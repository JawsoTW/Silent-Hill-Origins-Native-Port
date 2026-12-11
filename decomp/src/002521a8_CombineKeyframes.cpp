// 0x2521A8 CombineKeyframes(out, a, b): out's quaternion (+8..+0x14 as x, y, z, w) = a * b and out's position
// (+0x18..+0x20) = a's + b's. out may be a or b: every value is read from memory just when the game reads it, and the
// parts are stored as they are made (w; the cross product x, y, z; plus b * a.w; plus a * b.w).
// Leaf, no frame. f0 is the position's z.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2521A8, CombineKeyframes, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    const auto X = [&](uint32_t p) { return g.ldf(p + 8u); };
    const auto Y = [&](uint32_t p) { return g.ldf(p + 0xCu); };
    const auto Z = [&](uint32_t p) { return g.ldf(p + 0x10u); };
    const auto W = [&](uint32_t p) { return g.ldf(p + 0x14u); };
    {
        const float aw = W(a), bx = X(b), by = Y(b), ax = X(a), ay = Y(a), az = Z(a), bz = Z(b), bw = W(b);
        g.stf(out + 0x14u, sub_s(mul_s(aw, bw), add_s(add_s(mul_s(ax, bx), mul_s(ay, by)), mul_s(az, bz))));
    }
    float x, y, z;
    {
        const float ay = Y(a), bz = Z(b), by = Y(b), az = Z(a);
        x = sub_s(mul_s(ay, bz), mul_s(az, by));
        g.stf(out + 8u, x);
    }
    {
        const float bx = X(b), bz = Z(b), az = Z(a), ax = X(a);
        y = sub_s(mul_s(az, bx), mul_s(ax, bz));
        g.stf(out + 0xCu, y);
    }
    {
        const float ax = X(a), by = Y(b), ay = Y(a), bx = X(b);
        z = sub_s(mul_s(ax, by), mul_s(ay, bx));
        g.stf(out + 0x10u, z);
    }
    {
        const float bx = X(b);
        x = add_s(x, mul_s(bx, W(a)));
        g.stf(out + 8u, x);
        const float aw = W(a);
        y = add_s(y, mul_s(Y(b), aw));
        g.stf(out + 0xCu, y);
        const float bz = Z(b);
        z = add_s(z, mul_s(bz, W(a)));
        g.stf(out + 0x10u, z);
    }
    {
        const float ax = X(a);
        x = add_s(x, mul_s(ax, W(b)));
        g.stf(out + 8u, x);
        const float bw = W(b);
        y = add_s(y, mul_s(Y(a), bw));
        g.stf(out + 0xCu, y);
        const float az = Z(a);
        z = add_s(z, mul_s(az, W(b)));
        g.stf(out + 0x10u, z);
    }
    {
        const float ap = g.ldf(a + 0x18u);
        g.stf(out + 0x18u, add_s(ap, g.ldf(b + 0x18u)));
        const float bp = g.ldf(b + 0x1Cu);
        g.stf(out + 0x1Cu, add_s(g.ldf(a + 0x1Cu), bp));
        const float az = g.ldf(a + 0x20u);
        const float pz = add_s(az, g.ldf(b + 0x20u));
        g.stf(out + 0x20u, pz);
        ctx->f[0] = pz;
    }
    retVoid(ctx);
}
