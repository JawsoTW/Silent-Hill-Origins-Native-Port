// 0x2A0800 StrToDouble_2A0800(s00, se): newlib's _strtod_r (David Gay's netlib strtod, an older version) with
// soft doubles: SoftIntToDouble 0x1F7C40, SoftDoubleToInt 0x1F7CF8, add 0x1F7608, sub 0x1F7660, mul 0x1F76C8, div
// 0x1F7970, compare 0x1F7BF0; the big numbers live in six 0x40-byte stack headers (InitHeader 0x29F8D8) instead of
// Balloc. Skips white space (9-13, 32), takes a sign, the digits (the first 9 in y, the next 7 in z), a fraction
// and an exponent (9 or more exponent digits: 9999999). Few digits and a small exponent: one multiply or divide by
// tens (0x6ADF90). Else a first guess scaled by tens, bigtens (0x6AE048) / tinytens (0x6AE070), then Gay's
// correction loop with the bigints (BigintFromDecimal 0x29FB18, DoubleToBigint 0x2A05C0, pow5 0x2A0008, shifts
// 0x2A0080, SubtractBigints 0x2A0268, BigintCompare 0x2A0200, ratio 0x2A0730, Ulp 0x2A03F8). Out of range: errno
// (getreent 0x312268) = 34 (ERANGE), inf or 0. *se = the end (s00 when nothing was read). Returns the double in v0
// (negated by sub(0, x) for a minus sign).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2A0800, StrToDouble_2A0800, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s00 = arg(ctx, 0), se = arg(ctx, 1);
    const Frame frame(ctx, 0x290);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // soft doubles: the bits in a 64-bit register; hi / lo words as netlib's word0 / word1
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto add = [&](uint64_t a, uint64_t b) { return dcall(0x1F7608u, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return dcall(0x1F7660u, a, b); };
    auto mul = [&](uint64_t a, uint64_t b) { return dcall(0x1F76C8u, a, b); };
    auto div = [&](uint64_t a, uint64_t b) { return dcall(0x1F7970u, a, b); };
    auto cmp = [&](uint64_t a, uint64_t b) { return static_cast<int64_t>(dcall(0x1F7BF0u, a, b)); };
    auto fromInt = [&](uint32_t i) {
        setReg(ctx, 4, i);
        call(rdram, ctx, runtime, 0x1F7C40u, {});
        return reg64(ctx, 2);
    };
    // (double)(int)x: the int comes back in v0 and goes on whole as the next call's a0
    auto truncated = [&](uint64_t x) {
        setReg64(ctx, 4, x);
        call(rdram, ctx, runtime, 0x1F7CF8u, {});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7C40u, {});
        return reg64(ctx, 2);
    };
    auto ulp = [&](uint64_t x) {
        setReg64(ctx, 4, x);
        call(rdram, ctx, runtime, 0x2A03F8u, {});
        return reg64(ctx, 2);
    };
    auto hi = [](uint64_t x) { return static_cast<uint32_t>(x >> 32); };
    auto lo = [](uint64_t x) { return static_cast<uint32_t>(x); };
    auto withHi = [](uint64_t x, uint32_t h) { return (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(h) << 32); };
    auto lowSigned = [](uint64_t x) { return static_cast<int64_t>(static_cast<int32_t>(x)); };
    const uint64_t two32 = 0x41F0000000000000ull, one = 0x3FF0000000000000ull, half = 0x3FE0000000000000ull;
    const uint64_t two = 0x4000000000000000ull, minusOne = 0xBFF0000000000000ull;
    const uint32_t tens = 0x6ADF90u, bigtens = 0x6AE048u, tinytens = 0x6AE070u;
    auto s8 = [&](uint32_t p) { return static_cast<int32_t>(static_cast<int8_t>(g.ld8(p))); };
    // the stack: bigint headers at +0, +0x80, +0xC0, +0x100, +0x40, +0x140 (bb, bd, bd0, bs, bb1, delta at +0x19C ..
    // +0x1B0), bbe / bbbits at +0x180 / +0x184, se +0x188, e +0x18C, sign +0x190, the digits' start +0x194, y +0x198
    const uint32_t BB = at(0x19C), BD = at(0x1A0), BD0 = at(0x1A4), BS = at(0x1A8), BB1 = at(0x1AC), DELTA = at(0x1B0);
    const uint32_t E = at(0x18C), Y = at(0x198), SIGN = at(0x190);
    g.st32(at(0x188), se);
    g.st32(SIGN, 0);
    const uint32_t headers[6] = {at(0x00), at(0x80), at(0xC0), at(0x100), at(0x40), at(0x140)};
    for (int k = 0; k < 6; ++k)
        g.st32(BB + 4 * k, call(rdram, ctx, runtime, 0x29F8D8u, {headers[k]}));

    uint32_t s = s00, start = s00;
    uint64_t rv = 0;
    uint32_t nz = 0, nz0 = 0, nf = 0, nd = 0, nd0 = 0, z = 0;
    bool dsign = false;
    uint64_t aadj = 0, aadj1 = 0;
    int32_t c;
    for (;;)
    {
        c = s8(s);
        if (c == '-' || c == '+')
        {
            if (c == '-')
                g.st32(SIGN, 1);
            c = s8(++s);
            if (c == 0)
                goto ret0;
            break;
        }
        if (c == 0)
            goto ret0;
        if ((c >= 9 && c <= 13) || c == ' ')
        {
            ++s;
            continue;
        }
        break;
    }
    if (c == '0')
    {
        nz0 = 1;
        while ((c = s8(++s)) == '0')
        {
        }
        if (c == 0)
            goto ret;
    }
    g.st32(at(0x194), s);
    g.st32(Y, 0);
    for (nd = 0; c >= '0' && c <= '9'; c = s8(++s), ++nd)
    {
        if (static_cast<int32_t>(nd) < 9)
            g.st32(Y, g.ld32(Y) * 10 + c - '0');
        else if (static_cast<int32_t>(nd) < 16)
            z = z * 10 + c - '0';
    }
    nd0 = nd;
    if (c == '.')
    {
        c = s8(++s);
        if (nd == 0)
        {
            for (; c == '0'; c = s8(++s))
                ++nz;
            if (c > '0' && c <= '9')
            {
                nf = nz;
                g.st32(at(0x194), s);
                nz = 0;
                goto have_dig;
            }
            goto dig_done;
        }
        if (static_cast<uint32_t>(c - '0') >= 10)
            goto dig_done;
        for (;;)
        {
        have_dig:
            ++nz;
            if (c - '0' != 0)
            {
                const uint32_t digit = static_cast<uint32_t>(c - '0');
                nf += nz;
                uint32_t i = 1; // a2 in the game, which the first SoftIntToDouble compares
                for (; static_cast<int32_t>(i) < static_cast<int32_t>(nz);)
                {
                    if (static_cast<int32_t>(nd++) < 9)
                        g.st32(Y, g.ld32(Y) * 10);
                    else if (static_cast<int32_t>(nd) < 17)
                        z *= 10;
                    ++i;
                }
                setReg(ctx, 6, i);
                if (static_cast<int32_t>(nd++) < 9)
                    g.st32(Y, g.ld32(Y) * 10 + digit);
                else if (static_cast<int32_t>(nd) < 17)
                    z = z * 10 + digit;
                nz = 0;
            }
            c = s8(++s);
            if (static_cast<uint32_t>(c - '0') >= 10)
                break;
        }
    }
    dig_done:
    g.st32(E, 0);
    if (c == 'e' || c == 'E')
    {
        if (nd == 0 && nz == 0 && nz0 == 0)
        {
            s = s00;
            goto ret;
        }
        start = s; // s00 = s: where to back up to without exponent digits
        bool esign = false;
        c = s8(++s);
        if (c == '+' || c == '-')
        {
            esign = c == '-';
            c = s8(++s);
        }
        if (static_cast<uint32_t>(c - '0') < 10)
        {
            while (c == '0')
                c = s8(++s);
            if (c > '0' && c <= '9')
            {
                const uint32_t first = s;
                setReg(ctx, 6, first);
                g.st32(E, static_cast<uint32_t>(c - '0'));
                c = s8(++s);
                while (c >= '0' && c <= '9')
                {
                    g.st32(E, g.ld32(E) * 10 + c - '0');
                    c = s8(++s);
                }
                uint32_t L = g.ld32(E);
                if (!(static_cast<int32_t>(s - first) < 9))
                    L = 9999999;
                g.st32(E, esign ? 0u - L : L);
            }
            else
                g.st32(E, 0);
        }
        else
            s = start;
    }
    if (nd == 0)
    {
        if (nz == 0 && nz0 == 0)
            s = start;
        goto ret;
    }
    {
        const uint32_t k = static_cast<int32_t>(nd) < 17 ? nd : 16;
        g.st32(E, g.ld32(E) - nf);
        if (nd0 == 0)
            nd0 = nd;
        const uint32_t y = g.ld32(Y);
        rv = fromInt(y);
        if (static_cast<int32_t>(y) < 0)
            rv = add(rv, two32);
        if (static_cast<int32_t>(k) > 9)
        {
            const uint64_t scaled = mul(g.ld64(tens + 8 * (k - 9)), rv);
            uint64_t t = fromInt(z);
            if (static_cast<int32_t>(z) < 0)
                t = add(t, two32);
            rv = add(scaled, t);
        }
        int32_t e = static_cast<int32_t>(g.ld32(E));
        if (static_cast<int32_t>(nd) < 16)
        {
            if (e == 0)
                goto ret;
            if (e > 0)
            {
                if (e < 23)
                {
                    rv = mul(rv, g.ld64(tens + 8 * e));
                    goto ret;
                }
                const int32_t i = 15 - static_cast<int32_t>(nd);
                if (!(i + 22 < e))
                {
                    g.st32(E, static_cast<uint32_t>(e - i));
                    rv = mul(rv, g.ld64(tens + 8 * i));
                    rv = mul(rv, g.ld64(tens + 8 * static_cast<int32_t>(g.ld32(E))));
                    goto ret;
                }
            }
            else if (e >= -22)
            {
                rv = div(rv, g.ld64(tens - 8 * e));
                goto ret;
            }
        }
        int32_t e1 = e + static_cast<int32_t>(nd - k);
        if (e1 > 0)
        {
            if ((e1 & 15) != 0)
                rv = mul(rv, g.ld64(tens + 8 * (e1 & 15)));
            e1 &= ~15;
            if (e1 != 0)
            {
                if (!(e1 < 309))
                    goto ovfl;
                e1 >>= 4;
                int32_t j = 0;
                for (; e1 > 1; ++j, e1 >>= 1)
                    if (e1 & 1)
                        rv = mul(rv, g.ld64(bigtens + 8 * j));
                rv = withHi(rv, hi(rv) - 0x3500000u);
                rv = mul(rv, g.ld64(bigtens + 8 * j));
                const uint32_t zx = hi(rv) & 0x7FF00000u;
                if (zx > 0x7CA00000u)
                    goto ovfl;
                if (zx > 0x7C900000u)
                    rv = 0x7FEFFFFFFFFFFFFFull;
                else
                    rv = withHi(rv, hi(rv) + 0x3500000u);
            }
        }
        else if (e1 < 0)
        {
            e1 = -e1;
            if ((e1 & 15) != 0)
                rv = div(rv, g.ld64(tens + 8 * (e1 & 15)));
            e1 &= ~15;
            if (e1 != 0)
            {
                e1 >>= 4;
                int32_t j = 0;
                for (; e1 > 1; ++j, e1 >>= 1)
                    if (e1 & 1)
                        rv = mul(rv, g.ld64(tinytens + 8 * j));
                const uint64_t rv0 = rv, tiny = g.ld64(tinytens + 8 * j);
                rv = mul(rv0, tiny);
                if (cmp(rv, 0) == 0)
                {
                    if (cmp(mul(add(rv0, rv0), tiny), 0) == 0)
                        goto undfl;
                    rv = 1; // Tiny0 / Tiny1: the smallest denormal
                }
            }
        }

        // the correction loop: bd0 = the digits as a bigint
        g.st32(BD0, call(rdram, ctx, runtime, 0x29FB18u, {g.ld32(BD0), g.ld32(at(0x194)), nd0, nd, g.ld32(Y)}));
        g.st32(BD, call(rdram, ctx, runtime, 0x29F9D0u, {g.ld32(BD), g.ld32(g.ld32(BD0) + 4)}));
        g.st32(at(0x1E8), at(0x180));
        g.st32(at(0x1EC), at(0x184));
        for (;;)
        {
            call(rdram, ctx, runtime, 0x29F988u, {g.ld32(BD), g.ld32(BD0)});
            // bb = DoubleToBigint(bb, rv (a1, whole), &bbe, &bbbits)
            setReg64(ctx, 5, rv);
            setReg(ctx, 6, g.ld32(at(0x1E8)));
            setReg(ctx, 7, g.ld32(at(0x1EC)));
            g.st32(BB, call(rdram, ctx, runtime, 0x2A05C0u, {g.ld32(BB)}));
            g.st32(BS, call(rdram, ctx, runtime, 0x29FD98u, {g.ld32(BS), 1}));
            // (32-bit sums that wrap, as the game's addu / subu do: bbe / bbbits can be anything a fake left)
            auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
            const uint32_t eu = g.ld32(E);
            uint32_t bb2, bb5, bd2, bd5;
            if (!lt(eu, 0))
            {
                bb2 = bb5 = 0;
                bd2 = bd5 = eu;
            }
            else
            {
                bb2 = bb5 = 0u - eu;
                bd2 = bd5 = 0;
            }
            const uint32_t bbe = g.ld32(at(0x180));
            if (!lt(bbe, 0))
                bb2 += bbe;
            else
                bd2 -= bbe;
            uint32_t bs2 = bb2;
            const uint32_t bbbits = g.ld32(at(0x184));
            uint32_t j;
            if (lt(bbe + bbbits - 1, 0u - 1022))
                j = bbe + 1075;
            else
                j = 54 - bbbits;
            bb2 += j;
            bd2 += j;
            uint32_t i = lt(bb2, bd2) ? bb2 : bd2;
            if (lt(bs2, i))
                i = bs2;
            if (lt(0, i))
            {
                bb2 -= i;
                bd2 -= i;
                bs2 -= i;
            }
            if (lt(0, bb5))
            {
                g.st32(BS, call(rdram, ctx, runtime, 0x2A0008u, {g.ld32(BS), bb5}));
                const uint32_t bb1 = call(rdram, ctx, runtime, 0x29FDD0u, {g.ld32(BB1), g.ld32(BS), g.ld32(BB)});
                g.st32(BB1, g.ld32(BB)); // the old bb is the spare now
                g.st32(BB, bb1);
            }
            if (lt(0, bb2))
                g.st32(BB, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(BB), bb2}));
            if (lt(0, bd5))
                g.st32(BD, call(rdram, ctx, runtime, 0x2A0008u, {g.ld32(BD), bd5}));
            if (lt(0, bd2))
                g.st32(BD, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(BD), bd2}));
            if (lt(0, bs2))
                g.st32(BS, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(BS), bs2}));
            const uint32_t delta = call(rdram, ctx, runtime, 0x2A0268u, {g.ld32(DELTA), g.ld32(BB), g.ld32(BD)});
            g.st32(DELTA, delta);
            dsign = static_cast<int16_t>(g.ld16(delta + 0xE)) != 0;
            g.st16(delta + 0xE, 0);
            call(rdram, ctx, runtime, 0x2A0200u, {delta, g.ld32(BS)});
            const int64_t order = static_cast<int64_t>(reg64(ctx, 2));
            if (order < 0)
            {
                // less than half an ulp off: done, unless the mantissa is a power of two
                if (dsign || lowSigned(rv) != 0 || (hi(rv) & 0xFFFFFu) != 0)
                    break;
                g.st32(DELTA, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(DELTA), 1}));
                if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x2A0200u, {g.ld32(DELTA), g.ld32(BS)})) > 0)
                    goto drop_down;
                break;
            }
            if (order == 0)
            {
                // exactly half-way between
                if (dsign)
                {
                    if ((hi(rv) & 0xFFFFFu) == 0xFFFFFu && lowSigned(rv) == -1)
                    {
                        rv = static_cast<uint64_t>((hi(rv) & 0x7FF00000u) + 0x100000u) << 32;
                        break;
                    }
                }
                else if ((hi(rv) & 0xFFFFFu) == 0 && lowSigned(rv) == 0)
                {
                drop_down:
                    // the boundary: one exponent down, all mantissa bits set (the game's union at +0x1D8 keeps its
                    // low word)
                    const uint32_t h = ((hi(rv) & 0x7FF00000u) + 0xFFF00000u) | 0xFFFFFu;
                    g.st64(at(0x1D8), g.ld64(at(0x1D8)) & 0xFFFFFFFFull);
                    rv = (static_cast<uint64_t>(h) << 32) | 0xFFFFFFFFull;
                    break;
                }
                if ((lowSigned(rv) & 1) == 0)
                    break;
                if (dsign)
                    rv = add(rv, ulp(rv));
                else
                {
                    rv = sub(rv, ulp(rv));
                    if (cmp(rv, 0) == 0)
                        goto undfl;
                }
                break;
            }
            call(rdram, ctx, runtime, 0x2A0730u, {g.ld32(DELTA), g.ld32(BS)});
            aadj = reg64(ctx, 2);
            if (cmp(aadj, two) <= 0)
            {
                if (dsign)
                    aadj = aadj1 = one;
                else if (lowSigned(rv) != 0 || (hi(rv) & 0xFFFFFu) != 0)
                {
                    if (lowSigned(rv) == 1 && static_cast<int32_t>(hi(rv)) == 0)
                        goto undfl;
                    aadj = one;
                    aadj1 = minusOne;
                }
                else
                {
                    // a power of two to round down: the next one is half as far
                    if (cmp(aadj, one) < 0)
                        aadj = half;
                    else
                        aadj = mul(aadj, half);
                    aadj1 = sub(0, aadj);
                }
            }
            else
            {
                aadj = mul(aadj, half);
                aadj1 = dsign ? aadj : sub(0, aadj);
            }
            const uint32_t yExp = hi(rv) & 0x7FF00000u;
            g.st32(Y, yExp);
            const uint64_t rv0 = rv;
            if (yExp == 0x7FE00000u)
            {
                // near overflow: correct at a lower exponent
                rv = withHi(rv, hi(rv) - 0x3500000u);
                rv = add(rv, mul(aadj1, ulp(rv)));
                if ((hi(rv) & 0x7FF00000u) > 0x7C9FFFFFu)
                {
                    if (static_cast<int32_t>(hi(rv0)) == 0x7FEFFFFF && lowSigned(rv0) == -1)
                        goto ovfl;
                    // the largest double (built in the game's union at +0x1E0)
                    g.st64(at(0x1E0), 0x7FEFFFFFFFFFFFFFull);
                    rv = 0x7FEFFFFFFFFFFFFFull;
                    continue;
                }
                rv = withHi(rv, hi(rv) + 0x3500000u);
            }
            else
            {
                if (!(0x3400000u < yExp))
                {
                    if (cmp(aadj, one) >= 0)
                    {
                        aadj1 = truncated(add(aadj, half));
                        if (!dsign)
                            aadj1 = sub(0, aadj1);
                    }
                }
                else
                    setReg(ctx, 5, yExp); // a1 at Ulp (its mask has it)
                rv = add(rv, mul(aadj1, ulp(rv)));
            }
            if (g.ld32(Y) == (hi(rv) & 0x7FF00000u))
            {
                // can we stop now? (the tolerances are conservative)
                aadj = sub(aadj, truncated(aadj));
                if (dsign || lowSigned(rv) != 0 || (hi(rv) & 0xFFFFFu) != 0)
                {
                    if (cmp(aadj, g.ld64(0x6AE158u)) < 0 || cmp(aadj, g.ld64(0x6AE160u)) > 0)
                        break;
                }
                else if (cmp(aadj, g.ld64(0x6AE168u)) < 0)
                    break;
            }
        }
        for (const uint32_t place : {BB, BD, BS, BD0, DELTA, BB1})
            call(rdram, ctx, runtime, 0x29F960u, {g.ld32(place)});
        goto ret;
    ovfl:
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), 34);
        rv = g.ld64(0x6ACB50u); // inf
        goto ret;
    undfl:
        rv = 0;
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), 34);
        goto ret;
    }
    ret0:
    s = s00;
    g.st32(SIGN, 0);
    ret:
    if (g.ld32(at(0x188)) != 0)
        g.st32(g.ld32(at(0x188)), s);
    if (g.ld32(SIGN) != 0)
    {
        dcall(0x1F7660u, 0, rv);
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 2, rv);
    retVoid(ctx);
}
