// 0x1B7050 ClampView_1B7050(v): v[0] kept within 2..510, v[1] within v[3]..v[4].
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B7050, ClampView_1B7050, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const float lo = asFloat(0x40000000u), hi = asFloat(0x43FF0000u);
    if (FPU_C_OLT_S(g.ldf(v), lo))
        g.stf(v, lo);
    if (FPU_C_OLT_S(hi, g.ldf(v)))
        g.stf(v, hi);
    if (FPU_C_OLT_S(g.ldf(v + 4u), g.ldf(v + 0xCu)))
        g.stf(v + 4u, g.ldf(v + 0xCu));
    const float y = g.ldf(v + 4u), top = g.ldf(v + 0x10u);
    if (FPU_C_OLT_S(top, y))
        g.stf(v + 4u, top);
    ctx->f[0] = y;
    ctx->f[1] = top;
    retVoid(ctx);
}
