// 0x1379C8 AddFloat1ABCPercent(obj, f12): clears the float obj+0x1ACC when it is above 0, then +0x1ABC += f12 / 100 *
// +0x1AC0, at most +0x1AC0 (f0 = the sum before the limit).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1379C8, AddFloat1ABCPercent, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 0.0f;
    ctx->f[0] = g.ldf(obj + 0x1ACC);
    if (setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
        g.stf(obj + 0x1ACC, ctx->f[1]);
    ctx->f[1] = 100.0f;
    ctx->f[2] = g.ldf(obj + 0x1AC0);
    ctx->f[1] = FPU_DIV_S(ctx->f[12], ctx->f[1]);
    ctx->f[0] = g.ldf(obj + 0x1ABC);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    g.stf(obj + 0x1ABC, ctx->f[0]);
    if (setCC(ctx, FPU_C_LT_S(ctx->f[2], ctx->f[0])))
        g.stf(obj + 0x1ABC, ctx->f[2]);
    retVoid(ctx);
}
