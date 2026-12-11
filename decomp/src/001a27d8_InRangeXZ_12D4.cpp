// 0x1A27D8 InRangeXZ_12D4(obj, i, from, to): 0 if i is -1 (whole register). Else 1 when the x/z distance from `from`
// to `to` is within (float obj + 0x12D4 + i * 0x1C) + 0.25: dx^2 + 0 + dz^2 <= (r + 0.25)^2, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A27D8, InRangeXZ_12D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) == ~0ull)
        return ret(ctx, 0);
    const uint32_t a = arg(ctx, 2), b = arg(ctx, 3);
    const float dz = FPU_SUB_S(g.ldf(b + 8u), g.ldf(a + 8u));
    const float dx = FPU_SUB_S(g.ldf(b), g.ldf(a));
    const float dy = FPU_SUB_S(g.ldf(b + 4u), g.ldf(a + 4u));
    (void)dy; // computed by the game, then replaced by 0
    const float r = g.ldf(arg(ctx, 1) * 0x1Cu + arg(ctx, 0) + 0x12D4u);
    const float d = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), 0.0f), FPU_MUL_S(dz, dz));
    const float rr = FPU_ADD_S(r, 0.25f);
    const float lim = FPU_MUL_S(rr, rr);
    ctx->f[0] = lim;
    ret(ctx, FPU_C_OLE_S(d, lim) ? 1u : 0u);
}
