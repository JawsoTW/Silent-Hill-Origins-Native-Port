// 0x1C42D0 Fade_1C42D0(obj, up): obj+0x2D0 moves by 0.1 up or down, clamped to 0..1; returns 1 while it moves freely
// and 0 when it hit the limit.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C42D0, Fade_1C42D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float step = asFloat(0x3DCCCCCDu);
    setReg(ctx, 2, 1);
    if (reg64(ctx, 5) != 0)
    {
        const float v = FPU_ADD_S(g.ldf(obj + 0x2D0u), step);
        ctx->f[0] = v;
        ctx->f[1] = step;
        ctx->f[2] = 1.0f;
        g.stf(obj + 0x2D0u, v);
        if (FPU_C_OLT_S(1.0f, v))
        {
            g.stf(obj + 0x2D0u, 1.0f);
            setReg(ctx, 2, 0);
        }
    }
    else
    {
        const float v = FPU_SUB_S(g.ldf(obj + 0x2D0u), step);
        ctx->f[0] = v;
        ctx->f[1] = step;
        ctx->f[2] = 0.0f;
        g.stf(obj + 0x2D0u, v);
        if (FPU_C_OLT_S(v, 0.0f))
        {
            g.stf(obj + 0x2D0u, 0.0f);
            setReg(ctx, 2, 0);
        }
    }
    retVoid(ctx);
}
