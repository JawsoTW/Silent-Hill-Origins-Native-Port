// 0x1B6CE0 SpanReaches29C(obj, span): 0 without span; otherwise 1 when float obj+0x29C <= span+0xC - span+0x14
// (f0, f1, f2 are left holding the values, as in the game).
// PS2RECOMP-QUIRK: float results round to nearest and the compare follows IEEE rules, as PS2Recomp's FPU macros do;
// the EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B6CE0, SpanReaches29C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t obj = arg(ctx, 0), span = arg(ctx, 1);
    const float lo = g.ldf(span + 0x14u);
    const float len = FPU_SUB_S(g.ldf(span + 0xCu), lo);
    const float need = g.ldf(obj + 0x29Cu);
    ctx->f[0] = lo;
    ctx->f[1] = len;
    ctx->f[2] = need;
    ret(ctx, FPU_C_OLE_S(need, len) ? 1u : 0u);
}
