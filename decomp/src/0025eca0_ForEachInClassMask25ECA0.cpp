// 0x25ECA0 ForEachInClassMask25ECA0(mask, flags, filter): with flags | 0x40000000 in gp-0x79E8 for the duration,
// walks the object lists of every class whose bit is set in mask (list heads at 0x7043B0, next +0, object +4).
// Without a filter every object's update (+0x48) runs; with one, the filter's answer per object picks: 1 runs the
// update, 2 hands the object to 0x2544B8, anything else skips it. gp-0x79E8 goes back to 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25ECA0, ForEachInClassMask25ECA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    const uint32_t gp = reg(ctx, 28);
    uint32_t mask = arg(ctx, 0);
    const uint32_t filter = arg(ctx, 2);
    uint32_t v0 = 0x40000000u; // the game's v0 as it goes, which is what it hands back
    g.st32(gp - 0x79E8u, arg(ctx, 1) | 0x40000000u);
    setReg64(ctx, 5, reg64(ctx, 5) | 0x40000000u); // the game ORs it into a1 itself, which the callees see
    for (uint32_t index = 0; mask != 0; mask >>= 1, ++index)
    {
        v0 = mask & 1u;
        if (v0 == 0)
            continue;
        v0 = 0x7043B0u + 4u * index;
        for (uint32_t node = g.ld32(v0); node != 0; node = g.ld32(node))
        {
            const uint32_t object = g.ld32(node + 4u);
            if (filter == 0)
            {
                v0 = call(rdram, ctx, runtime, g.ld32(object + 0x48u), {object});
                continue;
            }
            v0 = call(rdram, ctx, runtime, filter, {object});
            if (v0 == 1)
            {
                const uint32_t target = g.ld32(node + 4u);
                v0 = call(rdram, ctx, runtime, g.ld32(target + 0x48u), {target});
            }
            else if (v0 == 2)
                v0 = call(rdram, ctx, runtime, 0x2544B8u, {g.ld32(node + 4u)});
        }
    }
    g.st32(gp - 0x79E8u, 0);
    return ret(ctx, v0);
}
