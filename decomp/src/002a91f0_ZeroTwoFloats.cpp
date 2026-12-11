// 0x2A91F0 ZeroTwoFloats (unused, unused, &a, &b): *b = *a = 0.0 (b first); returns 1, f0 = 0
#include "decomp_d.h"

PS2X_DECOMP(0x2A91F0, ZeroTwoFloats, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = 0.0f;
    g.stf(arg(ctx, 3), 0.0f);
    g.stf(arg(ctx, 2), 0.0f);
    ret(ctx, 1);
}
