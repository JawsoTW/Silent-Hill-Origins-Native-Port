// 0x26F450 AsinfCore26F450(x) (C library __ieee754_asinf, fdlibm's e_asinf.c): |x| == 1 gives x * pio2_hi +
// x * pio2_lo, |x| > 1 (or NaN) (x - x) / (x - x); |x| < 2^-27 gives x; |x| < 0.5 x + x * p(t) / q(t) with t = x^2;
// else t = (1 - |x|) / 2, s = sqrtf(t) (0x270748, |x| from 0x26C488) and the two near-1 / middle formulas, the
// sign of x put back. v0 is left as each path leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x26F450, AsinfCore26F450, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    g.stf(frame.at(0x40), ctx->f[22]);
    g.stf(frame.at(0x38), ctx->f[21]);
    g.stf(frame.at(0x30), ctx->f[20]);
    const float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const int32_t hx = static_cast<int32_t>(bits);
    const int32_t ix = hx & 0x7FFFFFFF;
    const float pio2Hi = fbits(0x3FC90FDAu), pio2Lo = fbits(0x33A22168u), pio4Hi = fbits(0x3F490FDBu);
    const float pS0 = fbits(0x3E2AAAABu), pS1 = fbits(0xBEA6B090u), pS2 = fbits(0x3E4E0AA8u), pS3 = fbits(0xBD241146u);
    const float pS4 = fbits(0x3A4F7F04u), pS5 = fbits(0x3811EF08u);
    const float qS1 = fbits(0xC019D139u), qS2 = fbits(0x4001572Du), qS3 = fbits(0xBF303361u), qS4 = fbits(0x3D9DC62Eu);
    auto finish = [&](float result, uint32_t v0)
    {
        ctx->f[0] = result;
        setReg(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x10)));
        ctx->pc = reg(ctx, 31);
    };
    // p(t) and q(t) of the rational approximation, in the game's order
    auto p = [&](float t)
    {
        float f = add_s(mul_s(t, pS5), pS4);
        f = add_s(mul_s(t, f), pS3);
        f = add_s(mul_s(t, f), pS2);
        f = add_s(mul_s(t, f), pS1);
        f = add_s(mul_s(t, f), pS0);
        return mul_s(t, f);
    };
    auto q = [&](float t)
    {
        float f = add_s(mul_s(t, qS4), qS3);
        f = add_s(mul_s(t, f), qS2);
        f = add_s(mul_s(t, f), qS1);
        return add_s(mul_s(t, f), 1.0f);
    };

    if (ix == 0x3F800000)
        return finish(add_s(mul_s(x, pio2Hi), mul_s(x, pio2Lo)), 0x7FFFFFFFu);
    if (ix > 0x3F800000)
    {
        const float d = sub_s(x, x);
        return finish(div_s(d, d), 1);
    }
    if (ix < 0x3F000000)
    {
        float t = ctx->f[20]; // (the caller's f20: t = x * x is only made for |x| >= 2^-27)
        const bool notTiny = ix > 0x31FFFFFF;
        if (notTiny)
            t = mul_s(x, x);
        else if (lt_s(1.0f, add_s(x, fbits(0x7149F2CAu))))
            return finish(x, 0);
        return finish(add_s(x, mul_s(x, div_s(p(t), q(t)))), notTiny ? 1u : 0u);
    }

    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x26C488u, {});
    const float w = sub_s(1.0f, ctx->f[0]);
    const float t = mul_s(w, 0.5f);
    const float pt = p(t), qt = q(t);
    ctx->f[12] = t;
    call(rdram, ctx, runtime, 0x270748u, {});
    const float s = ctx->f[0];
    float result;
    uint32_t v0;
    if (ix > 0x3F799999)
    {
        const float r = div_s(pt, qt);
        const float sw = add_s(s, mul_s(s, r));
        result = sub_s(pio2Hi, sub_s(add_s(sw, sw), pio2Lo));
        v0 = 1;
    }
    else
    {
        uint32_t sbits;
        std::memcpy(&sbits, &s, 4);
        const float wHi = fbits(sbits & 0xFFFFF000u);
        const float c = div_s(sub_s(t, mul_s(wHi, wHi)), add_s(s, wHi));
        const float r = div_s(pt, qt);
        const float pp = sub_s(mul_s(add_s(s, s), r), sub_s(pio2Lo, add_s(c, c)));
        const float qq = sub_s(pio4Hi, add_s(wHi, wHi));
        result = sub_s(pio4Hi, sub_s(pp, qq));
        v0 = 0xFFFFF000u;
    }
    finish(hx > 0 ? result : neg_s(result), v0);
}
