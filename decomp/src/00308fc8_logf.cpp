// 0x308FC8 logf (x in f12): fdlibm's __ieee754_logf (natural log, float): 0 gives the constant at 0x6B0E9C (-inf), negative
// gives (x - x) / 0, inf / NaN give x + x; else k + log of the mantissa near 1 by fdlibm's series (ln2_hi / ln2_lo split); the game
// leaves 0x6B0000, 1 or 0x35C288 - mantissa in v0 by the path taken
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x308FC8, logf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t ix = std::bit_cast<uint32_t>(ctx->f[12]);
    float x = ctx->f[12];
    int32_t k = 0;
    const float zero = fbits(0), one = fbits(0x3F800000u), half = fbits(0x3F000000u), two = fbits(0x40000000u);
    const float ln2_hi = fbits(0x3F317180u), ln2_lo = fbits(0x3717F7D1u), two25 = fbits(0x4C000000u);
    const float Lg1 = fbits(0x3F2AAAABu), Lg2 = fbits(0x3ECCCCCDu), Lg3 = fbits(0x3E924925u), Lg4 = fbits(0x3E638E29u);
    const float Lg5 = fbits(0x3E3A3325u), Lg6 = fbits(0x3E1CD04Fu), Lg7 = fbits(0x3E178897u);
    const auto done = [&](float r, uint32_t v0) {
        ctx->f[0] = r;
        ret(ctx, v0);
    };

    if (static_cast<int32_t>(ix) < 0x00800000)
    {
        if ((ix & 0x7FFFFFFFu) == 0)
            return done(g.ldf(0x6B0E9Cu), 0x6B0000u); // log(+-0) = -inf
        if (static_cast<int32_t>(ix) < 0)
            return done(div_s(sub_s(x, x), zero), 0x6B0000u); // log(-#) = NaN
        // subnormal: scale up
        k = -25;
        x = mul_s(x, two25);
        ix = std::bit_cast<uint32_t>(x);
    }
    if (static_cast<int32_t>(ix) > 0x7F7FFFFF)
        return done(add_s(x, x), 1);

    k += (static_cast<int32_t>(ix) >> 23) - 127;
    ix &= 0x007FFFFF;
    const uint32_t i = (ix + 0x4AFB20u) & 0x800000u;
    x = fbits(ix | (i ^ 0x3F800000u)); // normalize x or x / 2
    k += static_cast<int32_t>(i) >> 23;
    const float f = sub_s(x, one);
    const float dk = cvtsw(k);

    if (((ix + 15) & 0x007FFFFF) < 16)
    {
        // -2**-9 <= f < 2**-9
        if (eq_s(f, zero))
            return done(k == 0 ? zero : add_s(mul_s(dk, ln2_hi), mul_s(dk, ln2_lo)), 1);
        const float R = mul_s(mul_s(f, f), sub_s(half, mul_s(f, fbits(0x3EAAAAABu))));
        if (k == 0)
            return done(sub_s(f, R), 1);
        return done(sub_s(mul_s(dk, ln2_hi), sub_s(sub_s(R, mul_s(dk, ln2_lo)), f)), 1);
    }

    const float s = div_s(f, add_s(f, two));
    const int32_t lo = static_cast<int32_t>(ix - 0x30A3D0u), j = static_cast<int32_t>(0x35C288u - ix);
    const float z = mul_s(s, s), w = mul_s(z, z);
    const float t1 = mul_s(w, add_s(mul_s(w, add_s(mul_s(w, Lg6), Lg4)), Lg2));
    const float t2 = mul_s(z, add_s(mul_s(w, add_s(mul_s(w, add_s(mul_s(w, Lg7), Lg5)), Lg3)), Lg1));
    const float R = add_s(t2, t1);
    if ((lo | j) > 0)
    {
        const float hfsq = mul_s(mul_s(f, half), f);
        if (k == 0)
            return done(sub_s(f, sub_s(hfsq, mul_s(s, add_s(hfsq, R)))), static_cast<uint32_t>(j));
        return done(sub_s(mul_s(dk, ln2_hi), sub_s(sub_s(hfsq, add_s(mul_s(s, add_s(hfsq, R)), mul_s(dk, ln2_lo))), f)),
                    static_cast<uint32_t>(j));
    }
    if (k == 0)
        return done(sub_s(f, mul_s(s, sub_s(f, R))), static_cast<uint32_t>(j));
    return done(sub_s(mul_s(dk, ln2_hi), sub_s(sub_s(mul_s(s, sub_s(f, R)), mul_s(dk, ln2_lo)), f)), static_cast<uint32_t>(j));
}
