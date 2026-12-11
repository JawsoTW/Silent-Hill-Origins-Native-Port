// 0x185BE8 FadeFactor(obj): 1.0 in f0 while obj->+0x50 < 0, obj->+0x54 == 0 or obj->+0x60 == 0 (when
// it gets to that check obj->+0x54 is cleared first); else t = 1 - 3 * (obj->+0x50 - (the int at 0x6CBC94) * 0.5 *
// 0.5 / 48000) clamped to 0.7 .. 3.0, in f0 (v0 = 0x6D0000, the upper half of that address, as the code leaves it)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x185BE8, FadeFactor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float zero = 0.0f;
    const float level = g.ldf(obj + 0x50);
    if (setCC(ctx, FPU_C_LT_S(level, zero)))
    {
        fret(ctx, 1.0f);
        return;
    }
    const float cur = g.ldf(obj + 0x54);
    if (setCC(ctx, FPU_C_EQ_S(cur, zero)))
    {
        fret(ctx, 1.0f);
        return;
    }
    const uint32_t on = g.ld32(obj + 0x60);
    g.stf(obj + 0x54, zero);
    if (on == 0)
    {
        setReg(ctx, 2, 0);
        fret(ctx, 1.0f);
        return;
    }
    float t = FPU_CVT_S_W(g.ld32(0x6CBC94u));
    t = FPU_MUL_S(t, 0.5f);
    t = FPU_MUL_S(t, 0.5f);
    t = FPU_DIV_S(t, 48000.0f);
    t = FPU_SUB_S(level, t);
    t = FPU_MUL_S(t, 3.0f);
    t = FPU_SUB_S(1.0f, t);
    const float lo = asFloat(0x3F333333u);
    if (setCC(ctx, FPU_C_LT_S(t, lo)))
        t = lo;
    if (setCC(ctx, FPU_C_LT_S(3.0f, t)))
        t = 3.0f;
    setReg(ctx, 2, 0x6D0000u);
    fret(ctx, t);
}
