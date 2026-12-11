// 0x2B6468 BoxOutsideSegment (box, seg): blends the segment's two ends (+0 and +0x10) with the weights at gp-0x7EC4 / gp-0x7EC0 both ways;
// returns 1 when on every axis one blended point lies beyond the box (below its min +0 or above its max +0x10)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B6468, BoxOutsideSegment, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), seg = arg(ctx, 1);
    const float k1 = g.ldf(0x6BB070u - 0x7EC4u), k2 = g.ldf(0x6BB070u - 0x7EC0u);
    const float ax = g.ldf(seg), ay = g.ldf(seg + 4), az = g.ldf(seg + 8);
    const float bx = g.ldf(seg + 0x10), by = g.ldf(seg + 0x14), bz = g.ldf(seg + 0x18);
    const float hx = add_s(mul_s(bx, k1), mul_s(ax, k2)), hy = add_s(mul_s(by, k1), mul_s(ay, k2)), hz = add_s(mul_s(bz, k1), mul_s(az, k2));
    const float lx = add_s(mul_s(ax, k1), mul_s(bx, k2)), ly = add_s(mul_s(ay, k1), mul_s(by, k2)), lz = add_s(mul_s(az, k1), mul_s(bz, k2));
    uint32_t below = lt_s(g.ldf(box), lx) ? 1 : 0;
    if (lt_s(g.ldf(box + 4), ly))
        below += 2;
    uint32_t above = lt_s(hx, g.ldf(box + 0x10)) ? 1 : 0;
    if (lt_s(hy, g.ldf(box + 0x14)))
        above += 2;
    if (lt_s(hz, g.ldf(box + 0x18)))
        above += 4;
    ctx->f[0] = g.ldf(box + 8);
    if (lt_s(ctx->f[0], lz))
        below += 4;
    ret(ctx, (above | below) == 7 ? 1 : 0);
}
