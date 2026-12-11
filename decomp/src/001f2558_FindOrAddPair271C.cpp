// 0x1F2558 FindOrAddPair271C(obj, a, b): looks for a node with (+4, +8) = (a, b) in the list at obj+0x271C (next at
// +0); one holding (b, a) is turned into (a, b). Returns the node; if there is none, takes one (from the free list at
// obj+0x808 when the word at obj+0 is non-zero, else the next of the 0x1C-byte nodes at obj+0x80C, counter at
// obj+0x1D0C), sets it to (a, b) with +0x18 = obj, pushes it on the list and returns it. a and b are compared as
// whole registers.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F2558, FindOrAddPair271C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const uint64_t ka = reg64(ctx, 5), kb = reg64(ctx, 6);
    for (uint32_t n = g.ld32(obj + 0x271Cu); n != 0; n = g.ld32(n))
    {
        const uint64_t x = sext(g.ld32(n + 4u));
        if (x == ka && sext(g.ld32(n + 8u)) == kb)
            return ret(ctx, n);
        if (x == kb && sext(g.ld32(n + 8u)) == ka)
        {
            g.st32(n + 8u, b);
            g.st32(n + 4u, a);
            return ret(ctx, n);
        }
    }
    uint32_t n;
    if (g.ld32(obj) != 0)
    {
        n = g.ld32(obj + 0x808u);
        g.st32(obj + 0x808u, g.ld32(n));
    }
    else
    {
        const uint32_t k = g.ld32(obj + 0x1D0Cu);
        g.st32(obj + 0x1D0Cu, k + 1u);
        n = obj + (k * 0x1Cu + 0x80Cu);
    }
    g.st32(n + 4u, a);
    g.st32(n + 8u, b);
    g.st32(n + 0x18u, obj);
    g.st32(n, g.ld32(obj + 0x271Cu));
    g.st32(obj + 0x271Cu, n);
    ret(ctx, n);
}
