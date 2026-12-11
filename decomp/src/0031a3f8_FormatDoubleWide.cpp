// 0x31A3F8 FormatDoubleWide (value as a 64-bit double, precision, format 'f' or 'e', strip, signOut): FormatDouble 0x3178C8 for
// 16-bit characters: writes into the static buffer 0x7290E8 (the digits start at the pointer kept in 0x729230) and
// returns it; NaN / infinity copy L"nan" / L"-inf" / L"inf" (0x6B1D08 / 0x6B1CF0 / 0x6B1D00, wcscpy 0x320D90); the
// carry is run through by 0x31A268 and the exponent written by 0x31A350
#include "decomp_d.h"

PS2X_DECOMP(0x31A3F8, FormatDoubleWide, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buffer = 0x7290E8u, outAt = 0x729230u;
    const uint64_t value0 = reg64(ctx, 4);
    const int32_t precision = static_cast<int32_t>(arg(ctx, 1));
    const uint32_t format = arg(ctx, 2) & 0xFFFF;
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
    auto at = [&](int32_t i) { return g.ld32(outAt) + static_cast<uint32_t>(i) * 2; }; // a character of the digits
    setReg(ctx, 6, low);
    if (((high >> 20) & 0x7FF) == 0x7FF)
    {
        uint32_t text;
        if ((high & 0xFFFFF) != 0 || low != 0)
            text = 0x6B1D08u; // L"nan"
        else if ((high & 0x80000000u) != 0)
            text = 0x6B1CF0u; // L"-inf"
        else
            text = 0x6B1D00u; // L"inf"
        jal(rdram, ctx, runtime, 0x320D90u, {buffer, text});
        ret(ctx, buffer);
        return;
    }
    int32_t digitsMore = precision; // s5
    int32_t n = 0;                  // digits written (s4)
    uint64_t value = value0;
    if (cmp(value, 0) < 0)
    {
        if (signOut != 0)
        {
            g.st16(signOut, '-');
            g.st32(outAt, buffer);
        }
        else
        {
            g.st16(buffer, '-');
            g.st32(outAt, buffer + 2);
        }
        value = d2(0x1F7660u, 0, value);
    }
    else
        g.st32(outAt, buffer);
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
            setReg(ctx, 8, static_cast<uint32_t>(n - 1));
            const int32_t digit = static_cast<int32_t>(static_cast<uint32_t>(d1(0x1F7CF8u, d2(0x31E958u, ipart, ten))));
            g.st16(at(n), static_cast<uint16_t>(digit + 0x30));
            ++n;
            const uint64_t asDouble = d1(0x1F7C40u, static_cast<uint64_t>(static_cast<int64_t>(digit)));
            ipart = d2(0x1F76C8u, d2(0x1F7660u, ipart, asDouble), tenth);
            if (cmp(ipart, one) < 0)
                break;
        }
        int32_t j = n - 1;
        if (j > 0)
        {
            int32_t i = 0;
            uint16_t a1 = 0, a2 = 0;
            do
            {
                const uint32_t pj = at(j), pi = at(i);
                --j;
                a2 = g.ld16(pj);
                ++i;
                a1 = g.ld16(pi);
                g.st16(pi, a2);
                g.st16(pj, a1);
            } while (i < j);
            setReg(ctx, 6, a2);
            setReg(ctx, 7, 0);
            setReg(ctx, 9, 0x730000u);
        }
        setReg(ctx, 8, static_cast<uint32_t>(j));
        exponent = n;
    }
    if (exponent == 0)
    {
        if (format == 'f')
        {
            n = 1;
            g.st16(at(0), '0');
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
    const int32_t length = last + 1; // s7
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
        g.st16(at(n), static_cast<uint16_t>(digit + 0x30));
        ++n;
    }
    if (!(cmp(value, half) < 0))
        ++digit;
    g.st16(at(n), static_cast<uint16_t>(digit + 0x30));
    ++n;
    if (!(last < n))
    {
        setReg(ctx, 6, 0x730000u);
        while (!(last < n))
        {
            g.st16(at(n), '0');
            ++n;
        }
    }
    if (jal(rdram, ctx, runtime, 0x31A268u, {g.ld32(outAt), static_cast<uint32_t>(length)}) == 0)
    {
        last = length; // the carry ran off the front
        ++exponent;
        g.st16(at(0), '1');
    }
    if (precision != 0)
    {
        int32_t point = 1;
        if (format == 'f' && !(exponent < 1))
            point = exponent;
        setReg(ctx, 7, static_cast<uint32_t>(point) * 2);
        if (point < last)
        {
            setReg(ctx, 6, 0x730000u);
            for (int32_t k = last; point < k; --k)
                g.st16(at(k), g.ld16(at(k) - 2));
        }
        g.st16(at(point), '.');
    }
    else
        --last;
    if (strip != 0)
    {
        while (last != 0 && g.ld16(at(last)) == '0')
            --last;
        if (g.ld16(at(last)) == '.')
            --last;
    }
    if (format == 'f')
    {
        g.st16(at(last) + 2, 0);
        ret(ctx, buffer);
        return;
    }
    ++last;
    g.st16(at(last), static_cast<uint16_t>(format));
    ++last;
    if (exponent >= 0)
    {
        if (exponent != 0)
            --exponent;
        g.st16(at(last), '+');
        if (exponent < 10)
        {
            ++last;
            g.st16(at(last), '0');
        }
    }
    else
    {
        g.st16(at(last), '-');
        if (!(exponent < -9))
        {
            ++last;
            g.st16(at(last), '0');
        }
        exponent = -exponent;
    }
    ++last;
    jal(rdram, ctx, runtime, 0x31A350u, {static_cast<uint32_t>(exponent), at(last), 10});
    ret(ctx, buffer);
}
