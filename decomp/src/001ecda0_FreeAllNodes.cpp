// 0x1ECDA0 FreeAllNodes(list): clears list->+8 / +0xC, moves every node of the chain at list->+0x20 (next at +0) onto
// the global free list at 0x33E7A8, counting 0x33E7AC down once per node, then clears list->+0x14. Returns the last
// count (or 0 if the chain was empty).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ECDA0, FreeAllNodes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    uint32_t v0 = g.ld32(list + 0x20);
    g.st32(list + 0xC, 0);
    g.st32(list + 8, 0);
    while (g.ld32(list + 0x20) != 0)
    {
        const uint32_t n = g.ld32(list + 0x20);
        g.st32(list + 0x20, g.ld32(n));
        g.st32(n, g.ld32(0x33E7A8u));
        g.st32(0x33E7A8u, n);
        v0 = g.ld32(0x33E7ACu) - 1;
        g.st32(0x33E7ACu, v0);
    }
    g.st32(list + 0x14, 0);
    ret(ctx, v0);
}
