// 0x298A78 OstreamWriteInteger(os, value, sign) (C++ library, ostream's integer writer): writes the unsigned 64-bit
// value with the stream's format. sign < 0 writes a '-'; sign > 0 with showpos (flags 0x400) a '+', decimal only.
//  - The digits go backwards into a buffer on the stack ending at sp+0x22: octal (basefield 0x20; showbase 0x80 puts
//    a '0' in front unless the first digit is one), hex (0x40; digits from 0x6AD800 "0..9A..F" with uppercase 0x200,
//    else 0x6AD818; showbase gives the prefix "0X" / "0x" that follows each table), else decimal (64-bit / and %
//    by 10 through 0x1F6C28 / 0x3299C8 while the value is over 32 bits, then a 32-bit divu loop).
//  - Padding: width (ios +8, cleared) minus the length (digits + sign + prefix), with the fill character (+0x18),
//    by padn (0x29E550): before everything (right), between sign/prefix and the digits (internal, adjustfield 8)
//    or after (left, 2). The sign goes out by 0x29EF40, the prefix and digits by the streambuf's xsputn (vtable
//    +0x50, slot +0x34). A short write sets badbit (4).
//  - At the end (also after a failure) unitbuf / stdio (flags & 0x6000) flush through 0x299960(os); v0 is that
//    call's result, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x298A78, OstreamWriteInteger, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xE0);
    static const int kSave[10] = {16, 17, 18, 19, 20, 21, 22, 23, 30, 31};
    for (int i = 0; i < 10; ++i)
        st<uint64_t>(rdram, frame.at(0x40u + 0x10u * i), reg64(ctx, kSave[i]));
    auto finish = [&]() {
        for (int i = 0; i < 10; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(0x40u + 0x10u * i)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t os = static_cast<uint32_t>(reg64(ctx, 4));
    uint64_t value = reg64(ctx, 5);
    const int32_t sign = static_cast<int32_t>(reg64(ctx, 6));
    const uint32_t ios = g.ld32(os);
    // locals: the prefix (+0x30, +0x34) and whether a '+' goes out (+0x38)
    const uint32_t prefixAt = frame.at(0x30), prefixLengthAt = frame.at(0x34), showPosAt = frame.at(0x38);
    g.st32(prefixAt, 0x6AD7F8u);
    g.st32(prefixLengthAt, 0);
    g.st32(showPosAt, 0);
    const uint32_t end = frame.at(0x22);
    uint32_t digits = end;
    const uint64_t flags = g.ld64(ios + 0x10u);
    const uint32_t basefield = static_cast<uint32_t>(flags) & 0x70u;
    if (basefield == 0x20u)
    {
        uint8_t last;
        do
        {
            last = static_cast<uint8_t>('0' + (value & 7u));
            g.st8(--digits, last);
            value >>= 3;
        } while (value != 0);
        if ((g.ld64(ios + 0x10u) & 0x80u) && last != '0')
            g.st8(--digits, '0');
    }
    else if (basefield == 0x40u)
    {
        const uint32_t table = (flags & 0x200u) ? 0x6AD800u : 0x6AD818u;
        do
        {
            g.st8(--digits, g.ld8(table + static_cast<uint32_t>(value & 0xFu)));
            value >>= 4;
        } while (value != 0);
        if (g.ld64(ios + 0x10u) & 0x80u)
        {
            g.st32(prefixAt, table + 0x10u);
            g.st32(prefixLengthAt, 2);
        }
    }
    else
    {
        while (value > 0xFFFFFFFFull)
        {
            setReg64(ctx, 4, value);
            setReg64(ctx, 5, 10);
            call(rdram, ctx, runtime, 0x3299C8u); // value % 10
            g.st8(--digits, static_cast<uint8_t>(reg64(ctx, 2) + '0'));
            setReg64(ctx, 4, value);
            setReg64(ctx, 5, 10);
            call(rdram, ctx, runtime, 0x1F6C28u); // value / 10
            value = reg64(ctx, 2);
        }
        uint32_t low = static_cast<uint32_t>(value);
        do
        {
            g.st8(--digits, static_cast<uint8_t>('0' + low % 10u));
            low /= 10u;
        } while (low != 0);
        setReg64(ctx, 4, 10);
        setReg64(ctx, 5, 0);
        if (sign > 0)
            g.st32(showPosAt, (g.ld64(ios + 0x10u) & 0x400u) ? 1u : 0u);
    }

    // the length and the padding
    const int32_t showPos = static_cast<int32_t>(g.ld32(showPosAt));
    const int32_t count = static_cast<int32_t>(end - digits);
    int32_t length = count + showPos;
    if (sign < 0)
        length = length + 1;
    const int32_t width = static_cast<int32_t>(g.ld32(ios + 8u));
    const uint64_t flagsNow = g.ld64(ios + 0x10u);
    setReg64(ctx, 6, flagsNow);
    setReg64(ctx, 5, sext(static_cast<uint32_t>(count + showPos + 1)));
    const uint32_t adjust = static_cast<uint32_t>(flagsNow) & 0xEu;
    const uint32_t fill = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(ios + 0x18u))));
    length += static_cast<int32_t>(g.ld32(prefixLengthAt));
    g.st32(ios + 8u, 0);
    const int32_t padding = width < length ? 0 : width - length;
    const uint32_t sb = g.ld32(ios);

    auto badbit = [&]() {
        const uint32_t now = g.ld32(os);
        g.st8(now + 0x1Au, static_cast<uint8_t>(g.ld8(now + 0x1Au) | 4u));
    };
    auto flushIfAsked = [&]() {
        const uint64_t f = g.ld64(g.ld32(os) + 0x10u) & 0x6000u;
        setReg64(ctx, 2, f);
        if (f != 0)
            call(rdram, ctx, runtime, 0x299960u, {os});
        return finish();
    };
    auto pad = [&]() {
        call(rdram, ctx, runtime, 0x29E550u, {sb, fill, static_cast<uint32_t>(padding)});
        return static_cast<int64_t>(reg64(ctx, 2)) >= padding;
    };
    auto xsputn = [&](uint32_t from, uint32_t n) {
        const uint32_t vtable = g.ld32(sb + 0x50u);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x34u), {sb, from, n});
        return static_cast<int64_t>(reg64(ctx, 2));
    };

    if (padding > 0 && adjust != 2u && adjust != 8u && !pad())
    {
        badbit();
        return flushIfAsked();
    }
    if (sign < 0 || showPos != 0)
    {
        call(rdram, ctx, runtime, 0x29EF40u, {sign >= 0 ? static_cast<uint32_t>('+') : static_cast<uint32_t>('-'), sb});
        if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
        {
            badbit();
            return flushIfAsked();
        }
    }
    const uint32_t prefixLength = g.ld32(prefixLengthAt);
    if (prefixLength != 0 && xsputn(g.ld32(prefixAt), prefixLength) == 0)
    {
        badbit();
        return flushIfAsked();
    }
    if (adjust == 8u && padding > 0 && !pad())
    {
        badbit();
        return flushIfAsked();
    }
    if (xsputn(digits, static_cast<uint32_t>(count)) != count)
    {
        badbit();
        return flushIfAsked();
    }
    if (adjust == 2u && padding > 0 && !pad())
    {
        badbit();
        return flushIfAsked();
    }
    return flushIfAsked();
}
