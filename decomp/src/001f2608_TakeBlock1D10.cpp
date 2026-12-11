// 0x1F2608 TakeBlock1D10(obj): takes a 0x50-byte block: the first of the free list at obj+0x1D10 (unlinked), or else
// the next unused one of the array at obj+0x1D14 (count at obj+0x2714, then incremented). The block gets {+0 next =
// the list at obj+0x2718 (it becomes the head), +4 = 0, +8 = 0x10, +0x4C = obj}. Returns the block.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F2608, TakeBlock1D10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t block = g.ld32(obj + 0x1D10u);
    if (block != 0)
        g.st32(obj + 0x1D10u, g.ld32(block));
    else
    {
        const uint32_t n = g.ld32(obj + 0x2714u);
        g.st32(obj + 0x2714u, n + 1u);
        block = obj + n * 0x50u + 0x1D14u;
    }
    g.st32(block + 0x4Cu, obj);
    g.st32(block, g.ld32(obj + 0x2718u));
    g.st32(obj + 0x2718u, block);
    g.st32(block + 8u, 0x10);
    g.st32(block + 4u, 0);
    ret(ctx, block);
}
