// 0x1BEC10 Overshoot_1BEC10(range, pos, d f12): the span {x +0, w +8}; f0 = x + d + *pos - (x + w); when it is above
// 0, *pos = *pos - f0 (stored and returned in f0).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1BEC10, Overshoot_1BEC10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t range = arg(ctx, 0), pos = arg(ctx, 1);
    const float x = g.ldf(range), p = g.ldf(pos), w = g.ldf(range + 8u);
    const float end = FPU_ADD_S(FPU_ADD_S(x, ctx->f[12]), p);
    const float over = FPU_SUB_S(end, FPU_ADD_S(x, w));
    ctx->f[12] = end;
    ctx->f[0] = over;
    if (FPU_C_OLT_S(0.0f, over))
    {
        ctx->f[0] = FPU_SUB_S(p, over);
        g.stf(pos, ctx->f[0]);
    }
    retVoid(ctx);
}
