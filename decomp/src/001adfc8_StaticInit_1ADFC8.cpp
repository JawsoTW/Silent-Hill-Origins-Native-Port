// 0x1ADFC8 StaticInit_1ADFC8(init, priority): for priority 0xFFFF, the list at 0x6F8610 {count, head, tail, vtable
// 0x69B8C0 at +0xC; nodes +0 next, +4 prev}: init empties it, otherwise (exit) its nodes are unlinked one by one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ADFC8, StaticInit_1ADFC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kList = 0x6F8610u;
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, 0x69B8C0u);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 4, kList);
        g.st32(kList + 0xCu, 0x69B8C0u);
        g.st32(kList, 0);
        g.st32(kList + 8u, 0);
        g.st32(kList + 4u, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, kList);
    g.st32(kList + 0xCu, 0x69B8C0u);
    setReg(ctx, 2, g.ld32(kList + 4u));
    while (const uint32_t node = g.ld32(kList + 4u))
    {
        const uint32_t prev = g.ld32(node + 4u), next = g.ld32(node);
        if (prev != 0)
            g.st32(prev, next);
        else
            g.st32(kList + 4u, next);
        const uint32_t next2 = g.ld32(node), prev2 = g.ld32(node + 4u);
        if (next2 != 0)
            g.st32(next2 + 4u, prev2);
        else
            g.st32(kList + 8u, prev2);
        g.st32(kList, g.ld32(kList) - 1u);
        setReg(ctx, 3, node);
        setReg(ctx, 4, next2);
        setReg(ctx, 2, g.ld32(kList + 4u));
    }
    retVoid(ctx);
}
