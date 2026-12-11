// libsd 0x2358 DmaControl(command, ...): the SPU2 DMA helper. command >> 4 is the channel (0 = core 0 / IOP DMA 4,
// 1 = core 1 / DMA 7); command & 0xF:
//   2 (address): set the transfer start address (TSA) to the sound RAM address given, rounded down to 16 bytes.
//   4 (busy?): -1 when the core is in a DMA mode (ATTR bits 4-5), its IOP DMA is running or auto-DMA is on; else 0.
//   6 (write to sound RAM) / 5 (read from it) (iopAddr, size): switch the core to DMA write (ATTR 0x20) / read
//      (0x30), clear / set the bus delay bits and start the IOP DMA in 64-byte blocks; returns the bytes it will move
//      (size rounded up to 64).
//   10 (stop): stop the IOP DMA and the core's DMA mode (waiting for both), clear auto-DMA, mark the channel idle
//      and set its event flag; returns the IOP address the DMA had reached (low 24 bits, plus g_blockHalf << 24 when
//      auto-DMA was on), or 0 when it wasn't running.
//   anything else: returns 0.
// The original spills its register arguments to its caller's argument slots and reads the extra ones from there.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x2358, DmaControl)
{
    for (int i = 0; i < 4; ++i)
        st32(c, c.sp + 4 * i, c.a[i]);
    const uint32_t command = arg(c, 0);
    const uint32_t f = frame(c, 0x40);
    saveRa(c, 0x38);
    const uint32_t local = f + 0x10, intrState = f + 0x14;
    const uint32_t ch = static_cast<uint32_t>(static_cast<int32_t>(command) >> 4);
    const uint32_t core = ch << 10;              // the core's SPU2 register offset
    const uint32_t dma = ch * 0x440;             // the channel's IOP DMA register offset
    const uint32_t chcr = DMA_CHCR + dma;
    const uint32_t arg1 = ld32(c, c.sp + 4), arg2 = ld32(c, c.sp + 8);

    switch ((command & 0xF) - 2)
    {
    case 0: // 2: transfer start address
    {
        const uint32_t tsa = (arg1 >> 1) & ~7u;
        st16(c, SPU2_TSA + 2 + core, tsa);
        st16(c, SPU2_TSA + core, tsa >> 16);
        st16(c, local, ld16(c, SPU2_TSA + core));
        ret(c, 0);
        return;
    }
    case 2: // 4: busy?
        if ((ld16(c, SPU2_ATTR + core) & 0x30) != 0 || (ld32(c, chcr) & 0x01000000u) != 0 ||
            ld16(c, SPU2_ADMAS + core) != 0)
            ret(c, 0xFFFFFFFFu);
        else
            ret(c, 0);
        return;
    case 3: // 5: read
    case 4: // 6: write
    {
        const bool write = (command & 0xF) == 6;
        call(c, mod(c, stub::CpuSuspendIntr), intrState);
        const uint32_t attr = ld16(c, SPU2_ATTR + core);
        st16(c, SPU2_ATTR + core, write ? ((attr & 0xFFCF) | 0x20) : (attr | 0x30));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, intrState));
        call(c, mod(c, write ? fn_SpuDelayClear : fn_SpuDelaySet), ch);
        const uint32_t size = ld32(c, c.sp + 8), address = ld32(c, c.sp + 4);
        const uint32_t blocks = (size >> 6) + ((size & 0x3F) != 0);
        st32(c, DMA_MADR + dma, address);
        st16(c, DMA_BCR_SIZE + dma, 0x10);
        st16(c, DMA_BCR_COUNT + dma, blocks);
        st32(c, chcr, write ? 0x01000201u : 0x01000200u);
        st16(c, local, ld32(c, chcr));
        ret(c, blocks << 6);
        return;
    }
    case 8: // 10: stop
    {
        uint32_t tag = 0, reached = 0;
        if (ld32(c, chcr) & 0x01000000u)
        {
            const uint32_t tagA = ld32(c, mod(c, g_blockHalf) + 4 * ch);
            const uint32_t madrA = ld32(c, DMA_MADR + dma);
            tag = ld32(c, mod(c, g_blockHalf) + 4 * ch);
            reached = ld32(c, DMA_MADR + dma);
            if (tagA == tag && madrA != reached)
                reached = madrA;
            st32(c, chcr, ld32(c, chcr) & 0xFEFFFFFFu);
            if ((ld16(c, SPU2_ATTR + core) & 0x30) != 0 && (ld16(c, SPU2_STAT + core) & 0x80) == 0)
            {
                // wait (at most 0x1000000 tries) for the core's DMA to be ready
                for (uint32_t n = 1; !(0x01000000u < n); ++n)
                    if (ld16(c, SPU2_STAT + core) & 0x80)
                        break;
            }
        }
        const uint32_t attrReg = SPU2_ATTR + core;
        if (ld16(c, attrReg) & 0x30)
        {
            call(c, mod(c, stub::CpuSuspendIntr), intrState);
            const uint32_t attr = ld16(c, attrReg);
            const uint32_t state = ld32(c, intrState);
            st16(c, attrReg, attr & 0xFFCF);
            call(c, mod(c, stub::CpuResumeIntr), state);
            if (ld16(c, attrReg) & 0x30)
                for (uint32_t n = 1; n < 0xF01; ++n)
                    if ((ld16(c, attrReg) & 0x30) == 0)
                        break;
        }
        bool autoDma = false;
        if (ld16(c, SPU2_ADMAS + core) & 7)
        {
            autoDma = true;
            st16(c, SPU2_ADMAS + core, 0);
        }
        if (call(c, mod(c, stub::QueryIntrContext)) != 0)
            call(c, mod(c, stub::iSetEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 1);
        else
            call(c, mod(c, stub::SetEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 1);
        st32(c, mod(c, g_transDone) + 4 * ch, 0);
        st32(c, mod(c, g_dmaIdle) + 4 * ch, 1);
        st32(c, mod(c, g_chainNext) + 4 * ch, 0);
        st16(c, local, ld32(c, mod(c, g_dmaIdle) + 4 * ch));
        uint32_t result = 0;
        if (reached != 0)
        {
            result = reached & 0x00FFFFFFu;
            if (autoDma)
                result |= tag << 24;
        }
        ret(c, result);
        return;
    }
    default:
        ret(c, 0);
        return;
    }
}
