// libsd 0x2EB8 BlockTransStatus(channel, flag): where a block (streaming) transfer is: the IOP address its DMA has
// reached (low 24 bits; 0 when auto-DMA is off) with the buffer half playing in the top byte. The DMA address and
// g_blockHalf are read twice, and the first address kept when the half didn't change between the reads but the
// address did. flag is unused; the channel isn't masked.
#include "libsd.h"
using namespace libsd;

IOP_DECOMP(libsd, 0x2EB8, BlockTransStatus)
{
    const uint32_t ch = arg(c, 0);
    const uint32_t madr = DMA_MADR + ch * 0x440;
    const uint32_t halfA = ld32(c, mod(c, g_blockHalf) + 4 * ch);
    const uint32_t madrA = ld32(c, madr);
    const uint32_t halfB = ld32(c, mod(c, g_blockHalf) + 4 * ch);
    uint32_t reached = ld32(c, madr);
    if (halfA == halfB && madrA != reached)
        reached = madrA;
    if ((ld16(c, SPU2_ADMAS + (ch << 10)) & 7) == 0)
        reached = 0;
    ret(c, (halfB << 24) | (reached & 0x00FFFFFFu));
}
