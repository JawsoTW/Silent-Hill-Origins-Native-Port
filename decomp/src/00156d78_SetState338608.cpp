// 0x156D78 SetState338608(on): for the object at 0x338608 (returns 0x340000 if none): on (whole register) and +0x4C
// clear: +0x4C = 1, +0xA0 = +0xA4 = +0x50 = 0; on = 0 and +0x4C set: +0x50 = 1. Returns 1, or 0 when on = 0 and +0x4C
// is clear.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156D78, SetState338608, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = g.ld32(0x338608u);
    if (o == 0)
        return ret(ctx, 0x340000u);
    const uint32_t active = g.ld32(o + 0x4C);
    if (reg64(ctx, 4) != 0)
    {
        if (active == 0)
        {
            g.st32(o + 0xA4, 0);
            g.st32(o + 0x4C, 1);
            g.st32(o + 0x50, 0);
            g.st32(o + 0xA0, 0);
        }
        return ret(ctx, 1);
    }
    if (active == 0)
        return ret(ctx, 0);
    if (g.ld32(o + 0x50) == 0)
        g.st32(o + 0x50, 1);
    ret(ctx, 1);
}
