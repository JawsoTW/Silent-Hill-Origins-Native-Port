// 0x29D6D0 IoVfscanf(fp, format, args, errp) (libio _IO_vfscanf, the BSD scanf engine): reads from the streambuf
// fp as the format says and stores through the argument list (8-byte slots: a pointer in each). Returns the number
// of fields assigned, -1 when input ended before the first one (or for a "%" at the end of the format). *errp, when
// given, gets 2 on a failure and 1 when end of file was seen.
//  - White space in the format skips white space (getc 0x29EEF8, the first other character put back by ungetc
//    0x29EEC8); another ordinary character (or "%%") must match the next input character.
//  - A conversion: '*' (suppress, 8, only first), a width (digits, 0x40), 'h' (4) / 'l' (1) / 'L' (2) after only
//    those; then d i o u x X p D O (integers through strtol 0x31E6B0 / strtoul 0x317200: base 10 / 0 / 8 / 10 / 16
//    / 16), e E f F g (floats, strtod 0x2A0800, float by 0x1F7E60), s, [ (class table by 0x29E448), c, n (the
//    count read so far). Any other character converts like %d (long for an upper-case one).
//  - Before a conversion the input must not be at end of file (__underflow 0x29C9D0), and white space is skipped
//    except for [ and c. %c with suppress skips characters in blocks (the read area, then __underflow); without
//    reads them by the streambuf's xsgetn (vtable +0x50, slot +0x3C).
//  - Numbers are collected into a 350-byte buffer on the stack (width 1-349) as the BSD code does: prefix "0x"
//    only as the 2nd character with the prefix flag (0x100), base 0 becoming 8 on a leading 0 (basefix table
//    0x682648), an exponent only after digits; a bad end is pushed back.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x29D6D0, IoVfscanf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x320);
    static const int kSave[10] = {16, 17, 18, 19, 20, 21, 22, 23, 30, 31};
    for (int i = 0; i < 10; ++i)
        st<uint64_t>(rdram, frame.at(0x280u + 0x10u * i), reg64(ctx, kSave[i]));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        for (int i = 0; i < 10; ++i)
            setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(0x280u + 0x10u * i)));
        ctx->pc = reg(ctx, 31);
    };
    // flags
    const uint32_t kLong = 1, kLongDouble = 2, kShort = 4, kSuppress = 8, kPointer = 0x10, kNoSkip = 0x20,
                   kWidth = 0x40, kSignOk = 0x40, kNoDigits = 0x80, kPrefixOk = 0x100, kDotOk = 0x100,
                   kNonZeroDigits = 0x200, kExponentOk = 0x200;
    enum { kChar, kClass, kString, kInt, kFloat };
    const uint32_t kCtype = 0x6B11D1u; // newlib's _ctype_ + 1: 1 upper, 8 space
    const uint32_t kStrtol = 0x31E6B0u, kStrtoul = 0x317200u, kBasefix = 0x682648u;
    const int64_t kEof = -1;

    const uint32_t fp = reg(ctx, 4);
    uint32_t format = reg(ctx, 5);
    uint32_t args = reg(ctx, 6);
    const uint32_t errp = reg(ctx, 7);
    const uint32_t classTable = frame.at(0), buffer = frame.at(0x100);
    // the counters live in the frame, as the game keeps them
    const uint32_t errpAt = frame.at(0x260), assignedAt = frame.at(0x264), readAt = frame.at(0x268),
                   baseAt = frame.at(0x26C), convertAt = frame.at(0x270), eofAt = frame.at(0x274);
    g.st32(errpAt, errp);
    g.st32(baseAt, 0);
    g.st32(convertAt, 0);
    g.st32(eofAt, 0);
    g.st32(assignedAt, 0);
    g.st32(readAt, 0);
    auto bump = [&](uint32_t at, uint32_t by) { g.st32(at, g.ld32(at) + by); };
    auto isSpace = [&](uint32_t c) { return (g.ld8(kCtype + c) & 8u) != 0; };
    auto readPtr = [&]() { return g.ld32(fp + 4u); };
    auto setReadPtr = [&](uint32_t p) { g.st32(fp + 4u, p); };
    auto getc = [&]() {
        call(rdram, ctx, runtime, 0x29EEF8u, {fp});
        return static_cast<int64_t>(reg64(ctx, 2));
    };
    auto ungetc = [&](uint32_t c) { call(rdram, ctx, runtime, 0x29EEC8u, {c, fp}); };
    // the read pointer as the game loads it, into a1 (a callee may see it there)
    auto loadPtr = [&]() {
        const uint32_t p = readPtr();
        setReg64(ctx, 5, sext(p));
        return p;
    };
    auto underflowIsEof = [&]() {
        call(rdram, ctx, runtime, 0x29C9D0u, {fp});
        return static_cast<int64_t>(reg64(ctx, 2)) == kEof;
    };
    // the next character without taking it: -1 at end of file (refills through __underflow)
    auto peek = [&]() -> int64_t {
        const uint32_t p = loadPtr();
        if (p < g.ld32(fp + 8u))
            return g.ld8(p);
        if (underflowIsEof())
            return kEof;
        return g.ld8(loadPtr());
    };
    // take the character at the read pointer (a1 holds it) and look at the next one
    auto advancePeek = [&]() -> int64_t {
        const uint32_t after = readPtr() + 1u;
        setReadPtr(after);
        if (after < g.ld32(fp + 8u))
            return g.ld8(loadPtr());
        if (underflowIsEof())
            return kEof;
        return g.ld8(loadPtr());
    };
    auto nextArg = [&]() {
        args += 8u;
        return g.ld32(args - 8u);
    };

    // the endings
    auto done = [&]() {
        if (errp != 0 && g.ld32(eofAt) != 0)
            g.st32(errp, g.ld32(errp) | 1u);
        return finish(sext(g.ld32(assignedAt)));
    };
    auto matchFailure = [&]() {
        if (errp != 0)
            g.st32(errp, g.ld32(errp) | 2u);
        return done();
    };
    auto eofFailure = [&]() {
        bump(eofAt, 1);
        if (g.ld32(assignedAt) == 0)
            g.st32(assignedAt, 0xFFFFFFFFu);
        return matchFailure();
    };

    for (;;)
    {
        uint32_t c = g.ld8(format++);
        if (c == 0)
            return done();
        if (isSpace(c))
        {
            for (;;)
            {
                const int64_t n = getc();
                if (n == kEof)
                {
                    bump(eofAt, 1);
                    break;
                }
                if (!isSpace(static_cast<uint32_t>(n)))
                {
                    ungetc(static_cast<uint32_t>(n));
                    break;
                }
                bump(readAt, 1);
            }
            continue;
        }
        uint64_t width = 0;
        uint32_t flags = 0;
        int type;
        bool literal = c != '%';
        if (!literal)
        {
            bool again = true;
            while (again)
            {
                again = false;
                c = g.ld8(format++);
                switch (c)
                {
                case '%':
                    literal = true;
                    break;
                case '*':
                    if (flags != 0)
                        return matchFailure(); // control failure
                    flags = kSuppress;
                    again = true;
                    break;
                case 'l':
                case 'L':
                case 'h':
                    if (flags & ~(kSuppress | kWidth))
                        return matchFailure();
                    flags |= c == 'l' ? kLong : c == 'L' ? kLongDouble : kShort;
                    again = true;
                    break;
                case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                    if (flags & ~(kSuppress | kWidth))
                        return matchFailure();
                    flags |= kWidth;
                    width = width * 10u + c - '0';
                    again = true;
                    break;
                case 'D':
                    flags |= kLong;
                    [[fallthrough]];
                case 'd':
                    type = kInt;
                    g.st32(convertAt, kStrtol);
                    g.st32(baseAt, 10);
                    break;
                case 'i':
                    type = kInt;
                    g.st32(convertAt, kStrtol);
                    g.st32(baseAt, 0);
                    break;
                case 'O':
                    flags |= kLong;
                    [[fallthrough]];
                case 'o':
                    type = kInt;
                    g.st32(convertAt, kStrtoul);
                    g.st32(baseAt, 8);
                    break;
                case 'u':
                    type = kInt;
                    g.st32(convertAt, kStrtoul);
                    g.st32(baseAt, 10);
                    break;
                case 'X':
                case 'x':
                    flags |= kPrefixOk;
                    type = kInt;
                    g.st32(convertAt, kStrtoul);
                    g.st32(baseAt, 16);
                    break;
                case 'E': case 'F': case 'e': case 'f': case 'g':
                    type = kFloat;
                    break;
                case 's':
                    type = kString;
                    break;
                case '[':
                    format = call(rdram, ctx, runtime, 0x29E448u, {classTable, format});
                    flags |= kNoSkip;
                    type = kClass;
                    break;
                case 'c':
                    flags |= kNoSkip;
                    type = kChar;
                    break;
                case 'p':
                    flags |= kPointer | kPrefixOk;
                    type = kInt;
                    g.st32(convertAt, kStrtoul);
                    g.st32(baseAt, 16);
                    break;
                case 'n':
                {
                    if (flags & kSuppress)
                        break;
                    const uint32_t to = nextArg(), count = g.ld32(readAt);
                    if (flags & kShort)
                        g.st16(to, static_cast<uint16_t>(count));
                    else if (flags & kLong)
                        g.st64(to, sext(count));
                    else
                        g.st32(to, count);
                    break;
                }
                case 0:
                    g.st32(assignedAt, 0xFFFFFFFFu);
                    return done();
                default:
                    g.st32(convertAt, kStrtol);
                    g.st32(baseAt, 10);
                    type = kInt;
                    flags |= g.ld8(kCtype + c) & 1u; // upper case: long
                    break;
                }
            }
            if (!literal && c == 'n')
                continue;
        }
        if (literal)
        {
            const int64_t n = getc();
            if (n == kEof)
                return eofFailure();
            if (n != static_cast<int64_t>(c))
            {
                ungetc(static_cast<uint32_t>(n));
                return matchFailure();
            }
            bump(readAt, 1);
            continue;
        }

        // a conversion: there must be input, and white space goes first unless NOSKIP
        int64_t next = peek();
        if (next == kEof)
            return eofFailure();
        if ((flags & kNoSkip) == 0)
        {
            uint32_t ch = static_cast<uint32_t>(next);
            while (isSpace(ch))
            {
                bump(readAt, 1);
                next = advancePeek();
                if (next == kEof)
                    return eofFailure();
                ch = static_cast<uint32_t>(next);
            }
        }

        switch (type)
        {
        case kChar:
        {
            if (width == 0)
                width = 1;
            if (flags & kSuppress)
            {
                uint32_t sum = 0;
                for (;;)
                {
                    const int64_t w = static_cast<int32_t>(static_cast<uint32_t>(width));
                    setReg64(ctx, 6, static_cast<uint64_t>(w)); // a2, as the game has it each time round
                    const uint32_t p = loadPtr();
                    const int32_t n = static_cast<int32_t>(g.ld32(fp + 8u) - p);
                    if (n < w)
                    {
                        sum += static_cast<uint32_t>(n);
                        setReadPtr(p + static_cast<uint32_t>(n));
                        width -= static_cast<uint64_t>(static_cast<int64_t>(n));
                        call(rdram, ctx, runtime, 0x29C9D0u, {fp});
                        if (static_cast<int64_t>(reg64(ctx, 2)) == kEof)
                        {
                            if (sum == 0)
                                return eofFailure();
                            bump(eofAt, 1);
                            break;
                        }
                    }
                    else
                    {
                        setReadPtr(p + static_cast<uint32_t>(w));
                        sum += static_cast<uint32_t>(w);
                        break;
                    }
                }
                bump(readAt, sum);
            }
            else
            {
                const uint32_t vtable = g.ld32(fp + 0x50u);
                const uint32_t to = nextArg();
                const uint32_t xsgetn = g.ld32(vtable + 0x3Cu);
                call(rdram, ctx, runtime, xsgetn, {fp, to, static_cast<uint32_t>(width)});
                const uint64_t got = reg64(ctx, 2);
                if ((got & 0xFFFFFFFFull) != width)
                    return eofFailure();
                bump(readAt, static_cast<uint32_t>(got));
                bump(assignedAt, 1);
            }
            break;
        }
        case kClass:
        {
            if (width == 0)
                width = ~0ull;
            if (flags & kSuppress)
            {
                uint32_t n = 0;
                uint32_t p = loadPtr();
                if (g.ld8(classTable + g.ld8(p)) != 0)
                {
                    for (;;)
                    {
                        setReadPtr(p + 1u);
                        ++n;
                        if (--width == 0)
                            break;
                        const int64_t ch = peek();
                        if (ch == kEof)
                        {
                            if (n == 0)
                                return eofFailure();
                            bump(eofAt, 1);
                            break;
                        }
                        p = readPtr();
                        if (g.ld8(classTable + static_cast<uint32_t>(ch)) == 0)
                            break;
                    }
                }
                if (n == 0)
                    return matchFailure();
                bump(readAt, n);
            }
            else
            {
                const uint32_t start = nextArg();
                uint32_t to = start;
                uint32_t p = loadPtr();
                uint32_t ch = g.ld8(p);
                if (g.ld8(classTable + ch) != 0)
                {
                    for (;;)
                    {
                        g.st8(to, static_cast<uint8_t>(ch));
                        setReadPtr(p + 1u);
                        ++to;
                        if (--width == 0)
                            break;
                        const int64_t next2 = peek();
                        if (next2 == kEof)
                        {
                            if (to == start)
                                return eofFailure();
                            bump(eofAt, 1);
                            break;
                        }
                        p = readPtr();
                        ch = static_cast<uint32_t>(next2);
                        if (g.ld8(classTable + ch) == 0)
                            break;
                    }
                }
                const uint32_t n = to - start;
                if (n == 0)
                    return matchFailure();
                g.st8(to, 0);
                bump(assignedAt, 1);
                bump(readAt, n);
            }
            break;
        }
        case kString:
        {
            if (width == 0)
                width = ~0ull;
            if (flags & kSuppress)
            {
                uint32_t n = 0;
                uint32_t p = loadPtr();
                if (!isSpace(g.ld8(p)))
                {
                    for (;;)
                    {
                        setReadPtr(p + 1u);
                        ++n;
                        if (--width == 0)
                            break;
                        const int64_t ch = peek();
                        if (ch == kEof)
                        {
                            bump(eofAt, 1);
                            break;
                        }
                        p = readPtr();
                        if (isSpace(static_cast<uint32_t>(ch)))
                            break;
                    }
                }
                bump(readAt, n);
            }
            else
            {
                const uint32_t start = nextArg();
                uint32_t to = start;
                uint32_t p = loadPtr();
                uint32_t ch = g.ld8(p);
                if (!isSpace(ch))
                {
                    for (;;)
                    {
                        g.st8(to, static_cast<uint8_t>(ch));
                        setReadPtr(p + 1u);
                        ++to;
                        if (--width == 0)
                            break;
                        const int64_t next2 = peek();
                        if (next2 == kEof)
                        {
                            bump(eofAt, 1);
                            break;
                        }
                        p = readPtr();
                        ch = static_cast<uint32_t>(next2);
                        if (isSpace(ch))
                            break;
                    }
                }
                g.st32(assignedAt, g.ld32(assignedAt) + 1u);
                bump(readAt, to - start);
                g.st8(to, 0);
            }
            break;
        }
        case kInt:
        {
            if (width == 0 || !(static_cast<int64_t>(width) < 0x15E))
                width = 0x15D;
            flags |= kSignOk | kNoDigits | kNonZeroDigits;
            uint32_t p = buffer;
            uint32_t ch = width != 0 ? g.ld8(loadPtr()) : 0u;
            while (width != 0)
            {
                bool ok = false;
                int32_t base = static_cast<int32_t>(g.ld32(baseAt));
                switch (ch)
                {
                case '0':
                    if (base == 0)
                    {
                        g.st32(baseAt, 8);
                        flags |= kPrefixOk;
                    }
                    if (flags & kNonZeroDigits)
                        flags &= ~(kSignOk | kNonZeroDigits | kNoDigits);
                    else
                        flags &= ~(kSignOk | kPrefixOk | kNoDigits);
                    ok = true;
                    break;
                case '1': case '2': case '3': case '4': case '5': case '6': case '7':
                    g.st32(baseAt, sext(g.ld16(kBasefix + 2u * static_cast<uint32_t>(base))));
                    flags &= ~(kSignOk | kPrefixOk | kNoDigits);
                    ok = true;
                    break;
                case '8': case '9':
                    base = static_cast<int16_t>(g.ld16(kBasefix + 2u * static_cast<uint32_t>(base)));
                    g.st32(baseAt, static_cast<uint32_t>(base));
                    if (base < 9)
                        break;
                    flags &= ~(kSignOk | kPrefixOk | kNoDigits);
                    ok = true;
                    break;
                case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
                case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
                    if (base < 11)
                        break;
                    flags &= ~(kSignOk | kPrefixOk | kNoDigits);
                    ok = true;
                    break;
                case '+': case '-':
                    if (flags & kSignOk)
                    {
                        flags &= ~kSignOk;
                        ok = true;
                    }
                    break;
                case 'x': case 'X':
                    if ((flags & kPrefixOk) && p == buffer + 1u)
                    {
                        g.st32(baseAt, 16);
                        flags &= ~kPrefixOk;
                        ok = true;
                    }
                    break;
                default:
                    break;
                }
                if (!ok)
                    break;
                g.st8(p++, static_cast<uint8_t>(ch));
                const int64_t next2 = advancePeek();
                if (next2 == kEof)
                {
                    bump(eofAt, 1);
                    break;
                }
                ch = static_cast<uint32_t>(next2);
                --width;
            }
            if (flags & kNoDigits)
            {
                if (buffer < p)
                    ungetc(g.ld8(p - 1u));
                return matchFailure();
            }
            const uint32_t last = g.ld8(p - 1u);
            if (last == 'x' || last == 'X')
            {
                --p;
                ungetc(last);
            }
            if ((flags & kSuppress) == 0)
            {
                g.st8(p, 0);
                call(rdram, ctx, runtime, g.ld32(convertAt), {buffer, 0u, g.ld32(baseAt)});
                const uint64_t result = reg64(ctx, 2);
                if (flags & kPointer)
                    g.st32(nextArg(), static_cast<uint32_t>(result));
                else if (flags & kShort)
                    g.st16(nextArg(), static_cast<uint16_t>(result));
                else if (flags & kLong)
                    g.st64(nextArg(), result);
                else
                    g.st32(nextArg(), static_cast<uint32_t>(result));
                bump(assignedAt, 1);
            }
            bump(readAt, p - buffer);
            break;
        }
        case kFloat:
        default:
        {
            if (width == 0 || !(static_cast<int64_t>(width) < 0x15E))
                width = 0x15D;
            flags |= kSignOk | kNoDigits | kDotOk | kExponentOk;
            uint32_t p = buffer;
            uint32_t ch = width != 0 ? g.ld8(loadPtr()) : 0u;
            while (width != 0)
            {
                bool ok = false;
                switch (ch)
                {
                case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
                    flags &= ~(kSignOk | kNoDigits);
                    ok = true;
                    break;
                case '+': case '-':
                    if (flags & kSignOk)
                    {
                        flags &= ~kSignOk;
                        ok = true;
                    }
                    break;
                case '.':
                    if (flags & kDotOk)
                    {
                        flags &= ~(kSignOk | kDotOk);
                        ok = true;
                    }
                    break;
                case 'e': case 'E':
                    if ((flags & (kNoDigits | kExponentOk)) == kExponentOk)
                    {
                        flags = (flags & ~(kExponentOk | kDotOk)) | kSignOk | kNoDigits;
                        ok = true;
                    }
                    break;
                default:
                    break;
                }
                if (!ok)
                    break;
                g.st8(p++, static_cast<uint8_t>(ch));
                const int64_t next2 = advancePeek();
                if (next2 == kEof)
                {
                    bump(eofAt, 1);
                    break;
                }
                ch = static_cast<uint32_t>(next2);
                --width;
            }
            if (flags & kNoDigits)
            {
                if (flags & kExponentOk)
                {
                    // no digits at all: give everything back
                    if (!(buffer < p))
                        return matchFailure();
                    do
                        ungetc(g.ld8(--p));
                    while (buffer < p);
                    return matchFailure();
                }
                // just a bad exponent ('e' and maybe a sign)
                uint32_t ch = g.ld8(--p);
                if (ch != 'e' && ch != 'E')
                {
                    ungetc(ch);
                    ch = g.ld8(--p);
                }
                ungetc(ch);
            }
            if ((flags & kSuppress) == 0)
            {
                g.st8(p, 0);
                call(rdram, ctx, runtime, 0x2A0800u, {buffer, 0u});
                const uint64_t result = reg64(ctx, 2);
                if (flags & kLong)
                    g.st64(nextArg(), result);
                else
                {
                    setReg64(ctx, 4, result);
                    call(rdram, ctx, runtime, 0x1F7E60u); // double to float
                    uint32_t bits;
                    std::memcpy(&bits, &ctx->f[0], 4);
                    g.st32(nextArg(), bits);
                }
                bump(assignedAt, 1);
            }
            bump(readAt, p - buffer);
            break;
        }
        }
    }
}
