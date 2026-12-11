// 0x24EAD0 V2dLength24EAD0(v) (RenderWare RwV2dLength): sqrt(x * x + y * y) of the 2D vector at v (floats +0 / +4).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x24EAD0, V2dLength24EAD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    using namespace ps2x_decomp_fpu;
    const uint32_t v = arg(ctx, 0);
    const float x = g.ldf(v), y = g.ldf(v + 4u);
    const float yy = mul_s(y, y);
    ctx->f[1] = yy;
    ctx->f[0] = sqrt_s(add_s(mul_s(x, x), yy));
    ctx->pc = reg(ctx, 31);
}
