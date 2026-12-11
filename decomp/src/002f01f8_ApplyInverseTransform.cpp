// 0x2F01F8 ApplyInverseTransform (dst, src): dst = inverse(src) * dst for the 2x2 part (when src's determinant is not 0) and dst's translation
// minus src's; as in the game, the lower row uses -c/det for both terms (the d/det term is computed but not used)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2F01F8, ApplyInverseTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0) + 8, m = arg(ctx, 1) + 8;
    const float a = g.ldf(m), b = g.ldf(m + 4), c = g.ldf(m + 8), d = g.ldf(m + 0xC);
    const float det = sub_s(mul_s(a, d), mul_s(b, c));
    if (!eq_s(det, 0.0f))
    {
        const float inv = div_s(fbits(0x3F800000u), det);
        const float o2 = g.ldf(dst + 8), o0 = g.ldf(dst), o1 = g.ldf(dst + 4), o3 = g.ldf(dst + 0xC);
        const float i0 = mul_s(d, inv), i1 = mul_s(neg_s(b), inv), i2 = mul_s(neg_s(c), inv);
        g.stf(dst, add_s(mul_s(i0, o0), mul_s(i1, o2)));
        g.stf(dst + 4, add_s(mul_s(i0, o1), mul_s(i1, o3)));
        g.stf(dst + 8, add_s(mul_s(i2, o0), mul_s(i2, o2)));
        g.stf(dst + 0xC, add_s(mul_s(i2, o1), mul_s(i2, o3)));
    }
    const float tx = g.ldf(m + 0x10), ox = g.ldf(dst + 0x10), oy = g.ldf(dst + 0x14);
    ctx->f[0] = sub_s(ox, tx);
    g.stf(dst + 0x10, ctx->f[0]);
    g.stf(dst + 0x14, sub_s(oy, g.ldf(m + 0x14)));
    ret(ctx, dst);
}
