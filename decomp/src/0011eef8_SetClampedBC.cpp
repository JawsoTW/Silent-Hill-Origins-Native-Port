// 0x11EEF8 SetClampedBC(obj, x f12, y f13): x is clamped to 0.1 .. 2.0 (0.1 unless 0.1 < x, then 2.0
// unless it is < 2.0); unless obj->+0xBC == x and obj->+0xCC == y already: obj->+0xBC = x, +0xC4 = x * obj->+0xDC,
// +0xC8 and +0xC0 = obj->+0x58, +0xCC = y, +0xD0 = 0; returns obj + 0xBC (f0 = the last field it compared)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x11EEF8, SetClampedBC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0), y = farg(ctx, 1);
    const float lo = asFloat(0x3DCCCCCDu), hi = 2.0f;
    float v = setCC(ctx, FPU_C_LT_S(lo, x)) ? x : lo;
    if (!setCC(ctx, FPU_C_LT_S(v, hi)))
        v = hi;
    const float cur = g.ldf(obj + 0xBC);
    const float scaled = FPU_MUL_S(v, g.ldf(obj + 0xDC));
    const float base = g.ldf(obj + 0x58);
    ctx->f[0] = cur;
    if (setCC(ctx, FPU_C_EQ_S(v, cur)))
    {
        const float curY = g.ldf(obj + 0xCC);
        ctx->f[0] = curY;
        if (setCC(ctx, FPU_C_EQ_S(y, curY)))
        {
            ret(ctx, obj + 0xBC);
            return;
        }
    }
    g.stf(obj + 0xBC, v);
    g.stf(obj + 0xC4, scaled);
    g.stf(obj + 0xC8, base);
    g.stf(obj + 0xCC, y);
    g.st32(obj + 0xD0, 0);
    g.stf(obj + 0xC0, base);
    ret(ctx, obj + 0xBC);
}
