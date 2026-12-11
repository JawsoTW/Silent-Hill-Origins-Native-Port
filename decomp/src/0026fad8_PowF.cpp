// 0x26FAD8 PowF(x, y): powf, the single-precision fdlibm __ieee754_powf (f12, f13 -> f0). Special cases first (y
// zero, NaNs, y = +-inf, +-1, 2, 0.5 -> sqrtf 0x270748, x = 0 / inf / 1, negative x with a non-integer y). Then
// log2(|x|) in extra precision: near 1 or for |y| > 2^27 a short series in |x| - 1 (overflow / underflow return
// the constant at 0x6AC4EC (huge * huge, folded by the compiler) or 0), else the table split (bp / dp_h / dp_l at
// 0x6AC468 / 0x6AC470 / 0x6AC478, |x| from fabsf 0x26C488, subnormals scaled by 2^24). y * log2|x| is split
// into n + frac with overflow (s * huge * huge) and underflow (s * tiny * tiny) checks, 2^frac from the exp
// polynomial and the result scaled by 2^n (with scalbnf 0x272CF8 when the exponent underflows). s is -1 for a
// negative x to an odd integer power. Returns in f0 only (v0 is whatever the original leaves, not compared).
// 0x70-byte frame: s0..s4 +0..+0x40 (8 bytes each), ra +0x50, f20 +0x60, f21 +0x68.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x26FAD8, PowF, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto bitsOf = [](float v) { return std::bit_cast<uint32_t>(v); };
    const auto trunc12 = [&](float v) { return fbits(bitsOf(v) & 0xFFFFF000u); }; // low 12 bits cleared
    const float x = ctx->f[12], y = ctx->f[13];
    Frame f(ctx, 0x70);
    uint64_t s[10]; // s0-s4, 16 bytes each
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 5; ++i)
        g.st64(f.at(0x10u * i), s[2 * i]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x50u), ra);
    g.stf(f.at(0x60u), ctx->f[20]);
    g.stf(f.at(0x68u), ctx->f[21]);
    const float f20 = ctx->f[20], f21 = ctx->f[21];
    const auto finish = [&](float result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        ctx->f[20] = f20;
        ctx->f[21] = f21;
        ctx->f[0] = result;
        retVoid(ctx);
    };
    const auto callF = [&](uint32_t target) { call(rdram, ctx, runtime, target); return ctx->f[0]; };
    const int32_t hx = static_cast<int32_t>(bitsOf(x)), hy = static_cast<int32_t>(bitsOf(y));
    const int32_t ix = hx & 0x7FFFFFFF, iy = hy & 0x7FFFFFFF;
    if (iy == 0)
        return finish(1.0f);
    if (ix > 0x7F800000 || iy > 0x7F800000) // NaN
        return finish(add_s(x, y));
    // yisint: 0 y not an integer, 1 odd, 2 even (only worked out for a negative x)
    int32_t yisint = 0;
    if (hx < 0)
    {
        if (iy > 0x4B7FFFFF)
            yisint = 2;
        else if (iy > 0x3F7FFFFF)
        {
            const int32_t shift = 0x96 - (iy >> 23);
            const int32_t j = iy >> (shift & 31);
            setReg64(ctx, 5, sx(static_cast<uint32_t>(j)));
            if ((j << (shift & 31)) == iy)
                yisint = 2 - (j & 1);
        }
    }
    if (iy == 0x7F800000) // y is +-inf
    {
        if (ix == 0x3F800000)
            return finish(sub_s(y, y));
        if (ix > 0x3F800000)
            return finish(hy >= 0 ? y : 0.0f);
        return finish(hy < 0 ? neg_s(y) : 0.0f);
    }
    if (iy == 0x3F800000)
        return finish(hy >= 0 ? x : div_s(1.0f, x));
    if (hy == 0x40000000)
        return finish(mul_s(x, x));
    if (hy == 0x3F000000 && hx >= 0)
    {
        ctx->f[12] = x;
        return finish(callF(0x270748u)); // sqrtf
    }
    ctx->f[12] = x;
    float ax = callF(0x26C488u); // fabsf
    ctx->f[12] = ax;
    if (ix == 0x7F800000 || ix == 0 || ix == 0x3F800000)
    {
        if (ix == 0x3F800000)
            setReg(ctx, 10, static_cast<uint32_t>(hx) >> 31);
        float z = ax;
        if (hy < 0)
            z = div_s(1.0f, z);
        ctx->f[13] = z;
        if (hx < 0)
        {
            if (((ix - 0x3F800000) | yisint) == 0)
            {
                const float d = sub_s(z, z);
                z = div_s(d, d); // (-1)^non-integer is NaN
            }
            else if (yisint == 1)
                z = neg_s(z);
        }
        return finish(z);
    }
    setReg(ctx, 6, 0x3F800000u);
    const uint32_t sign = static_cast<uint32_t>(hx) >> 31; // t2
    setReg(ctx, 10, sign);
    if (((static_cast<int32_t>(sign) - 1) | yisint) == 0) // negative x to a non-integer power
    {
        const float d = sub_s(x, x);
        return finish(div_s(d, d));
    }
    float t1, t2; // log2|x| = t1 + t2
    if (iy > 0x4D000000) // |y| > 2^27
    {
        const float huge2 = g.ldf(0x6AC4ECu);
        if (ix <= 0x3F7FFFF7)
            return finish(hy < 0 ? huge2 : 0.0f);
        if (ix > 0x3F800007)
            return finish(hy > 0 ? huge2 : 0.0f);
        // |x| - 1 is tiny: log2(x) = t - t^2/2 + t^3/3 - t^4/4 over ln 2
        const float t = sub_s(ax, 1.0f);
        const float w = mul_s(mul_s(t, t), sub_s(0.5f, mul_s(t, sub_s(fbits(0x3EAAAAABu), mul_s(t, 0.25f)))));
        const float u = mul_s(t, fbits(0x3FB8AA00u)); // ivln2_h
        const float v = sub_s(mul_s(t, fbits(0x36ECA570u)), mul_s(w, fbits(0x3FB8AA3Bu)));
        t1 = trunc12(add_s(u, v));
        t2 = sub_s(v, sub_s(t1, u));
    }
    else
    {
        int32_t n = 0; // t1
        int32_t bits = ix; // s0
        if (ix <= 0x7FFFFF) // subnormal
        {
            ax = mul_s(ax, fbits(0x4B800000u));
            n = -24;
            bits = static_cast<int32_t>(bitsOf(ax));
        }
        const int32_t j = bits & 0x7FFFFF;
        n += (bits >> 23) - 0x7F;
        bits = j | 0x3F800000;
        int32_t k; // t0
        if (j <= 0x1CC471)
            k = 0;
        else if (j <= 0x5DB3D6)
            k = 1;
        else
        {
            k = 0;
            ++n;
            bits -= 0x800000;
        }
        setReg64(ctx, 8, sx(static_cast<uint32_t>(k)));
        ax = fbits(static_cast<uint32_t>(bits));
        const float bp = g.ldf(0x6AC468u + k * 4u), dp_h = g.ldf(0x6AC470u + k * 4u), dp_l = g.ldf(0x6AC478u + k * 4u);
        // s = (x - bp) / (x + bp), split s_h + s_l
        const float u0 = sub_s(ax, bp);
        const float v0 = div_s(1.0f, add_s(ax, bp));
        const float ss = mul_s(u0, v0);
        const float s_h = trunc12(ss);
        float t_h = fbits(static_cast<uint32_t>(((bits >> 1) | 0x20000000) + 0x00040000 + (k << 21)));
        float t_l = sub_s(ax, sub_s(t_h, bp));
        const float s_l = mul_s(v0, sub_s(sub_s(u0, mul_s(s_h, t_h)), mul_s(s_h, t_l)));
        // log(x) = 2s + 2/3 s^3 + ...
        float s2 = mul_s(ss, ss);
        float r = mul_s(s2, fbits(0x3E53F142u));
        r = mul_s(s2, add_s(r, fbits(0x3E6C3255u)));
        r = mul_s(s2, add_s(r, fbits(0x3E8BA305u)));
        r = mul_s(s2, add_s(r, fbits(0x3EAAAAABu)));
        r = mul_s(s2, add_s(r, fbits(0x3EDB6DB7u)));
        r = mul_s(mul_s(s2, s2), add_s(r, fbits(0x3F19999Au)));
        r = add_s(r, mul_s(s_l, add_s(s_h, ss)));
        s2 = mul_s(s_h, s_h);
        t_h = trunc12(add_s(add_s(s2, 3.0f), r));
        t_l = sub_s(r, sub_s(sub_s(t_h, 3.0f), s2));
        // u + v = s (1 + ...)
        const float u = mul_s(s_h, t_h);
        const float v = add_s(mul_s(s_l, t_h), mul_s(t_l, ss));
        const float p_h = trunc12(add_s(u, v));
        const float p_l = sub_s(v, sub_s(p_h, u));
        const float z_h = mul_s(p_h, fbits(0x3F763800u)); // cp_h
        const float z_l = add_s(add_s(mul_s(p_h, fbits(0x369DC3A0u)), mul_s(p_l, fbits(0x3F76384Fu))), dp_l);
        const float t = cvtsw(n);
        t1 = trunc12(add_s(add_s(add_s(z_h, z_l), dp_h), t));
        t2 = sub_s(z_l, sub_s(sub_s(sub_s(t1, t), dp_h), z_h));
    }
    // s: -1 for a negative x to an odd power
    const float sgn = ((static_cast<int32_t>(sign) - 1) | (yisint - 1)) == 0 ? -1.0f : 1.0f;
    // y * log2|x| = p_h + p_l
    const float y1 = trunc12(y);
    float p_l = add_s(mul_s(sub_s(y, y1), t1), mul_s(y, t2));
    float p_h = mul_s(y1, t1);
    float z = add_s(p_l, p_h);
    const int32_t j = static_cast<int32_t>(bitsOf(z));
    uint32_t zbits = static_cast<uint32_t>(j); // a3
    const float huge = fbits(0x7149F2CAu), tiny = fbits(0x0DA24260u);
    if (j > 0x43000000)
        return finish(mul_s(mul_s(sgn, huge), huge));
    if (j == 0x43000000 && lt_s(sub_s(z, p_h), add_s(p_l, fbits(0x3338AA3Cu))))
        return finish(mul_s(mul_s(sgn, huge), huge));
    if ((j & 0x7FFFFFFF) > 0x43160000)
        return finish(mul_s(mul_s(sgn, tiny), tiny));
    if (j == static_cast<int32_t>(0xC3160000u) && le_s(p_l, sub_s(z, p_h)))
        return finish(mul_s(mul_s(sgn, tiny), tiny));
    // n = the integer part (rounded), p_h keeps the fraction
    const int32_t i = j & 0x7FFFFFFF;
    int32_t n = 0;
    if (i > 0x3F000000)
    {
        n = j + (0x800000 >> (((i >> 23) - 0x7E) & 31));
        const int32_t k = ((n & 0x7FFFFFFF) >> 23) - 0x7F;
        setReg64(ctx, 8, sx(static_cast<uint32_t>(k)));
        const float t = fbits(static_cast<uint32_t>(n & ~(0x7FFFFF >> (k & 31))));
        n = ((n & 0x7FFFFF) | 0x800000) >> ((0x17 - k) & 31);
        if (j < 0)
            n = -n;
        p_h = sub_s(p_h, t);
        zbits = bitsOf(add_s(p_l, p_h));
    }
    // 2^(p_l + p_h)
    const float t = fbits(zbits & 0xFFFFF000u);
    const float u = mul_s(t, fbits(0x3F317200u)); // lg2_h
    const float v = add_s(mul_s(sub_s(p_l, sub_s(t, p_h)), fbits(0x3F317218u)), mul_s(t, fbits(0x35BFBE8Cu)));
    z = add_s(u, v);
    const float w = sub_s(v, sub_s(z, u));
    const float tt = mul_s(z, z);
    float poly = mul_s(tt, fbits(0x3331BB4Cu));
    poly = mul_s(tt, add_s(poly, fbits(0xB5DDEA0Eu)));
    poly = mul_s(tt, add_s(poly, fbits(0x388AB355u)));
    poly = mul_s(tt, add_s(poly, fbits(0xBB360B61u)));
    poly = mul_s(tt, add_s(poly, fbits(0x3E2AAAABu)));
    const float tt1 = sub_s(z, poly);
    const float r = sub_s(div_s(mul_s(z, tt1), sub_s(tt1, 2.0f)), add_s(w, mul_s(z, w)));
    z = sub_s(1.0f, sub_s(r, z));
    const int32_t zj = static_cast<int32_t>(bitsOf(z) + (static_cast<uint32_t>(n) << 23));
    if ((zj >> 23) <= 0) // the exponent underflows: scalbnf
    {
        setReg64(ctx, 4, sx(static_cast<uint32_t>(n)));
        setReg64(ctx, 5, sx(static_cast<uint32_t>(zj)));
        setReg(ctx, 6, 0x7FFFFFFFu);
        setReg64(ctx, 7, sx(zbits));
        setReg64(ctx, 9, sx(static_cast<uint32_t>(n)));
        ctx->f[12] = z;
        ctx->f[13] = z;
        ctx->f[14] = v;
        ctx->f[15] = u;
        z = callF(0x272CF8u);
    }
    else
        z = fbits(static_cast<uint32_t>(zj));
    finish(mul_s(sgn, z));
}
