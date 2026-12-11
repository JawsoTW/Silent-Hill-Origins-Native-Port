// 0x1B6DF0 SetRange256Mid(p): p[0] = 256.0f; p[1] = p[3] + (p[4] - p[3]) * 0.5f (floats). f0 is left as the half
// difference.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B6DF0, SetRange256Mid, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const float lo = g.ldf(p + 0xCu);
    const float hi = g.ldf(p + 0x10u);
    g.stf(p, 256.0f);
    const float half = FPU_MUL_S(FPU_SUB_S(hi, lo), 0.5f);
    g.stf(p + 4u, FPU_ADD_S(lo, half));
    ctx->f[0] = half;
    retVoid(ctx);
}
