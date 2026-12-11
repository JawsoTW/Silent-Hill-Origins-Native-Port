// 0x26F7F0 Atan2fCore26F7F0(y, x) (C library __ieee754_atan2f, fdlibm's e_atan2f.c): NaN in gives x + y; x == 1
// gives atanf(y) (0x26C020). By m = sign of y | 2 * sign of x: y == 0 gives y, pi or -pi; x == 0 gives +-pi/2;
// x infinite gives +-pi/4, +-3pi/4 (y infinite too), or 0, -0 (the word at 0x6AC450), pi, -pi; y infinite
// gives +-pi/2. Else z = atanf(|y / x|) (0 when x < 0 and the exponents differ by more than 60, pi/2 + a little
// when y's is more than 60 above) and the quadrant fix-up with pi_lo. v0 is left as each path leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x26F7F0, Atan2fCore26F7F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    const float y = ctx->f[12], x = ctx->f[13];
    uint32_t xbits, ybits;
    std::memcpy(&xbits, &x, 4);
    std::memcpy(&ybits, &y, 4);
    const int32_t hx = static_cast<int32_t>(xbits), hy = static_cast<int32_t>(ybits);
    const int32_t ix = hx & 0x7FFFFFFF, iy = hy & 0x7FFFFFFF;
    constexpr int32_t kInf = 0x7F800000;
    constexpr uint32_t kPi = 0x40490FDAu, kMinusPi = 0xC0490FDAu, kHalfPi = 0x3FC90FDBu, kMinusHalfPi = 0xBFC90FDBu;
    constexpr uint32_t kPiLo = 0x34222168u;
    // the result in f0 and v0 as the path leaves it; s0 comes back from the frame
    auto finish = [&](float result, uint32_t v0)
    {
        ctx->f[0] = result;
        setReg(ctx, 2, v0);
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    };

    if (ix > kInf)
        return finish(add_s(x, y), 1);
    if (iy > kInf)
        return finish(add_s(x, y), 0x3F800000u);
    if (hx == 0x3F800000)
    {
        ctx->f[12] = y;
        const uint32_t v0 = call(rdram, ctx, runtime, 0x26C020u, {});
        return finish(ctx->f[0], v0);
    }
    const uint32_t m = (static_cast<uint32_t>(hy) >> 31) | ((static_cast<uint32_t>(hx >> 30)) & 2u);
    setReg(ctx, 16, m);

    if (iy == 0)
    {
        if (m == 2)
            return finish(fbits(kPi), 1);
        if (m < 2)
            return finish(y, 3);
        return finish(fbits(kMinusPi), 3);
    }
    if (ix == 0)
        return finish(fbits(hy >= 0 ? kHalfPi : kMinusHalfPi), 0x7F800000u);
    if (ix == kInf)
    {
        if (iy == kInf)
        {
            switch (m)
            {
            case 0: return finish(fbits(0x3F490FDBu), 0x7F800000u);
            case 1: return finish(fbits(0xBF490FDBu), 1);
            case 2: return finish(fbits(0x4016CBE4u), 3);
            default: return finish(fbits(0xC016CBE4u), 0x7F800000u);
            }
        }
        switch (m)
        {
        case 0: return finish(0.0f, 0x7F800000u);
        case 1: return finish(g.ldf(0x6AC450u), 0x6B0000u);
        case 2: return finish(fbits(kPi), 3);
        default: return finish(fbits(kMinusPi), 0x7F800000u);
        }
    }
    if (iy == kInf)
        return finish(fbits(hy >= 0 ? kHalfPi : kMinusHalfPi), static_cast<uint32_t>(iy - ix));

    const int32_t k = (iy - ix) >> 23;
    uint32_t zbits;
    if (k > 60)
        zbits = 0x3FC90FDCu; // pi/2 + 0.5 * pi_lo
    else if (hx < 0 && k < -60)
        zbits = 0;
    else
    {
        ctx->f[12] = div_s(y, x);
        call(rdram, ctx, runtime, 0x26C488u, {});
        ctx->f[12] = ctx->f[0];
        call(rdram, ctx, runtime, 0x26C020u, {});
        std::memcpy(&zbits, &ctx->f[0], 4);
    }
    const float z = fbits(zbits);
    switch (m)
    {
    case 0: return finish(z, 1);
    case 1: return finish(fbits(zbits ^ 0x80000000u), 0x80000000u);
    case 2: return finish(sub_s(fbits(kPi), sub_s(z, fbits(kPiLo))), 2);
    default: return finish(sub_s(sub_s(z, fbits(kPiLo)), fbits(kPi)), 2);
    }
}
