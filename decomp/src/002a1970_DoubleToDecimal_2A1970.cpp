// 0x2A1970 DoubleToDecimal_2A1970(d, mode, ndigits, decpt, sign, rve): newlib's _dtoa_r (David Gay's netlib
// dtoa, an older version) with soft doubles (as in StrToDouble_2A0800) and the result buffer in globals (0x682C90,
// its size class at 0x707BF4, which starts at 3 here; Balloc 0x29F900) instead of the reent. The sign goes to
// *sign and is dropped; Infinity / NaN (*decpt 9999) and 0 (*decpt 1) answer constant strings (0x6AE170 / 0x6AE180
// / 0x6AE188). Else k ~ log10(d) from d2b (0x2A05C0); modes 0-9 (6-9: no quick try) set the digit count; a quick
// try with doubles (up to 14 digits), the small-integer case (k <= 14), else the bigint digit loop (QuotientDigit
// 0x2A1758, MultAdd 0x29FA48, Steele & White's shortest digits when "left-right"), rounding the last digit. *decpt
// = k + 1; *rve = the end; returns the digits (the result buffer).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2A1970, DoubleToDecimal_2A1970, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t d0 = reg64(ctx, 4);
    const uint32_t decpt = arg(ctx, 3), sign = arg(ctx, 4), rve = arg(ctx, 5);
    const Frame frame(ctx, 0x250);
    auto at = [&](uint32_t o) { return frame.at(o); };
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
    auto fromInt = [&](uint64_t i) {
        setReg64(ctx, 4, i);
        call(rdram, ctx, runtime, 0x1F7C40u, {});
        return reg64(ctx, 2);
    };
    auto toInt = [&](uint64_t x) {
        setReg64(ctx, 4, x);
        call(rdram, ctx, runtime, 0x1F7CF8u, {});
        return reg64(ctx, 2);
    };
    auto hi = [](uint64_t x) { return static_cast<uint32_t>(x >> 32); };
    auto lo = [](uint64_t x) { return static_cast<uint32_t>(x); };
    auto withHi = [](uint64_t x, uint32_t h) { return (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(h) << 32); };
    auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    auto s8 = [&](uint32_t p) { return static_cast<int32_t>(static_cast<int8_t>(g.ld8(p))); };
    const uint64_t one = 0x3FF0000000000000ull, half = 0x3FE0000000000000ull, ten = 0x4024000000000000ull;
    const uint32_t tens = 0x6ADF90u, bigtens = 0x6AE048u;
    const uint32_t RESULT = 0x682C90u, RESULT_K = 0x707BF4u;
    // the stack: be / bbits +0x140 / +0x144, mode +0x148, ndigits +0x14C, decpt +0x150, rve +0x154, b2 +0x158, b5
    // +0x15C, ilim +0x160, ilim0 +0x164, ilim1 +0x168, k0 +0x16C, k_check +0x170, leftright +0x174, s5 +0x178,
    // spec_case +0x17C, try_quick +0x180, denorm +0x184, the spare bigint +0x188, S +0x18C, mhi +0x190, mlo +0x194,
    // d2 +0x198, s0 (the digits) +0x1A0, mode < 2 +0x1A4
    const uint32_t MODE = at(0x148), NDIGITS = at(0x14C), B2 = at(0x158), B5 = at(0x15C), ILIM = at(0x160);
    const uint32_t ILIM0 = at(0x164), ILIM1 = at(0x168), K0 = at(0x16C), KCHECK = at(0x170), LEFTRIGHT = at(0x174);
    const uint32_t S5 = at(0x178), SPEC = at(0x17C), QUICK = at(0x180), DENORM = at(0x184), SPARE = at(0x188);
    const uint32_t SS = at(0x18C), MHI = at(0x190), MLO = at(0x194), D2 = at(0x198), S0 = at(0x1A0), MODE2 = at(0x1A4);
    g.st32(MODE, arg(ctx, 1));
    g.st32(NDIGITS, arg(ctx, 2));
    g.st32(at(0x150), decpt);
    g.st32(at(0x154), rve);
    g.st32(SPARE, call(rdram, ctx, runtime, 0x29F8D8u, {at(0x00)}));
    uint32_t b = call(rdram, ctx, runtime, 0x29F8D8u, {at(0x40)}); // s7 in the game
    g.st32(MHI, 0);
    g.st32(SS, call(rdram, ctx, runtime, 0x29F8D8u, {at(0x100)}));
    g.st32(MLO, 0);
    uint64_t d = d0, ds = 0, eps = 0;
    uint32_t s = 0, k = 0, i = 0, j = 0, ieps = 0, L = 0, s2 = 0, m2 = 0, m5 = 0, dig = 0;
    int64_t jj = 0, j1 = 0;
    if (const uint32_t result = g.ld32(RESULT); result != 0)
    {
        g.st16(result + 0xC, 0);
        const uint32_t rk = g.ld32(RESULT_K);
        g.st32(result + 4, rk);
        g.st32(result + 8, 1u << (rk & 31));
    }
    if (static_cast<int32_t>(hi(d)) < 0)
    {
        g.st32(sign, 1);
        d = withHi(d, hi(d) & 0x7FFFFFFFu);
    }
    else
        g.st32(sign, 0);
    if ((hi(d) & 0x7FF00000u) == 0x7FF00000u)
    {
        // Infinity or NaN
        g.st32(decpt, 9999);
        const bool inf = lo(d) == 0 && (hi(d) & 0xFFFFFu) == 0;
        const uint32_t str = inf ? 0x6AE170u : 0x6AE180u;
        if (rve != 0)
            g.st32(rve, str + (inf ? 8 : 3));
        ret(ctx, str);
        return;
    }
    if (cmp(d, 0) == 0)
    {
        g.st32(decpt, 1);
        if (rve != 0)
            g.st32(rve, 0x6AE188u + 1);
        ret(ctx, 0x6AE188u);
        return;
    }
    setReg(ctx, 6, at(0x140));
    setReg(ctx, 7, at(0x144));
    setReg64(ctx, 5, d);
    b = call(rdram, ctx, runtime, 0x2A05C0u, {b});
    {
        uint32_t bbits;
        i = static_cast<uint32_t>(d >> 52) & 0x7FF;
        if (i != 0)
        {
            g.st64(D2, (d & 0xFFFFFFFFull) | (static_cast<uint64_t>((hi(d) & 0xFFFFFu) | 0x3FF00000u) << 32));
            i -= 1023;
            g.st32(DENORM, 0);
            bbits = g.ld32(at(0x144));
        }
        else
        {
            // a denormal: the top bits as an integer
            bbits = g.ld32(at(0x144));
            const uint32_t sum = bbits + g.ld32(at(0x140));
            i = sum + 1074;
            uint64_t x;
            if (!lt(i, 33))
                x = sx(hi(d) << ((0u - i) & 31)) | sx(lo(d) >> ((sum + 1042) & 31));
            else
                x = sx(lo(d) << ((0u - i) & 31));
            uint64_t d2 = fromInt(x);
            g.st64(D2, d2);
            if (static_cast<int64_t>(x) < 0)
            {
                d2 = add(d2, 0x41F0000000000000ull);
                g.st64(D2, d2);
            }
            i -= 1075;
            g.st32(DENORM, 1);
            d2 = g.ld64(D2);
            g.st64(D2, withHi(d2, hi(d2) + 0xFE100000u));
        }
        // k ~ log10(d): (d2 - 1.5) * log10(e) / 2 ... + i * log10(2)
        const uint64_t t = add(mul(sub(g.ld64(D2), 0x3FF8000000000000ull), g.ld64(0x6AE190u)), g.ld64(0x6AE198u));
        ds = add(t, mul(fromInt(sx(i)), g.ld64(0x6AE1A0u)));
        uint64_t kv = toInt(ds);
        if (cmp(ds, 0) < 0)
        {
            const int64_t c = cmp(ds, fromInt(kv));
            if (c != 0)
                kv = sx(lo(kv) - 1);
        }
        k = lo(kv);
        g.st32(KCHECK, 1);
        if (k < 23)
        {
            g.st32(KCHECK, 0);
            if (cmp(d, g.ld64(tens + 8 * k)) < 0)
                --k;
        }
        j = bbits - i - 1;
        if (!lt(j, 0))
        {
            g.st32(B2, 0);
            s2 = j;
        }
        else
        {
            g.st32(B2, 0u - j);
            s2 = 0;
        }
        if (!lt(k, 0))
        {
            g.st32(B5, 0);
            s2 += k;
            g.st32(S5, k);
        }
        else
        {
            g.st32(B5, 0u - k);
            g.st32(B2, g.ld32(B2) - k);
            g.st32(S5, 0);
        }
    }
    // the mode: 6-9 like 2-5 without the quick try, others 0
    g.st32(QUICK, 1);
    if (g.ld32(MODE) > 9)
        g.st32(MODE, 0);
    if (!lt(g.ld32(MODE), 6))
    {
        g.st32(QUICK, 0);
        g.st32(MODE, g.ld32(MODE) - 4);
    }
    g.st32(LEFTRIGHT, 1);
    switch (g.ld32(MODE))
    {
    case 0:
    case 1:
        g.st32(ILIM1, 0xFFFFFFFFu);
        i = 18;
        g.st32(ILIM, 0xFFFFFFFFu);
        g.st32(NDIGITS, 0);
        break;
    case 2:
        g.st32(LEFTRIGHT, 0);
        [[fallthrough]];
    case 4:
        i = lt(0, g.ld32(NDIGITS)) ? g.ld32(NDIGITS) : 1;
        g.st32(NDIGITS, i);
        g.st32(ILIM1, i);
        g.st32(ILIM, i);
        break;
    case 3:
        g.st32(LEFTRIGHT, 0);
        [[fallthrough]];
    case 5:
        i = g.ld32(NDIGITS) + k + 1;
        g.st32(ILIM1, i - 1);
        g.st32(ILIM, i);
        if (!lt(0, i))
            i = 1;
        break;
    default: // modes 6-9 came down to 2-5; a negative one keeps i as it was
        break;
    }
    // the result buffer: big enough for i digits (size class from 3)
    {
        g.st32(RESULT_K, 3);
        if (!(i < 0x34))
        {
            uint32_t size = 0x20;
            do
            {
                size <<= 1;
                g.st32(RESULT_K, g.ld32(RESULT_K) + 1);
            } while (!(i < size + 20));
        }
        const bool quickOk = g.ld32(ILIM) < 15;
        const uint32_t result = g.ld32(RESULT);
        if (result == 0 || lt(g.ld32(result + 4), g.ld32(RESULT_K)))
        {
            call(rdram, ctx, runtime, 0x29F960u, {result});
            g.st32(RESULT, call(rdram, ctx, runtime, 0x29F900u, {g.ld32(RESULT_K)}));
        }
        s = g.ld32(RESULT);
        g.st32(S0, s);
        if (!quickOk || g.ld32(QUICK) == 0)
            goto small_int;
    }
    // the quick try with doubles
    ieps = 2;
    g.st64(D2, d);
    g.st32(K0, k);
    g.st32(ILIM0, g.ld32(ILIM));
    if (lt(0, k))
    {
        ds = g.ld64(tens + 8 * (k & 15));
        j = static_cast<uint32_t>(static_cast<int32_t>(k) >> 4);
        if (j & 16)
        {
            // prevent overflows
            j &= 15;
            ieps = 3;
            d = div(d, g.ld64(bigtens + 0x20));
        }
        for (uint32_t t = bigtens; j != 0; j = static_cast<uint32_t>(static_cast<int32_t>(j) >> 1), t += 8)
            if (j & 1)
            {
                ++ieps;
                ds = mul(ds, g.ld64(t));
            }
        d = div(d, ds);
    }
    else if (const uint32_t j1u = 0u - k; j1u != 0)
    {
        d = mul(d, g.ld64(tens + 8 * (j1u & 15)));
        j = static_cast<uint32_t>(static_cast<int32_t>(j1u) >> 4);
        for (uint32_t t = bigtens; j != 0; j = static_cast<uint32_t>(static_cast<int32_t>(j) >> 1), t += 8)
            if (j & 1)
            {
                ++ieps;
                d = mul(d, g.ld64(t));
            }
    }
    if (g.ld32(KCHECK) != 0 && cmp(d, one) < 0 && lt(0, g.ld32(ILIM)))
    {
        if (!lt(0, g.ld32(ILIM1)))
            goto fast_failed;
        g.st32(ILIM, g.ld32(ILIM1));
        --k;
        d = mul(d, ten);
        ++ieps;
    }
    eps = add(mul(fromInt(sx(ieps)), d), 0x401C000000000000ull);
    eps = withHi(eps, hi(eps) - 0x3400000u);
    if (g.ld32(ILIM) == 0)
    {
        d = sub(d, 0x4014000000000000ull);
        if (cmp(d, eps) > 0)
            goto one_digit;
        if (cmp(d, sub(0, eps)) < 0)
            goto no_digits;
        goto fast_failed;
    }
    if (g.ld32(LEFTRIGHT) != 0)
    {
        // Steele & White: only the digits needed
        eps = sub(div(half, g.ld64(tens + 8 * (g.ld32(ILIM) - 1))), eps);
        for (i = 0;;)
        {
            L = lo(toInt(d));
            d = sub(d, fromInt(sx(L)));
            g.st8(s++, static_cast<uint8_t>('0' + L));
            if (cmp(d, eps) < 0)
            {
                ++k;
                goto ret1;
            }
            if (cmp(sub(one, d), eps) < 0)
                goto bump_up_k;
            if (!lt(++i, g.ld32(ILIM)))
                break;
            eps = mul(eps, ten);
            d = mul(d, ten);
        }
    }
    else
    {
        // ilim digits, then fix them up
        eps = mul(eps, g.ld64(tens + 8 * (g.ld32(ILIM) - 1)));
        for (i = 1;; ++i)
        {
            L = lo(toInt(d));
            d = sub(d, fromInt(sx(L)));
            g.st8(s++, static_cast<uint8_t>('0' + L));
            if (i == g.ld32(ILIM))
                break;
            d = mul(d, ten);
        }
        if (cmp(d, add(eps, half)) > 0)
        {
            ++k;
            goto bump_up;
        }
        ++k; // (the game counts it before the test that gives up)
        if (cmp(d, sub(half, eps)) < 0)
        {
            while (s8(--s) == '0')
            {
            }
            ++s;
            goto ret1;
        }
    }
    fast_failed:
    d = g.ld64(D2);
    k = g.ld32(K0);
    g.st32(ILIM, g.ld32(ILIM0));
    s = g.ld32(S0);

    small_int:
    // a "small" integer: one digit at a time with doubles
    if (!lt(g.ld32(at(0x140)), 0) && lt(k, 15))
    {
        ds = g.ld64(tens + 8 * k);
        if (lt(g.ld32(NDIGITS), 0) && !lt(0, g.ld32(ILIM)))
        {
            if (lt(g.ld32(ILIM), 0))
                goto no_digits;
            if (cmp(d, mul(ds, 0x4014000000000000ull)) <= 0)
                goto no_digits;
            goto one_digit;
        }
        ++k;
        for (i = 1;;)
        {
            L = lo(toInt(div(d, ds)));
            d = sub(d, mul(fromInt(sx(L)), ds));
            g.st8(s++, static_cast<uint8_t>('0' + L));
            if (i == g.ld32(ILIM))
                break;
            d = mul(d, ten);
            const bool zero = cmp(d, 0) == 0;
            ++i;
            if (zero)
                goto ret1;
        }
        d = add(d, d);
        if (cmp(d, ds) > 0)
            goto bump_up;
        if (cmp(d, ds) != 0 || (L & 1) == 0)
            goto ret1;
        goto bump_up;
    }
    {
        m2 = g.ld32(B2);
        m5 = g.ld32(B5);
        g.st32(MODE2, lt(g.ld32(MODE), 2) ? 1 : 0);
        if (g.ld32(LEFTRIGHT) != 0)
        {
            if (g.ld32(MODE2) != 0)
                i = g.ld32(DENORM) != 0 ? g.ld32(at(0x140)) + 1075 : 54 - g.ld32(at(0x144));
            else
            {
                j = g.ld32(ILIM) - 1;
                if (!lt(g.ld32(B5), j))
                    m5 = g.ld32(B5) - j;
                else
                {
                    m5 = 0;
                    const uint32_t more = j - g.ld32(B5);
                    g.st32(B5, g.ld32(B5) + more);
                    g.st32(S5, g.ld32(S5) + more);
                }
                i = g.ld32(ILIM);
                if (lt(i, 0))
                {
                    m2 = g.ld32(B2) - i;
                    i = 0;
                }
            }
            s2 += i;
            const uint32_t header = call(rdram, ctx, runtime, 0x29F8D8u, {at(0x80)});
            g.st32(B2, g.ld32(B2) + i);
            g.st32(MHI, call(rdram, ctx, runtime, 0x29FD98u, {header, 1}));
        }
        if (lt(0, m2) && lt(0, s2))
        {
            i = lt(m2, s2) ? m2 : s2;
            s2 -= i;
            m2 -= i;
            g.st32(B2, g.ld32(B2) - i);
        }
        if (lt(0, g.ld32(B5)))
        {
            if (g.ld32(LEFTRIGHT) != 0)
            {
                if (lt(0, m5))
                {
                    g.st32(MHI, call(rdram, ctx, runtime, 0x2A0008u, {g.ld32(MHI), m5}));
                    const uint32_t b1 = call(rdram, ctx, runtime, 0x29FDD0u, {g.ld32(SPARE), g.ld32(MHI), b});
                    g.st32(SPARE, b);
                    b = b1;
                }
                if (const uint32_t rest = g.ld32(B5) - m5; rest != 0)
                    b = call(rdram, ctx, runtime, 0x2A0008u, {b, rest});
            }
            else
                b = call(rdram, ctx, runtime, 0x2A0008u, {b, g.ld32(B5)});
        }
        g.st32(SS, call(rdram, ctx, runtime, 0x29FD98u, {g.ld32(SS), 1}));
        if (lt(0, g.ld32(S5)))
            g.st32(SS, call(rdram, ctx, runtime, 0x2A0008u, {g.ld32(SS), g.ld32(S5)}));
        // d a normalized power of two (modes 0 / 1 only; the game leaves spec_case as it was otherwise)
        if (g.ld32(MODE2) != 0)
        {
            if (lo(d) == 0 && (hi(d) & 0xFFFFFu) == 0 && (hi(d) & 0x7FF00000u) != 0)
            {
                ++s2;
                g.st32(SPEC, 1);
                g.st32(B2, g.ld32(B2) + 1);
            }
            else
                g.st32(SPEC, 0);
        }
        // shift so the divisor has 4 leading zero bits
        if (g.ld32(S5) != 0)
        {
            const uint32_t S = g.ld32(SS);
            i = s2 - call(rdram, ctx, runtime, 0x29FC50u, {g.ld32(S + 0x14 + 4 * (g.ld32(S + 0x10) - 1))});
        }
        else
            i = s2 + 1;
        i &= 31;
        if (i != 0)
            i = 32 - i;
        if (lt(4, i))
        {
            i -= 4;
            s2 += i;
            m2 += i;
            g.st32(B2, g.ld32(B2) + i);
        }
        else if (lt(i, 4))
        {
            i += 28;
            s2 += i;
            m2 += i;
            g.st32(B2, g.ld32(B2) + i);
        }
        if (lt(0, g.ld32(B2)))
            b = call(rdram, ctx, runtime, 0x2A0080u, {b, g.ld32(B2)});
        if (lt(0, s2))
            g.st32(SS, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(SS), s2}));
        if (g.ld32(KCHECK) != 0)
        {
            if (static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SS)}))) < 0)
            {
                --k;
                b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10, 0});
                if (g.ld32(LEFTRIGHT) != 0)
                    g.st32(MHI, call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(MHI), 10, 0}));
                g.st32(ILIM, g.ld32(ILIM1));
            }
        }
        if (!lt(0, g.ld32(ILIM)) && !lt(g.ld32(MODE), 3))
        {
            if (lt(g.ld32(ILIM), 0))
                goto no_digits;
            g.st32(SS, call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(SS), 5, 0}));
            if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SS)})) > 0)
                goto one_digit;
            goto no_digits;
        }
        if (g.ld32(LEFTRIGHT) != 0)
        {
            if (lt(0, m2))
                g.st32(MHI, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(MHI), m2}));
            // mlo: mhi, or for the power-of-two case a copy with mhi doubled
            if (g.ld32(SPEC) != 0)
            {
                const uint32_t header = call(rdram, ctx, runtime, 0x29F8D8u, {at(0xC0)});
                g.st32(MLO, call(rdram, ctx, runtime, 0x29F9D0u, {header, g.ld32(g.ld32(MHI) + 4)}));
                call(rdram, ctx, runtime, 0x29F988u, {g.ld32(MLO), g.ld32(MHI)});
                g.st32(MHI, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(MHI), 1}));
            }
            else
                g.st32(MLO, g.ld32(MHI));
            ++k;
            for (i = 1;; ++i)
            {
                dig = call(rdram, ctx, runtime, 0x2A1758u, {b, g.ld32(SS)}) + '0';
                // do we yet have the shortest decimal string that will round to d?
                jj = static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(MLO)})));
                const uint32_t delta = call(rdram, ctx, runtime, 0x2A0268u, {g.ld32(SPARE), g.ld32(SS), g.ld32(MHI)});
                g.st32(SPARE, delta);
                j1 = 1;
                if (g.ld16(delta + 0xE) == 0)
                    j1 = static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SPARE)})));
                if (j1 == 0 && g.ld32(MODE) == 0 && (lo(d) & 1) == 0)
                {
                    if (dig == '9')
                        goto round_9_up;
                    if (jj > 0)
                        ++dig;
                    g.st8(s++, static_cast<uint8_t>(dig));
                    goto ret;
                }
                if (jj < 0 || (jj == 0 && g.ld32(MODE) == 0 && (lo(d) & 1) == 0))
                {
                    if (j1 > 0)
                    {
                        b = call(rdram, ctx, runtime, 0x2A0080u, {b, 1});
                        j1 = static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SS)})));
                        if (j1 > 0 || (j1 == 0 && (dig & 1) != 0))
                        {
                            if (dig++ == '9')
                                goto round_9_up;
                        }
                    }
                    g.st8(s++, static_cast<uint8_t>(dig));
                    goto ret;
                }
                if (j1 > 0)
                {
                    if (dig == '9')
                        goto round_9_up;
                    g.st8(s++, static_cast<uint8_t>(dig + 1));
                    goto ret;
                }
                g.st8(s++, static_cast<uint8_t>(dig));
                if (i == g.ld32(ILIM))
                    break;
                b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10, 0});
                if (g.ld32(MLO) == g.ld32(MHI))
                {
                    const uint32_t m = call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(MHI), 10, 0});
                    g.st32(MHI, m);
                    g.st32(MLO, m);
                }
                else
                {
                    g.st32(MLO, call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(MLO), 10, 0}));
                    g.st32(MHI, call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(MHI), 10, 0}));
                }
            }
        }
        else
        {
            ++k;
            for (i = 1;; ++i)
            {
                dig = call(rdram, ctx, runtime, 0x2A1758u, {b, g.ld32(SS)}) + '0';
                g.st8(s++, static_cast<uint8_t>(dig));
                if (!lt(i, g.ld32(ILIM)))
                    break;
                b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10, 0});
            }
        }
        // round off the last digit
        b = call(rdram, ctx, runtime, 0x2A0080u, {b, 1});
        jj = static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SS)})));
        if (jj > 0 || (jj == 0 && (dig & 1) != 0))
            goto roundoff;
        while (s8(--s) == '0')
        {
        }
        ++s;
        goto ret;
    }

    round_9_up:
    g.st8(s++, '9');
    roundoff:
    // (the digits before end in 9s: carry)
    while (s8(--s) == '9')
        if (s == g.ld32(S0))
        {
            ++k;
            g.st8(s++, '1');
            goto ret;
        }
    g.st8(s, static_cast<uint8_t>(g.ld8(s) + 1));
    ++s;
    goto ret;

    bump_up_k:
    ++k;
    bump_up:
    // round the quick digits up: 9s carry, all 9s become "1" with k one up
    while (s8(--s) == '9')
        if (s == g.ld32(S0))
        {
            ++k;
            g.st8(s, '0');
            break;
        }
    g.st8(s, static_cast<uint8_t>(g.ld8(s) + 1));
    ++s;
    goto ret1;

    no_digits:
    k = ~g.ld32(NDIGITS) + 1;
    goto ret;
    one_digit:
    k += 2;
    s = g.ld32(S0);
    g.st8(s++, '1');

    ret:
    call(rdram, ctx, runtime, 0x29F960u, {g.ld32(SPARE)});
    call(rdram, ctx, runtime, 0x29F960u, {g.ld32(SS)});
    if (g.ld32(MHI) != 0)
    {
        if (g.ld32(MLO) != 0 && g.ld32(MLO) != g.ld32(MHI))
            call(rdram, ctx, runtime, 0x29F960u, {g.ld32(MLO)});
        call(rdram, ctx, runtime, 0x29F960u, {g.ld32(MHI)});
    }
    ret1:
    call(rdram, ctx, runtime, 0x29F960u, {b});
    g.st8(s, 0);
    g.st32(g.ld32(at(0x150)), k);
    if (g.ld32(at(0x154)) != 0)
        g.st32(g.ld32(at(0x154)), s);
    ret(ctx, g.ld32(S0));
}
