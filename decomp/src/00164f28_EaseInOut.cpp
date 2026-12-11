// 0x164F28 EaseInOut(t f12, in f13, out f14): an ease-in / ease-out curve: returns t when in + out is 0;
// in and out are scaled down to add up to 1 when they add up to more; with k = 1 / (2 - in - out): k / in * t * t
// for t < in, k * (2t - in) up to 1 - out, else 1 - k / out * (1 - t) * (1 - t) (in f0)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x164F28, EaseInOut, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const float t = farg(ctx, 0);
    float in = farg(ctx, 1), out = farg(ctx, 2);
    const float sum = FPU_ADD_S(in, out);
    if (setCC(ctx, FPU_C_EQ_S(sum, 0.0f)))
    {
        fret(ctx, t);
        return;
    }
    if (setCC(ctx, FPU_C_LT_S(1.0f, sum)))
    {
        out = FPU_DIV_S(out, sum);
        in = FPU_DIV_S(in, sum);
    }
    const bool early = setCC(ctx, FPU_C_LT_S(t, in));
    const float k = FPU_DIV_S(1.0f, FPU_SUB_S(FPU_SUB_S(2.0f, in), out));
    if (early)
    {
        fret(ctx, FPU_MUL_S(FPU_MUL_S(FPU_DIV_S(k, in), t), t));
        return;
    }
    const float outStart = FPU_SUB_S(1.0f, out);
    if (setCC(ctx, FPU_C_LT_S(t, outStart)))
    {
        fret(ctx, FPU_MUL_S(k, FPU_SUB_S(FPU_ADD_S(t, t), in)));
        return;
    }
    const float rest = FPU_SUB_S(1.0f, t);
    fret(ctx, FPU_SUB_S(1.0f, FPU_MUL_S(FPU_MUL_S(FPU_DIV_S(k, out), rest), rest)));
}
