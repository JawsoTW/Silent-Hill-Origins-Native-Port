// 0x1EF368 Advance0C_1EF368(obj, dt f12): float obj+0xC += dt * float obj+0x14; returns 1 while it is still below
// 1.0, 0 once it reaches 1.0.
// PS2RECOMP-QUIRK: float results round to nearest and the compare follows IEEE rules, as PS2Recomp's FPU macros do;
// the EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1EF368, Advance0C_1EF368, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float rate = g.ldf(obj + 0x14u);
    const float step = FPU_MUL_S(ctx->f[12], rate);
    const float t = FPU_ADD_S(g.ldf(obj + 0xCu), step);
    const float one = asFloat(0x3F800000u);
    g.stf(obj + 0xCu, t);
    ctx->f[1] = rate;
    ctx->f[12] = step;
    ctx->f[2] = one;
    ctx->f[0] = t;
    ret(ctx, FPU_C_OLE_S(one, t) ? 0u : 1u);
}
