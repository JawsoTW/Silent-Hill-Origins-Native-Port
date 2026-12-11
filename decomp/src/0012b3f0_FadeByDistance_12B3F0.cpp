// 0x12B3F0 FadeByDistance_12B3F0(obj, eye): the alpha (+0x2D2C, sent with func_1DD808 (0x1DD808)(+0x104, ..) when it
// changes) is 255, unless eye is no more than 0.5 below obj (func_13C330 (0x13C330)(obj + 0x40)) and at most +0x2D34
// above it, and nearer on the ground than +0x2D3C: then it goes from +0x2D30 at the distance +0x2D38 up to 255, kept
// within 0..255. Both y values are zeroed on the way, as the game does.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12B3F0, FadeByDistance_12B3F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), eye = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t at = frame.at(0);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj + 0x40});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(at + i, g.ld32(pos + i));
    setReg(ctx, 4, g.ld32(at + 8)); // a0: left by the copy
    int32_t alpha = 0xFF;
    ctx->f[2] = -0.5f;
    ctx->f[0] = g.ldf(eye + 4);
    ctx->f[1] = FPU_SUB_S(ctx->f[0], g.ldf(at + 4));
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[2], ctx->f[1])))
    {
        ctx->f[0] = g.ldf(obj + 0x2D34);
        if (setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0])))
        {
            g.st32(at + 4, 0);
            g.st32(eye + 4, 0);
            ctx->f[3] = g.ldf(eye + 0);
            ctx->f[2] = g.ldf(eye + 8);
            ctx->f[0] = FPU_SUB_S(g.ldf(at + 0), ctx->f[3]);
            ctx->f[1] = FPU_SUB_S(g.ldf(at + 8), ctx->f[2]);
            ctx->f[2] = g.ldf(at + 4);
            g.stf(at + 0, ctx->f[0]);
            g.stf(at + 8, ctx->f[1]);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
            ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
            ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
            ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
            ctx->f[3] = FPU_SQRT_S(ctx->f[0]);
            ctx->f[1] = g.ldf(obj + 0x2D3C);
            if (setCC(ctx, FPU_C_OLT_S(ctx->f[3], ctx->f[1])))
            {
                ctx->f[0] = g.ldf(obj + 0x2D38);
                ctx->f[4] = 1.0f;
                ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
                ctx->f[0] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
                if (ctx->f[1] == 0.0f)
                    ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
                ctx->f[3] = FPU_DIV_S(ctx->f[0], ctx->f[1]);
                if (setCC(ctx, FPU_C_OLT_S(ctx->f[4], ctx->f[3])))
                    ctx->f[3] = ctx->f[4];
                else if (setCC(ctx, FPU_C_OLT_S(ctx->f[3], ctx->f[2])))
                    ctx->f[3] = ctx->f[2];
                ctx->f[0] = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(obj + 0x2D30)));
                ctx->f[1] = 255.0f;
                ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
                ctx->f[1] = FPU_MUL_S(ctx->f[3], ctx->f[1]);
                ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
                alpha = cvtWS(ctx->f[1]);
                ctx->f[0] = asFloat(static_cast<uint32_t>(alpha));
                if (alpha >= 0x100)
                    alpha = 0xFF;
                else if (alpha < 0)
                    alpha = 0;
            }
        }
    }
    const uint32_t was = g.ld32(obj + 0x2D2C);
    if (static_cast<uint32_t>(alpha) == was)
    {
        ret(ctx, was);
        return;
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x1DD808u, {g.ld32(obj + 0x104), static_cast<uint32_t>(alpha)});
    g.st32(obj + 0x2D2C, static_cast<uint32_t>(alpha));
    ret(ctx, v0);
}
