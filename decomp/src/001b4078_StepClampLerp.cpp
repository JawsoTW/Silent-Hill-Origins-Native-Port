// 0x1B4078 StepClampLerp(t, out, step f12, max f13, scale f14, from f15, to f16): *t += step; if max <= *t then
// *t = max and returns 0, else 1; then *out = from + (to - from) * *t * scale.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B4078, StepClampLerp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 0);
    const float v = FPU_ADD_S(g.ldf(t), ctx->f[12]);
    g.stf(t, v);
    uint32_t r = 1;
    if (FPU_C_OLE_S(ctx->f[13], v))
    {
        g.stf(t, ctx->f[13]);
        r = 0;
    }
    const float d = FPU_SUB_S(ctx->f[16], ctx->f[15]);
    const float cur = g.ldf(t);
    ctx->f[1] = cur;
    const float o = FPU_ADD_S(ctx->f[15], FPU_MUL_S(FPU_MUL_S(d, cur), ctx->f[14]));
    g.stf(arg(ctx, 1), o);
    ctx->f[0] = o;
    ret(ctx, r);
}
