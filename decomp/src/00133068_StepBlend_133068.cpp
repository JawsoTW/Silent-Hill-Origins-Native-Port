// 0x133068 StepBlend_133068(obj, f12 dt): with +0x1524 set and the level +0x152C not the "off" value
// *0x68DE10: below +0x150C the first target is +0x1508 + (1 - +0x1508) * the fraction (level - +0x150C) / -+0x150C
// kept
// in 0..1, and not below 0; below +0x151C the second target is worked out the same way from +0x1518. Then both
// entries
// +0x1504 / +0x1514 step towards their target (0 otherwise) with StepTowards_1373A0 (0x1373A0)(obj, .., target, dt).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x133068, StepBlend_133068, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x40);
    const uint32_t first = frame.at(0), second = frame.at(8);
    const float zero = 0.0f, one = 1.0f;
    g.stf(first, zero);
    g.stf(second, zero);
    auto divide = [&](float a, float b) {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    // the target for one entry: base + (1 - base) * the fraction, but at least what the slot holds (0)
    auto target = [&](float level, float from, uint32_t base, uint32_t slot) {
        float t = FPU_ADD_S(divide(FPU_SUB_S(level, from), FPU_SUB_S(zero, from)), zero);
        if (setCC(ctx, FPU_C_OLT_S(t, zero)))
            t = zero;
        else if (setCC(ctx, FPU_C_OLT_S(one, t)))
            t = one;
        const float b = g.ldf(obj + base);
        const float value = FPU_ADD_S(b, FPU_MUL_S(FPU_SUB_S(one, b), FPU_SUB_S(t, zero)));
        g.stf(slot + 4, value);
        if (setCC(ctx, FPU_C_OLT_S(g.ldf(slot), value)))
            g.stf(slot, value);
    };
    if (g.ld32(obj + 0x1524) != 0 && !setCC(ctx, FPU_C_EQ_S(g.ldf(obj + 0x152C), g.ldf(0x68DE10u))))
    {
        const float from = g.ldf(obj + 0x150C);
        if (setCC(ctx, FPU_C_OLT_S(g.ldf(obj + 0x152C), from)))
            target(g.ldf(obj + 0x152C), from, 0x1508, first);
        const float from2 = g.ldf(obj + 0x151C);
        if (setCC(ctx, FPU_C_OLT_S(g.ldf(obj + 0x152C), from2)))
            target(g.ldf(obj + 0x152C), from2, 0x1518, second);
    }
    ctx->f[12] = g.ldf(first);
    ctx->f[13] = dt;
    call(rdram, ctx, runtime, 0x1373A0u, {obj, obj + 0x1504});
    ctx->f[12] = g.ldf(second);
    ctx->f[13] = dt;
    call(rdram, ctx, runtime, 0x1373A0u, {obj, obj + 0x1514});
    retVoid(ctx);
}
