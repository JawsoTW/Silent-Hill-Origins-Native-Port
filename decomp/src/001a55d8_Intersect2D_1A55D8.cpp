// 0x1A55D8 Intersect2D_1A55D8(a, b, out): where the 2D segments a and b ({x0, y0, x1, y1}) cross. Parallel: 0
// when they are on one line, else 5. Otherwise the crossing (at ua along a) goes to out when given, and the result
// is 2 when it lies on both segments, 3 when only on b, 4 when only on a, else 1.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A55D8, Intersect2D_1A55D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), out = arg(ctx, 2);
    const float ax0 = g.ldf(a), ay0 = g.ldf(a + 4u), ax1 = g.ldf(a + 8u), ay1 = g.ldf(a + 0xCu);
    const float bx0 = g.ldf(b), by0 = g.ldf(b + 4u), bx1 = g.ldf(b + 8u), by1 = g.ldf(b + 0xCu);
    const float offY = FPU_SUB_S(ay0, by0), offX = FPU_SUB_S(ax0, bx0);
    const float dax = FPU_SUB_S(ax1, ax0), day = FPU_SUB_S(ay1, ay0);
    const float dby = FPU_SUB_S(by1, by0), dbx = FPU_SUB_S(bx1, bx0);
    const float den = FPU_SUB_S(FPU_MUL_S(dax, dby), FPU_MUL_S(day, dbx));
    const float numA = FPU_SUB_S(FPU_MUL_S(offY, dbx), FPU_MUL_S(offX, dby));
    if (FPU_C_EQ_S(den, 0.0f))
    {
        ctx->f[0] = FPU_MUL_S(offY, dbx);
        ret(ctx, FPU_C_EQ_S(numA, 0.0f) ? 0u : 5u);
        return;
    }
    const float ua = FPU_DIV_S(numA, den);
    const float ub = FPU_DIV_S(FPU_SUB_S(FPU_MUL_S(offY, dax), FPU_MUL_S(offX, day)), den);
    if (reg64(ctx, 6) != 0)
    {
        g.stf(out, FPU_ADD_S(ax0, FPU_MUL_S(ua, dax)));
        g.stf(out + 4u, FPU_ADD_S(g.ldf(a + 4u), FPU_MUL_S(ua, day)));
    }
    const bool onA = FPU_C_OLE_S(0.0f, ua) && FPU_C_OLE_S(ua, 1.0f);
    const bool onB = FPU_C_OLE_S(0.0f, ub) && FPU_C_OLE_S(ub, 1.0f);
    if (onA && onB)
    {
        ctx->f[0] = 1.0f;
        ret(ctx, 2);
        return;
    }
    if (onB)
    {
        ctx->f[0] = 1.0f;
        ret(ctx, 3);
        return;
    }
    ctx->f[0] = FPU_C_OLE_S(0.0f, ua) ? 1.0f : 0.0f;
    ret(ctx, onA ? 4u : 1u);
}
