// libsd 0x1C08 sceSdStopTrans(channel): stops the voice/block transfer on the DMA channel (its low bit): marks it
// stopped in g_transIntrData, clears its counts and runs DmaControl's stop. Returns what that returns.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x1C08, sceSdStopTrans)
{
    const uint32_t ch = arg(c, 0) & 1;
    const uint32_t local = frame(c, 0x20) + 0x10;
    st32(c, local, ch);
    st32(c, mod(c, g_transIntrData) + 8 * ch, ch);
    st32(c, mod(c, g_blockCallback) + 8 * ch, 0);
    st32(c, mod(c, g_blockCallback) + 8 * ch + 4, 0);
    st32(c, local, ld32(c, mod(c, g_blockCallback) + 8 * ch + 4));
    call(c, mod(c, fn_DmaControl), (ch << 4) | 0xA);
}
