// 0x2D4648 GetBoxExtentAlong (m, dir, &max, &min): the dot products of dir with m's three rows; the largest goes to max and the smallest
// to min (picked by the comparison code, as in PickBoxCorner); returns 1
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2D4648, GetBoxExtentAlong, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0), dir = arg(ctx, 1), maxOut = arg(ctx, 2), minOut = arg(ctx, 3);
    const float d0 = g.ldf(dir), d1 = g.ldf(dir + 4), d2 = g.ldf(dir + 8);
    float v[3];
    v[0] = add_s(add_s(mul_s(d0, g.ldf(m + 0)), mul_s(d1, g.ldf(m + 4))), mul_s(d2, g.ldf(m + 8)));
    v[1] = add_s(add_s(mul_s(d0, g.ldf(m + 0x10)), mul_s(d1, g.ldf(m + 0x14))), mul_s(d2, g.ldf(m + 0x18)));
    v[2] = add_s(add_s(mul_s(d0, g.ldf(m + 0x20)), mul_s(d1, g.ldf(m + 0x24))), mul_s(d2, g.ldf(m + 0x28)));
    uint32_t code = 0;
    if (lt_s(v[1], v[0]))
        code = 0x10;
    if (lt_s(v[2], v[0]))
        code |= 8;
    if (lt_s(v[2], v[1]))
        code |= 4;
    const uint32_t hi = (0x21312300u >> code) & 3, lo = (0x00321312u >> code) & 3;
    g.stf(maxOut, v[hi]);
    ctx->f[0] = v[lo];
    g.stf(minOut, ctx->f[0]);
    ret(ctx, 1);
}
