// 0x2B46A8 BoxToSphere (sphere, box): center = (min + max) * 0.5 (the x and y sums stored first, then all three halved),
// radius (+0xC) = |max - min| * 0.5 (sqrt.s). f0 = the radius
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B46A8, BoxToSphere, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sphere = arg(ctx, 0), box = arg(ctx, 1);
    const float half = fbits(0x3F000000u);
    const float sx = add_s(g.ldf(box + 0x10), g.ldf(box));
    g.stf(sphere, sx);
    const float sy = add_s(g.ldf(box + 0x14), g.ldf(box + 4));
    g.stf(sphere + 4, sy);
    const float sz = add_s(g.ldf(box + 0x18), g.ldf(box + 8));
    g.stf(sphere, mul_s(sx, half));
    g.stf(sphere + 4, mul_s(sy, half));
    g.stf(sphere + 8, mul_s(sz, half));
    const float dx = sub_s(g.ldf(box + 0x10), g.ldf(box));
    const float dy = sub_s(g.ldf(box + 0x14), g.ldf(box + 4));
    const float dz = sub_s(g.ldf(box + 0x18), g.ldf(box + 8));
    const float len2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
    const float radius = mul_s(sqrt_s(len2), half);
    ctx->f[0] = radius;
    g.stf(sphere + 0xC, radius);
    retVoid(ctx);
}
