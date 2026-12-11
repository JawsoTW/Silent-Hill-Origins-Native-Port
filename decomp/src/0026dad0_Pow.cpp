// 0x26DAD0 Pow(x, y): pow, the double-precision fdlibm __ieee754_pow, in software floating point (x in a0, y in
// a1, the result in v0; add / sub / mul / div 0x1F7608 / 0x1F7660 / 0x1F76C8 / 0x1F7970, compare 0x1F7BF0, int to
// double 0x1F7C40). Special cases first (y zero, NaNs, y = +-inf, +-1, 2, 0.5 -> sqrt 0x26ED18, x = 0 / inf / 1
// with |x| from fabs 0x272660, negative x with a non-integer y). Then log2(|x|) in extra precision: for
// |y| > 2^31 a short series in x - 1 (overflow / underflow return the constant at 0x6AC120 (huge * huge, folded
// by the compiler) or 0), else the table split (bp / dp_h / dp_l at 0x6AC018 / 0x6AC028 / 0x6AC038, subnormals
// scaled by 2^53). y * log2|x| is split into n + frac with overflow (s * huge * huge) and underflow
// (s * tiny * tiny) checks, 2^frac from the exp polynomial and the result scaled by 2^n (scalbn 0x272AF0 when
// the exponent underflows). s is -1 for a negative x to an odd integer power. The constants are read from
// 0x6AC120.. as the original does.
// 0xD0-byte frame: y +0, s +8, a temporary +0x10, yisint +0x18, n +0x1C, x's sign +0x20, s0 +0x30, s1..s7
// +0x40..+0xA0, fp +0xB0, ra +0xC0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x26DAD0, Pow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const auto hi = [](uint64_t d) { return static_cast<int32_t>(d >> 32); };
    const auto lo = [](uint64_t d) { return static_cast<int32_t>(static_cast<uint32_t>(d)); };
    const auto withHi = [](uint64_t d, uint32_t h) { return (d & 0xFFFFFFFFull) | static_cast<uint64_t>(h) << 32; };
    constexpr uint64_t kHiMask = 0xFFFFFFFF00000000ull; // the low word cleared
    constexpr uint64_t one = 0x3FF0000000000000ull, two = 0x4000000000000000ull, half = 0x3FE0000000000000ull;
    constexpr uint64_t quarter = 0x3FD0000000000000ull, three = 0x4008000000000000ull, two53 = 0x4340000000000000ull;
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    g.st64(sp + 0x50u, s[4]);
    g.st64(sp, y);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0xC0u, ra);
    g.st64(sp + 0xB0u, fpSave[0]);
    for (int i = 7; i >= 3; --i)
        g.st64(sp + 0x30u + 0x10u * i, s[2 * i]); // s7..s3
    g.st64(sp + 0x40u, s[2]);
    g.st64(sp + 0x30u, s[0]);
    const auto fn = [&](uint32_t target, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, target);
        return reg64(ctx, 2);
    };
    const auto add = [&](uint64_t a, uint64_t b) { return fn(0x1F7608u, a, b); };
    const auto sub = [&](uint64_t a, uint64_t b) { return fn(0x1F7660u, a, b); };
    const auto mul = [&](uint64_t a, uint64_t b) { return fn(0x1F76C8u, a, b); };
    const auto div = [&](uint64_t a, uint64_t b) { return fn(0x1F7970u, a, b); };
    const auto K = [&](uint32_t addr) { return g.ld64(addr); };
    const auto result = [&]() -> uint64_t {
        const int32_t hx = hi(x), lx = lo(x), hy = hi(y), ly = lo(y);
        const int32_t ix = hx & 0x7FFFFFFF, iy = hy & 0x7FFFFFFF;
        if ((iy | ly) == 0)
            return one;
        if (ix > 0x7FF00000 || (ix == 0x7FF00000 && lx != 0) || iy > 0x7FF00000 || (iy == 0x7FF00000 && ly != 0))
            return add(x, y); // NaN
        // yisint: 0 y not an integer, 1 odd, 2 even (only worked out for a negative x)
        int32_t yisint = 0;
        g.st32(sp + 0x18u, 0);
        if (hx < 0)
        {
            if (iy > 0x433FFFFF)
                g.st32(sp + 0x18u, yisint = 2);
            else if (iy > 0x3FEFFFFF)
            {
                const int32_t k = (iy >> 20) - 0x3FF;
                if (k > 20)
                {
                    const uint32_t shift = static_cast<uint32_t>(52 - k) & 31u;
                    const uint32_t j = static_cast<uint32_t>(ly) >> shift;
                    if ((j << shift) == static_cast<uint32_t>(ly))
                        g.st32(sp + 0x18u, yisint = 2 - static_cast<int32_t>(j & 1u));
                }
                else if (ly == 0)
                {
                    const uint32_t shift = static_cast<uint32_t>(20 - k) & 31u;
                    const int32_t j = iy >> shift;
                    if (static_cast<int32_t>(static_cast<uint32_t>(j) << shift) == iy)
                        g.st32(sp + 0x18u, yisint = 2 - (j & 1));
                }
            }
        }
        if (ly == 0) // special values of y
        {
            if (iy == 0x7FF00000) // +-inf
            {
                if (((ix - 0x3FF00000) | lx) == 0)
                    return sub(y, y); // (-1)^inf is NaN
                if (ix > 0x3FEFFFFF)
                    return hy < 0 ? 0 : y; // |x| > 1
                return hy < 0 ? sub(0, y) : 0;
            }
            if (iy == 0x3FF00000) // +-1
                return hy < 0 ? div(one, x) : x;
            if (hy == 0x40000000)
                return mul(x, x);
            if (hy == 0x3FE00000 && hx >= 0)
                return fn(0x26ED18u, x, y); // sqrt(x)
        }
        const uint64_t ax = fn(0x272660u, x, y); // fabs(x)
        // special values of x
        if (lx == 0 && (ix == 0x7FF00000 || ix == 0 || ix == 0x3FF00000))
        {
            uint64_t z = ax;
            if (hy < 0)
                z = div(one, z);
            if (hx >= 0)
                return z;
            if (((ix - 0x3FF00000) | yisint) == 0)
            {
                const uint64_t d = sub(z, z);
                return div(d, d); // (-1)^non-int is NaN
            }
            if (yisint == 1)
                return sub(0, z);
            return z;
        }
        const uint32_t sign = static_cast<uint32_t>(hx) >> 31;
        setReg64(ctx, 5, sx(static_cast<uint32_t>(yisint)));
        g.st32(sp + 0x20u, sign);
        if (((sign - 1u) | static_cast<uint32_t>(yisint)) == 0)
        {
            const uint64_t d = sub(x, x);
            return div(d, d); // negative x to a non-integer power
        }
        uint64_t t1, t2;
        if (iy > 0x41E00000) // |y| > 2^31
        {
            if (iy > 0x43F00000) // |y| > 2^64: overflow or underflow
            {
                if (ix <= 0x3FEFFFFF)
                    return hy < 0 ? K(0x6AC120u) : 0;
                return hy > 0 ? K(0x6AC120u) : 0;
            }
            if (ix <= 0x3FEFFFFE)
                return hy < 0 ? K(0x6AC120u) : 0;
            if (ix > 0x3FF00000)
                return hy > 0 ? K(0x6AC120u) : 0;
            // |1 - x| tiny: log(x) from a short series in t = x - 1
            const uint64_t t = sub(x, one);
            const uint64_t w = mul(t, t);
            const uint64_t u = mul(w, sub(half, mul(t, sub(K(0x6AC138u), mul(t, quarter)))));
            const uint64_t uh = mul(t, K(0x6AC140u)); // ivln2_h
            g.st64(sp + 0x10u, uh);
            const uint64_t ul = mul(t, K(0x6AC148u)); // ivln2_l
            const uint64_t v = sub(ul, mul(u, K(0x6AC150u))); // ivln2
            t1 = add(g.ld64(sp + 0x10u), v) & kHiMask;
            t2 = sub(v, sub(t1, g.ld64(sp + 0x10u)));
        }
        else
        {
            int32_t n = 0;
            g.st32(sp + 0x1Cu, 0);
            uint64_t a = ax;
            int32_t hiA = ix;
            if (ix <= 0xFFFFF) // subnormal x: scaled by 2^53
            {
                g.st32(sp + 0x1Cu, static_cast<uint32_t>(-53));
                a = mul(a, two53);
                hiA = hi(a);
            }
            n = static_cast<int32_t>(g.ld32(sp + 0x1Cu));
            const int32_t j = hiA & 0xFFFFF;
            n += -0x3FF + (hiA >> 20);
            int32_t ixn = j | 0x3FF00000; // x normalised into [1, 2)
            g.st32(sp + 0x1Cu, static_cast<uint32_t>(n));
            uint32_t k;
            if (j <= 0x3988E) // |x| < sqrt(3/2)
                k = 0;
            else if (j < 0xBB67A) // |x| < sqrt(3)
                k = 1;
            else
            {
                k = 0;
                ixn += static_cast<int32_t>(0xFFF00000u);
                g.st32(sp + 0x1Cu, g.ld32(sp + 0x1Cu) + 1u);
            }
            a = withHi(a, static_cast<uint32_t>(ixn));
            // compute ss = s_h + s_l = (x - 1) / (x + 1) or (x - 1.5) / (x + 1.5)
            const uint64_t bp = K(0x6AC018u + k * 8u);
            const uint64_t u = sub(a, bp);
            g.st64(sp + 0x10u, u);
            const uint64_t v = div(one, add(a, bp));
            const uint64_t ss = mul(g.ld64(sp + 0x10u), v);
            g.st64(sp + 8u, ss);
            const uint64_t sh = ss & kHiMask;
            // t_h = ax + bp[k] high
            const uint32_t th32 = ((static_cast<uint32_t>(ixn >> 1) | 0x20000000u) + ((k << 18) + 0x80000u));
            const uint64_t th = static_cast<uint64_t>(th32) << 32;
            const uint64_t tl = sub(a, sub(th, bp));
            const uint64_t sl0 = sub(g.ld64(sp + 0x10u), mul(sh, th));
            const uint64_t sl = mul(v, sub(sl0, mul(sh, tl)));
            // log(ax)
            const uint64_t s2 = mul(g.ld64(sp + 8u), g.ld64(sp + 8u));
            const uint64_t s4 = mul(s2, s2);
            uint64_t r = mul(s2, K(0x6AC158u));
            for (uint32_t c = 0x6AC160u; c <= 0x6AC178u; c += 8u) // L5..L2
                r = mul(s2, add(r, K(c)));
            r = mul(s4, add(r, K(0x6AC180u))); // L1
            r = add(r, mul(sl, add(sh, g.ld64(sp + 8u))));
            const uint64_t sh2 = mul(sh, sh);
            const uint64_t thn = add(add(sh2, three), r) & kHiMask;
            const uint64_t tln = sub(r, sub(sub(thn, three), sh2));
            // u + v = ss * (1 + ...)
            const uint64_t uu = mul(sh, thn);
            g.st64(sp + 0x10u, uu);
            const uint64_t vv0 = mul(sl, thn);
            const uint64_t vv = add(vv0, mul(tln, g.ld64(sp + 8u)));
            // 2 / (3 log2) * (ss + ...)
            const uint64_t ph = add(g.ld64(sp + 0x10u), vv) & kHiMask;
            const uint64_t pl = sub(vv, sub(ph, g.ld64(sp + 0x10u)));
            const uint64_t zh = mul(ph, K(0x6AC188u)); // cp_h
            const uint64_t zl0 = mul(ph, K(0x6AC190u)); // cp_l
            const uint64_t dpl = K(0x6AC038u + k * 8u);
            const uint64_t zl = add(add(zl0, mul(pl, K(0x6AC198u))), dpl); // cp, dp_l
            // log2(ax) = (ss + ..) * 2 / (3 log2) = n + dp_h + z_h + z_l
            setReg64(ctx, 4, sx(g.ld32(sp + 0x1Cu))); // (double)n (a1 is what the last call left)
            call(rdram, ctx, runtime, 0x1F7C40u);
            const uint64_t t = reg64(ctx, 2);
            const uint64_t dph = K(0x6AC028u + k * 8u);
            t1 = add(add(add(zh, zl), dph), t) & kHiMask;
            t2 = sub(zl, sub(sub(sub(t1, t), dph), zh));
        }
        // s (the sign of the result): -1 for a negative x to an odd integer power
        const uint32_t signBit = g.ld32(sp + 0x20u);
        const uint32_t odd = g.ld32(sp + 0x18u);
        setReg64(ctx, 4, sx(odd));
        setReg64(ctx, 5, one);
        g.st64(sp + 8u, one);
        if (((signBit - 1u) | (odd - 1u)) == 0)
            g.st64(sp + 8u, 0xBFF0000000000000ull);
        // split y into y1 + y2 and compute (y1 + y2) * (t1 + t2)
        const uint64_t yy = g.ld64(sp);
        const uint64_t y1 = yy & kHiMask;
        const uint64_t pl0 = mul(sub(yy, y1), t1);
        const uint64_t pl = add(pl0, mul(g.ld64(sp), t2));
        const uint64_t ph = mul(y1, t1);
        uint64_t z = add(pl, ph);
        int32_t j = hi(z);
        const int32_t i = lo(z);
        const auto overflow = [&](uint32_t c) { // s * huge * huge, or s * tiny * tiny
            const uint64_t h = K(c);
            return mul(mul(g.ld64(sp + 8u), h), h);
        };
        if (j > 0x408FFFFF) // z >= 1024
        {
            if (((j - 0x40900000) | i) != 0)
                return overflow(0x6AC128u);
            const uint64_t pv = add(pl, K(0x6AC1A0u)); // ovt
            if (static_cast<int64_t>(fn(0x1F7BF0u, pv, sub(z, ph))) > 0)
                return overflow(0x6AC128u);
        }
        else if ((j & 0x7FFFFFFF) > 0x4090CBFF) // z <= -1075
        {
            if (((j + 0x3F6F3400) | i) != 0)
                return overflow(0x6AC130u);
            const uint64_t d = sub(z, ph);
            const bool above = static_cast<int64_t>(fn(0x1F7BF0u, pl, d)) > 0;
            setReg64(ctx, 6, sx(0x7FFF0000u));
            if (!above)
                return overflow(0x6AC130u);
        }
        // 2^(p_h + p_l)
        setReg64(ctx, 6, sx(0x7FFFFFFFu));
        g.st32(sp + 0x1Cu, 0);
        const int32_t ia = j & 0x7FFFFFFF;
        uint64_t phn = ph;
        if (ia > 0x3FE00000) // |z| > 0.5: n = [z + 0.5]
        {
            const uint32_t m = static_cast<uint32_t>(j) + (0x00100000u >> (static_cast<uint32_t>((ia >> 20) - 0x3FE) & 31u));
            g.st32(sp + 0x1Cu, m);
            const int32_t k = static_cast<int32_t>((m & 0x7FFFFFFFu) >> 20) - 0x3FF;
            const uint32_t mm = g.ld32(sp + 0x1Cu);
            const uint64_t tt = static_cast<uint64_t>(mm & ~(0xFFFFFu >> (static_cast<uint32_t>(k) & 31u))) << 32;
            uint32_t nn = ((mm & 0xFFFFFu) | 0x00100000u) >> (static_cast<uint32_t>(20 - k) & 31u);
            g.st32(sp + 0x1Cu, nn);
            if (j < 0)
                nn = 0u - nn;
            g.st32(sp + 0x1Cu, nn);
            phn = sub(ph, tt);
        }
        const uint64_t t = add(pl, phn) & kHiMask;
        const uint64_t uu = mul(t, K(0x6AC1A8u)); // lg2_h
        g.st64(sp + 0x10u, uu);
        const uint64_t vv0 = mul(sub(pl, sub(t, phn)), K(0x6AC1B0u)); // lg2
        const uint64_t vv = add(vv0, mul(t, K(0x6AC1B8u))); // lg2_l
        z = add(g.ld64(sp + 0x10u), vv);
        const uint64_t w = sub(vv, sub(z, g.ld64(sp + 0x10u)));
        const uint64_t tz = mul(z, z);
        uint64_t p = mul(tz, K(0x6AC1C0u));
        for (uint32_t c = 0x6AC1C8u; c <= 0x6AC1E0u; c += 8u)
            p = mul(tz, add(p, K(c)));
        const uint64_t tt1 = sub(z, p);
        const uint64_t r0 = mul(z, tt1);
        const uint64_t r = div(r0, sub(tt1, two));
        z = sub(one, sub(sub(r, add(w, mul(z, w))), z));
        j = static_cast<int32_t>(static_cast<uint32_t>(hi(z)) + (g.ld32(sp + 0x1Cu) << 20));
        if ((j >> 20) <= 0)
            z = fn(0x272AF0u, z, sx(g.ld32(sp + 0x1Cu))); // scalbn(z, n): subnormal output
        else
            z = withHi(z, static_cast<uint32_t>(j));
        return mul(g.ld64(sp + 8u), z);
    }();
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
