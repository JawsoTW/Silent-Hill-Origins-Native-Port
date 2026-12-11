// 0x24E998 Vec3NormalizeInv(out, v): the same as 0x24EA20 Vec3Normalize, but returns 1 / |v| in f0 (|v| itself when it
// is not above 0). (Its sqrt.s names its operand in the ft field, as the EE reads it: the PC's recompiler has done so
// since sho patch 0127; upstream PS2Recomp takes sqrt($f0) there.)
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24E998, Vec3NormalizeInv, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), v = arg(ctx, 1);
    const float x = g.ldf(v), y = g.ldf(v + 4), z = g.ldf(v + 8);
    const float len = sqrt_s(add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
    const float k = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
    g.stf(out, mul_s(g.ldf(v), k));
    g.stf(out + 4, mul_s(g.ldf(v + 4), k));
    g.stf(out + 8, mul_s(g.ldf(v + 8), k));
    ctx->f[0] = k;
    retVoid(ctx);
}
