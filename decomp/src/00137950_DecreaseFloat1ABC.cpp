// 0x137950 DecreaseFloat1ABC(obj, f12): when the float obj+0x1ABC is above 0 and obj+0x1B84 is not 10: +0x1ABC -=
// f12, and when that reaches 0 or less, +0x1ABC = 0 and +0x1ACC = +0x1AD0. Returns obj+0x1B84 ^ 10 (v0 left as it was
// when +0x1ABC was not above 0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x137950, DecreaseFloat1ABC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 0.0f;
    ctx->f[0] = g.ldf(obj + 0x1ABC);
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
        return retVoid(ctx);
    const uint32_t k = g.ld32(obj + 0x1B84) ^ 0xAu;
    if (k == 0)
        return ret(ctx, 0);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[12]);
    g.stf(obj + 0x1ABC, ctx->f[0]);
    if (setCC(ctx, FPU_C_LE_S(ctx->f[0], ctx->f[1])))
    {
        ctx->f[0] = g.ldf(obj + 0x1AD0);
        g.stf(obj + 0x1ABC, ctx->f[1]);
        g.stf(obj + 0x1ACC, ctx->f[0]);
    }
    ret(ctx, k);
}
