// 0x3160C0 strtod_r (ptr, s00, se): newlib's _strtod_r with doubles as 64-bit words through the soft-float helpers (0x1F76C8 mul,
// 0x1F7608 add, 0x1F7660 sub, 0x1F7970 div, 0x1F7BF0 compare, 0x1F7C40 / 0x1F6AA8 from int / long long, 0x1F7CF8 /
// 0x3291D0 to int / long long): sign, digits (y for the first 9, z up to 16), '.', exponent (clamped at 9999999),
// the quick exact cases with tens (0x6B23A8), bigtens / tinytens scaling (0x6B2470 / 0x6B2498, ERANGE in ptr->_errno
// with HUGE_VAL 0x6B2348 or 0), then the Bigint correction loop (s2b, Balloc, d2b, i2b, pow5mult, mult, lshift, diff,
// cmp, ratio, ulp, Bfree at 0x31FFD8...). *se = the end; returns the double in v0 (negated by 0 - rv)
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x3160C0, strtod_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ptr = arg(ctx, 0), s00 = arg(ctx, 1), se = arg(ctx, 2);
    const Frame frame(ctx, 0xF0);
    const uint32_t sp = frame.at(0), bbeP = sp, bbbitsP = sp + 4; // d2b's out-parameters
    constexpr uint32_t kMul = 0x1F76C8u, kAdd = 0x1F7608u, kSub = 0x1F7660u, kDiv = 0x1F7970u, kCmp = 0x1F7BF0u;
    constexpr uint32_t kBfree = 0x31FE98u, kUlp = 0x3208E8u, kLshift = 0x320598u, kCmpB = 0x3206F0u, kPow5 = 0x320498u;
    const uint32_t tens = 0x6B23A8u, bigtens = 0x6B2470u, tinytens = 0x6B2498u;
    constexpr uint64_t kOne = 0x3FF0000000000000ull, kHalf = 0x3FE0000000000000ull, kLow32 = 0xFFFFFFFFull;
    constexpr uint64_t kFrac = 0x000FFFFFFFFFFFFFull, kBig = 0x7FEFFFFFFFFFFFFFull;
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b) { // a soft-float helper on two doubles (a0, a1)
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto dcall1 = [&](uint32_t fn, uint64_t a) {
        setReg64(ctx, 4, a);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto dcmp = [&](uint64_t a, uint64_t b) { return static_cast<int32_t>(dcall(kCmp, a, b)); };
    auto hi = [](uint64_t d) { return static_cast<uint32_t>(d >> 32); };
    auto withHi = [](uint64_t d, uint32_t h) { return (d & 0xFFFFFFFFull) | static_cast<uint64_t>(h) << 32; };
    auto sx = [](uint32_t b) { return static_cast<int32_t>(static_cast<int8_t>(b)); };
    uint32_t s = s00, s0 = 0, ssave = s00; // ssave: where s goes back to (a1: s00, or the 'e')
    uint32_t sign = 0, nz0 = 0, nz = 0, nf = 0, nd = 0, nd0 = 0;
    int32_t y = 0, c = 0, e1 = 0;
    uint64_t rv = 0, z = 0;
    int64_t e = 0;
    uint32_t bb = 0, bd = 0, bs = 0, delta = 0, bd0 = 0, dsign = 0;
    int32_t i = 0;
    uint64_t aadj = 0, aadj1 = 0;
    // leading white space and sign (the jump table at 0x6B17A0)
    for (;;)
    {
        c = sx(g.ld8(s));
        if (c == '-' || c == '+')
        {
            if (c == '-')
                sign = 1;
            ++s;
            if (g.ld8(s) == 0)
            {
                s = s00;
                goto ret;
            }
            c = sx(g.ld8(s));
            break;
        }
        if (c == 0)
        {
            s = s00;
            goto ret;
        }
        if (c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r' || c == ' ')
        {
            ++s;
            continue;
        }
        break;
    }
    if (c == '0')
    {
        nz0 = 1;
        do
            ++s;
        while (sx(g.ld8(s)) == '0');
        if (g.ld8(s) == 0)
            goto ret;
    }
    c = sx(g.ld8(s));
    s0 = s;
    for (; c >= '0' && c <= '9'; ++nd)
    {
        if (static_cast<int32_t>(nd) < 9)
            y = y * 10 + c - '0';
        else if (static_cast<int32_t>(nd) < 16)
            z = z * 10 + static_cast<uint64_t>(static_cast<int64_t>(c)) - '0';
        ++s;
        c = sx(g.ld8(s));
    }
    nd0 = nd;
    if (c == '.')
    {
        ++s;
        c = sx(g.ld8(s));
        uint32_t next = 0;
        if (nd == 0)
        {
            for (; c == '0'; ++nz)
            {
                ++s;
                c = sx(g.ld8(s));
            }
            if (static_cast<uint32_t>(c - '1') >= 9)
                goto dig_done;
            nf = nz;
            s0 = s;
            nz = 0;
            next = s + 1;
            goto have_dig;
        }
        for (next = s + 1; static_cast<uint32_t>(c - '0') < 10; next = s + 1)
        {
        have_dig:
            c -= '0';
            ++nz;
            if (c != 0)
            {
                nf += nz;
                for (uint32_t k = 1; static_cast<int32_t>(k) < static_cast<int32_t>(nz); ++k)
                    if (static_cast<int32_t>(nd++) < 9)
                        y *= 10;
                    else if (static_cast<int32_t>(nd) < 17)
                        z *= 10;
                if (static_cast<int32_t>(nd++) < 9)
                    y = y * 10 + c;
                else if (static_cast<int32_t>(nd) < 17)
                    z = z * 10 + static_cast<uint64_t>(static_cast<int64_t>(c));
                nz = 0;
            }
            s = next;
            c = sx(g.ld8(s));
        }
    }
    dig_done:
    e = 0;
    if (c == 'e' || c == 'E')
    {
        if (!nd && !nz && !nz0)
        {
            s = s00;
            goto ret;
        }
        ssave = s;
        uint32_t esign = 0;
        ++s;
        c = sx(g.ld8(s));
        if (c == '+' || c == '-')
        {
            if (c == '-')
                esign = 1;
            ++s;
            c = sx(g.ld8(s));
        }
        if (static_cast<uint32_t>(c - '0') < 10)
        {
            while (c == '0')
            {
                ++s;
                c = sx(g.ld8(s));
            }
            if (static_cast<uint32_t>(c - '1') < 9)
            {
                const uint32_t s1 = s;
                e = c - '0';
                ++s;
                c = sx(g.ld8(s));
                while (c >= '0' && c <= '9')
                {
                    ++s;
                    e = e * 10 + c - '0';
                    c = sx(g.ld8(s));
                }
                if (static_cast<int32_t>(s - s1) >= 9) // too many digits: an overflow / underflow for sure
                    e = 9999999;
                if (esign)
                    e = -e;
            }
            else
                e = 0;
        }
        else
            s = ssave;
    }
    if (!nd)
    {
        if (!nz)
            s = nz0 ? s : ssave;
        goto ret;
    }
    {
        // the value of the first 16 digits
        e -= static_cast<int32_t>(nf);
        e1 = static_cast<int32_t>(e);
        const uint32_t k = static_cast<int32_t>(nd) < 17 ? nd : 16;
        setReg(ctx, 6, nz); // a2 still holds nz here, and 0x1F7C40 is seen to read it
        rv = dcall1(0x1F7C40u, sext(static_cast<uint32_t>(y)));
        if (!nd0)
            nd0 = nd;
        if (y < 0) // unsigned y: from int gave y - 2^32
            rv = dcall(kAdd, rv, 0x41F0000000000000ull);
        if (static_cast<int32_t>(k) > 9)
        {
            rv = dcall(kMul, g.ld64(tens + (k - 9) * 8), rv);
            uint64_t zd;
            // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on z (64-bit) tests only its low 32 bits here; the real EE tests all 64 (z < 10^7 anyway)
            if (br64(z) >= 0)
                zd = dcall1(0x1F6AA8u, z);
            else
            {
                zd = dcall1(0x1F6AA8u, (z & 1) | (z >> 1));
                zd = dcall(kAdd, zd, zd);
            }
            rv = dcall(kAdd, rv, zd);
        }
        bd0 = 0;
        if (static_cast<int32_t>(nd) < 16)
        {
            if (e == 0)
                goto ret;
            if (e > 0)
            {
                if (e < 23)
                {
                    rv = dcall(kMul, g.ld64(tens + static_cast<uint32_t>(static_cast<int32_t>(e)) * 8), rv);
                    goto ret;
                }
                const int32_t room = 15 - static_cast<int32_t>(nd);
                if (!(room + 22 < e)) // a few more digits: exact anyway
                {
                    e -= room;
                    rv = dcall(kMul, g.ld64(tens + static_cast<uint32_t>(room) * 8), rv);
                    rv = dcall(kMul, g.ld64(tens + static_cast<uint32_t>(static_cast<int32_t>(e)) * 8), rv);
                    goto ret;
                }
            }
            else if (e >= -22)
            {
                rv = dcall(kDiv, rv, g.ld64(tens - static_cast<uint32_t>(static_cast<int32_t>(e)) * 8));
                goto ret;
            }
        }
        e1 += static_cast<int32_t>(nd - k);
        // scale by 10^e1 in steps
        if (e1 > 0)
        {
            if (const uint32_t i0 = e1 & 15)
                rv = dcall(kMul, g.ld64(tens + i0 * 8), rv);
            e1 &= ~15;
            if (e1)
            {
                if (e1 > 308)
                    goto ovfl;
                e1 >>= 4;
                uint32_t j = 0;
                if (e1)
                {
                    for (; e1 > 1; ++j, e1 >>= 1)
                        if (e1 & 1)
                            rv = dcall(kMul, g.ld64(bigtens + j * 8), rv);
                    // the last multiplication could overflow: scale down by 2^-848 first
                    rv = withHi(rv, hi(rv) + 0xFCB00000u);
                    rv = dcall(kMul, g.ld64(bigtens + j * 8), rv);
                    const uint32_t ze = hi(rv) & 0x7FF00000u;
                    if (ze > 0x7CA00000u)
                        goto ovfl;
                    if (ze > 0x7C900000u)
                        rv = kBig; // the largest number
                    else
                        rv = withHi(rv, hi(rv) + 0x03500000u);
                }
            }
        }
        else if (e1 < 0)
        {
            e1 = -e1;
            if (const uint32_t i0 = e1 & 15)
                rv = dcall(kDiv, rv, g.ld64(tens + i0 * 8));
            e1 &= ~15;
            if (e1)
            {
                e1 >>= 4;
                if (e1 >= 32)
                    goto undfl;
                uint32_t j = 0;
                for (; e1 > 1; ++j, e1 >>= 1)
                    if (e1 & 1)
                        rv = dcall(kMul, g.ld64(tinytens + j * 8), rv);
                const uint64_t t = g.ld64(tinytens + j * 8), rv0 = rv;
                rv = dcall(kMul, t, rv);
                if (!dcmp(rv, 0))
                {
                    rv = dcall(kAdd, rv0, rv0);
                    rv = dcall(kMul, t, rv);
                    if (!dcmp(rv, 0))
                        goto undfl;
                    rv = 1; // the smallest denormal
                }
            }
        }
    }
    // now the hard part: adjust rv against the exact value with Bigints
    bd0 = jal(rdram, ctx, runtime, 0x31FFD8u, {ptr, s0, nd0, nd, static_cast<uint32_t>(y)}); // s2b
    for (;;)
    {
        bd = jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, g.ld32(bd0 + 4)}); // Balloc(k)
        jal(rdram, ctx, runtime, 0x1D7F70u, {bd + 0xC, bd0 + 0xC, g.ld32(bd0 + 0x10) * 4 + 8}); // Bcopy
        setReg(ctx, 4, ptr);
        setReg64(ctx, 5, rv);
        setReg(ctx, 6, bbeP);
        setReg(ctx, 7, bbbitsP);
        bb = jal(rdram, ctx, runtime, 0x320B48u); // d2b(rv, &bbe, &bbbits)
        bs = jal(rdram, ctx, runtime, 0x320258u, {ptr, 1}); // i2b
        int32_t bb2, bb5, bd2, bd5, bs2;
        // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on e (64-bit) tests only its low 32 bits here; the real EE tests all 64 (e fits in 32)
        if (br64(e) >= 0)
        {
            bb2 = bb5 = 0;
            bd2 = bd5 = static_cast<int32_t>(e);
        }
        else
        {
            bb2 = bb5 = -static_cast<int32_t>(e);
            bd2 = bd5 = 0;
        }
        // 32-bit sums that wrap like the EE's addu / subu (not undefined C++ overflow)
        auto add = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) + static_cast<uint32_t>(b)); };
        auto sub = [](int32_t a, int32_t b) { return static_cast<int32_t>(static_cast<uint32_t>(a) - static_cast<uint32_t>(b)); };
        const int32_t bbe = static_cast<int32_t>(g.ld32(bbeP));
        if (bbe >= 0)
            bb2 = add(bb2, bbe);
        else
            bd2 = sub(bd2, bbe);
        const int32_t bbbits = static_cast<int32_t>(g.ld32(bbbitsP));
        bs2 = bb2;
        const int32_t j0 = sub(add(bbe, bbbits), 1) < -1022 ? add(bbe, 1075) : sub(54, bbbits);
        bd2 = add(bd2, j0);
        bb2 = add(bb2, j0);
        i = bb2 < bd2 ? bb2 : bd2;
        if (bs2 < i)
            i = bs2;
        if (i > 0)
        {
            bs2 = sub(bs2, i);
            bb2 = sub(bb2, i);
            bd2 = sub(bd2, i);
        }
        if (bb5 > 0)
        {
            bs = jal(rdram, ctx, runtime, kPow5, {ptr, bs, static_cast<uint32_t>(bb5)});
            const uint32_t bb1 = jal(rdram, ctx, runtime, 0x320290u, {ptr, bs, bb}); // mult
            const uint32_t old = bb;
            bb = bb1;
            jal(rdram, ctx, runtime, kBfree, {ptr, old});
        }
        if (bb2 > 0)
            bb = jal(rdram, ctx, runtime, kLshift, {ptr, bb, static_cast<uint32_t>(bb2)});
        if (bd5 > 0)
            bd = jal(rdram, ctx, runtime, kPow5, {ptr, bd, static_cast<uint32_t>(bd5)});
        if (bd2 > 0)
            bd = jal(rdram, ctx, runtime, kLshift, {ptr, bd, static_cast<uint32_t>(bd2)});
        if (bs2 > 0)
            bs = jal(rdram, ctx, runtime, kLshift, {ptr, bs, static_cast<uint32_t>(bs2)});
        delta = jal(rdram, ctx, runtime, 0x320758u, {ptr, bb, bd}); // diff
        dsign = g.ld32(delta + 0xC);
        g.st32(delta + 0xC, 0);
        i = static_cast<int32_t>(jal(rdram, ctx, runtime, kCmpB, {delta, bs}));
        if (i < 0)
        {
            // less than half an ulp off: done, unless the mantissa is a power of two
            if (dsign || (rv & kFrac))
                goto break_loop;
            delta = jal(rdram, ctx, runtime, kLshift, {ptr, delta, 1});
            if (static_cast<int32_t>(jal(rdram, ctx, runtime, kCmpB, {delta, bs})) > 0)
                goto drop_down;
            goto break_loop;
        }
        if (i == 0)
        {
            // exactly half-way between two doubles
            if (dsign)
            {
                if ((rv & kFrac) == kFrac)
                {
                    rv = static_cast<uint64_t>((hi(rv) & 0x7FF00000u) + 0x00100000ull) << 32; // the next power of two
                    goto break_loop;
                }
            }
            else if (!(rv & kFrac))
            {
            drop_down: // the largest double below the power of two
                rv = (static_cast<uint64_t>((hi(rv) & 0x7FF00000u) + 0xFFF00000u) << 32) | 0x000FFFFF00000000ull | kLow32;
                goto break_loop;
            }
            if (!(rv & 1))
                goto break_loop;
            setReg(ctx, 5, bb); // a1 still holds bb (loaded for the Bfree on the way out); ulp is seen to read it
            if (dsign)
                rv = dcall(kAdd, dcall1(kUlp, rv), rv);
            else
            {
                rv = dcall(kSub, rv, dcall1(kUlp, rv));
                if (!dcmp(rv, 0))
                    goto undfl;
            }
            goto break_loop;
        }
        jal(rdram, ctx, runtime, 0x320CC8u, {delta, bs}); // ratio (a double)
        aadj = reg64(ctx, 2);
        if (dcmp(aadj, 0x4000000000000000ull) <= 0)
        {
            if (dsign)
                aadj = aadj1 = kOne;
            else if (rv & kFrac)
            {
                if (rv == 1)
                    goto undfl;
                aadj = kOne;
                aadj1 = 0xBFF0000000000000ull; // -1.0
            }
            else
            {
                if (dcmp(aadj, kOne) < 0)
                    aadj = kHalf;
                else
                    aadj = dcall(kMul, aadj, kHalf);
                aadj1 = dcall(kSub, 0, aadj);
            }
        }
        else
        {
            aadj = dcall(kMul, aadj, kHalf);
            aadj1 = aadj;
            if (!dsign)
                aadj1 = dcall(kSub, 0, aadj);
        }
        y = static_cast<int32_t>(hi(rv) & 0x7FF00000u);
        if (static_cast<uint32_t>(y) == 0x7FE00000u)
        {
            // check for overflow
            const uint64_t rv0 = rv;
            rv = withHi(rv, hi(rv) + 0xFCB00000u);
            const uint64_t adj = dcall(kMul, aadj1, dcall1(kUlp, rv));
            rv = dcall(kAdd, adj, rv);
            if ((hi(rv) & 0x7FF00000u) > 0x7C9FFFFFu)
            {
                if (rv0 == kBig)
                    goto ovfl;
                rv = kBig;
                goto cont;
            }
            rv = withHi(rv, hi(rv) + 0x03500000u);
        }
        else
        {
            if (static_cast<uint32_t>(y) <= 0x03400000u && dcmp(aadj, kOne) >= 0)
            {
                aadj1 = dcall1(0x1F7C40u, sext(static_cast<uint32_t>(dcall1(0x1F7CF8u, dcall(kAdd, aadj, kHalf)))));
                if (!dsign)
                    aadj1 = dcall(kSub, 0, aadj1);
            }
            const uint64_t adj = dcall(kMul, aadj1, dcall1(kUlp, rv));
            rv = dcall(kAdd, adj, rv);
        }
        if (static_cast<uint32_t>(y) == (hi(rv) & 0x7FF00000u))
        {
            // can we stop now?
            aadj = dcall(kSub, aadj, dcall1(0x1F6AA8u, dcall1(0x3291D0u, aadj)));
            if (dsign || (rv & kFrac))
            {
                if (dcmp(aadj, 0x3FDFFFFF94A03595ull) < 0) // 0.4999999
                    goto break_loop;
                if (dcmp(aadj, 0x3FE0000035AFE535ull) > 0) // 0.5000001
                    goto break_loop;
            }
            else if (dcmp(aadj, 0x3FCFFFFF94A03595ull) < 0) // 0.4999999 / 2
                goto break_loop;
        }
    cont:
        jal(rdram, ctx, runtime, kBfree, {ptr, bb});
        jal(rdram, ctx, runtime, kBfree, {ptr, bd});
        jal(rdram, ctx, runtime, kBfree, {ptr, bs});
        jal(rdram, ctx, runtime, kBfree, {ptr, delta});
    }
    ovfl:
    g.st32(ptr, 34); // ERANGE
    rv = g.ld64(0x6B2348u); // HUGE_VAL
    if (bd0)
        goto break_loop;
    goto ret;
    undfl:
    g.st32(ptr, 34);
    rv = 0;
    if (!bd0)
        goto ret;
    break_loop:
    jal(rdram, ctx, runtime, kBfree, {ptr, bb});
    jal(rdram, ctx, runtime, kBfree, {ptr, bd});
    jal(rdram, ctx, runtime, kBfree, {ptr, bs});
    jal(rdram, ctx, runtime, kBfree, {ptr, bd0});
    jal(rdram, ctx, runtime, kBfree, {ptr, delta});
    ret:
    if (se)
        g.st32(se, s);
    if (sign)
        rv = dcall(kSub, 0, rv);
    setReg64(ctx, 2, rv);
    retVoid(ctx);
}
