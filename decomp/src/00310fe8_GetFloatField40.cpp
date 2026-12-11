// 0x310FE8 GetFloatField40 (obj): f0 = obj->+0x40 (a float), v0 untouched
#include "decomp_d.h"

PS2X_DECOMP(0x310FE8, GetFloatField40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = g.ldf(arg(ctx, 0) + 0x40);
    retVoid(ctx);
}
