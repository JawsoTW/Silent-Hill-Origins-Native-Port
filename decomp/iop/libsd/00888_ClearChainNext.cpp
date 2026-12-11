// libsd 0x0888 ClearChainNext(channel): run when one block of a chained clear (sceSdCleanEffectWorkArea) has gone:
// moves to the next block of g_chain[channel] and starts its DMA (address, then g_zeroBlock and its size), and
// unhooks itself (g_chainNext) when that is the last block. Returns 0.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x0888, ClearChainNext)
{
    const uint32_t channel = arg(c, 0);
    frame(c, 0x20);
    const uint32_t index = mod(c, g_chainIndex) + 4 * channel;
    st32(c, index, ld32(c, index) + 1);
    if (!(static_cast<int32_t>(ld32(c, index)) < static_cast<int32_t>(ld32(c, mod(c, g_chainCount) + 4 * channel) - 1)))
        st32(c, mod(c, g_chainNext) + 4 * channel, 0);
    const uint32_t list = mod(c, g_chain) + channel * 0x308;
    call(c, mod(c, fn_DmaControl), (channel << 4) | 2, ld32(c, list + ld32(c, index) * 8));
    call(c, mod(c, fn_DmaControl), (channel << 4) | 6, mod(c, g_zeroBlock), ld32(c, list + ld32(c, index) * 8 + 4));
    ret(c, 0);
}
