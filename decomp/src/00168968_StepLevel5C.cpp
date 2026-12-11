// 0x168968 StepLevel5C(obj, f12): the float obj+0x5C goes up by f12 * +0x60 (at most 1.0) when obj+0x50 is set, else
// down by f12 * +0x64 (at least 0). Then +0x6C = +0x58 * it, +0x68 = +0x54 * it and +0x70 = (int)(+0x6C * 1024).
// Returns obj+0x50.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x168968, StepLevel5C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t up = g.ld32(obj + 0x50);
    if (up != 0)
    {
        ctx->f[0] = g.ldf(obj + 0x60);
        ctx->f[1] = g.ldf(obj + 0x5C);
        ctx->f[0] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
        ctx->f[2] = 1.0f;
        ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
        const bool over = setCC(ctx, FPU_C_LT_S(ctx->f[2], ctx->f[1]));
        g.stf(obj + 0x5C, ctx->f[1]);
        if (over)
            g.stf(obj + 0x5C, ctx->f[2]);
    }
    else
    {
        ctx->f[0] = g.ldf(obj + 0x64);
        ctx->f[1] = g.ldf(obj + 0x5C);
        ctx->f[0] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
        ctx->f[2] = 0.0f;
        ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
        const bool under = setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[2]));
        g.stf(obj + 0x5C, ctx->f[1]);
        if (under)
            g.stf(obj + 0x5C, ctx->f[2]);
    }
    ctx->f[3] = g.ldf(obj + 0x5C);
    ctx->f[1] = g.ldf(obj + 0x58);
    ctx->f[0] = g.ldf(obj + 0x54);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[3]);
    ctx->f[2] = 1024.0f;
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[3]);
    ctx->f[2] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
    g.stf(obj + 0x6C, ctx->f[1]);
    g.stf(obj + 0x68, ctx->f[0]);
    const uint32_t fixed = static_cast<uint32_t>(cvtWS(ctx->f[2]));
    ctx->f[0] = asFloat(fixed);
    g.st32(obj + 0x70, fixed);
    ret(ctx, up);
}
