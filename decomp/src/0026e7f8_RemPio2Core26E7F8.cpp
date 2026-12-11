// 0x26E7F8 RemPio2Core26E7F8(x, y) (C library __ieee754_rem_pio2, fdlibm's e_rem_pio2.c; doubles in 64-bit
// registers, soft float): x reduced by multiples of pi/2, the remainder as y[0] + y[1], the multiple's low bits
// given back. |x| <= pi/4 needs nothing; |x| < 3pi/4 is +-1 with pi/2 in two or three parts (pio2_1.., constants
// at 0x6AC3C0..0x6AC3F8); up to 2^19 pi/2 n = (int)(|x| 2/pi + 0.5) with one to three rounds of the 33-bit pieces
// (0x6AC408..0x6AC430, the npio2_hw table at 0x6AC2F0); Inf / NaN give x - x; larger x is split into three 24-bit
// pieces for 0x270AD0 __kernel_rem_pio2 (two_over_pi at 0x6AC1E8). A negative x negates y as 0 - y.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x26E7F8, RemPio2Core26E7F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xD0);
    static const uint32_t kAt[8] = {0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0x90, 0xA0}; // s0-s7
    for (int i = 0; i < 8; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0xB0), reg64(ctx, 30));
    st<uint64_t>(rdram, frame.at(0xC0), reg64(ctx, 31));
    auto finish = [&](int32_t n)
    {
        setReg(ctx, 2, static_cast<uint32_t>(n));
        for (int i = 0; i < 8; ++i)
            setReg64(ctx, 16 + i, ld<uint64_t>(rdram, frame.at(kAt[i])));
        setReg64(ctx, 30, ld<uint64_t>(rdram, frame.at(0xB0)));
        ctx->pc = reg(ctx, 31);
    };
    auto op = [&](uint32_t fn, uint64_t a, uint64_t b)
    {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto one = [&](uint32_t fn, uint64_t a)
    {
        setReg64(ctx, 4, a);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto mul = [&](uint64_t a, uint64_t b) { return op(0x1F76C8u, a, b); };
    auto add = [&](uint64_t a, uint64_t b) { return op(0x1F7608u, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return op(0x1F7660u, a, b); };
    auto toInt = [&](uint64_t a) { return static_cast<int32_t>(one(0x1F7CF8u, a)); };
    auto toDouble = [&](int32_t k) { return one(0x1F7C40u, static_cast<uint64_t>(static_cast<int64_t>(k))); };
    auto c = [&](uint32_t at) { return ld<uint64_t>(rdram, at); };
    auto exponent = [](uint64_t d) { return static_cast<int32_t>((d >> 52) & 0x7FFu); };
    constexpr uint64_t kHalf = 0x3FE0000000000000ull, kTwo24 = 0x4170000000000000ull;

    const uint64_t x = reg64(ctx, 4);
    const uint32_t y = reg(ctx, 5);
    const int32_t hx = static_cast<int32_t>(x >> 32);
    const int32_t ix = hx & 0x7FFFFFFF;
    auto store = [&](uint64_t y0, uint64_t y1)
    {
        st<uint64_t>(rdram, y, y0);
        st<uint64_t>(rdram, y + 8u, y1);
    };

    if (ix <= 0x3FE921FB) // |x| <= pi/4
    {
        store(x, 0);
        return finish(0);
    }
    if (ix < 0x4002D97C) // |x| < 3pi/4: n = +-1
    {
        const bool positive = hx > 0;
        const uint32_t k = positive ? 0x6AC3C0u : 0x6AC3E0u; // pio2_1, pio2_1t, pio2_2, pio2_2t
        auto step = [&](uint64_t a, uint64_t b) { return positive ? sub(a, b) : add(a, b); };
        uint64_t z = step(x, c(k));
        uint64_t tail = c(k + 8u);
        if (ix == 0x3FF921FB) // near pi/2: 33 + 33 + 53 bits of pi
        {
            z = step(z, c(k + 0x10u));
            tail = c(k + 0x18u);
        }
        const uint64_t y0 = step(z, tail);
        st<uint64_t>(rdram, y, y0);
        st<uint64_t>(rdram, y + 8u, step(sub(z, y0), tail));
        return finish(positive ? 1 : -1);
    }

    if (ix <= 0x413921FB) // |x| <= 2^19 pi/2
    {
        const uint64_t t = one(0x272660u, x); // fabs
        const int32_t n = toInt(add(mul(t, c(0x6AC400u)), kHalf));
        const uint64_t fn = toDouble(n);
        uint64_t r = sub(t, mul(fn, c(0x6AC408u)));
        uint64_t w = mul(fn, c(0x6AC410u));
        uint64_t y0;
        if (n < 32 && ix != static_cast<int32_t>(g.ld32(0x6AC2F0u + 4u * static_cast<uint32_t>(n - 1))))
        {
            y0 = sub(r, w);
            st<uint64_t>(rdram, y, y0);
        }
        else
        {
            const int32_t j = ix >> 20;
            y0 = sub(r, w);
            st<uint64_t>(rdram, y, y0);
            // more rounds with the next 33-bit pieces of pi/2 while bits cancel
            auto round = [&](uint32_t piece, uint32_t pieceTail)
            {
                const uint64_t told = r;
                w = mul(fn, c(piece));
                r = sub(told, w);
                const uint64_t tailPart = mul(fn, c(pieceTail));
                w = sub(tailPart, sub(sub(told, r), w));
                y0 = sub(r, w);
                st<uint64_t>(rdram, y, y0);
            };
            if (j - exponent(y0) > 16)
            {
                round(0x6AC418u, 0x6AC420u);
                if (j - exponent(y0) > 49)
                    round(0x6AC428u, 0x6AC430u);
            }
        }
        const uint64_t y1 = sub(sub(r, y0), w);
        st<uint64_t>(rdram, y + 8u, y1);
        if (hx >= 0)
            return finish(n);
        st<uint64_t>(rdram, y, sub(0, y0));
        st<uint64_t>(rdram, y + 8u, sub(0, y1));
        return finish(-n);
    }

    if (ix > 0x7FEFFFFF) // Inf / NaN
    {
        const uint64_t d = sub(x, x);
        store(d, d);
        return finish(0);
    }
    // z = |x| scaled to 2^23..2^24 (e0 = ilogb(x) - 23), split into three 24-bit pieces
    const int32_t e0 = (ix >> 20) - 1046;
    uint64_t z = (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(ix - (e0 << 20))) << 32);
    const uint32_t tx = frame.at(0);
    for (uint32_t i = 0; i < 2u; ++i)
    {
        const uint64_t piece = toDouble(toInt(z));
        st<uint64_t>(rdram, tx + 8u * i, piece);
        z = mul(sub(z, piece), kTwo24);
    }
    st<uint64_t>(rdram, tx + 0x10u, z);
    uint32_t nx = 3;
    while (static_cast<int32_t>(op(0x1F7BF0u, ld<uint64_t>(rdram, tx + 8u * (nx - 1u)), 0)) == 0)
        --nx; // skip zero pieces
    const int32_t n = static_cast<int32_t>(
        call(rdram, ctx, runtime, 0x270AD0u, {tx, y, static_cast<uint32_t>(e0), nx, 2u, 0x6AC1E8u}));
    if (hx >= 0)
        return finish(n);
    st<uint64_t>(rdram, y, sub(0, ld<uint64_t>(rdram, y)));
    st<uint64_t>(rdram, y + 8u, sub(0, ld<uint64_t>(rdram, y + 8u)));
    finish(-n);
}
