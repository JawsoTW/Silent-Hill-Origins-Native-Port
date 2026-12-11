// 0x257188 AcosOfNegZ(v): acosf(-v[0xA]) (the float at +0x28), the single-precision fdlibm acos inlined: |x| >= 1
// gives 0 or pi (no NaN for |x| > 1), |x| < 2^-57 gives pi/2, |x| < 0.5 uses the rational approximation around 0,
// x <= -0.5 and x >= 0.5 the half-angle forms with sqrt. A leaf; the registers it works in (v0, v1, a0, at, f0-f13)
// are left as the original leaves them.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x257188, AcosOfNegZ, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    float *const F = ctx->f;
    // the constants (fdlibm's names)
    const float pS0 = fbits(0x3E2AAAABu), pS1 = fbits(0xBEA6B090u), pS2 = fbits(0x3E4E0AA8u), pS3 = fbits(0xBD241146u),
                pS4 = fbits(0x3A4F7F04u), pS5 = fbits(0x3811EF08u), qS1 = fbits(0xC019D139u), qS2 = fbits(0x4001572Du),
                qS3 = fbits(0xBF303361u), qS4 = fbits(0x3D9DC62Eu), pio2_lo = fbits(0x33A22168u),
                pio2_hi = fbits(0x3FC90FDAu), one = fbits(0x3F800000u), half = fbits(0x3F000000u);
    F[0] = g.ldf(reg(ctx, 4) + 0x28u);
    F[13] = neg_s(F[0]);
    const float x = F[13];
    const uint64_t hx = sx(std::bit_cast<uint32_t>(x));
    setReg64(ctx, 4, hx);
    const uint64_t ix = hx & 0x7FFFFFFFu;
    setReg64(ctx, 3, ix);
    const auto done = [&](uint64_t v0, uint32_t at) {
        setReg64(ctx, 2, v0);
        setReg(ctx, 1, at);
        F[0] = F[13];
        retVoid(ctx);
    };
    if (static_cast<int64_t>(ix) > 0x3F7FFFFF)
    {
        // |x| >= 1: pi for x <= -1, else 0
        F[13] = fbits(0x40490FDBu);
        F[0] = F[13];
        if (static_cast<int64_t>(hx) <= 0)
            return done(1, 0x40490FDBu);
        F[13] = fbits(0);
        return done(1, 0x40490FDBu);
    }
    if (static_cast<int64_t>(ix) <= 0x3EFFFFFF)
    {
        // |x| < 0.5
        if (!(static_cast<int64_t>(ix) > 0x23000000))
        {
            F[13] = fbits(0x3FC90FDBu); // pi/2
            return done(0, 0x3FC90FDBu);
        }
        const float z = mul_s(x, x);
        F[12] = z;
        F[3] = pS4, F[6] = pS3, F[2] = qS3, F[7] = pS2, F[4] = qS2, F[9] = pS1, F[8] = pS0, F[5] = one;
        float p = mul_s(z, pS5), q = mul_s(z, qS4);
        p = add_s(p, pS4);
        q = add_s(q, qS3);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS3);
        q = add_s(q, qS2);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS2);
        q = add_s(q, qS1);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS1);
        q = add_s(q, one);
        p = mul_s(z, p);
        p = add_s(p, pS0);
        p = mul_s(z, p);
        F[1] = q;
        F[10] = pio2_hi;
        F[3] = qS1;
        F[0] = mul_s(x, div_s(p, q));
        F[2] = sub_s(x, sub_s(pio2_lo, F[0]));
        F[13] = sub_s(pio2_hi, F[2]);
        return done(1, 0x3FC90FDAu);
    }
    if (static_cast<int64_t>(hx) < 0)
    {
        // x <= -0.5: pi - 2 (s + (r s - pio2_lo)), s = sqrt((1 + x) / 2)
        F[10] = one;
        const float z = mul_s(add_s(x, one), half);
        F[12] = z;
        F[4] = pS4, F[6] = pS3, F[2] = qS3, F[7] = pS2, F[3] = qS2, F[8] = pS1, F[5] = qS1, F[9] = pS0;
        float p = mul_s(z, pS5), q = mul_s(z, qS4);
        p = add_s(p, pS4);
        q = add_s(q, qS3);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS3);
        q = add_s(q, qS2);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS2);
        q = add_s(q, qS1);
        p = mul_s(z, p);
        q = mul_s(z, q);
        p = add_s(p, pS1);
        q = add_s(q, one);
        p = mul_s(z, p);
        p = add_s(p, pS0);
        p = mul_s(z, p);
        const float s = sqrt_s(z);
        F[13] = s;
        const float r = div_s(p, q);
        F[2] = pio2_lo;
        F[3] = fbits(0x40490FDAu);
        F[1] = mul_s(r, s);
        F[0] = sub_s(F[1], pio2_lo);
        F[0] = add_s(s, F[0]);
        F[0] = add_s(F[0], F[0]);
        F[13] = sub_s(F[3], F[0]);
        return done(0x23000000u, 0x40490FDAu);
    }
    // x >= 0.5: 2 (df + (r s + c)), s = sqrt((1 - x) / 2), df = s with the low 12 bits cleared
    F[11] = one;
    const float z = mul_s(sub_s(one, x), half);
    F[12] = z;
    const float s = sqrt_s(z);
    F[13] = s;
    const uint64_t sbits = sx(std::bit_cast<uint32_t>(s));
    const uint64_t dbits = sbits & 0xFFFFFFFFFFFFF000ull;
    setReg64(ctx, 3, dbits);
    const float df = fbits(static_cast<uint32_t>(dbits));
    F[2] = df;
    float p = mul_s(z, pS5);
    F[3] = add_s(s, df);
    float c = sub_s(z, mul_s(df, df));
    p = add_s(p, pS4);
    float q = mul_s(z, qS4);
    c = div_s(c, F[3]);
    F[5] = c;
    p = mul_s(z, p);
    F[3] = qS1;
    q = add_s(q, qS3);
    p = add_s(p, pS3);
    q = mul_s(z, q);
    p = mul_s(z, p);
    q = add_s(q, qS2);
    p = add_s(p, pS2);
    q = mul_s(z, q);
    p = mul_s(z, p);
    q = add_s(q, qS1);
    p = add_s(p, pS1);
    q = mul_s(z, q);
    p = mul_s(z, p);
    q = add_s(q, one);
    p = add_s(p, pS0);
    p = mul_s(z, p);
    F[1] = q;
    F[4] = qS2, F[6] = qS3, F[7] = pS2, F[8] = pS0, F[9] = pS1, F[10] = pS3;
    F[0] = add_s(mul_s(div_s(p, q), s), c);
    F[2] = add_s(df, F[0]);
    F[13] = add_s(F[2], F[2]);
    done(0xFFFFFFFFFFFFF000ull, 0x3E2AAAABu);
}
