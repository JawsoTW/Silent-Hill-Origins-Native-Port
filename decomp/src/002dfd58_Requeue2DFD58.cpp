// 0x2DFD58 Requeue2DFD58 (obj): when obj +0xC bit 0 is set: unlinks obj (+0 next, +4 prev), lets go of its owner +8 (0x2D9DC0(owner, 6,
// 2, 0) and, when that answers, 0x2D9C40(owner, 6, 1, 0); then 0x2D9CF0(owner, 9, 1, 0)), puts obj at the head of the
// list at gp-0x6FD8, takes it off the counters (gp-0x73E8 one less, gp-0x73E4 minus its weight +0x10), copies +0x24 to
// +0x20 and clears bits 0-1, +0x58 and +0x10. Then 0x2DFEF0(obj), sets bit 1 and the weight to the byte +0x1D of its
// template +0x28 (2 instead when the template's +0x54 bit 1 is set, 0x2D9DC0(gp-0x73F0 word, 3, 2, 0) answers 4 and that
// word's first pointer chain ends at 0x6AFE00), and counts it back in. Returns the weight
#include "decomp_d.h"

PS2X_DECOMP(0x2DFD58, Requeue2DFD58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t gp = reg(ctx, 28), list = gp - 0x6FD8, count = gp - 0x73E8, weight = gp - 0x73E4;
    if (g.ld32(obj + 0xC) & 1)
    {
        g.st32(g.ld32(obj + 4), g.ld32(obj + 0));
        g.st32(g.ld32(obj + 0) + 4, g.ld32(obj + 4));
        const uint32_t owner = g.ld32(obj + 8);
        if (owner != 0)
        {
            if (jal(rdram, ctx, runtime, 0x2D9DC0u, {owner, 6, 2, 0}) != 0)
                jal(rdram, ctx, runtime, 0x2D9C40u, {owner, 6, 1, 0});
            jal(rdram, ctx, runtime, 0x2D9CF0u, {owner, 9, 1, 0});
            g.st32(obj + 8, 0);
        }
        const uint32_t first = g.ld32(list);
        g.st32(obj + 4, list);
        g.st32(obj + 0, first);
        const uint32_t n = g.ld32(count);
        g.st32(g.ld32(list) + 4, obj);
        g.st32(list, obj);
        g.st32(count, n - 1);
        g.st32(weight, g.ld32(weight) - g.ld32(obj + 0x10));
        g.st32(obj + 0x20, g.ld32(obj + 0x24));
        g.st32(obj + 0xC, g.ld32(obj + 0xC) & 0xFFFFFFFCu);
        g.st32(obj + 0x58, 0);
        g.st32(obj + 0x10, 0);
    }
    jal(rdram, ctx, runtime, 0x2DFEF0u, {obj});
    const uint32_t flags = g.ld32(obj + 0xC);
    g.st32(obj + 0x10, 1);
    const uint32_t tmpl = g.ld32(obj + 0x28);
    g.st32(obj + 0xC, flags | 2);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x10, g.ld8(tmpl + 0x1D));
    if (g.ld32(tmpl + 0x54) & 2)
        if (jal(rdram, ctx, runtime, 0x2D9DC0u, {g.ld32(gp - 0x73F0), 3, 2, 0}) == 4 &&
            g.ld32(g.ld32(g.ld32(g.ld32(gp - 0x73F0)))) == 0x6AFE00u)
            g.st32(obj + 0x10, 2);
    const uint32_t w = g.ld32(obj + 0x10);
    g.st32(weight, g.ld32(weight) + w);
    g.st32(count, g.ld32(count) + 1);
    ret(ctx, w);
}
