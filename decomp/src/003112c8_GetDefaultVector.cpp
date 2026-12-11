// 0x3112C8 GetDefaultVector (unused, v): v = {0, 0, 0, w} with w the float at 0x6B3DEC (stored x, w, z, y); returns v, f0 = 0
#include "decomp_d.h"

PS2X_DECOMP(0x3112C8, GetDefaultVector, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 1);
    ctx->f[0] = 0.0f;
    const float w = g.ldf(0x6B3DECu);
    g.stf(v + 0, 0.0f);
    g.stf(v + 0xC, w);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    ret(ctx, v);
}
