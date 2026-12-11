// 0x251230 InterpolateKeyFrame(out, a, b, time): blends two animation key frames {time +4, rotation quaternion
// +8..+0x14, translation +0x18..+0x20} at `time` (f12): t = (time - a.time) / (b.time - a.time). The translation is
// lerped. When the quaternions' dot product is negative, b's quaternion is negated in place (and the dot). At a dot
// of 0.999 or more the rotation is lerped too (weights 1 - t and t); else it is slerped: theta = acos(dot) (the
// single-precision fdlibm acos inlined, as in 0x257188), the weights sin((1 - t) theta) / sin(theta) and
// sin(t theta) / sin(theta) from an inline sine polynomial. A leaf; v0 is left as the original leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x251230, InterpolateKeyFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    const float one = fbits(0x3F800000u), half = fbits(0x3F000000u);
    // the blend factor and the quaternions' dot product
    const float aTime = g.ldf(a + 4u);
    float t = div_s(sub_s(ctx->f[12], aTime), sub_s(g.ldf(b + 4u), aTime));
    float dot = add_s(add_s(add_s(mul_s(g.ldf(a + 8u), g.ldf(b + 8u)), mul_s(g.ldf(a + 0xCu), g.ldf(b + 0xCu))),
                            mul_s(g.ldf(a + 0x10u), g.ldf(b + 0x10u))),
                      mul_s(g.ldf(a + 0x14u), g.ldf(b + 0x14u)));
    for (uint32_t k = 0x18u; k <= 0x20u; k += 4u) // the translation
    {
        const float from = g.ldf(a + k);
        g.stf(out + k, add_s(from, mul_s(t, sub_s(g.ldf(b + k), from))));
    }
    if (lt_s(dot, 0.0f)) // the shorter way round: flip b
    {
        dot = neg_s(dot);
        for (uint32_t k = 8u; k <= 0x14u; k += 4u)
            g.stf(b + k, neg_s(g.ldf(b + k)));
    }
    uint64_t v0 = 1;
    float wa = sub_s(one, t), wb = t; // f14, f12
    if (!le_s(fbits(0x3F7FBE77u), dot))
    {
        // theta = acos(dot)
        const float pS0 = fbits(0x3E2AAAABu), pS1 = fbits(0xBEA6B090u), pS2 = fbits(0x3E4E0AA8u),
                    pS3 = fbits(0xBD241146u), pS4 = fbits(0x3A4F7F04u), pS5 = fbits(0x3811EF08u),
                    qS1 = fbits(0xC019D139u), qS2 = fbits(0x4001572Du), qS3 = fbits(0xBF303361u),
                    qS4 = fbits(0x3D9DC62Eu), pio2_lo = fbits(0x33A22168u), pio2_hi = fbits(0x3FC90FDAu);
        const auto rational = [&](float z) { // p(z) / q(z)
            float p = mul_s(z, pS5), q = mul_s(z, qS4);
            p = mul_s(z, add_s(p, pS4));
            q = mul_s(z, add_s(q, qS3));
            p = mul_s(z, add_s(p, pS3));
            q = mul_s(z, add_s(q, qS2));
            p = mul_s(z, add_s(p, pS2));
            q = mul_s(z, add_s(q, qS1));
            p = mul_s(z, add_s(p, pS1));
            q = add_s(q, one);
            p = mul_s(z, add_s(p, pS0));
            return div_s(p, q);
        };
        const float x = dot;
        const uint64_t hx = sx(std::bit_cast<uint32_t>(x)), ix = hx & 0x7FFFFFFFu; // a3, v1
        setReg64(ctx, 7, hx);
        setReg64(ctx, 3, ix);
        float theta; // f10
        if (static_cast<int64_t>(ix) > 0x3F7FFFFF) // |x| >= 1
        {
            v0 = 1;
            theta = static_cast<int64_t>(hx) > 0 ? 0.0f : fbits(0x40490FDBu);
        }
        else if (static_cast<int64_t>(ix) <= 0x3EFFFFFF) // |x| < 0.5
        {
            if (static_cast<int64_t>(ix) > 0x23000000)
            {
                v0 = 1;
                theta = sub_s(pio2_hi, sub_s(x, sub_s(pio2_lo, mul_s(x, rational(mul_s(x, x))))));
            }
            else
            {
                v0 = 0;
                theta = fbits(0x3FC90FDBu);
            }
        }
        else if (static_cast<int64_t>(hx) < 0) // x <= -0.5
        {
            v0 = 0x23000000u;
            const float z = mul_s(add_s(x, one), half);
            const float r = rational(z), s = sqrt_s(z);
            theta = sub_s(fbits(0x40490FDAu), add_s(add_s(s, sub_s(mul_s(r, s), pio2_lo)), add_s(s, sub_s(mul_s(r, s), pio2_lo))));
        }
        else // x >= 0.5
        {
            const float z = mul_s(sub_s(one, x), half);
            const float s = sqrt_s(z);
            const uint64_t dbits = sx(std::bit_cast<uint32_t>(s)) & 0xFFFFFFFFFFFFF000ull;
            v0 = 0xFFFFFFFFFFFFF000ull;
            setReg64(ctx, 3, dbits);
            const float df = fbits(static_cast<uint32_t>(dbits));
            const float c = div_s(sub_s(z, mul_s(df, df)), add_s(s, df));
            const float w = add_s(df, add_s(mul_s(rational(z), s), c));
            theta = add_s(w, w);
        }
        // the sine polynomial
        const float S1 = fbits(0xBE2AAAABu), S2 = fbits(0x3C088889u), S3 = fbits(0xB9500D01u), S4 = fbits(0x3638EF1Bu),
                    S5 = fbits(0xB2D72F34u), S6 = fbits(0x2F2EC9D3u);
        const auto sine = [&](float y) {
            const float y2 = mul_s(y, y);
            float p = mul_s(y2, S6);
            p = mul_s(y2, add_s(p, S5));
            p = mul_s(y2, add_s(p, S4));
            p = mul_s(y2, add_s(p, S3));
            p = add_s(mul_s(y2, add_s(p, S2)), S1);
            return add_s(y, mul_s(mul_s(y2, y), p));
        };
        const float inv = div_s(one, sine(theta));
        wa = mul_s(sine(mul_s(wa, theta)), inv);
        wb = mul_s(sine(mul_s(wb, theta)), inv);
    }
    // the rotation
    for (uint32_t k = 8u; k <= 0x14u; k += 4u)
    {
        const float fromB = mul_s(wb, g.ldf(b + k));
        g.stf(out + k, add_s(mul_s(wa, g.ldf(a + k)), fromB));
        ctx->f[0] = fromB;
    }
    setReg(ctx, 1, 0x3F800000u);
    setReg64(ctx, 2, v0);
    retVoid(ctx);
}
