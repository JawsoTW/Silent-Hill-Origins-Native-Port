// 0x1AE3F0 SetFloat18(obj, v f12): float obj+0x18 = v.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AE3F0, SetFloat18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(arg(ctx, 0) + 0x18u, ctx->f[12]);
    retVoid(ctx);
}
