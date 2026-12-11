// 0x2A9188 ZeroVector (unused, unused, v): v = {0, 0, 0} (x, z, y order); returns v, f0 = 0
#include "decomp_d.h"

PS2X_DECOMP(0x2A9188, ZeroVector, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 2);
    ctx->f[0] = 0.0f;
    g.stf(v + 0, 0.0f);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    ret(ctx, v);
}
