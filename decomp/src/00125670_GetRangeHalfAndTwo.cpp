// 0x125670 GetRangeHalfAndTwo(obj, p): *obj = 0.5, *p = 2.0 (the second and third arguments).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125670, GetRangeHalfAndTwo, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), p = arg(ctx, 2);
    g.stf(obj, 0.5f);
    g.stf(p, 2.0f);
    ctx->f[0] = 0.5f;
    retVoid(ctx);
}
