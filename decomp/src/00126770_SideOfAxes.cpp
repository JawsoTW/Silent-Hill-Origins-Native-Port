// 0x126770 SideOfAxes(obj, v): with m = obj->+0x40 and v a vector of 3 floats: a = 2 * (v . m row at
// +0x10) and b = 0.5 * (v . m row at +0x30); returns, when |a| < |b|: 1 if 0 <= b else 0; otherwise 2 if 0 <= a
// else 3 (f0 = 0.0)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x126770, SideOfAxes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    const uint32_t m = g.ld32(obj + 0x40);
    const float x = g.ldf(v + 0), y = g.ldf(v + 4), z = g.ldf(v + 8);
    const float dotA = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, g.ldf(m + 0x10)), FPU_MUL_S(y, g.ldf(m + 0x14))),
                                 FPU_MUL_S(z, g.ldf(m + 0x18)));
    const float dotB = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, g.ldf(m + 0x30)), FPU_MUL_S(y, g.ldf(m + 0x34))),
                                 FPU_MUL_S(z, g.ldf(m + 0x38)));
    const float a = FPU_ADD_S(dotA, dotA);
    const float b = FPU_MUL_S(dotB, 0.5f);
    ctx->f[0] = 0.0f;
    if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(a), FPU_ABS_S(b))))
    {
        ret(ctx, setCC(ctx, FPU_C_LE_S(0.0f, b)) ? 1u : 0u);
        return;
    }
    ret(ctx, setCC(ctx, FPU_C_LE_S(0.0f, a)) ? 2u : 3u);
}
