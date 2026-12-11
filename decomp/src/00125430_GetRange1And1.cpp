// 0x125430 GetRange1And1(obj, p): *obj = 1.0, *p = 1.0 (the second and third arguments).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125430, GetRange1And1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), p = arg(ctx, 2);
    g.stf(obj, 1.0f);
    g.stf(p, 1.0f);
    ctx->f[0] = 1.0f;
    retVoid(ctx);
}
