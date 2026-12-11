// libsd 0x1890 sceSdVoiceTrans(channel, mode, iopAddr, spuAddr, size): starts a DMA transfer between IOP memory and
// sound RAM on DMA channel (its low bit). mode & 3: 0 write to sound RAM, 1 read from it; mode & 8 (write only):
// written by the CPU through the data port (PioWrite), done on return. The size is rounded up to 0x40 bytes. Returns the DMA start's result (or, for
// a PIO write, the rounded size), or: -100 size 0 or a bad mode, -210 the channel's DMA is busy, -201 a transfer is
// already running.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x1890, sceSdVoiceTrans)
{
    const uint32_t ch = arg(c, 0) & 1, mode = arg(c, 1), iopAddr = arg(c, 2), spuAddr = arg(c, 3);
    const uint32_t size = arg(c, 4);
    frame(c, 0x38);
    if (size == 0)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    if (call(c, mod(c, fn_DmaControl), (ch << 4) | 4) != 0)
    {
        ret(c, static_cast<uint32_t>(-210));
        return;
    }
    if (ld32(c, mod(c, g_dmaIdle) + 4 * ch) != 1)
    {
        ret(c, static_cast<uint32_t>(-201));
        return;
    }
    const uint32_t direction = mode & 3;
    if (direction != 0 && direction != 1)
    {
        ret(c, static_cast<uint32_t>(-100));
        return;
    }
    const uint32_t rounded = ((size >> 6) << 6) + ((size & 0x3F) ? 0x40 : 0);
    st32(c, mod(c, g_transIntrData) + 8 * ch, ch | (direction == 0 ? 0x500 : 0x900));
    st32(c, mod(c, g_blockCallback) + 8 * ch, 0);
    st32(c, mod(c, g_blockCallback) + 8 * ch + 4, 0);
    if (direction == 1)
        st32(c, mod(c, g_pioDone) + 4 * ch, 0);
    call(c, mod(c, fn_DmaControl), (ch << 4) | 2, spuAddr);
    if (call(c, mod(c, stub::QueryIntrContext)) != 0)
        call(c, mod(c, stub::iClearEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 0xFFFFFFFEu);
    else
        call(c, mod(c, stub::ClearEventFlag), ld32(c, mod(c, g_transEvent) + 4 * ch), 0xFFFFFFFEu);
    st32(c, mod(c, g_dmaIdle) + 4 * ch, 0);
    if (direction == 1)
    {
        call(c, mod(c, fn_DmaControl), (ch << 4) | 5, iopAddr, rounded);
        return;
    }
    if ((mode & 8) == 0)
    {
        st32(c, mod(c, g_pioDone) + 4 * ch, 0);
        call(c, mod(c, fn_DmaControl), (ch << 4) | 6, iopAddr, rounded);
        return;
    }
    st32(c, mod(c, g_pioDone) + 4 * ch, 1);
    call(c, mod(c, fn_PioWrite), iopAddr, rounded, ch);
    ret(c, rounded);
}
