// 0x1E3300 Call1E2D20Normalized(a, lo, hi, x f12): 0x1E2D20(a, lo, hi) with f12 = (x - lo.y) / (hi.y - lo.y) (y =
// the float at +4).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E3300, Call1E2D20Normalized, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float lo = g.ldf(arg(ctx, 1) + 4u);
    const float hi = g.ldf(arg(ctx, 2) + 4u);
    const float num = FPU_SUB_S(ctx->f[12], lo);
    const float den = FPU_SUB_S(hi, lo);
    ctx->f[1] = lo;
    ctx->f[0] = den;
    ctx->f[12] = FPU_DIV_S(num, den);
    call(rdram, ctx, runtime, 0x1E2D20u);
    retVoid(ctx);
}
