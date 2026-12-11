// 0x24B220 SumSquaredUnitErrors(m): m = three vectors a (+0), b (+0x10), c (+0x20): (|a|^2 - 1)^2 + (|b|^2 - 1)^2 +
// (|c|^2 - 1)^2 in f0 (how far from unit length they are; the local copy on the stack isn't kept; v0 = m + 0x10).
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x24B220, SumSquaredUnitErrors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const float ax = g.ldf(m), ay = g.ldf(m + 4), az = g.ldf(m + 8);
    const float bx = g.ldf(m + 0x10), by = g.ldf(m + 0x14), bz = g.ldf(m + 0x18);
    const float cx = g.ldf(m + 0x20), cy = g.ldf(m + 0x24), cz = g.ldf(m + 0x28);
    const float b = sub_s(add_s(add_s(mul_s(bx, bx), mul_s(by, by)), mul_s(bz, bz)), 1.0f);
    const float a = sub_s(add_s(add_s(mul_s(ax, ax), mul_s(ay, ay)), mul_s(az, az)), 1.0f);
    const float c = sub_s(add_s(add_s(mul_s(cx, cx), mul_s(cy, cy)), mul_s(cz, cz)), 1.0f);
    ctx->f[0] = add_s(add_s(mul_s(a, a), mul_s(b, b)), mul_s(c, c));
    ret(ctx, m + 0x10);
}
