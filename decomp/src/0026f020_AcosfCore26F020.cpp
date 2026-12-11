// 0x26F020 AcosfCore26F020(x) (C library __ieee754_acosf, fdlibm's e_acosf.c): |x| == 1 gives 0 or pi, |x| > 1 (or
// NaN) (x - x) / (x - x); |x| <= 2^-57 gives pi/2; |x| < 0.5 pio2_hi - (x - (pio2_lo - x * r)) with r = p(z) / q(z),
// z = x^2; x <= -0.5 pi - 2 (s + r s - pio2_lo); x >= 0.5 2 (df + r s + c) with s = sqrtf((1 - x) / 2) (0x270748)
// and df its high bits. v0 is left as each path leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x26F020, AcosfCore26F020, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    g.stf(frame.at(0x20), ctx->f[22]);
    g.stf(frame.at(0x18), ctx->f[21]);
    g.stf(frame.at(0x10), ctx->f[20]);
    const float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const int32_t hx = static_cast<int32_t>(bits);
    const int32_t ix = hx & 0x7FFFFFFF;
    const float pi = fbits(0x40490FDAu), pio2Hi = fbits(0x3FC90FDAu), pio2Lo = fbits(0x33A22168u);
    const float pS0 = fbits(0x3E2AAAABu), pS1 = fbits(0xBEA6B090u), pS2 = fbits(0x3E4E0AA8u), pS3 = fbits(0xBD241146u);
    const float pS4 = fbits(0x3A4F7F04u), pS5 = fbits(0x3811EF08u);
    const float qS1 = fbits(0xC019D139u), qS2 = fbits(0x4001572Du), qS3 = fbits(0xBF303361u), qS4 = fbits(0x3D9DC62Eu);
    auto finish = [&](float result, uint32_t v0)
    {
        ctx->f[0] = result;
        setReg(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    // r = p(z) / q(z), the rational approximation, in the game's order
    auto ratio = [&](float z)
    {
        float f = add_s(mul_s(z, pS5), pS4);
        f = add_s(mul_s(z, f), pS3);
        f = add_s(mul_s(z, f), pS2);
        f = add_s(mul_s(z, f), pS1);
        f = add_s(mul_s(z, f), pS0);
        const float p = mul_s(z, f);
        float d = add_s(mul_s(z, qS4), qS3);
        d = add_s(mul_s(z, d), qS2);
        d = add_s(mul_s(z, d), qS1);
        const float q = add_s(mul_s(z, d), 1.0f);
        return div_s(p, q);
    };
    auto sqrtf = [&](float z)
    {
        ctx->f[12] = z;
        call(rdram, ctx, runtime, 0x270748u, {});
        return ctx->f[0];
    };

    if (ix == 0x3F800000)
        return finish(hx > 0 ? 0.0f : fbits(0x40490FDBu), 0x7FFFFFFFu);
    if (ix > 0x3F800000)
    {
        const float d = sub_s(x, x);
        return finish(div_s(d, d), 1);
    }
    if (ix < 0x3F000000)
    {
        if (ix <= 0x23000000)
            return finish(fbits(0x3FC90FDBu), 0);
        const float r = ratio(mul_s(x, x));
        return finish(sub_s(pio2Hi, sub_s(x, sub_s(pio2Lo, mul_s(x, r)))), 1);
    }
    if (hx < 0)
    {
        const float z = mul_s(add_s(x, 1.0f), 0.5f);
        const float r = ratio(z);
        const float s = sqrtf(z); // v0 as sqrtf leaves it
        const float w = sub_s(mul_s(r, s), pio2Lo);
        const float h = add_s(s, w);
        ctx->f[0] = sub_s(pi, add_s(h, h));
        ctx->pc = reg(ctx, 31);
        return;
    }
    const float z = mul_s(sub_s(1.0f, x), 0.5f);
    const float s = sqrtf(z);
    uint32_t sbits;
    std::memcpy(&sbits, &s, 4);
    const float df = fbits(sbits & 0xFFFFF000u);
    const float c = div_s(sub_s(z, mul_s(df, df)), add_s(s, df));
    const float r = ratio(z);
    const float h = add_s(df, add_s(mul_s(r, s), c));
    finish(add_s(h, h), 0xFFFFF000u);
}
