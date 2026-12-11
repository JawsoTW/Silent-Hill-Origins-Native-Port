// 0x270AD0 KernelRemPio2(x, y, e0, nx, prec, ipio2) (C library, fdlibm __kernel_rem_pio2, double): the
// large-argument part of RemPio2Core (0x26E7F8). x[0..nx-1] are 24-bit pieces of the argument scaled down by 2^e0;
// ipio2 is the 2/pi integer table (two_over_pi, 0x6AC1E8). Every double operation goes through the soft-float
// library: 0x1F7608 add, 0x1F7660 subtract, 0x1F76C8 multiply, 0x1F7BF0 compare, 0x1F7C40 int to double,
// 0x1F7CF8 double to int, 0x272AF0 scalbn, 0x2726B8 floor.
// jk = init_jk[prec] (0x6AC918: 2, 3, 4, 6), jv = (e0 - 3) / 24 (at least 0), q0 = e0 - 24 (jv + 1). f[] gets
// the table entries as doubles, q[i] the products; then the "recompute" step splits q[jz] into 24-bit iq[] words,
// scales by 2^q0, takes n = z mod 8, works out ih from the top word (or z >= 0.5 when q0 < 0), complements iq[]
// when ih > 0 (n + 1, z = 1 - z and the 2^q0 carry when ih is 2), takes more terms when z is 0 and the low words
// are 0, drops zero words, scales q[] back, sums with PIo2 (0x6AC928) into fq[] and folds fq[] into y by prec
// (0: one double, 1 / 2: two, 3: three after two compensated passes; others: none). ih != 0 negates y (0 - y).
// Returns n & 7.
// The scratch arrays live in the game's stack frame (iq at +0, f at +0x50, fq at +0xF0, q at +0x190), so reads
// past what was written see the same memory the game sees; n & 7 is kept at +0x258 like the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x270AD0, KernelRemPio2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x310);
    constexpr uint32_t kInitJk = 0x6AC918u, kPIo2 = 0x6AC928u;
    constexpr uint32_t kAdd = 0x1F7608u, kSub = 0x1F7660u, kMul = 0x1F76C8u, kCompare = 0x1F7BF0u,
                       kFromInt = 0x1F7C40u, kToInt = 0x1F7CF8u, kScalbn = 0x272AF0u, kFloor = 0x2726B8u;
    constexpr uint64_t kZero = 0, kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull;
    constexpr uint64_t kEighth = 0x3FC0000000000000ull, kEight = 0x4020000000000000ull;
    constexpr uint64_t kTwo24 = 0x4170000000000000ull, kTwon24 = 0x3E70000000000000ull;
    const uint32_t x = arg(ctx, 0), y = arg(ctx, 1);
    const int32_t e0 = static_cast<int32_t>(arg(ctx, 2)), nx = static_cast<int32_t>(arg(ctx, 3));
    const int32_t prec = static_cast<int32_t>(reg(ctx, 8));
    const uint32_t ipio2 = reg(ctx, 9);

    // the soft-float calls (doubles in whole 64-bit registers)
    auto op = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto add = [&](uint64_t a, uint64_t b) { return op(kAdd, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return op(kSub, a, b); };
    auto mul = [&](uint64_t a, uint64_t b) { return op(kMul, a, b); };
    auto compare = [&](uint64_t a, uint64_t b) { return static_cast<int32_t>(op(kCompare, a, b)); };
    auto fromInt = [&](int32_t v) {
        call(rdram, ctx, runtime, kFromInt, {static_cast<uint32_t>(v)});
        return reg64(ctx, 2);
    };
    auto toInt = [&](uint64_t v) {
        setReg64(ctx, 4, v);
        return static_cast<int32_t>(call(rdram, ctx, runtime, kToInt, {}));
    };
    auto scalbn = [&](uint64_t v, int32_t n) {
        setReg64(ctx, 4, v);
        setReg(ctx, 5, static_cast<uint32_t>(n));
        call(rdram, ctx, runtime, kScalbn, {});
        return reg64(ctx, 2);
    };
    auto floorOf = [&](uint64_t v) {
        setReg64(ctx, 4, v);
        call(rdram, ctx, runtime, kFloor, {});
        return reg64(ctx, 2);
    };

    // the stack arrays
    const uint32_t iqBase = stackFrame.at(0), fBase = stackFrame.at(0x50), fqBase = stackFrame.at(0xF0),
                   qBase = stackFrame.at(0x190);
    auto word = [](uint32_t base, int32_t i) { return base + static_cast<uint32_t>(i) * 4u; };
    auto dbl = [](uint32_t base, int32_t i) { return base + static_cast<uint32_t>(i) * 8u; };
    auto iq = [&](int32_t i) { return static_cast<int32_t>(g.ld32(word(iqBase, i))); };
    auto setIq = [&](int32_t i, int32_t v) { g.st32(word(iqBase, i), static_cast<uint32_t>(v)); };
    auto q = [&](int32_t i) { return g.ld64(dbl(qBase, i)); };
    auto fq = [&](int32_t i) { return g.ld64(dbl(fqBase, i)); };
    const uint32_t nOut = stackFrame.at(0x258);

    const int32_t jx = nx - 1;
    // q[i] = sum over j of x[j] * f[jx + i - j]
    auto product = [&](int32_t i) {
        uint64_t fw = kZero;
        for (int32_t j = 0; j <= jx; ++j)
            fw = add(fw, mul(g.ld64(dbl(x, j)), g.ld64(dbl(fBase, jx + i - j))));
        g.st64(dbl(qBase, i), fw);
    };

    const int32_t jk = static_cast<int32_t>(g.ld32(kInitJk + static_cast<uint32_t>(prec) * 4u));
    int32_t jv = (e0 - 3) / 24;
    if (jv < 0)
        jv = 0;
    int32_t q0 = e0 - 24 * (jv + 1);

    // f[0 .. jx + jk] from ipio2[jv - jx ..], 0 before the table
    for (int32_t i = 0, j = jv - jx; i <= jx + jk; ++i, ++j)
        g.st64(dbl(fBase, i), j < 0 ? kZero : fromInt(static_cast<int32_t>(g.ld32(word(ipio2, j)))));
    if (jk >= 0)
        for (int32_t i = 0; i <= jk; ++i)
            product(i);

    int32_t jz = jk, n, ih;
    uint64_t z;
    for (;;) // recompute
    {
        z = q(jz);
        for (int32_t i = 0, j = jz; j > 0; ++i, --j)
        {
            const uint64_t fw = fromInt(toInt(mul(z, kTwon24)));
            setIq(i, toInt(sub(z, mul(fw, kTwo24))));
            z = add(q(j - 1), fw);
        }
        z = scalbn(z, q0);
        z = sub(z, mul(floorOf(mul(z, kEighth)), kEight));
        n = toInt(z);
        z = sub(z, fromInt(n));
        if (q0 > 0)
        {
            const uint32_t shift = static_cast<uint32_t>(24 - q0) & 31u;
            int32_t top = iq(jz - 1);
            const int32_t i = top >> shift;
            n += i;
            top -= static_cast<int32_t>(static_cast<uint32_t>(i) << shift);
            setIq(jz - 1, top);
            ih = top >> (static_cast<uint32_t>(23 - q0) & 31u);
        }
        else if (q0 == 0)
            ih = iq(jz - 1) >> 23;
        else
            ih = compare(z, kHalf) < 0 ? 0 : 2;

        if (ih > 0) // q > 0.5
        {
            n += 1;
            bool carry = false;
            for (int32_t i = 0; i < jz; ++i)
            {
                const int32_t j = iq(i);
                if (!carry)
                {
                    if (j != 0)
                    {
                        carry = true;
                        setIq(i, 0x1000000 - j);
                    }
                }
                else
                    setIq(i, 0xFFFFFF - j);
            }
            if (q0 == 1)
                setIq(jz - 1, iq(jz - 1) & 0x7FFFFF);
            else if (q0 == 2)
                setIq(jz - 1, iq(jz - 1) & 0x3FFFFF);
            if (ih == 2)
            {
                z = sub(kOne, z);
                if (carry)
                    z = sub(z, scalbn(kOne, q0));
            }
        }

        if (compare(z, kZero) != 0)
            break;
        int32_t j = 0;
        for (int32_t i = jz - 1; i >= jk; --i)
            j |= iq(i);
        if (j != 0)
            break;
        // need more terms
        int32_t k = 1;
        while (iq(jk - k) == 0)
            ++k;
        for (int32_t i = jz + 1; i <= jz + k; ++i)
        {
            g.st64(dbl(fBase, jx + i), fromInt(static_cast<int32_t>(g.ld32(word(ipio2, jv + i)))));
            product(i);
        }
        jz += k;
    }

    // chop off zero terms
    if (compare(z, kZero) == 0)
    {
        jz -= 1;
        q0 -= 24;
        while (iq(jz) == 0)
        {
            jz -= 1;
            q0 -= 24;
        }
        g.st32(nOut, static_cast<uint32_t>(n) & 7u);
    }
    else
    {
        z = scalbn(z, -q0);
        g.st32(nOut, static_cast<uint32_t>(n) & 7u);
        if (compare(z, kTwo24) >= 0)
        {
            q0 += 24;
            const uint64_t fw = fromInt(toInt(mul(z, kTwon24)));
            setIq(jz, toInt(sub(z, mul(fw, kTwo24))));
            jz += 1;
            setIq(jz, toInt(fw));
        }
        else
            setIq(jz, toInt(z));
    }

    // q[jz .. 0] = iq * 2^q0, 2^(q0 - 24), ...
    uint64_t fw = scalbn(kOne, q0);
    for (int32_t i = jz; i >= 0; --i)
    {
        g.st64(dbl(qBase, i), mul(fw, fromInt(iq(i))));
        fw = mul(fw, kTwon24);
    }
    // fq[jz - i] = sum over k of PIo2[k] * q[i + k]
    for (int32_t i = jz; i >= 0; --i)
    {
        fw = kZero;
        if (jk >= 0)
            for (int32_t k = 0;;)
            {
                fw = add(fw, mul(g.ld64(kPIo2 + static_cast<uint32_t>(k) * 8u), q(i + k)));
                ++k;
                if (jk < k || jz - i < k)
                    break;
            }
        g.st64(dbl(fqBase, jz - i), fw);
    }

    // fold fq into y
    if (prec == 0)
    {
        fw = kZero;
        for (int32_t i = jz; i >= 0; --i)
            fw = add(fw, fq(i));
        g.st64(y, fw);
        if (ih != 0)
            g.st64(y, sub(kZero, fw));
    }
    else if (prec == 1 || prec == 2)
    {
        fw = kZero;
        const uint64_t first = fq(0);
        for (int32_t i = jz; i >= 0; --i)
            fw = add(fw, fq(i));
        g.st64(y, fw);
        if (ih != 0)
            g.st64(y, sub(kZero, fw));
        fw = sub(first, fw);
        for (int32_t i = 1; i <= jz; ++i)
            fw = add(fw, fq(i));
        g.st64(y + 8u, fw);
        if (ih != 0)
            g.st64(y + 8u, sub(kZero, fw));
    }
    else if (prec == 3)
    {
        auto fold = [&](int32_t i) {
            const uint64_t high = fq(i), low = fq(i - 1);
            const uint64_t sum = add(low, high);
            g.st64(dbl(fqBase, i), add(high, sub(low, sum)));
            g.st64(dbl(fqBase, i - 1), sum);
        };
        for (int32_t i = jz; i > 0; --i)
            fold(i);
        for (int32_t i = jz; i > 1; --i)
            fold(i);
        fw = kZero;
        const uint64_t first = fq(0), second = fq(1);
        for (int32_t i = jz; i >= 2; --i)
            fw = add(fw, fq(i));
        if (ih == 0)
        {
            g.st64(y + 0x10u, fw);
            g.st64(y, first);
            g.st64(y + 8u, second);
        }
        else
        {
            g.st64(y, sub(kZero, first));
            g.st64(y + 8u, sub(kZero, second));
            g.st64(y + 0x10u, sub(kZero, fw));
        }
    }
    return ret(ctx, g.ld32(nOut));
}
