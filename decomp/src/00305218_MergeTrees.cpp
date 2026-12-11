// 0x305218 MergeTrees (&roots, a, b): goes up from a and b to their top nodes (parent at +0xC); the same top: nothing (returns 0).
// Else b's top goes at the end of the sibling chain (+4) of a's top, gets a's top as its parent, and is taken out of
// the root list (next at +8) that starts at *roots; returns b's top
#include "decomp_d.h"

PS2X_DECOMP(0x305218, MergeTrees, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t link = arg(ctx, 0);
    auto top = [&](uint32_t n) {
        while (g.ld32(n + 0xC) != 0)
            n = g.ld32(n + 0xC);
        return n;
    };
    const uint32_t topA = top(arg(ctx, 1)), topB = top(arg(ctx, 2));
    if (topA == topB)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t last = topA;
    while (g.ld32(last + 4) != 0)
        last = g.ld32(last + 4);
    g.st32(last + 4, topB);
    g.st32(topB + 0xC, topA);
    while (g.ld32(link) != topB) // find the root-list link that points at b's top
        link = g.ld32(link) + 8;
    g.st32(link, g.ld32(topB + 8));
    ret(ctx, topB);
}
