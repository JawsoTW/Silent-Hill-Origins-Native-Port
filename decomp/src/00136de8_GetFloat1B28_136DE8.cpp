// 0x136DE8 GetFloat1B28_136DE8(obj): the float at +0x1B28 of the object (in f0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x136DE8, GetFloat1B28_136DE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x1B28);
    retVoid(ctx);
}
