// 0x2D4550 PickBoxCorner (m, dir, out): the negated dot products of dir with the three rows of m pick one of m's first four 16-byte rows
// (by which is smallest: index (0x21312300 >> code) & 3), copied to out (12 bytes); returns out
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2D4550, PickBoxCorner, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0), dir = arg(ctx, 1), out = arg(ctx, 2);
    const float d0 = g.ldf(dir), d1 = g.ldf(dir + 4), d2 = g.ldf(dir + 8);
    const float x = neg_s(add_s(add_s(mul_s(d0, g.ldf(m + 0)), mul_s(d1, g.ldf(m + 4))), mul_s(d2, g.ldf(m + 8))));
    const float y = neg_s(add_s(add_s(mul_s(d0, g.ldf(m + 0x10)), mul_s(d1, g.ldf(m + 0x14))), mul_s(d2, g.ldf(m + 0x18))));
    const float z = neg_s(add_s(add_s(mul_s(d0, g.ldf(m + 0x20)), mul_s(d1, g.ldf(m + 0x24))), mul_s(d2, g.ldf(m + 0x28))));
    const uint32_t tmp = reg(ctx, 29) - 0x10; // the game keeps {x, y, z} in its stack frame
    g.stf(tmp, x);
    g.stf(tmp + 4, y);
    g.stf(tmp + 8, z);
    uint32_t code = 0;
    if (lt_s(y, x))
        code = 0x10;
    if (lt_s(z, x))
        code |= 8;
    if (lt_s(z, y))
        code |= 4;
    const uint32_t row = m + ((0x21312300u >> code) & 3) * 16;
    g.stf(out, g.ldf(row));
    g.stf(out + 4, g.ldf(row + 4));
    ctx->f[0] = g.ldf(row + 8);
    g.stf(out + 8, ctx->f[0]);
    setReg64(ctx, 2, reg64(ctx, 6));
    retVoid(ctx);
}
