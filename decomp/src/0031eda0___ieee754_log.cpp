// 0x31EDA0 __ieee754_log (x as a 64-bit double in a0): fdlibm's natural log on soft-float doubles (0x1F7608 add, 0x1F7660 sub,
// 0x1F76C8 mul, 0x1F7970 div, 0x1F7BF0 compare, 0x1F7C40 int to double): +-0 gives [0x6B2320] (-inf), a negative number 0 (the game's
// build folds (x-x)/0 away), inf / NaN x+x; else splits x into 2^k * (1+f) with 1+f near 1 and sums k*ln2 (hi and lo parts) with the
// Lg1-Lg7 series in s = f/(2+f), or the short series for |f| < 2^-20; the result is the 64-bit v0
#include "decomp_d.h"

PS2X_DECOMP(0x31EDA0, __ieee754_log, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const auto call = [&](uint32_t fn, uint64_t a, uint64_t b) {
        ps2x_decomp::setReg64(ctx, 4, a);
        ps2x_decomp::setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const auto add = [&](uint64_t a, uint64_t b) { return call(0x1F7608u, a, b); };
    const auto sub = [&](uint64_t a, uint64_t b) { return call(0x1F7660u, a, b); };
    const auto mul = [&](uint64_t a, uint64_t b) { return call(0x1F76C8u, a, b); };
    const auto div = [&](uint64_t a, uint64_t b) { return call(0x1F7970u, a, b); };
    const auto toDouble = [&](int32_t k) {
        ps2x_decomp::setReg64(ctx, 4, static_cast<uint64_t>(static_cast<int64_t>(k)));
        jal(rdram, ctx, runtime, 0x1F7C40u);
        return reg64(ctx, 2);
    };
    const auto result = [&](uint64_t v) {
        ps2x_decomp::setReg64(ctx, 2, v);
        retVoid(ctx);
    };
    const uint64_t two54 = 0x4350000000000000ull, one = 0x3FF0000000000000ull, two = 0x4000000000000000ull,
                   half = 0x3FE0000000000000ull, third = 0x3FD5555555555555ull;
    const uint64_t ln2_hi = 0x3FE62E42FEE00000ull, ln2_lo = 0x3DEA39EF35793C76ull;
    const uint64_t Lg1 = 0x3FE5555555555593ull, Lg2 = 0x3FD999999997FA04ull, Lg3 = 0x3FD2492494229359ull,
                   Lg4 = 0x3FCC71C51D8E78AFull, Lg5 = 0x3FC7466496CB03DEull, Lg6 = 0x3FC39A09D078C69Full,
                   Lg7 = 0x3FC2F112DF3E5244ull;

    uint64_t x = reg64(ctx, 4);
    int32_t hx = static_cast<int32_t>(x >> 32);
    const uint32_t lx = static_cast<uint32_t>(x);
    int32_t k = 0;
    if (hx < 0x00100000)
    {
        if (((static_cast<uint32_t>(hx) & 0x7FFFFFFFu) | lx) == 0)
            return result(g.ldu64(0x6B2320u)); // log(+-0) = -inf
        if (hx < 0)
            return result(0); // log(negative)
        k = -54; // subnormal: scale up
        x = mul(x, two54);
        hx = static_cast<int32_t>(x >> 32);
    }
    if (hx > 0x7FEFFFFF)
        return result(add(x, x));
    k += (hx >> 20) - 1023;
    const uint32_t m = static_cast<uint32_t>(hx) & 0x000FFFFFu;
    const uint32_t i = (m + 0x95F64u) & 0x100000u;
    x = (x & 0xFFFFFFFFull) | static_cast<uint64_t>(m | (i ^ 0x3FF00000u)) << 32; // normalise x or x/2
    k += static_cast<int32_t>(i) >> 20;
    const uint64_t f = sub(x, one);

    if (((m + 2) & 0x000FFFFFu) < 3)
    {
        // |f| < 2^-20
        if (call(0x1F7BF0u, f, 0) == 0)
        {
            if (k == 0)
                return result(0);
            const uint64_t dk = toDouble(k);
            const uint64_t hi = mul(dk, ln2_hi);
            return result(add(hi, mul(dk, ln2_lo)));
        }
        const uint64_t ff = mul(f, f);
        const uint64_t R = mul(ff, sub(half, mul(f, third)));
        if (k == 0)
            return result(sub(f, R));
        const uint64_t dk = toDouble(k);
        const uint64_t hi = mul(dk, ln2_hi);
        return result(sub(hi, sub(sub(R, mul(dk, ln2_lo)), f)));
    }
    const uint64_t s = div(f, add(f, two));
    const uint64_t dk = toDouble(k);
    const uint64_t z = mul(s, s);
    int32_t ii = static_cast<int32_t>(m - 0x6147Au);
    const uint64_t w = mul(z, z);
    const int32_t j = static_cast<int32_t>(0x6B851u - m);
    const uint64_t t1 = mul(w, add(mul(w, add(mul(w, Lg6), Lg4)), Lg2));
    ii |= j;
    const uint64_t t2 = mul(z, add(mul(w, add(mul(w, add(mul(w, Lg7), Lg5)), Lg3)), Lg1));
    const uint64_t R = add(t2, t1);
    if (ii > 0)
    {
        const uint64_t hfsq = mul(f, mul(f, half));
        if (k == 0)
            return result(sub(f, sub(hfsq, mul(s, add(hfsq, R)))));
        const uint64_t hi = mul(dk, ln2_hi);
        const uint64_t sR = mul(s, add(hfsq, R));
        return result(sub(hi, sub(sub(hfsq, add(sR, mul(dk, ln2_lo))), f)));
    }
    if (k == 0)
        return result(sub(f, mul(s, sub(f, R))));
    const uint64_t hi = mul(dk, ln2_hi);
    const uint64_t sR = mul(s, sub(f, R));
    return result(sub(hi, sub(sub(sR, mul(dk, ln2_lo)), f)));
}
