// 0x31E958 __ieee754_fmod (x, y as 64-bit doubles in a0 / a1) (newlib e_fmod.c, soft-float for the bad cases: (x * y) / (x * y) with
// __muldf3 0x1F76C8 / __divdf3 0x1F7970 when y is 0, x is not finite or y is NaN); |x| < |y| gives x, |x| = |y| a signed
// zero (0x6B22B8); else the shift-and-subtract remainder on the two 32-bit halves, renormalised (subnormal results
// shifted down) with x's sign
#include "decomp_d.h"

PS2X_DECOMP(0x31E958, __ieee754_fmod, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    int32_t hx = static_cast<int32_t>(x >> 32), hy = static_cast<int32_t>(y >> 32);
    uint32_t lx = static_cast<uint32_t>(x), ly = static_cast<uint32_t>(y);
    const uint32_t sx = static_cast<uint32_t>(hx) & 0x80000000u;
    hy &= 0x7FFFFFFF;
    hx ^= static_cast<int32_t>(sx);
    auto zero = [&]() {
        setReg64(ctx, 2, g.ld64(0x6B22B8u + (sx >> 31) * 8)); // a zero with x's sign
        retVoid(ctx);
    };
    if ((static_cast<uint32_t>(hy) | ly) == 0 || hx > 0x7FEFFFFF || 0x7FF00000u < (static_cast<uint32_t>(hy) | ((ly | (0u - ly)) >> 31)))
    {
        setReg(ctx, 7, static_cast<uint32_t>(hx));
        setReg(ctx, 8, lx);
        setReg(ctx, 9, static_cast<uint32_t>(hy));
        setReg(ctx, 10, ly);
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, y);
        jal(rdram, ctx, runtime, 0x1F76C8u);
        const uint64_t p = reg64(ctx, 2);
        setReg64(ctx, 4, x);
        setReg64(ctx, 5, y);
        jal(rdram, ctx, runtime, 0x1F76C8u);
        const uint64_t q = reg64(ctx, 2);
        setReg64(ctx, 4, p);
        setReg64(ctx, 5, q);
        jal(rdram, ctx, runtime, 0x1F7970u);
        retVoid(ctx);
        return;
    }
    if (hx <= hy)
    {
        if (hx < hy || lx < ly)
        {
            setReg64(ctx, 2, x); // |x| < |y|
            retVoid(ctx);
            return;
        }
        if (lx == ly)
        {
            zero();
            return;
        }
    }
    auto ilogb = [&](int32_t h, uint32_t l) {
        int32_t e;
        if (h < 0x00100000)
        {
            if (h == 0)
            {
                e = -1043;
                for (int32_t i = static_cast<int32_t>(l); i > 0; i = static_cast<int32_t>(static_cast<uint32_t>(i) << 1))
                    --e;
            }
            else
            {
                e = -1022;
                for (int32_t i = static_cast<int32_t>(static_cast<uint32_t>(h) << 11); i > 0;
                     i = static_cast<int32_t>(static_cast<uint32_t>(i) << 1))
                    --e;
            }
        }
        else
            e = (h >> 20) - 1023;
        return e;
    };
    int32_t ix = ilogb(hx, lx), iy = ilogb(hy, ly);
    auto normalise = [&](int32_t e, int32_t &h, uint32_t &l) {
        if (e >= -1022)
            h = static_cast<int32_t>(0x00100000u | (0x000FFFFFu & static_cast<uint32_t>(h)));
        else
        {
            const uint32_t n = static_cast<uint32_t>(-1022 - e);
            if (static_cast<int32_t>(n) < 32)
            {
                h = static_cast<int32_t>((static_cast<uint32_t>(h) << (n & 31)) | (l >> ((0u - n) & 31)));
                l <<= n & 31;
            }
            else
            {
                h = static_cast<int32_t>(l << (n & 31));
                l = 0;
            }
        }
    };
    normalise(ix, hx, lx);
    normalise(iy, hy, ly);
    for (int32_t n = ix - iy; n != 0; --n)
    {
        const int32_t hz = static_cast<int32_t>(static_cast<uint32_t>(hx) - static_cast<uint32_t>(hy) - (lx < ly ? 1u : 0u));
        const uint32_t lz = lx - ly;
        if (hz < 0)
        {
            hx = static_cast<int32_t>((static_cast<uint32_t>(hx) << 1) + (lx >> 31));
            lx <<= 1;
        }
        else
        {
            if ((static_cast<uint32_t>(hz) | lz) == 0)
            {
                zero();
                return;
            }
            hx = static_cast<int32_t>((static_cast<uint32_t>(hz) << 1) + (lz >> 31));
            lx = lz << 1;
        }
    }
    {
        const int32_t hz = static_cast<int32_t>(static_cast<uint32_t>(hx) - static_cast<uint32_t>(hy) - (lx < ly ? 1u : 0u));
        const uint32_t lz = lx - ly;
        if (hz >= 0)
        {
            hx = hz;
            lx = lz;
        }
    }
    if ((static_cast<uint32_t>(hx) | lx) == 0)
    {
        zero();
        return;
    }
    while (hx < 0x00100000)
    {
        hx = static_cast<int32_t>((static_cast<uint32_t>(hx) << 1) + (lx >> 31));
        lx <<= 1;
        --iy;
    }
    uint32_t high;
    if (iy >= -1022)
        high = (static_cast<uint32_t>(hx) - 0x00100000u) | (static_cast<uint32_t>(iy + 1023) << 20);
    else
    {
        const uint32_t n = static_cast<uint32_t>(-1022 - iy);
        if (static_cast<int32_t>(n) < 0x15)
        {
            lx = (lx >> (n & 31)) | (static_cast<uint32_t>(hx) << ((0u - n) & 31));
            high = static_cast<uint32_t>(hx >> (n & 31));
        }
        else if (static_cast<int32_t>(n) < 0x20)
        {
            lx = (static_cast<uint32_t>(hx) << ((0u - n) & 31)) | (lx >> (n & 31));
            high = sx;
        }
        else
        {
            lx = static_cast<uint32_t>(hx >> (n & 31));
            high = sx;
        }
    }
    setReg64(ctx, 2, (static_cast<uint64_t>(high | sx) << 32) | lx);
    retVoid(ctx);
}
