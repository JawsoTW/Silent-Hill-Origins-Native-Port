// 0x26ED18 SqrtCore26ED18(x) (C library __ieee754_sqrt, fdlibm's e_sqrt.c; the double in a0, soft float): Inf /
// NaN give x * x + x (0x1F76C8 multiply, 0x1F7608 add), +-0 gives x, a negative (x - x) / (x - x) (0x1F7660
// subtract, 0x1F7970 divide). Otherwise the square root bit by bit: subnormals normalised, 22 + 32 result bits
// from the high and low words, then the rounding step (two 0x1F7BF0 compares of 1.0 with 1.0, as the compiler
// folded "one - tiny" / "one + tiny"), the exponent halved back in.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x26ED18, SqrtCore26ED18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x80);
    static const uint32_t kAt[6] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60}; // s0-s5
    for (int i = 0; i < 6; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    auto finish = [&](uint64_t result)
    {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 6; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        ctx->pc = reg(ctx, 31);
    };
    auto callD = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    constexpr uint32_t kSign = 0x80000000u;
    const uint64_t x = reg64(ctx, 4);
    int32_t ix0 = static_cast<int32_t>(x >> 32);
    uint32_t ix1 = static_cast<uint32_t>(x);

    if ((ix0 & 0x7FF00000) == 0x7FF00000)
        return finish(callD(0x1F7608u, callD(0x1F76C8u, x, x), x));
    if (ix0 <= 0)
    {
        if (((static_cast<uint32_t>(ix0) & 0x7FFFFFFFu) | ix1) == 0)
            return finish(x);
        if (ix0 < 0)
        {
            const uint64_t d = callD(0x1F7660u, x, x);
            return finish(callD(0x1F7970u, d, d));
        }
    }

    int32_t m = ix0 >> 20;
    if (m == 0) // subnormal
    {
        while (ix0 == 0)
        {
            m -= 21;
            ix0 |= static_cast<int32_t>(ix1 >> 11);
            ix1 <<= 21;
        }
        int32_t i = 0;
        while ((ix0 & 0x00100000) == 0)
        {
            ix0 <<= 1;
            ++i;
        }
        m -= i - 1;
        // srlv / sllv use the low 5 bits: with i == 0 this ors ix1 in whole (the C's ix1 >> 32)
        ix0 |= static_cast<int32_t>(ix1 >> ((32 - i) & 31));
        ix1 <<= (i & 31);
    }
    m -= 1023;
    ix0 = (ix0 & 0x000FFFFF) | 0x00100000;
    auto shiftUp = [&]()
    {
        ix0 += ix0 + static_cast<int32_t>((ix1 & kSign) >> 31);
        ix1 += ix1;
    };
    if (m & 1)
        shiftUp();
    m >>= 1;
    shiftUp();

    int32_t q = 0, s0 = 0;
    uint32_t q1 = 0, s1 = 0;
    for (int32_t r = 0x00200000; r != 0; r = static_cast<int32_t>(static_cast<uint32_t>(r) >> 1))
    {
        const int32_t t = s0 + r;
        if (t <= ix0)
        {
            s0 = t + r;
            ix0 -= t;
            q += r;
        }
        shiftUp();
    }
    for (uint32_t r = kSign; r != 0; r >>= 1)
    {
        const uint32_t t1 = s1 + r;
        const int32_t t = s0;
        if (t < ix0 || (t == ix0 && t1 <= ix1))
        {
            s1 = t1 + r;
            if ((t1 & kSign) == kSign && (s1 & kSign) == 0)
                s0 += 1;
            ix0 -= t;
            if (ix1 < t1)
                ix0 -= 1;
            ix1 -= t1;
            q1 += r;
        }
        shiftUp();
    }

    if ((static_cast<uint32_t>(ix0) | ix1) != 0)
    {
        constexpr uint64_t kOne = 0x3FF0000000000000ull;
        setReg64(ctx, 16, kOne);
        if (static_cast<int32_t>(callD(0x1F7BF0u, kOne, kOne)) >= 0) // z = one - tiny; z >= one
        {
            if (q1 == 0xFFFFFFFFu)
            {
                q1 = 0;
                q += 1;
            }
            else if (static_cast<int32_t>(callD(0x1F7BF0u, kOne, kOne)) > 0) // z = one + tiny; z > one
            {
                if (q1 == 0xFFFFFFFEu)
                    q += 1;
                q1 += 2;
            }
            else
                q1 += (q1 & 1u);
        }
    }
    int32_t hi = (q >> 1) + 0x3FE00000;
    uint32_t lo = q1 >> 1;
    if ((q & 1) == 1)
        lo |= kSign;
    hi += static_cast<int32_t>(static_cast<uint32_t>(m) << 20);
    finish((static_cast<uint64_t>(static_cast<uint32_t>(hi)) << 32) | lo);
}
