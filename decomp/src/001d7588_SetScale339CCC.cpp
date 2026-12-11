// 0x1D7588 SetScale339CCC(value f12, div f13): floats at 0x339CCC.. : [0x339CCC] = [0x339CDC], [0x339CD0] = value,
// [0x339CD8] = 1 / div (1.0 when div == 0), [0x339CD4] = 0. f0 is left as 1 / div, or the [0x339CDC] value when
// div == 0; v0 as 0x340000.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1D7588, SetScale339CCC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float x = g.ldf(0x339CDCu);
    const bool zero = FPU_C_EQ_S(ctx->f[13], 0.0f);
    g.stf(0x339CCCu, x);
    g.stf(0x339CD0u, ctx->f[12]);
    g.stf(0x339CD8u, 1.0f);
    float f0 = x;
    if (!zero)
    {
        f0 = FPU_DIV_S(1.0f, ctx->f[13]);
        g.stf(0x339CD8u, f0);
    }
    g.stf(0x339CD4u, 0.0f);
    ctx->f[0] = f0;
    ret(ctx, 0x340000u);
}
