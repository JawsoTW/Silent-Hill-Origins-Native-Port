// libsd 0x29EC TransIntrHandler(data): the IOP DMA interrupt handler of channel 4 / 7 (data = &g_transIntrData[ch]).
// data->mode says what was running: bits 0xC00 0x400 = a write to sound RAM, 0x800 = a read from it (anything else:
// nothing is done); bit 0 the channel; bits 0x300 0x100 = a voice transfer, 0x200 = a block (streaming) transfer.
//   voice: wait for the core's DMA to be ready and leave DMA mode; after a read flush the data cache. A chained
//      transfer goes on through g_chainNext(ch, 0); otherwise set the channel's event flag, then call the
//      transfer-interrupt handler (ch, data->arg) or the transfer callback (marking the channel idle), or with
//      neither just note g_transDone.
//   block, mode 0x8000 (a callback feeds the buffers): ask g_blockCallback(ch, arg, &address, &size) for the next
//      buffer and restart the DMA on it; size <= 0 (or no callback) ends the transfer (AutoDmaOff). No handler call.
//   block, mode 0x1000 (two halves): restart the DMA on the other half of the buffer; otherwise end the transfer.
//      Then flush after a read and call the handler or callback as above (without marking the channel idle).
// Always returns 1 (the interrupt was handled).
#include "libsd.h"
using namespace libsd;

namespace
{
    // the handler or callback the transfer was started with; v0 = the function, as the original's jalr leaves it
    void CallHandler(Ctx &c, uint32_t ch, uint32_t data, bool markIdle)
    {
        const uint32_t handler = ld32(c, mod(c, g_transIntrHandler) + 4 * ch);
        if (handler != 0)
        {
            if (markIdle)
                st32(c, mod(c, g_dmaIdle) + 4 * ch, 1);
            const uint32_t argument = ld32(c, data + 4);
            c.v0 = handler;
            call(c, handler, ch, argument);
            return;
        }
        const uint32_t callback = ld32(c, mod(c, g_transCallback) + 4 * ch);
        if (callback != 0)
        {
            if (markIdle)
                st32(c, mod(c, g_dmaIdle) + 4 * ch, 1);
            c.v0 = callback;
            call(c, callback);
        }
        else if (markIdle)
            st32(c, mod(c, g_transDone) + 4 * ch, 1);
    }
}

IOP_DECOMP(libsd, 0x29EC, TransIntrHandler)
{
    const uint32_t data = arg(c, 0);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x3C);
    const uint32_t mode = ld32(c, data);
    uint32_t write;
    if ((mode & 0xC00) == 0x400)
        write = 1;
    else if ((mode & 0xC00) == 0x800)
        write = 0;
    else
    {
        ret(c, 1);
        return;
    }
    const uint32_t ch = mode & 1;
    const uint32_t core = ch << 10, dma = ch * 0x440;

    if ((mode & 0x300) == 0x100) // voice transfer
    {
        const uint32_t stat = SPU2_STAT + core;
        if ((ld16(c, stat) & 0x80) == 0)
            for (uint32_t n = 1; !(0x01000000 < static_cast<int32_t>(n)); ++n)
                if (ld16(c, stat) & 0x80)
                    break;
        const uint32_t attr = SPU2_ATTR + core;
        st16(c, attr, ld16(c, attr) & 0xFFCF);
        if (ld16(c, attr) & 0x30)
            for (uint32_t n = 1; n < 0xF01; ++n)
                if ((ld16(c, attr) & 0x30) == 0)
                    break;
        if (!write)
            call(c, mod(c, stub::FlushDcache));
        const uint32_t next = ld32(c, mod(c, g_chainNext) + 4 * ch);
        if (next != 0)
        {
            c.v0 = next;
            call(c, next, ch, 0);
            ret(c, 1);
            return;
        }
        call(c, mod(c, stub::iSetEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 1);
        CallHandler(c, ch, data, true);
        ret(c, 1);
        return;
    }
    if ((mode & 0x300) != 0x200)
    {
        ret(c, 1);
        return;
    }

    // block transfer
    const uint32_t chcr = DMA_CHCR + dma;
    if (mode & 0x8000)
    {
        const uint32_t cb = mod(c, g_blockCallback) + 8 * ch;
        const uint32_t fn = ld32(c, cb);
        if (fn != 0)
        {
            const uint32_t address = f + 0x14, size = f + 0x18;
            const uint32_t argument = ld32(c, cb + 4);
            c.v0 = fn;
            call(c, fn, ch, argument, address, size);
            const int32_t bytes = static_cast<int32_t>(ld32(c, size));
            if (bytes <= 0)
            {
                call(c, mod(c, 0x29A8), ch, ch << 9);
                st32(c, cb, 0);
                st32(c, cb + 4, 0);
            }
            else
            {
                const int32_t q = bytes >> 6;
                st16(c, DMA_BCR_COUNT + dma, q + ((bytes - (q << 6)) > 0));
                st32(c, DMA_MADR + dma, ld32(c, address));
                st32(c, chcr, write | 0x01000200u);
                st32(c, f + 0x10, ld32(c, chcr));
            }
        }
        else
            call(c, mod(c, 0x29A8), ch, ch << 9);
        if (!write)
            call(c, mod(c, stub::FlushDcache));
        ret(c, 1);
        return;
    }
    if (mode & 0x1000)
    {
        const uint32_t half = 1 - ld32(c, mod(c, g_blockHalf) + 4 * ch);
        const uint32_t address =
            ld32(c, mod(c, g_blockBuffer) + 4 * ch) + half * ld32(c, mod(c, g_blockHalfSize) + 4 * ch);
        const int32_t halfSize = static_cast<int32_t>(ld32(c, mod(c, g_blockHalfSize) + 4 * ch));
        st16(c, DMA_BCR_COUNT + dma, halfSize / 64 + (halfSize % 64 > 0));
        st32(c, mod(c, g_blockHalf) + 4 * ch, half);
        st32(c, DMA_MADR + dma, address);
        st32(c, chcr, write | 0x01000200u);
        st32(c, f + 0x10, ld32(c, chcr));
    }
    else
        call(c, mod(c, 0x29A8), ch, ch << 9);
    if (!write)
        call(c, mod(c, stub::FlushDcache));
    CallHandler(c, ch, data, false);
    ret(c, 1);
}
