// libsd 0x1C70 sceSdBlockTrans(channel, mode, iopAddr, size, ...): starts (or stops) a block transfer: the
// continuous stream DMA used for PCM output/input on DMA channel (its low bit). mode & 3: 0 write (play from
// iopAddr), 3 write starting at the extra address argument, 1 read, 2 stop. Mode flags: 0x80 = two more arguments
// (a function, which must be non-zero, and its argument) that the DMA interrupt asks for each next buffer; 0x10 =
// the buffer is two halves played in turn (size is halved; when 0x80 isn't given). The transfer itself is BlockTransWrite / BlockTransRead. Returns their result (on an
// error the channel's state is reset), DmaControl's stop result, or: -100 size 0, a bad mode or a zero callback, -210 the channel's DMA is busy.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x1C70, sceSdBlockTrans)
{
    st32(c, c.sp + 0xC, c.a[3]); // the original spills a3 to its argument slot (the varargs follow it)
    const uint32_t channel = arg(c, 0), mode = arg(c, 1), iopAddr = arg(c, 2);
    uint32_t size = arg(c, 3);
    const uint32_t f = frame(c, 0x48);
    saveRa(c, 0x40);
    const uint32_t local = f + 0x18;
    const uint32_t ch = channel & 1;
    const uint32_t data = mod(c, g_transIntrData) + 8 * ch, counts = mod(c, g_blockCallback) + 8 * ch;
    const uint32_t busy = call(c, mod(c, fn_DmaControl), (ch << 4) | 4);
    const uint32_t kind = mode & 3;

    auto reset = [&]() {
        st32(c, local, ch);
        st32(c, counts, 0);
        st32(c, counts + 4, 0);
        st32(c, data, ch);
        st32(c, local, ld32(c, counts + 4));
    };

    if (kind == 2)
    {
        reset();
        call(c, mod(c, fn_DmaControl), (ch << 4) | 0xA);
        return;
    }
    if (size == 0)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    if (busy != 0)
    {
        ret(c, static_cast<uint32_t>(-210));
        return;
    }
    int32_t result;
    if (kind == 0 || kind == 3)
    {
        st32(c, data, ch | 0x600);
        uint32_t start = 0, next = 4; // the extra arguments: [start address (mode 3)], [callback, its argument (0x80)]
        if (kind == 3)
            start = arg(c, next++);
        st32(c, counts, 0);
        st32(c, counts + 4, 0);
        if (mode & 0x80)
        {
            const uint32_t callback = arg(c, next), callbackArg = arg(c, next + 1);
            if (callback == 0)
            {
                st32(c, data, ch);
                ret(c, static_cast<uint32_t>(-100));
                return;
            }
            st32(c, counts, callback);
            st32(c, counts + 4, callbackArg);
            st32(c, data, ld32(c, data) | 0x8000);
            st32(c, local, ld32(c, counts + 4));
        }
        else if (mode & 0x10)
        {
            st32(c, data, ld32(c, data) | 0x1000);
            size >>= 1;
        }
        result = static_cast<int32_t>(call(c, mod(c, fn_BlockTransWrite), iopAddr, size,
                                           static_cast<int32_t>(static_cast<int16_t>(channel)), mode & 0xFFFF, start));
    }
    else // 1: read
    {
        st32(c, data, ch | 0xA00);
        st32(c, counts, 0);
        st32(c, counts + 4, 0);
        if (mode & 0x80)
        {
            const uint32_t callback = arg(c, 4), callbackArg = arg(c, 5);
            if (callback == 0)
            {
                st32(c, data, ch);
                ret(c, static_cast<uint32_t>(-100));
                return;
            }
            st32(c, counts, callback);
            st32(c, counts + 4, callbackArg);
            st32(c, data, ld32(c, data) | 0x8000);
            st32(c, local, ld32(c, counts + 4));
        }
        else if (mode & 0x10)
        {
            st32(c, data, ld32(c, data) | 0x1000);
            size >>= 1;
        }
        result = static_cast<int32_t>(call(c, mod(c, fn_BlockTransRead), iopAddr, size, ch, mode & 0xFFFF));
    }
    if (result < 0)
        reset();
    ret(c, static_cast<uint32_t>(result));
}
