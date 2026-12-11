// 0x26D5E0 LogCore26D5E0(x) (C library __ieee754_log, fdlibm's e_log.c; the double in a0, every operation through
// the soft-float helpers 0x1F76C8 multiply, 0x1F7608 add, 0x1F7660 subtract, 0x1F7970 divide, 0x1F7BF0 compare,
// 0x1F7C40 int to double): +-0 gives -Inf (the constant at 0x6ABF90), a negative (x - x) / 0, Inf / NaN x + x;
// subnormals are scaled by 2^54. x = 2^k * (1 + f) with sqrt(2)/2 < 1 + f < sqrt(2); |f| < 2^-20 uses the short
// series, else s = f / (2 + f) and the Lg1..Lg7 polynomial (constants 0x6ABF98..0x6AC010), with k * ln2 in hi
// and lo parts. The operations are done in the game's order and grouping.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x26D5E0, LogCore26D5E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0xA0);
    static const uint32_t kAt[9] = {0x00, 0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80}; // s0-s7, fp
    for (int i = 0; i < 8; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 30));
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    auto finish = [&](uint64_t result)
    {
        setReg64(ctx, 2, result);
        for (int i = 0; i < 8; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 30, ld<uint64_t>(rdram, frame.at(0x80)));
        ctx->pc = reg(ctx, 31);
    };
    auto op = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto mul = [&](uint64_t a, uint64_t b) { return op(0x1F76C8u, a, b); };
    auto add = [&](uint64_t a, uint64_t b) { return op(0x1F7608u, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return op(0x1F7660u, a, b); };
    auto div = [&](uint64_t a, uint64_t b) { return op(0x1F7970u, a, b); };
    auto toDouble = [&](int32_t k)
    {
        setReg64(ctx, 4, static_cast<int64_t>(k));
        call(rdram, ctx, runtime, 0x1F7C40u, {});
        return reg64(ctx, 2);
    };
    auto c = [&](uint32_t at) { return ld<uint64_t>(rdram, at); };
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull, kTwo = 0x4000000000000000ull;
    constexpr uint64_t kTwo54 = 0x4350000000000000ull;
    constexpr uint32_t kMinusInf = 0x6ABF90u, kThird = 0x6ABFA8u;

    uint64_t x = reg64(ctx, 4);
    int32_t hx = static_cast<int32_t>(x >> 32);
    const uint32_t lx = static_cast<uint32_t>(x);
    int32_t k = 0;
    if (hx < 0x00100000)
    {
        if (((static_cast<uint32_t>(hx) & 0x7FFFFFFFu) | lx) == 0)
            return finish(c(kMinusInf)); // -two54 / zero
        if (hx < 0)
            return finish(div(sub(x, x), 0)); // (x - x) / zero
        k = -54;
        x = mul(x, kTwo54);
        hx = static_cast<int32_t>(x >> 32);
    }
    if (hx > 0x7FEFFFFF)
        return finish(add(x, x));
    k += (hx >> 20) - 1023;
    hx &= 0x000FFFFF;
    const int32_t i = (hx + 0x95F64) & 0x100000;
    x = (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(hx | (i ^ 0x3FF00000))) << 32);
    k += i >> 20;
    const uint64_t f = sub(x, kOne);

    if ((0x000FFFFF & (2 + hx)) < 3) // |f| < 2^-20
    {
        if (static_cast<int32_t>(op(0x1F7BF0u, f, 0)) == 0)
        {
            if (k == 0)
                return finish(0);
            const uint64_t dk = toDouble(k);
            const uint64_t hi = mul(dk, c(0x6ABF98u));
            return finish(add(hi, mul(dk, c(0x6ABFA0u))));
        }
        const uint64_t ff = mul(f, f);
        const uint64_t R = mul(ff, sub(kHalf, mul(f, c(kThird))));
        if (k == 0)
            return finish(sub(f, R));
        const uint64_t dk = toDouble(k);
        const uint64_t hi = mul(dk, c(0x6ABFB0u));
        return finish(sub(hi, sub(sub(R, mul(dk, c(0x6ABFB8u))), f)));
    }

    const uint64_t s = div(f, add(f, kTwo));
    const uint64_t dk = toDouble(k);
    const uint64_t z = mul(s, s);
    int32_t ii = hx - 0x6147A;
    const uint64_t w = mul(z, z);
    const int32_t j = 0x6B851 - hx;
    // t1 = w * (Lg2 + w * (Lg4 + w * Lg6)), then R = z * (Lg1 + w * (Lg3 + w * (Lg5 + w * Lg7))) + t1
    const uint64_t t1 = mul(w, add(mul(w, add(mul(w, c(0x6ABFC0u)), c(0x6ABFC8u))), c(0x6ABFD0u)));
    ii |= j;
    const uint64_t odd = mul(w, add(mul(w, add(mul(w, c(0x6ABFD8u)), c(0x6ABFE0u))), c(0x6ABFE8u)));
    const uint64_t R = add(mul(z, add(odd, c(0x6ABFF0u))), t1);
    if (ii > 0)
    {
        const uint64_t hfsq = mul(mul(f, kHalf), f);
        if (k == 0)
            return finish(sub(f, sub(hfsq, mul(s, add(hfsq, R)))));
        const uint64_t hi = mul(dk, c(0x6ABFF8u));
        const uint64_t sr = mul(s, add(hfsq, R));
        return finish(sub(hi, sub(sub(hfsq, add(sr, mul(dk, c(0x6AC000u)))), f)));
    }
    if (k == 0)
        return finish(sub(f, mul(s, sub(f, R))));
    const uint64_t hi = mul(dk, c(0x6AC008u));
    const uint64_t sr = mul(s, sub(f, R));
    finish(sub(hi, sub(sub(sr, mul(dk, c(0x6AC010u))), f)));
}
