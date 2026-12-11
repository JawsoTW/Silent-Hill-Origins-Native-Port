// 0x1C8000 StaticInit_1C8000(init, priority): for (1, 0xFFFF): *0x6F86B0 = *0x3398F4 * 0.5 and *0x6F86B4 =
// 1 / *0x339910.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C8000, StaticInit_1C8000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFF);
    if (reg64(ctx, 5) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, 0x340000u);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    const float inv = FPU_DIV_S(1.0f, g.ldf(0x339910u));
    const float half = FPU_MUL_S(g.ldf(0x3398F4u), 0.5f);
    g.stf(0x6F86B0u, half);
    g.stf(0x6F86B4u, inv);
    ctx->f[0] = half;
    ctx->f[1] = 0.5f;
    ctx->f[2] = inv;
    ctx->f[3] = g.ldf(0x339910u);
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, 0x700000u);
    retVoid(ctx);
}
