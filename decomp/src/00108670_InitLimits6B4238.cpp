// 0x108670 InitLimits6B4238(on, id): with id = 0xFFFF (whole register) and on set, fills the floats at 0x6B4238:
// +0x20, +0x2C, +0x30 = 1.0, +0x3C = -10.0, +0x40 = 10.0 (f0), +0x18, +0x1C, +0x28, +0x38 = 0; returns 0x6B4238. Else
// returns 0xFFFF (id not 0xFFFF) or 0x6B0000.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x108670, InitLimits6B4238, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0x6B0000u);
    const uint32_t t = 0x6B4238u;
    ctx->f[1] = 1.0f;
    ctx->f[2] = -10.0f;
    ctx->f[0] = 10.0f;
    g.stf(t + 0x30, 1.0f);
    g.stf(t + 0x40, 10.0f);
    g.stf(t + 0x3C, -10.0f);
    g.stf(t + 0x20, 1.0f);
    g.st32(t + 0x18, 0);
    g.st32(t + 0x1C, 0);
    g.st32(t + 0x28, 0);
    g.stf(t + 0x2C, 1.0f);
    g.st32(t + 0x38, 0);
    ret(ctx, t);
}
