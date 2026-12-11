// 0x1C0598 FitRect_1C0598(rect): keeps a {x, y, w, h} rectangle on the 512x448 screen: when the width scaled by
// 1088/1920 and the aspect (0.857, or 0.643 when *(*0x33830C + 0x198) is set) reaches 448 it pulls y up so the
// height fits and then, as the game does, clears any y above 0; else centres it, y = (448 - scaled) / 2. x is
// kept left of 512 - w and likewise cleared above 0. All four end up truncated to whole numbers. Returns y.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C0598, FitRect_1C0598, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rect = arg(ctx, 0);
    const bool wide = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0;
    const float aspect = asFloat(wide ? 0x3F24924Au : 0x3F5B6DB7u);
    const float scaled = FPU_MUL_S(FPU_DIV_S(FPU_DIV_S(g.ldf(rect + 8u), 1920.0f), aspect), 1088.0f);
    if (FPU_C_OLE_S(448.0f, scaled))
    {
        const float top = FPU_DIV_S(FPU_SUB_S(448.0f, g.ldf(rect + 0xCu)), aspect);
        if (FPU_C_OLT_S(g.ldf(rect + 4u), top))
            g.stf(rect + 4u, top);
        if (FPU_C_OLT_S(0.0f, g.ldf(rect + 4u)))
            g.stf(rect + 4u, 0.0f);
    }
    else
    {
        g.stf(rect + 4u, FPU_MUL_S(FPU_SUB_S(448.0f, scaled), 0.5f));
    }
    const float left = FPU_SUB_S(512.0f, g.ldf(rect + 8u));
    if (FPU_C_OLT_S(g.ldf(rect), left))
        g.stf(rect, left);
    if (FPU_C_OLT_S(0.0f, g.ldf(rect)))
        g.stf(rect, 0.0f);
    const int32_t x = cvtWS(g.ldf(rect)), y = cvtWS(g.ldf(rect + 4u));
    const int32_t w = cvtWS(g.ldf(rect + 8u)), h = cvtWS(g.ldf(rect + 0xCu));
    ctx->f[0] = static_cast<float>(x);
    ctx->f[1] = static_cast<float>(y);
    ctx->f[2] = static_cast<float>(w);
    ctx->f[3] = static_cast<float>(h);
    g.stf(rect, ctx->f[0]);
    g.stf(rect + 4u, ctx->f[1]);
    g.stf(rect + 8u, ctx->f[2]);
    g.stf(rect + 0xCu, ctx->f[3]);
    ctx->f[4] = aspect;
    setReg(ctx, 5, static_cast<uint32_t>(x));
    setReg(ctx, 3, static_cast<uint32_t>(w));
    setReg(ctx, 4, static_cast<uint32_t>(h));
    setReg(ctx, 6, rect);
    ret(ctx, static_cast<uint32_t>(y));
}
