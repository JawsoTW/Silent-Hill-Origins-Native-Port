// 0x16F998 PointInPolyline(p, poly): p is two floats in one 64-bit register (x low, y high); poly =
// {count +0, points +4: 0xC bytes each, x at +0, y at +8}; counts the edges between neighbouring points (count - 1 of
// them, no closing edge) that a ray from p towards +x crosses (y between the ends, one end inclusive); returns that
// count & 1 (f0 = the last value the walk left there)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x16F998, PointInPolyline, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t poly = arg(ctx, 1);
    const uint64_t p = reg64(ctx, 4);
    const float px = asFloat(static_cast<uint32_t>(p)), py = asFloat(static_cast<uint32_t>(p >> 32));
    int32_t left = static_cast<int32_t>(g.ld32(poly)) - 1;
    uint32_t crossings = 0;
    if (left <= 0)
    {
        ret(ctx, 0);
        return;
    }
    float f0 = ctx->f[0];
    for (uint32_t e = g.ld32(poly + 4); left != 0; --left, e += 0xC)
    {
        const float y0 = g.ldf(e + 8);
        bool cross = false;
        if (setCC(ctx, FPU_C_LE_S(y0, py)))
        {
            f0 = g.ldf(e + 0x14);
            cross = setCC(ctx, FPU_C_LT_S(py, f0));
        }
        if (!cross)
        {
            if (!setCC(ctx, FPU_C_LT_S(py, y0)))
                continue;
            f0 = g.ldf(e + 0x14);
            if (!setCC(ctx, FPU_C_LE_S(f0, py)))
                continue;
        }
        const float ya = g.ldf(e + 8), yb = g.ldf(e + 0x14), xa = g.ldf(e + 0), xb = g.ldf(e + 0xC);
        f0 = FPU_SUB_S(xb, xa);
        const float x = FPU_ADD_S(xa, FPU_MUL_S(FPU_DIV_S(FPU_SUB_S(py, ya), FPU_SUB_S(yb, ya)), f0));
        if (setCC(ctx, FPU_C_LT_S(px, x)))
            ++crossings;
    }
    ctx->f[0] = f0;
    ret(ctx, crossings & 1u);
}
