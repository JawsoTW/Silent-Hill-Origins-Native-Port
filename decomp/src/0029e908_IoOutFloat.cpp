// 0x29E908 IoOutFloat(value, sb, type, width, precision, flags, signMode, fill) (libio _IO_outfloat): prints a double
// (in a0 as 64 bits) to the streambuf the way printf's %e / %f / %g would, and returns the count of characters
// written, or -1 when a write falls short.
//  - type 'f': dtoa mode 3. 'e' / 'E': mode 2 with one more digit (unless precision is 999, "not given"), the
//    exponent letter is the type. 'g' / 'G': mode 2, exponent letter 'e' / 'E', precision 0 counts as 1, and
//    without showpoint (flags 0x100) trailing zeros are dropped. Precision 999 makes any mode but 3 mode 0
//    (shortest). Another type leaves the mode as it was in s4 (the caller's), as the game does.
//  - The digits come from dtoa (0x2A1970: digits, decimal point position, sign, end). For %e, and for %g when the
//    exponent is below -4 or not below the precision, the exponent goes into a small buffer on the stack (letter,
//    sign, two or more digits) and the decimal point is put after the first digit. 9999 (inf / nan) prints the
//    digits as they are.
//  - The sign character: '-' when negative; else '+' for signMode '+', ' ' for any other non-zero signMode, none
//    for 0. Width padding with fill by padn (0x29E550): before everything, after the sign (internal, flags & 0xE
//    == 8) or after everything (left, 2). Then the integer part (zeros added up to the point), the point (when
//    showpoint or digits follow), leading zeros for a point position <= 0, the other digits, the trailing zeros
//    for the precision, the exponent. Characters by 0x29EF40, strings by xsputn (vtable +0x50, slot +0x34).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x29E908, IoOutFloat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xF0);
    static const int kSave[10] = {16, 17, 18, 19, 20, 21, 22, 23, 30, 31};
    for (int i = 0; i < 10; ++i)
        st<uint64_t>(rdram, frame.at(0x50u + 0x10u * i), reg64(ctx, kSave[i]));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 10; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(0x50u + 0x10u * i)));
        ctx->pc = reg(ctx, 31);
    };
    const uint64_t value = reg64(ctx, 4);
    const uint32_t sb = static_cast<uint32_t>(reg64(ctx, 5));
    int32_t type = static_cast<int32_t>(reg64(ctx, 6));
    const int32_t width = static_cast<int32_t>(reg64(ctx, 7));
    int32_t precision = static_cast<int32_t>(reg64(ctx, 8));
    const uint32_t flags = static_cast<uint32_t>(reg64(ctx, 9));
    const int32_t signMode = static_cast<int32_t>(reg64(ctx, 10));
    const uint32_t fill = static_cast<uint32_t>(reg64(ctx, 11));
    // the locals the game keeps on the stack
    const uint32_t decptAt = frame.at(0x10), negativeAt = frame.at(0x14), endAt = frame.at(0x18);
    const int32_t padKind = static_cast<int32_t>(flags & 0xEu);
    int32_t showDot = (static_cast<int32_t>(flags) >> 8) & 1;
    g.st32(frame.at(0x1C), static_cast<uint32_t>(width));
    g.st32(frame.at(0x20), static_cast<uint32_t>(signMode));
    g.st32(frame.at(0x24), fill);
    g.st32(frame.at(0x28), static_cast<uint32_t>(padKind));

    uint64_t mode = reg64(ctx, 20); // s4 (all 64 bits): set by the types below only
    int32_t skipZeroes = 0;
    int32_t exponentLetter = 0;
    switch (type)
    {
    case 'f':
        mode = 3;
        break;
    case 'e':
    case 'E':
        if (precision != 999)
            precision = precision + 1;
        exponentLetter = type;
        mode = 2;
        break;
    case 'g':
    case 'G':
        exponentLetter = type == 'g' ? 'e' : 'E';
        skipZeroes = (flags & 0x100u) ? 0 : 1;
        if (precision == 0)
            precision = 1;
        type = 'g';
        mode = 2;
        break;
    default:
        break;
    }
    if (precision == 999 && mode != 3)
        mode = 0;

    // dtoa(value, mode, precision, &decpt, &negative, &end), skipZeroes kept over the call in the frame (sq / lq)
    setReg64(ctx, 10, static_cast<uint64_t>(skipZeroes));
    std::memcpy(rdram + frame.at(0x40), &ctx->r[10], 16);
    setReg64(ctx, 4, value);
    setReg64(ctx, 5, mode);
    setReg64(ctx, 6, sext(static_cast<uint32_t>(precision)));
    setReg64(ctx, 7, sext(decptAt));
    setReg64(ctx, 8, sext(negativeAt));
    setReg64(ctx, 9, sext(endAt));
    call(rdram, ctx, runtime, 0x2A1970u);
    const uint32_t digits = reg(ctx, 2);
    g.st32(frame.at(0x30), digits);
    std::memcpy(&ctx->r[10], rdram + frame.at(0x40), 16);
    const int32_t ndigits = static_cast<int32_t>(g.ld32(endAt) - digits);
    if (mode == 0)
        precision = ndigits;

    // the exponent, written backwards to end at sp+0xC
    const uint32_t exponentEnd = frame.at(0xC);
    uint32_t exponent = exponentEnd;
    bool useExponent = false;
    if (mode != 3)
    {
        const int32_t decpt = static_cast<int32_t>(g.ld32(decptAt));
        if (decpt != 9999)
        {
            int32_t e = decpt - 1;
            setReg64(ctx, 4, sext(static_cast<uint32_t>(e)));
            if (type == 'g' || type == 'F')
                useExponent = e < -4 || !(e < precision);
            else
                useExponent = true;
            if (useExponent)
            {
                uint32_t signChar = '+';
                if (e < 0)
                {
                    signChar = '-';
                    e = static_cast<int32_t>(0u - static_cast<uint32_t>(e));
                }
                int32_t quotient;
                for (;;)
                {
                    quotient = e / 10;
                    g.st8(--exponent, static_cast<uint8_t>(e % 10 + '0'));
                    e = quotient;
                    if (quotient < 10)
                        break;
                }
                g.st8(--exponent, static_cast<uint8_t>(quotient + '0'));
                g.st8(--exponent, static_cast<uint8_t>(signChar));
                g.st8(--exponent, static_cast<uint8_t>(exponentLetter));
                // the registers the loop leaves (a fake callee hashes them)
                setReg64(ctx, 4, sext(static_cast<uint32_t>(quotient)));
                setReg64(ctx, 6, sext(static_cast<uint32_t>(quotient)));
                setReg64(ctx, 7, 10);
                setReg64(ctx, 8, 0);
                setReg64(ctx, 9, signChar);
            }
        }
        if (mode == 1)
            precision = 1;
    }
    const int32_t exponentLength = static_cast<int32_t>(exponentEnd - exponent);
    if (exponentLength != 0)
        g.st32(decptAt, 1);
    int32_t decpt = static_cast<int32_t>(g.ld32(decptAt));
    if (decpt == 9999)
    {
        g.st32(decptAt, static_cast<uint32_t>(ndigits));
        precision = 0;
        showDot = 0;
        decpt = ndigits;
    }

    // trailing zeros for the precision
    int32_t zeros = 0;
    if (!skipZeroes)
    {
        if (type == 'f')
            zeros = decpt < ndigits ? precision - (ndigits - decpt) : precision;
        else
        {
            zeros = precision - ndigits;
            if (exponentLength == 0 && !(decpt < ndigits))
                zeros = precision - decpt;
        }
        if (zeros < 0)
            zeros = 0;
    }
    if (zeros != 0 || decpt < ndigits)
        showDot = 1;
    g.st32(frame.at(0x2C), static_cast<uint32_t>(showDot));

    int32_t signChar;
    const int32_t negative = static_cast<int32_t>(g.ld32(negativeAt));
    if (signMode == 0)
        signChar = negative ? '-' : 0;
    else
        signChar = negative ? '-' : signMode == '+' ? '+' : ' ';
    setReg64(ctx, 5, sext(static_cast<uint32_t>(signMode)));

    int32_t length = zeros + ndigits + showDot + exponentLength + (signChar != 0 ? 1 : 0);
    if (ndigits < decpt)
        length = length + (decpt - ndigits);
    else if (decpt <= 0)
        length = length + 1 - decpt;
    const int32_t padding = length < width ? width - length : 0;
    setReg64(ctx, 5, sext(static_cast<uint32_t>(padKind)));

    int32_t count = 0;
    auto padn = [&](uint32_t c, int32_t n) {
        call(rdram, ctx, runtime, 0x29E550u, {sb, c, static_cast<uint32_t>(n)});
        return static_cast<int64_t>(reg64(ctx, 2)) == n;
    };
    auto putc = [&](uint32_t c) {
        call(rdram, ctx, runtime, 0x29EF40u, {c, sb});
        return static_cast<int64_t>(reg64(ctx, 2)) >= 0;
    };
    auto sputn = [&](uint32_t from, int32_t n) {
        const uint32_t vtable = g.ld32(sb + 0x50u);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x34u), {sb, from, static_cast<uint32_t>(n)});
        return static_cast<int64_t>(reg64(ctx, 2)) == n;
    };

    if (padding > 0 && padKind != 2 && padKind != 8)
    {
        count = padding;
        if (!padn(fill, padding))
            return finish(~0ull);
    }
    if (signChar != 0)
    {
        if (!putc(static_cast<uint32_t>(signChar)))
            return finish(~0ull);
        ++count;
    }
    if (padKind == 8 && padding > 0)
    {
        count += padding;
        if (!padn(fill, padding))
            return finish(~0ull);
    }
    decpt = static_cast<int32_t>(g.ld32(decptAt));
    if (decpt > 0)
    {
        if (ndigits < decpt)
        {
            count += ndigits;
            if (!sputn(digits, ndigits))
                return finish(~0ull);
            const int32_t more = static_cast<int32_t>(g.ld32(decptAt)) - ndigits;
            count += more;
            if (!padn('0', more))
                return finish(~0ull);
        }
        else
        {
            count += decpt;
            if (!sputn(digits, decpt))
                return finish(~0ull);
        }
        if (g.ld32(frame.at(0x2C)) != 0)
        {
            if (!putc('.'))
                return finish(~0ull);
            const int32_t point = static_cast<int32_t>(g.ld32(decptAt));
            ++count;
            if (point < ndigits)
            {
                const int32_t rest = ndigits - point;
                count += rest;
                if (!sputn(digits + static_cast<uint32_t>(point), rest))
                    return finish(~0ull);
            }
        }
    }
    else
    {
        if (!putc('0'))
            return finish(~0ull);
        ++count;
        if (g.ld32(frame.at(0x2C)) != 0)
        {
            if (!putc('.'))
                return finish(~0ull);
            ++count;
            const int32_t leading = static_cast<int32_t>(0u - g.ld32(decptAt));
            count += leading;
            if (!padn('0', leading))
                return finish(~0ull);
            count += ndigits;
            if (!sputn(digits, ndigits))
                return finish(~0ull);
        }
    }
    count += zeros;
    if (!padn('0', zeros))
        return finish(~0ull);
    if (exponentLength != 0)
    {
        count += exponentLength;
        if (!sputn(exponent, exponentLength))
            return finish(~0ull);
    }
    if (padKind == 2 && padding > 0)
    {
        count += padding;
        if (!padn(fill, padding))
            return finish(~0ull);
    }
    return finish(sext(static_cast<uint32_t>(count)));
}
