// 0x311030 BuildCurveTerms (src, out, zero): zero's three floats = 0; out +0xC, +0x10, +0x14 = 0 and +0x18 = 1; with a = src+0x40 +
// src+0x4C and b = src+0x44 + src+0x4C: out+8 = b*b/2 and out+0, +4 = (3b*b + 8a*2a) * (gp-0x7CAC); f0 = b*b*(gp-0x7CB0)*2a
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x311030, BuildCurveTerms, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 0), out = arg(ctx, 1), zero = arg(ctx, 2), gp = reg(ctx, 28);
    const float z = fbits(0);
    g.stf(zero, z);
    g.stf(zero + 8, z);
    g.stf(zero + 4, z);
    g.stf(out + 0xC, z);
    g.stf(out + 0x14, z);
    g.stf(out + 0x18, fbits(0x3F800000u));
    g.stf(out + 0x10, z);
    const float b = add_s(g.ldf(src + 0x44), g.ldf(src + 0x4C));
    const float a2 = [&] { const float a = add_s(g.ldf(src + 0x40), g.ldf(src + 0x4C)); return add_s(a, a); }();
    const float k1 = g.ldf(gp - 0x7CB0), k2 = g.ldf(gp - 0x7CAC);
    const float b3b = mul_s(b, mul_s(b, fbits(0x40400000u)));   // 3b * b
    const float a8a = mul_s(a2, mul_s(a2, fbits(0x40800000u))); // 2a * 4 * 2a
    const float bkb = mul_s(b, mul_s(b, k1));
    g.stf(out + 8, mul_s(mul_s(b, b), fbits(0x3F000000u)));
    const float r = mul_s(add_s(b3b, a8a), k2);
    g.stf(out + 4, r);
    g.stf(out, r);
    ctx->f[0] = mul_s(bkb, a2);
    retVoid(ctx);
}
