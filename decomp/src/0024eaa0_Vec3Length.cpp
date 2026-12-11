// 0x24EAA0 Vec3Length(v): sqrt(x*x + y*y + z*z) of the three floats at v, in f0.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24EAA0, Vec3Length, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const float xx = mul_s(g.ldf(v), g.ldf(v));
    const float yy = mul_s(g.ldf(v + 4), g.ldf(v + 4));
    const float zz = mul_s(g.ldf(v + 8), g.ldf(v + 8));
    ctx->f[2] = yy;
    ctx->f[1] = zz;
    ctx->f[0] = sqrt_s(add_s(add_s(xx, yy), zz));
    ctx->pc = reg(ctx, 31);
}
