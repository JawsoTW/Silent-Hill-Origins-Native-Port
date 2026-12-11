// 0x3178C8 FormatDouble (value as a 64-bit double, precision, format 'f' or 'e', strip, signOut): writes the number into the
// static buffer 0x728F40 and returns it, all in soft float (__cmpdf2 0x1F7BF0, __subdf3 0x1F7660, __muldf3 0x1F76C8,
// __fixdfsi 0x1F7CF8, __floatsidf 0x1F7C40, floor 0x31E768, fmod 0x31E958): NaN / infinity copy "nan" / "inf" / "-inf"
// (0x6B1860..0x6B1870); a minus goes to signOut or the buffer; the integer digits (at most 0xA3) come from repeated fmod
// 10, the value is scaled to one digit for 'e' (exponent in s3), then precision digits more are taken while they are
// above the error bound (2^-54, times 10 each digit), the last rounded at 0.5 and the carry run through by 0x317740 (a
// new leading 1 when it overflows); a "." goes in, strip drops trailing zeros (and a lone "."), 'e' adds e+NN / e-NN
// (0x317828 writes the exponent)
#include "decomp_d.h"

PS2X_DECOMP(0x3178C8, FormatDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buffer = 0x728F40u;
    const uint64_t value0 = reg64(ctx, 4);
    const int32_t precision = static_cast<int32_t>(arg(ctx, 1));
    const int32_t format = static_cast<int8_t>(static_cast<uint8_t>(arg(ctx, 2)));
    const uint32_t strip = arg(ctx, 3), signOut = arg(ctx, 4);
    const Frame frame(ctx, 0xB0);
    const uint32_t high = static_cast<uint32_t>(value0 >> 32), low = static_cast<uint32_t>(value0);
    const uint64_t one = 0x3FF0000000000000ull, ten = 0x4024000000000000ull, tenth = 0x3FB999999999999Aull;
    const uint64_t half = 0x3FE0000000000000ull;
    auto d2 = [&](uint32_t fn, uint64_t a, uint64_t b) { // a soft-float call on two doubles
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto d1 = [&](uint32_t fn, uint64_t a) {
        setReg64(ctx, 4, a);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto cmp = [&](uint64_t a, uint64_t b) { return static_cast<int32_t>(static_cast<uint32_t>(d2(0x1F7BF0u, a, b))); };
    if (((high >> 20) & 0x7FF) == 0x7FF)
    {
        if ((high & 0xFFFFF) != 0 || low != 0)
            g.st32(buffer, g.ld32(0x6B1870u)); // "nan"
        else if ((high & 0x80000000u) != 0)
        {
            g.st32(buffer, g.ld32(0x6B1860u)); // "-inf"
            g.st8(buffer + 4, g.ld8(0x6B1864u));
        }
        else
            g.st32(buffer, g.ld32(0x6B1868u)); // "inf"
        ret(ctx, buffer);
        return;
    }
    int32_t digitsMore = precision; // s5
    int32_t n = 0;                  // digits written (s4)
    uint64_t value = value0;
    uint32_t out;                   // the digits start here (s6)
    setReg(ctx, 6, low);
    if (cmp(value, 0) < 0)
    {
        if (signOut != 0)
        {
            g.st8(signOut, '-');
            out = buffer;
        }
        else
        {
            g.st8(buffer, '-');
            out = buffer + 1;
        }
        value = d2(0x1F7660u, 0, value);
    }
    else
        out = buffer;
    int32_t exponent = 0; // s3
    if (cmp(value, one) >= 0)
    {
        // the integer digits, last first, then turned round
        uint64_t ipart = d1(0x31E768u, value);
        value = d2(0x1F7660u, value, ipart);
        for (;;)
        {
            if (!(n < 0xA3))
                break;
            setReg(ctx, 7, static_cast<uint32_t>(n - 1));
            const int32_t digit = static_cast<int32_t>(static_cast<uint32_t>(d1(0x1F7CF8u, d2(0x31E958u, ipart, ten))));
            g.st8(out + n, static_cast<uint8_t>(digit + 0x30));
            const uint64_t asDouble = d1(0x1F7C40u, static_cast<uint64_t>(static_cast<int64_t>(digit)));
            ++n;
            ipart = d2(0x1F76C8u, d2(0x1F7660u, ipart, asDouble), tenth);
            if (cmp(ipart, one) < 0)
                break;
        }
        int32_t j = n - 1;
        if (j > 0)
        {
            uint32_t a1 = out, a2 = out + static_cast<uint32_t>(j);
            int32_t i = 0;
            do
            {
                const uint8_t hi = g.ld8(a2), lo = g.ld8(a1);
                ++i;
                --j;
                g.st8(a1, hi);
                g.st8(a2, lo);
                ++a1;
                --a2;
            } while (i < j);
            setReg(ctx, 6, a2);
        }
        setReg(ctx, 7, static_cast<uint32_t>(j));
        exponent = n;
    }
    if (exponent == 0)
    {
        if (format == 'f')
        {
            g.st8(out, '0');
            n = 1;
        }
        else
        {
            if (cmp(value, 0) != 0)
                for (;;)
                {
                    // scale up to one digit before the point
                    value = d2(0x1F76C8u, value, ten);
                    if (cmp(value, one) >= 0 || exponent < -0x3FC)
                    {
                        --exponent;
                        break;
                    }
                    --exponent;
                }
            if (cmp(value, one) >= 0)
            {
                digitsMore = precision + 1;
                value = d2(0x1F76C8u, value, tenth);
            }
        }
    }
    int32_t last; // s1
    if (exponent < 0)
        last = digitsMore;
    else if (format != 'f')
        last = digitsMore + 1;
    else
        last = digitsMore + (exponent > 0 ? exponent : 1);
    const int32_t length = last + 1; // fp
    uint64_t bound = 0x3C90000000000000ull; // 2^-54
    int32_t digit;
    for (;;)
    {
        value = d2(0x1F76C8u, value, ten);
        digit = static_cast<int32_t>(static_cast<uint32_t>(d1(0x1F7CF8u, value)));
        const uint64_t asDouble = d1(0x1F7C40u, static_cast<uint64_t>(static_cast<int64_t>(digit)));
        value = d2(0x1F7660u, value, asDouble);
        bound = d2(0x1F76C8u, bound, ten);
        if (!(n < last) || cmp(value, bound) < 0 || cmp(value, d2(0x1F7660u, one, bound)) > 0)
            break;
        g.st8(out + n, static_cast<uint8_t>(digit + 0x30));
        ++n;
    }
    if (!(cmp(value, half) < 0))
        ++digit;
    g.st8(out + n, static_cast<uint8_t>(digit + 0x30));
    ++n;
    while (!(last < n))
    {
        g.st8(out + n, '0');
        ++n;
    }
    if (jal(rdram, ctx, runtime, 0x317740u, {out, static_cast<uint32_t>(length)}) == 0)
    {
        g.st8(out, '1'); // the carry ran off the front
        last = length;
        ++exponent;
    }
    if (precision != 0)
    {
        int32_t point = 1;
        if (format == 'f' && !(exponent < 1))
            point = exponent;
        for (int32_t k = last; point < k; --k)
            g.st8(out + k, g.ld8(out + k - 1));
        g.st8(out + point, '.');
    }
    else
        --last;
    if (strip != 0)
    {
        while (last != 0 && static_cast<int8_t>(g.ld8(out + last)) == '0')
            --last;
        if (static_cast<int8_t>(g.ld8(out + last)) == '.')
            --last;
    }
    if (format == 'f')
    {
        g.st8(out + last + 1, 0);
        ret(ctx, buffer);
        return;
    }
    ++last;
    g.st8(out + last, static_cast<uint8_t>(format));
    ++last;
    if (exponent >= 0)
    {
        if (exponent != 0)
            --exponent;
        g.st8(out + last, '+');
        if (exponent < 10)
        {
            ++last;
            g.st8(out + last, '0');
        }
    }
    else
    {
        g.st8(out + last, '-');
        if (!(exponent < -9))
        {
            ++last;
            g.st8(out + last, '0');
        }
        exponent = -exponent;
    }
    ++last;
    jal(rdram, ctx, runtime, 0x317828u, {static_cast<uint32_t>(exponent), out + last, 10});
    ret(ctx, buffer);
}
