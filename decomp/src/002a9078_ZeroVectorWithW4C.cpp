// 0x2A9078 ZeroVectorWithW4C (obj, v): v.xyz = 0 (x, z, y order) and v.w = obj->+0x4C; returns v, f0 = 0
#include "decomp_d.h"

PS2X_DECOMP(0x2A9078, ZeroVectorWithW4C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 1);
    ctx->f[0] = 0.0f;
    g.stf(v + 0, 0.0f);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    g.stf(v + 0xC, g.ldf(arg(ctx, 0) + 0x4C));
    ret(ctx, v);
}
