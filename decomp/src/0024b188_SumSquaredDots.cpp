// 0x24B188 SumSquaredDots(m): m = three vectors a (+0), b (+0x10), c (+0x20): (b.c)^2 + (c.a)^2 + (a.b)^2 in f0 (how
// far from orthogonal the three are; the dots' local copy on the stack isn't kept; v0 = m + 0x10).
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24B188, SumSquaredDots, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const float ax = g.ldf(m), ay = g.ldf(m + 4), az = g.ldf(m + 8);
    const float bx = g.ldf(m + 0x10), by = g.ldf(m + 0x14), bz = g.ldf(m + 0x18);
    const float cx = g.ldf(m + 0x20), cy = g.ldf(m + 0x24), cz = g.ldf(m + 0x28);
    const float bc = add_s(add_s(mul_s(bx, cx), mul_s(by, cy)), mul_s(bz, cz));
    const float ca = add_s(add_s(mul_s(cx, ax), mul_s(cy, ay)), mul_s(cz, az));
    const float ab = add_s(add_s(mul_s(ax, bx), mul_s(ay, by)), mul_s(az, bz));
    ctx->f[0] = add_s(add_s(mul_s(bc, bc), mul_s(ca, ca)), mul_s(ab, ab));
    ret(ctx, m + 0x10);
}
