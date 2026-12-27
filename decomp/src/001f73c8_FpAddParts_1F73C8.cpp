// 0x1F73C8 FpAddParts(a, b, tmp): libgcc fp-bit _fpadd_parts for doubles, on unpacked numbers (class +0: 0/1 NaN,
// 2 zero, 3 normal, 4 infinity; sign +4; exponent +8; 64-bit fraction +0x10). NaNs and infinities come back as
// they are (opposite infinities give the NaN at 0x701A08), zeros give the other operand (two zeros: a's copy with
// the signs anded). Otherwise the smaller operand's fraction is shifted right (keeping a sticky bit; dropped past
// 64 places), the fractions added or subtracted by sign, and the result normalised into tmp, which is returned.
#include "ps2x_decomp.h"
#include "ps2x_br64_10804.h" // port 10804

PS2X_DECOMP(0x1F73C8, FpAddParts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), tmp = arg(ctx, 2);
    const uint32_t aClass = g.ld32(a), bClass = g.ld32(b);
    if (aClass < 2u) // a NaN
    {
        ret(ctx, a);
        return;
    }
    if (bClass < 2u)
    {
        ret(ctx, b);
        return;
    }
    if (aClass == 4u) // infinity
    {
        if (bClass == 4u && g.ld32(a + 4u) != g.ld32(b + 4u))
            ret(ctx, 0x701A08u); // __thenan_df: inf - inf
        else
            ret(ctx, a);
        return;
    }
    if (bClass == 4u)
    {
        ret(ctx, b);
        return;
    }
    if (bClass == 2u) // b is zero
    {
        if (aClass != 2u)
        {
            ret(ctx, a);
            return;
        }
        g.st64(tmp, g.ld64(a));
        g.st64(tmp + 8u, g.ld64(a + 8u));
        g.st64(tmp + 0x10u, g.ld64(a + 0x10u));
        g.st32(tmp + 4u, g.ld32(a + 4u) & g.ld32(b + 4u));
        ret(ctx, tmp);
        return;
    }
    if (aClass == 2u)
    {
        ret(ctx, b);
        return;
    }

    int32_t aExp = static_cast<int32_t>(g.ld32(a + 8u));
    int32_t bExp = static_cast<int32_t>(g.ld32(b + 8u));
    uint64_t aFrac = g.ld64(a + 0x10u), bFrac = g.ld64(b + 0x10u);
    const uint32_t aSign = g.ld32(a + 4u), bSign = g.ld32(b + 4u);
    int32_t diff = static_cast<int32_t>(static_cast<uint32_t>(aExp) - static_cast<uint32_t>(bExp));
    if (diff < 0)
        diff = static_cast<int32_t>(0u - static_cast<uint32_t>(diff));
    int32_t exp;
    if (diff < 64)
    {
        while (bExp < aExp)
        {
            bFrac = (bFrac >> 1) | (bFrac & 1u);
            ++bExp;
        }
        if (aExp < bExp)
        {
            for (uint32_t n = static_cast<uint32_t>(bExp - aExp); n != 0; --n)
                aFrac = (aFrac >> 1) | (aFrac & 1u);
            exp = bExp;
        }
        else
            exp = aExp;
    }
    else if (bExp < aExp)
    {
        bFrac = 0;
        exp = aExp;
    }
    else
    {
        exp = bExp;
        aFrac = 0;
    }

    uint64_t frac;
    if (aSign == bSign)
    {
        frac = aFrac + bFrac;
        g.st32(tmp + 4u, aSign);
        g.st32(tmp + 8u, static_cast<uint32_t>(exp));
        g.st64(tmp + 0x10u, frac);
    }
    else
    {
        const uint64_t d = aSign != 0 ? bFrac - aFrac : aFrac - bFrac;
        g.st32(tmp + 8u, static_cast<uint32_t>(exp));
        // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz tests only the low 32 bits of the 64-bit difference
        if (br64(d) < 0)
        {
            g.st64(tmp + 0x10u, 0u - d);
            g.st32(tmp + 4u, 1u);
        }
        else
        {
            g.st64(tmp + 0x10u, d);
            g.st32(tmp + 4u, 0u);
        }
        frac = g.ld64(tmp + 0x10u);
        // normalise: while 0 < fraction < IMPLICIT_1, shift left
        while (frac - 1u <= 0x0FFFFFFFFFFFFFFEull)
        {
            frac <<= 1;
            g.st64(tmp + 0x10u, frac);
            g.st32(tmp + 8u, g.ld32(tmp + 8u) - 1u);
        }
    }
    g.st32(tmp, 3u); // CLASS_NUMBER
    if (frac > 0x1FFFFFFFFFFFFFFFull) // past IMPLICIT_2
    {
        g.st64(tmp + 0x10u, (frac >> 1) | (frac & 1u));
        g.st32(tmp + 8u, g.ld32(tmp + 8u) + 1u);
    }
    ret(ctx, tmp);
}
