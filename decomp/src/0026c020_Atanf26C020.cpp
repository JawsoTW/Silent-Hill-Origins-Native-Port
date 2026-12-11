// 0x26C020 Atanf26C020(x) (C library atanf, fdlibm's s_atanf.c): |x| >= 2^34 gives +-(atanhi[3] + atanlo[3])
// (x + x for NaN); |x| < 2^-29 gives x (the "huge + x > 1" test). Otherwise |x| (0x26C488 fabsf) is reduced by
// its range (< 7/16 none, < 11/16 (2x-1)/(2+x), < 19/16 (x-1)/(x+1), < 39/16 (x-1.5)/(1+1.5x), else -1/x) and
// the odd / even halves of the 11-term polynomial (aT at 0x6ABAD0) are summed; the table (atanhi at 0x6ABAB0,
// atanlo at 0x6ABAC0) gives the offset of the range, and the sign of x comes back.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x26C020, Atanf26C020, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    constexpr uint32_t kAtanHi = 0x6ABAB0u, kAtanLo = 0x6ABAC0u, kAT = 0x6ABAD0u;
    float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const int32_t hx = static_cast<int32_t>(bits);
    const int32_t ix = static_cast<int32_t>(bits & 0x7FFFFFFFu);
    // the result in f0, v0 as the path leaves it; s0 / s1 come back from the frame
    auto finish = [&](float result, uint32_t v0)
    {
        ctx->f[0] = result;
        setReg(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x10)));
        ctx->pc = reg(ctx, 31);
    };

    if (ix > 0x507FFFFF)
    {
        if (ix > 0x7F800000)
            return finish(add_s(x, x), 1);
        if (hx > 0)
            return finish(add_s(g.ldf(kAtanHi + 0xCu), g.ldf(kAtanLo + 0xCu)), 0x6B0000u);
        return finish(sub_s(neg_s(g.ldf(kAtanHi + 0xCu)), g.ldf(kAtanLo + 0xCu)), 0x6B0000u);
    }

    int32_t id;
    if (ix <= 0x3EDFFFFF)
    {
        id = -1;
        if (ix <= 0x30FFFFFF && lt_s(1.0f, add_s(x, fbits(0x7149F2CAu))))
            return finish(x, 0);
    }
    else
    {
        setReg64(ctx, 16, static_cast<uint32_t>(ix));
        setReg64(ctx, 17, static_cast<int64_t>(hx));
        call(rdram, ctx, runtime, 0x26C488u, {});
        x = ctx->f[0];
        if (ix <= 0x3F97FFFF)
        {
            if (ix <= 0x3F2FFFFF)
            {
                id = 0;
                x = div_s(sub_s(add_s(x, x), 1.0f), add_s(x, 2.0f));
            }
            else
            {
                id = 1;
                x = div_s(sub_s(x, 1.0f), add_s(x, 1.0f));
            }
        }
        else if (ix <= 0x401BFFFF)
        {
            id = 2;
            x = div_s(sub_s(x, 1.5f), add_s(mul_s(x, 1.5f), 1.0f));
        }
        else
        {
            id = 3;
            x = div_s(-1.0f, x);
        }
    }

    auto aT = [&](uint32_t i) { return g.ldf(kAT + 4u * i); };
    const float z = mul_s(x, x);
    const float w = mul_s(z, z);
    // the odd terms (aT0, 2, .., 10) and the even ones (aT1, 3, .., 9), interleaved as the game computes them
    float odd = add_s(aT(8), mul_s(w, aT(10)));
    float even = add_s(aT(7), mul_s(w, aT(9)));
    odd = add_s(aT(6), mul_s(w, odd));
    even = add_s(aT(5), mul_s(w, even));
    odd = add_s(aT(4), mul_s(w, odd));
    even = add_s(aT(3), mul_s(w, even));
    odd = add_s(aT(2), mul_s(w, odd));
    even = add_s(aT(1), mul_s(w, even));
    const float s1 = mul_s(z, add_s(aT(0), mul_s(w, odd)));
    const float s2 = mul_s(w, even);
    if (id < 0)
        return finish(sub_s(x, mul_s(x, add_s(s1, s2))), kAT);
    float result = sub_s(g.ldf(kAtanHi + 4u * id), sub_s(sub_s(mul_s(x, add_s(s1, s2)), g.ldf(kAtanLo + 4u * id)), x));
    if (hx < 0)
        result = neg_s(result);
    return finish(result, kAtanLo + 4u * static_cast<uint32_t>(id));
}
