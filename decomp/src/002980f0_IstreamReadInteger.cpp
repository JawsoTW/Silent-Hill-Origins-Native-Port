// 0x2980F0 IstreamReadInteger(is, value, negative) (C++ library, istream's integer reader): reads an unsigned 64-bit
// number into *value and its sign into *negative (1 for '-', else 0); returns 1 when it read one.
//  - The stream must be good (ios state +0x1A zero; else the fail bit 2 is set and it returns 0). The tied stream
//    (+4) is flushed first (0x299680) and, with skipws (flags +0x10 bit 0), white space skipped (0x2997B0, 0 = fail).
//  - On the streambuf (ios +0): the first character after white space (0x2979C0); an optional '+' or '-' and white
//    space again. EOF there sets fail | eof (3) and returns 0.
//  - The base: dec / oct / hex from the basefield (flags & 0x70: 0x40 hex, 0x20 oct... see below), or with none set,
//    a leading 0 picks octal ("0x" / "0X" hexadecimal); a 0 at EOF gives 0 (returns 1). After "0x" EOF fails (3).
//    A 0 followed by something else puts that back (0x29B878) and goes on from the 0 in base 8.
//  - Digits 0-9, A-F, a-f (other characters count as 999) below the base: value = value * base (0x1F9390, 64-bit)
//    + digit, the next one by 0x29EEF8. The first character that isn't one is put back; with no digit at all the
//    fail bit is set and it returns 0. EOF after a digit returns 1.
// Basefield: 0x40 hex; else 0 after clearing 0x20 (that is: exactly 0x20) octal; any other value decimal.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2980F0, IstreamReadInteger, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    static const int kSave[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    for (int i = 0; i < 9; ++i)
        st<uint64_t>(rdram, frame.at(0x10u * i), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 9; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(0x10u * i)));
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x90)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t is = static_cast<uint32_t>(reg64(ctx, 4));
    const uint32_t value = static_cast<uint32_t>(reg64(ctx, 5));
    const uint32_t negative = static_cast<uint32_t>(reg64(ctx, 6));
    setReg64(ctx, 20, reg64(ctx, 5));
    setReg64(ctx, 18, reg64(ctx, 4));
    setReg64(ctx, 16, reg64(ctx, 6));
    const int64_t kEof = -1;
    auto setState = [&](uint8_t bits) {
        const uint32_t ios = g.ld32(is);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | bits));
    };
    auto character = [&]() { return static_cast<int64_t>(reg64(ctx, 2)); };

    // the sentry
    uint32_t ios = g.ld32(is);
    if (g.ld8(ios + 0x1Au) != 0)
    {
        setState(2);
        return finish(0);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        call(rdram, ctx, runtime, 0x299680u, {tie});
        ios = g.ld32(is);
    }
    if (g.ld64(ios + 0x10u) & 1u)
    {
        call(rdram, ctx, runtime, 0x2997B0u, {is});
        if (reg64(ctx, 2) == 0)
            return finish(0);
    }

    // the sign
    const uint32_t sb = g.ld32(g.ld32(is));
    setReg64(ctx, 17, sext(sb));
    setReg64(ctx, 19, 10);
    setReg64(ctx, 22, 0);
    call(rdram, ctx, runtime, 0x2979C0u, {sb});
    int64_t c = character();
    if (c == kEof)
    {
        setState(3);
        return finish(0);
    }
    g.st32(negative, 0);
    if (c == '+' || c == '-')
    {
        if (c == '-')
            g.st32(negative, 1);
        setReg64(ctx, 5, static_cast<uint64_t>(c));
        call(rdram, ctx, runtime, 0x2979C0u, {sb});
        c = character();
    }
    setReg64(ctx, 16, ~0ull);
    if (c == kEof)
    {
        setState(3);
        return finish(0);
    }

    // the base
    int32_t base = 10;
    const uint32_t basefield = static_cast<uint32_t>(g.ld64(g.ld32(is) + 0x10u)) & 0x70u;
    if (basefield == 0x40u)
        base = 16;
    else if (basefield != 0)
        base = (basefield ^ 0x20u) == 0 ? 8 : 10;
    else if (c == '0')
    {
        setReg64(ctx, 5, static_cast<uint64_t>(c));
        call(rdram, ctx, runtime, 0x29EEF8u, {sb});
        c = character();
        if (c == kEof)
        {
            g.st64(value, 0);
            return finish(1);
        }
        if (c == 'x' || c == 'X')
        {
            // (for 'X' the game has already shifted a1 << 24)
            setReg64(ctx, 5, c == 'x' ? static_cast<uint64_t>(c) : sext(static_cast<uint32_t>(c) << 24));
            base = 16;
            call(rdram, ctx, runtime, 0x29EEF8u, {sb});
            c = character();
            if (c == kEof)
            {
                setState(3);
                return finish(0);
            }
        }
        else
        {
            base = 8;
            call(rdram, ctx, runtime, 0x29B878u,
                 {sb, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(c))))});
            c = '0';
        }
    }
    g.st64(value, 0);
    setReg64(ctx, 19, sext(static_cast<uint32_t>(base)));
    setReg64(ctx, 30, 5);
    setReg64(ctx, 21, sext(static_cast<uint32_t>(base)));
    setReg64(ctx, 23, ~0ull);

    // the digits
    int32_t digits = 0;
    for (;;)
    {
        const int32_t c32 = static_cast<int32_t>(c);
        int32_t digit;
        if (static_cast<uint32_t>(c32 - 0x30) < 10u)
            digit = c32 - 0x30;
        else if (static_cast<uint32_t>(c32 - 0x41) < 6u)
            digit = c32 - 0x37;
        else
            digit = static_cast<uint64_t>(static_cast<int64_t>(c32 - 0x61)) > 5u ? 999 : c32 - 0x57;
        setReg64(ctx, 16, sext(static_cast<uint32_t>(digit)));
        if (digit >= base)
        {
            call(rdram, ctx, runtime, 0x29B878u,
                 {sb, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(c32))))});
            if (digits == 0)
            {
                setState(2);
                return finish(0);
            }
            return finish(1);
        }
        setReg64(ctx, 5, g.ld64(value));
        ++digits;
        setReg64(ctx, 22, sext(static_cast<uint32_t>(digits)));
        call(rdram, ctx, runtime, 0x1F9390u, {static_cast<uint32_t>(base)});
        g.st64(value, static_cast<uint64_t>(static_cast<int64_t>(digit)) + reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x29EEF8u, {sb});
        c = character();
        if (c == kEof)
            return finish(1);
    }
}
