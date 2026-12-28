// Hand-written game functions 0x29D558 to 0x2A36D0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x29D558 IoUnsaveMarkers
//   0x29D580 IoDefaultPbackfail29D580
//   0x29D6D0 IoVfscanf
//   0x29E448 ScanfCharset
//   0x29E550 IoPadn29E550
//   0x29E670 IoGetlineInfo29E670
//   0x29E808 IoSeekoff
//   0x29E8A8 FilebufSetbuf
//   0x29E908 IoOutFloat
//   0x29EEC8 UngetcToStreambuf
//   0x29EEF8 StreambufSbumpc
//   0x29EF40 StreambufSputc
//   0x29EF90 CallResetState2A2B30
//   0x29EFB0 FilebufConstruct
//   0x29F020 FilebufConstructWith
//   0x29F0A8 StdioStreambufConstruct
//   0x29F158 FilebufDestruct
//   0x29F1D8 IoFileOpen29F1D8
//   0x29F338 PassTo2A2C48
//   0x29F358 PassTo2A2DB0
//   0x29F378 CallResetPointers
//   0x29F398 PassTo29F7F0
//   0x29F3B8 PassTo2A30E8
//   0x29F3D8 PassTo2A2FB8
//   0x29F3F8 PassTo2A3260
//   0x29F418 PassTo2A3318
//   0x29F438 ReturnUnlessCheck
//   0x29F468 CallForwardField38To321968
//   0x29F488 CallStreamCall321A10
//   0x29F4A8 PassTo2A36D0
//   0x29F4C8 CallStreamCall321AD0
//   0x29F4E8 CallStreamCall321A08
//   0x29F508 SeekWrapper2A3780
//   0x29F538 PassTo29B550
//   0x29F558 ResetStreamFrom
//   0x29F5B8 IosInitFromOther
//   0x29F618 InitStdioFiles
//   0x29F7F0 FileDoAllocate
//   0x29F8D8 InitHeader
//   0x29F900 Balloc
//   0x29F960 FreeIfUnused
//   0x29F988 BigintCopy
//   0x29F9D0 BigintEnsureSize
//   0x29FA48 BigintMultAdd
//   0x29FB18 BigintFromDecimal29FB18
//   0x29FC50 CountLeadingZeros
//   0x29FCD8 Lo0Bits
//   0x29FD98 NewNodeWithValue
//   0x29FDD0 BigintMultiply
//   0x2A0008 MultiplyByPowerOf5
//   0x2A0080 ShiftBigintLeft
//   0x2A0200 BigintCompare
//   0x2A0268 SubtractBigints
//   0x2A03F8 Ulp
//   0x2A0490 BigintToDouble
//   0x2A05C0 DoubleToBigint
//   0x2A0730 ratio2A0730
//   0x2A0800 StrToDouble_2A0800
//   0x2A1758 BigintQuotientDigit
//   0x2A1970 DoubleToDecimal_2A1970
//   0x2A2B30 ResetState2A2B30
//   0x2A2B70 CloseStream
//   0x2A2C48 OpenStreamFile
//   0x2A2DB0 OpenStreamOnce
//   0x2A2E48 ResetPointers
//   0x2A2E98 StreamWriteRaw
//   0x2A2FB8 StreamRefill
//   0x2A30E8 StreamPutcFlush
//   0x2A3260 FlushStream
//   0x2A3318 StreamSeek
//   0x2A3648 ForwardField38To321968
//   0x2A3670 StreamCall321A10
//   0x2A3690 StreamCall321AD0
//   0x2A36B0 StreamCall321A08
//   0x2A36D0 StreamWrite

// ===== 0x29D558 IoUnsaveMarkers (was 0029d558_IoUnsaveMarkers.cpp) =====
// 0x29D558 IoUnsaveMarkers(fp) (C++ library, libio _IO_unsave_markers): drops the stream's markers (+0x30) and, if
// it has a save area (+0x24), frees it (tail call to 0x29C7B8 _IO_free_backup_area).
#include "ps2x_decomp.h"
namespace fn_0029d558 {
PS2X_DECOMP(0x29D558, IoUnsaveMarkers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if (g.ld32(fp + 0x30u) != 0)
        g.st32(fp + 0x30u, 0);
    setReg(ctx, 2, g.ld32(fp + 0x24u));
    if (reg64(ctx, 2) != 0)
        call(rdram, ctx, runtime, 0x29C7B8u); // the game jumps there: it returns straight to our caller
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029d558

// ===== 0x29D580 IoDefaultPbackfail29D580 (was 0029d580_IoDefaultPbackfail29D580.cpp) =====
// 0x29D580 IoDefaultPbackfail29D580(fp, c) (C library, _IO_default_pbackfail): puts c back before the read pointer
// (+4). With no room above the get base (+0xC) it moves to the backup area (+0x24; 0x29C6D0 switches, a new 0x80-byte
// one comes from malloc 0x3151C8 with +0x28 / +0x2C at its end) or, already there, doubles it (malloc, the old bytes
// copied to the top half by 0x1D7F70, free 0x315218). The byte before the pointer is set to c unless c is -1 or it
// is c already. Returns the byte now at the read pointer, or -1 when malloc fails.
#include "ps2x_decomp.h"
namespace fn_0029d580 {
PS2X_DECOMP(0x29D580, IoDefaultPbackfail29D580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t fp = arg(ctx, 0);
    const uint64_t c = reg64(ctx, 5); // the game compares the whole register
    uint32_t ptr = g.ld32(fp + 4u);
    if (!(g.ld32(fp + 0xCu) < ptr))
    {
        bool grow = true;
        if (g.ld32(fp + 0x24u) != 0)
        {
            if ((g.ld32(fp) & 0x100u) == 0)
            {
                call(rdram, ctx, runtime, 0x29C6D0u, {fp});
                grow = g.ld32(fp + 0x24u) != 0;
            }
        }
        else
            grow = false;
        if (!grow)
        {
            const uint32_t area = call(rdram, ctx, runtime, 0x3151C8u, {0x80});
            setReg(ctx, 3, area);
            if (area == 0)
                return ret(ctx, 0xFFFFFFFFu);
            g.st32(fp + 0x24u, area);
            g.st32(fp + 0x28u, area + 0x80u);
            g.st32(fp + 0x2Cu, area + 0x80u);
            call(rdram, ctx, runtime, 0x29C6D0u, {fp});
            ptr = g.ld32(fp + 4u);
        }
        else
        {
            ptr = g.ld32(fp + 4u);
            const uint32_t base = g.ld32(fp + 0xCu);
            setReg(ctx, 6, base);
            if (!(base < ptr))
            {
                const uint32_t size = g.ld32(fp + 8u) - base, doubled = size << 1;
                const uint32_t area = call(rdram, ctx, runtime, 0x3151C8u, {doubled});
                if (area == 0)
                    return ret(ctx, 0xFFFFFFFFu);
                const uint32_t top = area + (doubled - size);
                call(rdram, ctx, runtime, 0x1D7F70u, {top, g.ld32(fp + 0xCu), size});
                call(rdram, ctx, runtime, 0x315218u, {g.ld32(fp + 0xCu)});
                g.st32(fp + 0xCu, area);
                g.st32(fp + 8u, area + doubled);
                g.st32(fp + 4u, top);
                g.st32(fp + 0x28u, top);
                ptr = top;
            }
        }
    }
    setReg(ctx, 4, ptr);
    g.st32(fp + 4u, ptr - 1u);
    if (c != ~0ull && static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(g.ld8(ptr - 1u)))) != c)
        g.st8(ptr - 1u, static_cast<uint8_t>(c));
    setReg(ctx, 3, g.ld32(fp + 4u));
    return ret(ctx, g.ld8(g.ld32(fp + 4u)));
}
} // namespace fn_0029d580

// ===== 0x29D6D0 IoVfscanf (was 0029d6d0_IoVfscanf.cpp) =====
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
namespace fn_0029d6d0 {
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
} // namespace fn_0029d6d0

// ===== 0x29E448 ScanfCharset (was 0029e448_ScanfCharset.cpp) =====
// 0x29E448 ScanfCharset(tab, fmt): newlib's __sccl: fills the 256-byte table tab for a scanf %[...] set starting at fmt
// (after the '['): 1 for the characters in the set (^ = the ones not in it). Returns the address after the closing ']'
// (or of the 0 that ends the format).
#include "ps2x_decomp.h"
namespace fn_0029e448 {
PS2X_DECOMP(0x29E448, ScanfCharset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    uint32_t fmt = arg(ctx, 1);
    uint32_t c = g.ld8(fmt++), v = 0;
    if (c == '^')
    {
        v = 1;
        c = g.ld8(fmt++);
    }
    for (int n = 255; n >= 0; --n)
        g.st8(tab + n, static_cast<uint8_t>(v));
    if (c == 0)
        return ret(ctx, fmt - 1);
    v = 1 - v;
    g.st8(tab + c, static_cast<uint8_t>(v));
    for (;;)
    {
        const uint32_t n = g.ld8(fmt++);
        if (n == 0)
            return ret(ctx, fmt - 1);
        if (n == ']')
            return ret(ctx, fmt);
        if (n == '-')
        {
            const uint32_t end = g.ld8(fmt);
            if (end != ']' && !(static_cast<int32_t>(end) < static_cast<int32_t>(c)))
            {
                ++fmt;
                do
                    g.st8(tab + ++c, static_cast<uint8_t>(v));
                while (static_cast<int32_t>(c) < static_cast<int32_t>(end));
                continue; // the character after a range is read without being set first
            }
            c = '-';
        }
        else
            c = n;
        g.st8(tab + c, static_cast<uint8_t>(v));
    }
}
} // namespace fn_0029e448

// ===== 0x29E550 IoPadn29E550 (was 0029e550_IoPadn29E550.cpp) =====
// 0x29E550 IoPadn29E550(fp, pad, count) (C++ library, libio _IO_padn): writes count copies of pad through the
// stream's xsputn (vtable +0x50, slot +0x34) in pieces of 16, from the 16 blanks at 0x6ADEE0, the 16 zeros at
// 0x6ADEF0, or 16 copies of pad built on the stack. Stops early when a piece is cut short. Returns the bytes written
// (as an unsigned 32-bit value).
#include "ps2x_decomp.h"
namespace fn_0029e550 {
PS2X_DECOMP(0x29E550, IoPadn29E550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    // the game's own frame holds what its prologue saved (a callee may be handed the pad bytes at sp+0)
    for (const auto &[off, r] : {std::pair{0x10u, 16}, {0x20u, 17}, {0x30u, 18}, {0x40u, 19}, {0x50u, 20}, {0x60u, 31}})
        st<uint64_t>(rdram, frame.at(off), reg64(ctx, r));
    const uint32_t fp = arg(ctx, 0), pad = arg(ctx, 1);
    int32_t left = static_cast<int32_t>(arg(ctx, 2));
    uint32_t from;
    if (pad == 0x20u)
        from = 0x6ADEE0u;
    else if (pad == 0x30u)
        from = 0x6ADEF0u;
    else
    {
        for (int32_t i = 15; i >= 0; --i)
            g.st8(frame.at(static_cast<uint32_t>(i)), static_cast<uint8_t>(pad));
        from = frame.at(0);
    }
    uint32_t written = 0;
    const auto put = [&](uint32_t n) {
        const uint32_t vtable = g.ld32(fp + 0x50u);
        setReg(ctx, 3, vtable);
        const uint32_t got = call(rdram, ctx, runtime, g.ld32(vtable + 0x34u), {fp, from, n});
        written += got;
        return got;
    };
    bool shortPiece = false;
    while (left >= 16)
    {
        if (put(16) != 16u)
        {
            shortPiece = true;
            break;
        }
        left -= 16;
    }
    if (!shortPiece && left > 0)
        put(static_cast<uint32_t>(left));
    setReg64(ctx, 2, static_cast<uint64_t>(written));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029e550

// ===== 0x29E670 IoGetlineInfo29E670 (was 0029e670_IoGetlineInfo29E670.cpp) =====
// 0x29E670 IoGetlineInfo29E670(fp, buf, n, delim, extract, eof) (C library, _IO_getline_info): copies up to n
// characters into buf until delim. *eof (when given) = 0, and -1 when the stream runs out (0x29CAA0 uflow). Whole
// runs of the get area are searched with memchr (0x312278) and copied with memcpy (0x1D7F70); the delimiter is
// stored and counted when extract > 0, skipped when extract == 0, and left unread when extract < 0 (a delimiter that
// came from uflow is put back by 0x29D130). Returns the number of characters stored.
#include "ps2x_decomp.h"
namespace fn_0029e670 {
PS2X_DECOMP(0x29E670, IoGetlineInfo29E670, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    const uint32_t fp = arg(ctx, 0), buf = arg(ctx, 1), delim = arg(ctx, 3), eof = arg(ctx, 5);
    const int32_t extract = static_cast<int32_t>(arg(ctx, 4));
    uint64_t left = reg64(ctx, 6); // the game's first test looks at the whole register
    uint32_t out = buf;
    if (eof != 0)
        g.st32(eof, 0);
    const auto done = [&](uint32_t count) { return ret(ctx, count); };
    while (left != 0)
    {
        const uint32_t ptr = g.ld32(fp + 4u);
        const int32_t len = static_cast<int32_t>(g.ld32(fp + 8u) - ptr);
        setReg(ctx, 4, ptr);
        setReg(ctx, 6, static_cast<uint32_t>(len));
        if (len <= 0)
        {
            const uint32_t c = call(rdram, ctx, runtime, 0x29CAA0u, {fp});
            setReg(ctx, 5, c);
            if (c == 0xFFFFFFFFu)
            {
                if (eof != 0)
                    g.st32(eof, c);
                return done(out - buf);
            }
            if (c != delim)
            {
                g.st8(out, static_cast<uint8_t>(c));
                left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left) - 1u)));
                ++out;
                continue;
            }
            if (extract > 0)
            {
                g.st8(out, static_cast<uint8_t>(c));
                ++out;
            }
            else if (extract < 0)
                call(rdram, ctx, runtime, 0x29D130u, {fp});
            return done(out - buf);
        }
        uint64_t take = static_cast<uint64_t>(static_cast<int64_t>(len));
        if (!(take < left))
            take = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left))));
        const uint32_t n32 = static_cast<uint32_t>(take);
        const uint32_t hit = call(rdram, ctx, runtime, 0x312278u, {ptr, delim, n32});
        const uint32_t from = g.ld32(fp + 4u);
        setReg(ctx, 5, from);
        if (hit == 0)
        {
            call(rdram, ctx, runtime, 0x1D7F70u, {out, from, n32});
            left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left) - n32)));
            out += n32;
            g.st32(fp + 4u, g.ld32(fp + 4u) + n32);
            continue;
        }
        const uint32_t stored = out - buf;
        uint32_t count = hit - from, next = hit;
        if (extract >= 0)
        {
            if (extract >= 1)
                count += 1u;
            next += 1u;
        }
        call(rdram, ctx, runtime, 0x1D7F70u, {out, from, count});
        g.st32(fp + 4u, next);
        return done(stored + count);
    }
    return done(out - buf);
}
} // namespace fn_0029e670

// ===== 0x29E808 IoSeekoff (was 0029e808_IoSeekoff.cpp) =====
// 0x29E808 IoSeekoff(fp, offset, dir, mode) (C++ library, libio _IO_seekoff): if the stream has a save area
// (+0x24), first drops it (0x29C7B8), and a relative seek (dir 1) made while reading from the backup area (flags
// +0 & 0x100) is moved back by what is left there (+8 - +4). Then returns the virtual seekoff (jump table +0x50,
// slot +0x44) with (fp, offset, dir, mode).
#include "ps2x_decomp.h"
namespace fn_0029e808 {
PS2X_DECOMP(0x29E808, IoSeekoff, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t fpReg = reg64(ctx, 4), dir = reg64(ctx, 6), mode = reg64(ctx, 7);
    const uint32_t fp = static_cast<uint32_t>(fpReg);
    uint64_t offset = reg64(ctx, 5);
    if (g.ld32(fp + 0x24u) != 0)
    {
        if (dir == 1 && (g.ld32(fp) & 0x100u) != 0)
        {
            const int32_t left = static_cast<int32_t>(g.ld32(fp + 8u) - g.ld32(fp + 4u));
            setReg(ctx, 2, static_cast<uint32_t>(left));
            offset -= static_cast<uint64_t>(static_cast<int64_t>(left));
        }
        setReg64(ctx, 4, fpReg);
        call(rdram, ctx, runtime, 0x29C7B8u);
    }
    const uint32_t jumpTable = g.ld32(fp + 0x50u);
    setReg(ctx, 3, jumpTable);
    setReg64(ctx, 4, fpReg);
    setReg64(ctx, 5, offset);
    setReg64(ctx, 6, dir);
    setReg64(ctx, 7, mode);
    call(rdram, ctx, runtime, g.ld32(jumpTable + 0x44u));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029e808

// ===== 0x29E8A8 FilebufSetbuf (was 0029e8a8_FilebufSetbuf.cpp) =====
// 0x29E8A8 FilebufSetbuf(fb, buf, len) (C++ library): releases fb's own buffer first when it has one (+0x24,
// 0x29C7B8 FilebufReleaseBuffer), then calls setbuf in fb's jump table (+0x50, entry +0x4C) with (fb, buf, len).
// Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_0029e8a8 {
PS2X_DECOMP(0x29E8A8, FilebufSetbuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t fb = reg64(ctx, 4), buf = reg64(ctx, 5), len = reg64(ctx, 6);
    const uint32_t ownBuffer = g.ld32(static_cast<uint32_t>(fb) + 0x24u);
    setReg(ctx, 2, ownBuffer);
    if (ownBuffer != 0)
        call(rdram, ctx, runtime, 0x29C7B8u);
    const uint32_t table = g.ld32(static_cast<uint32_t>(fb) + 0x50u);
    const uint32_t setbuf = g.ld32(table + 0x4Cu);
    setReg(ctx, 3, table);
    setReg(ctx, 2, setbuf);
    setReg64(ctx, 4, fb);
    setReg64(ctx, 5, buf);
    setReg64(ctx, 6, len);
    call(rdram, ctx, runtime, setbuf);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029e8a8

// ===== 0x29E908 IoOutFloat (was 0029e908_IoOutFloat.cpp) =====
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
namespace fn_0029e908 {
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
} // namespace fn_0029e908

// ===== 0x29EEC8 UngetcToStreambuf (was 0029eec8_UngetcToStreambuf.cpp) =====
// 0x29EEC8 UngetcToStreambuf(c, sb): puts c back into the stream buffer (0x29D130 sputbackc(sb, c & 0xFF)) and
// returns what that returns; with c == EOF (-1, whole register) returns EOF and does nothing.
#include "ps2x_decomp.h"
namespace fn_0029eec8 {
PS2X_DECOMP(0x29EEC8, UngetcToStreambuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t c = reg64(ctx, 4);
    if (c == ~0ull)
        return ret(ctx, 0xFFFFFFFFu);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, c & 0xFF);
    call(rdram, ctx, runtime, 0x29D130u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029eec8

// ===== 0x29EEF8 StreambufSbumpc (was 0029eef8_StreambufSbumpc.cpp) =====
// 0x29EEF8 StreambufSbumpc(sb) (C++ library, std::streambuf::sbumpc()): if a character is left in the get area
// (gptr +4 below egptr +8), returns it (unsigned) and moves gptr on by one; otherwise returns 0x29CAA0 uflow(sb).
#include "ps2x_decomp.h"
namespace fn_0029eef8 {
PS2X_DECOMP(0x29EEF8, StreambufSbumpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 4u), egptr = g.ld32(sb + 8u);
    setReg(ctx, 3, gptr);
    if (gptr < egptr)
    {
        const uint8_t c = g.ld8(gptr);
        g.st32(sb + 4u, gptr + 1u);
        return ret(ctx, c);
    }
    setReg(ctx, 2, gptr + 1u);
    call(rdram, ctx, runtime, 0x29CAA0u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as uflow left it
}
} // namespace fn_0029eef8

// ===== 0x29EF40 StreambufSputc (was 0029ef40_StreambufSputc.cpp) =====
// 0x29EF40 StreambufSputc(c, sb): stores c at the put pointer (+0x14) when it is below the end (+0x18) and returns
// c & 0xFF; else 0x29C808 overflow(sb, c & 0xFF).
#include "ps2x_decomp.h"
namespace fn_0029ef40 {
PS2X_DECOMP(0x29EF40, StreambufSputc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t c = reg64(ctx, 4);
    const uint32_t sb = arg(ctx, 1);
    const uint32_t put = g.ld32(sb + 0x14u);
    setReg64(ctx, 6, c);
    setReg(ctx, 3, put);
    if (put < g.ld32(sb + 0x18u))
    {
        g.st8(put, static_cast<uint8_t>(c));
        g.st32(sb + 0x14u, put + 1u);
        return ret(ctx, static_cast<uint32_t>(c & 0xFFu));
    }
    setReg(ctx, 4, sb);
    setReg(ctx, 5, static_cast<uint32_t>(c & 0xFFu));
    call(rdram, ctx, runtime, 0x29C808u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029ef40

// ===== 0x29EF90 CallResetState2A2B30 (was 0029ef90_CallResetState2A2B30.cpp) =====
// 0x29EF90 CallResetState2A2B30(...): C++ library, a wrapper of ResetState2A2B30: calls 0x2A2B30 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029ef90 {
PS2X_DECOMP(0x29EF90, CallResetState2A2B30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A2B30u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029ef90

// ===== 0x29EFB0 FilebufConstruct (was 0029efb0_FilebufConstruct.cpp) =====
// 0x29EFB0 FilebufConstruct(fb) (C++ library): filebuf::filebuf(): the streambuf base (0x29B7C0(fb, 0)), the filebuf
// vtable 0x6AD920 at +0x50, then the file state is reset (0x2A2B30); returns fb. (The exception clean-up code after it
// is never reached through a plain return.)
#include "ps2x_decomp.h"
namespace fn_0029efb0 {
PS2X_DECOMP(0x29EFB0, FilebufConstruct, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x29B7C0u, {fb, 0});
    g.st32(fb + 0x50u, 0x6AD920u);
    setReg(ctx, 3, 0x6AD920u);
    call(rdram, ctx, runtime, 0x2A2B30u, {fb});
    return ret(ctx, fb);
}
} // namespace fn_0029efb0

// ===== 0x29F020 FilebufConstructWith (was 0029f020_FilebufConstructWith.cpp) =====
// 0x29F020 FilebufConstructWith(fb, x) (C++ library): like FilebufConstruct (0x29EFB0), then 0x2A2DB0(fb, x) (the
// filebuf(fd) / attach constructor); returns fb.
#include "ps2x_decomp.h"
namespace fn_0029f020 {
PS2X_DECOMP(0x29F020, FilebufConstructWith, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x29B7C0u, {fb, 0});
    g.st32(fb + 0x50u, 0x6AD920u);
    setReg(ctx, 3, 0x6AD920u);
    call(rdram, ctx, runtime, 0x2A2B30u, {fb});
    call(rdram, ctx, runtime, 0x2A2DB0u, {fb, x});
    return ret(ctx, fb);
}
} // namespace fn_0029f020

// ===== 0x29F0A8 StdioStreambufConstruct (was 0029f0a8_StdioStreambufConstruct.cpp) =====
// 0x29F0A8 StdioStreambufConstruct(object, a, b, c) (C++ library): a streambuf-derived constructor: builds the base
// (0x29B7C0(object, 0)), sets the vtable (+0x50 = 0x6AD920), then runs 0x2A2B30(object), 0x2A2DB0(object, a) and
// 0x29F378(object, b, c); returns the object. (The game's exception clean-up code after it, 0x29B7F8 then a rethrow,
// is never reached by a normal call.)
#include "ps2x_decomp.h"
namespace fn_0029f0a8 {
PS2X_DECOMP(0x29F0A8, StdioStreambufConstruct, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3);
    call(rdram, ctx, runtime, 0x29B7C0u, {object, 0});
    g.st32(object + 0x50u, 0x6AD920u);
    call(rdram, ctx, runtime, 0x2A2B30u, {object});
    call(rdram, ctx, runtime, 0x2A2DB0u, {object, a});
    call(rdram, ctx, runtime, 0x29F378u, {object, b, c});
    return ret(ctx, object);
}
} // namespace fn_0029f0a8

// ===== 0x29F158 FilebufDestruct (was 0029f158_FilebufDestruct.cpp) =====
// 0x29F158 FilebufDestruct(fb, flags) (C++ library): filebuf::~filebuf(): the filebuf vtable 0x6AD920 again at +0x50;
// when a file is open (+0x38 >= 0) the pending output (pbase +0x10 .. pptr +0x14) is written (0x2A2E98) and, unless
// _flags has 0x40 (don't close), the file is closed through the vtable's +0x84 slot; then the streambuf base
// destructor (0x29B7F8(fb, flags)), whose result is returned.
#include "ps2x_decomp.h"
namespace fn_0029f158 {
PS2X_DECOMP(0x29F158, FilebufDestruct, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(fb + 0x50u, 0x6AD920u);
    if (static_cast<int32_t>(g.ld32(fb + 0x38u)) >= 0)
    {
        const uint32_t pbase = g.ld32(fb + 0x10u);
        call(rdram, ctx, runtime, 0x2A2E98u, {fb, pbase, g.ld32(fb + 0x14u) - pbase});
        if ((g.ld32(fb) & 0x40u) == 0)
            call(rdram, ctx, runtime, g.ld32(g.ld32(fb + 0x50u) + 0x84u), {fb});
    }
    call(rdram, ctx, runtime, 0x29B7F8u, {fb, flags});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f158

// ===== 0x29F1D8 IoFileOpen29F1D8 (was 0029f1d8_IoFileOpen29F1D8.cpp) =====
// 0x29F1D8 IoFileOpen29F1D8(fp, filename, mode, prot) (C library, _IO_file_open): NULL when the file already has a
// descriptor (+0x38 >= 0). The stream mode bits (1 read, 2 write, 3 both, 8 append, 0x10 truncate, 0x20, 0x40, 0x80
// dropped) become open() flags (0x3219E0); a failed open gives NULL. The descriptor goes in +0x38 and the
// read/write/append flags (0x100C) into the flags word; append mode then seeks to the end (0x29E808(fp, 0, 2, 3),
// NULL if that fails). The file is linked in (0x29C620) and fp returned.
#include "ps2x_decomp.h"
namespace fn_0029f1d8 {
PS2X_DECOMP(0x29F1D8, IoFileOpen29F1D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    const uint32_t fp = arg(ctx, 0), filename = arg(ctx, 1);
    uint32_t mode = arg(ctx, 2);
    setReg64(ctx, 6, reg64(ctx, 7)); // a2 = prot (the branch's delay slot)
    if (static_cast<int32_t>(g.ld32(fp + 0x38u)) >= 0)
        return ret(ctx, 0);
    if ((mode & 8u) != 0)
        mode |= 2u;
    uint32_t flags, readWrite;
    if ((mode & 3u) == 3u)
        flags = 2, readWrite = 0;
    else if ((mode & 2u) != 0)
        flags = 1, readWrite = 4;
    else if ((mode & 1u) != 0)
        flags = 0, readWrite = 8;
    else
        flags = 0, readWrite = 0xC;
    if ((mode & 0x80u) != 0)
        mode &= ~0x80u;
    if ((mode & 0x10u) != 0 || mode == 2u)
        flags |= 0x400u;
    if ((mode & 8u) != 0)
    {
        flags |= 8u;
        readWrite |= 0x1000u;
    }
    if ((mode & 0x20u) == 0 && (mode ^ 1u) != 0)
        flags |= 0x200u;
    if ((mode & 0x40u) != 0)
        flags |= 0x800u;
    const uint32_t fd = call(rdram, ctx, runtime, 0x3219E0u, {filename, flags});
    if (static_cast<int32_t>(fd) < 0)
    {
        setReg(ctx, 4, fd);
        return ret(ctx, 0);
    }
    g.st32(fp + 0x38u, fd);
    g.st32(fp, (g.ld32(fp) & ~0x100Cu) | (readWrite & 0x100Cu));
    setReg(ctx, 4, mode & 0xCu);
    if ((mode & 0xCu) != 0)
    {
        if (call(rdram, ctx, runtime, 0x29E808u, {fp, 0, 2, 3}) == 0xFFFFFFFFu)
            return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, 0x29C620u, {fp});
    return ret(ctx, fp);
}
} // namespace fn_0029f1d8

// ===== 0x29F338 PassTo2A2C48 (was 0029f338_PassTo2A2C48.cpp) =====
// 0x29F338 PassTo2A2C48(...): C++ library, a wrapper: calls 0x2A2C48 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f338 {
PS2X_DECOMP(0x29F338, PassTo2A2C48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A2C48u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f338

// ===== 0x29F358 PassTo2A2DB0 (was 0029f358_PassTo2A2DB0.cpp) =====
// 0x29F358 PassTo2A2DB0(...): C++ library, a wrapper: calls 0x2A2DB0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f358 {
PS2X_DECOMP(0x29F358, PassTo2A2DB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A2DB0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f358

// ===== 0x29F378 CallResetPointers (was 0029f378_CallResetPointers.cpp) =====
// 0x29F378 CallResetPointers(...): C++ library, a wrapper of ResetPointers (the game's daddu a2, a2, zero changes nothing): calls 0x2A2E48 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f378 {
PS2X_DECOMP(0x29F378, CallResetPointers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A2E48u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f378

// ===== 0x29F398 PassTo29F7F0 (was 0029f398_PassTo29F7F0.cpp) =====
// 0x29F398 PassTo29F7F0(...): C++ library, a wrapper: calls 0x29F7F0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f398 {
PS2X_DECOMP(0x29F398, PassTo29F7F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29F7F0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f398

// ===== 0x29F3B8 PassTo2A30E8 (was 0029f3b8_PassTo2A30E8.cpp) =====
// 0x29F3B8 PassTo2A30E8(...): calls 0x2A30E8 with the same arguments and returns what it returns (its own stack frame
// only, so not a plain jump).
#include "ps2x_decomp.h"
namespace fn_0029f3b8 {
PS2X_DECOMP(0x29F3B8, PassTo2A30E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A30E8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f3b8

// ===== 0x29F3D8 PassTo2A2FB8 (was 0029f3d8_PassTo2A2FB8.cpp) =====
// 0x29F3D8 PassTo2A2FB8(...): C++ library, a wrapper: calls 0x2A2FB8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f3d8 {
PS2X_DECOMP(0x29F3D8, PassTo2A2FB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A2FB8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f3d8

// ===== 0x29F3F8 PassTo2A3260 (was 0029f3f8_PassTo2A3260.cpp) =====
// 0x29F3F8 PassTo2A3260(...): C++ library, a wrapper: calls 0x2A3260 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f3f8 {
PS2X_DECOMP(0x29F3F8, PassTo2A3260, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A3260u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f3f8

// ===== 0x29F418 PassTo2A3318 (was 0029f418_PassTo2A3318.cpp) =====
// 0x29F418 PassTo2A3318(...): C++ library, a wrapper: calls 0x2A3318 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f418 {
PS2X_DECOMP(0x29F418, PassTo2A3318, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A3318u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f418

// ===== 0x29F438 ReturnUnlessCheck (was 0029f438_ReturnUnlessCheck.cpp) =====
// 0x29F438 ReturnUnlessCheck(x) (C++ library): returns x if 0x2A2B70(x) returns 0, else NULL.
#include "ps2x_decomp.h"
namespace fn_0029f438 {
PS2X_DECOMP(0x29F438, ReturnUnlessCheck, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2A2B70u);
    setReg64(ctx, 2, reg64(ctx, 2) != 0 ? 0 : x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f438

// ===== 0x29F468 CallForwardField38To321968 (was 0029f468_CallForwardField38To321968.cpp) =====
// 0x29F468 CallForwardField38To321968(...): C++ library, a wrapper of ForwardField38To321968: calls 0x2A3648 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f468 {
PS2X_DECOMP(0x29F468, CallForwardField38To321968, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A3648u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f468

// ===== 0x29F488 CallStreamCall321A10 (was 0029f488_CallStreamCall321A10.cpp) =====
// 0x29F488 CallStreamCall321A10(...): C++ library, a wrapper of StreamCall321A10: calls 0x2A3670 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f488 {
PS2X_DECOMP(0x29F488, CallStreamCall321A10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A3670u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f488

// ===== 0x29F4A8 PassTo2A36D0 (was 0029f4a8_PassTo2A36D0.cpp) =====
// 0x29F4A8 PassTo2A36D0(...): C++ library, a wrapper: calls 0x2A36D0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f4a8 {
PS2X_DECOMP(0x29F4A8, PassTo2A36D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A36D0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f4a8

// ===== 0x29F4C8 CallStreamCall321AD0 (was 0029f4c8_CallStreamCall321AD0.cpp) =====
// 0x29F4C8 CallStreamCall321AD0(...): C++ library, a wrapper of StreamCall321AD0: calls 0x2A3690 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f4c8 {
PS2X_DECOMP(0x29F4C8, CallStreamCall321AD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A3690u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f4c8

// ===== 0x29F4E8 CallStreamCall321A08 (was 0029f4e8_CallStreamCall321A08.cpp) =====
// 0x29F4E8 CallStreamCall321A08(...): C++ library, a wrapper of StreamCall321A08: calls 0x2A36B0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f4e8 {
PS2X_DECOMP(0x29F4E8, CallStreamCall321A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A36B0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f4e8

// ===== 0x29F508 SeekWrapper2A3780 (was 0029f508_SeekWrapper2A3780.cpp) =====
// 0x29F508 SeekWrapper2A3780(a, b, n) (C++ library): calls 0x2A3780 with n made a proper 32-bit value and returns its result
// zero-extended from 32 bits.
#include "ps2x_decomp.h"
namespace fn_0029f508 {
PS2X_DECOMP(0x29F508, SeekWrapper2A3780, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 6, reg(ctx, 6));
    call(rdram, ctx, runtime, 0x2A3780u);
    setReg64(ctx, 2, reg(ctx, 2));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f508

// ===== 0x29F538 PassTo29B550 (was 0029f538_PassTo29B550.cpp) =====
// 0x29F538 PassTo29B550(...): C++ library, a wrapper: calls 0x29B550 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029f538 {
PS2X_DECOMP(0x29F538, PassTo29B550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29B550u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f538

// ===== 0x29F558 ResetStreamFrom (was 0029f558_ResetStreamFrom.cpp) =====
// 0x29F558 ResetStreamFrom(dst, src): unless dst == src, resets the record at dst->+0 from src's: +0 = (src->+0)->+0
// (call it h), 16-bit +0x18 = 0x20, u8 +0x1A = (h ? 0 : 4), u8 +0x1B = 0, +0x1C = 6, 64-bit +0x10 = 0x11, +4, +8 and
// +0x20 = 0; dst->+4 = 0. Returns dst.
#include "ps2x_decomp.h"
namespace fn_0029f558 {
PS2X_DECOMP(0x29F558, ResetStreamFrom, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    if (src == dst)
        return ret(ctx, dst);
    const uint32_t h = g.ld32(g.ld32(src));
    const uint32_t r = g.ld32(dst);
    g.st8(r + 0x1A, h != 0 ? 0 : 4);
    g.st8(r + 0x1B, 0);
    g.st32(r + 0x1C, 6);
    g.st32(r + 8, 0);
    g.st32(r, h);
    g.st16(r + 0x18, 0x20);
    g.st64(r + 0x10, 0x11);
    g.st32(r + 0x20, 0);
    g.st32(r + 4, 0);
    g.st32(dst + 4, 0);
    ret(ctx, dst);
}
} // namespace fn_0029f558

// ===== 0x29F5B8 IosInitFromOther (was 0029f5b8_IosInitFromOther.cpp) =====
// 0x29F5B8 IosInitFromOther(dst, src): unless they are the same, sets up dst's ios (+0) from src's streambuf (the
// streambuf of src's ios): +0 = it, state +0x1A = 4 when it is NULL else 0, +0x18 = 0x20, +0x10 = 0x11, +0x1C = 6,
// the rest 0; returns dst.
#include "ps2x_decomp.h"
namespace fn_0029f5b8 {
PS2X_DECOMP(0x29F5B8, IosInitFromOther, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0);
    setReg64(ctx, 7, reg64(ctx, 4));
    if (reg64(ctx, 5) == reg64(ctx, 4))
        return ret(ctx, dst);
    const uint32_t srcIos = g.ld32(arg(ctx, 1));
    const uint32_t sb = g.ld32(srcIos);
    const uint32_t ios = g.ld32(dst);
    g.st8(ios + 0x1Au, sb == 0 ? 4u : 0u);
    g.st32(ios, sb);
    g.st16(ios + 0x18u, 0x20);
    g.st64(ios + 0x10u, 0x11);
    g.st32(ios + 0x1Cu, 6);
    g.st32(ios + 0x20u, 0);
    g.st8(ios + 0x1Bu, 0);
    g.st32(ios + 4u, 0);
    g.st32(ios + 8u, 0);
    setReg(ctx, 5, sb);
    setReg(ctx, 6, ios);
    setReg(ctx, 3, 0x11);
    setReg(ctx, 4, 6);
    return ret(ctx, dst);
}
} // namespace fn_0029f5b8

// ===== 0x29F618 InitStdioFiles (was 0029f618_InitStdioFiles.cpp) =====
// 0x29F618 InitStdioFiles (libio): builds the three standard 0x60-byte FILEs from a template on the stack (cleared by
// 0x3124F4 memset each time): stdin at 0x682AF0 (flags 0xFBAD208A, chain +0x34 = 0x682A98), stdout at 0x682B50
// (0xFBAD2086, fileno +0x38 = 1, chain 0x682AF0), stderr at 0x682BB0 (0xFBAD2086, fileno 2, chain 0x682B50); each
// with the jump table 0x6AE1E8 (+0x50) and its handle (+0x58) from the table at *0x686CCC (+4 / +8 / +0xC).
// v0 is left as the game leaves it: the template's doubleword at +0x50 (its last copy loop's load).
#include "ps2x_decomp.h"
namespace fn_0029f618 {
PS2X_DECOMP(0x29F618, InitStdioFiles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xD0); // the game's stack frame: the template is at its +0
    const uint32_t file = stackFrame.at(0);
    struct Std { uint32_t at, flags, chain, fileno, handle; };
    const Std files[3] = {{0x682AF0u, 0xFBAD208Au, 0x682A98u, 0, 4},
                          {0x682B50u, 0xFBAD2086u, 0x682AF0u, 1, 8},
                          {0x682BB0u, 0xFBAD2086u, 0x682B50u, 2, 0xC}};
    for (const Std &f : files)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {file, 0, 0x60u});
        g.st32(file, f.flags);
        g.st32(file + 0x34u, f.chain);
        if (f.fileno != 0)
            g.st32(file + 0x38u, f.fileno);
        g.st32(file + 0x50u, 0x6AE1E8u);
        g.st32(file + 0x58u, g.ld32(g.ld32(0x686CCCu) + f.handle));
        for (uint32_t o = 0; o < 0x60u; o += 8)
            g.st64(f.at + o, g.ld64(file + o));
    }
    setReg64(ctx, 2, g.ld64(file + 0x50u));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f618

// ===== 0x29F7F0 FileDoAllocate (was 0029f7f0_FileDoAllocate.cpp) =====
// 0x29F7F0 FileDoAllocate(file) (C++ library): _IO_file_doallocate(): runs the hook at 0x683030 when set; the buffer
// size is the file's block size (its stat, vtable +0x50 slot +0x8C, +0x48), or 0x400 when that is under 1 or there is
// no file number (+0x38 < 0) or the stat fails; allocates it (0x3151C8 malloc; -1 when that fails) and sets it as the
// buffer (0x29CB80(file, start, end, 1)); a character device (mode 0x2000) that is a terminal (0x321AC8) also gets
// line buffering (flag 0x200). Returns 1.
#include "ps2x_decomp.h"
namespace fn_0029f7f0 {
PS2X_DECOMP(0x29F7F0, FileDoAllocate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the stat result is at its +0
    const uint32_t file = arg(ctx, 0);
    const uint32_t hook = g.ld32(0x683030u);
    if (hook != 0)
        call(rdram, ctx, runtime, hook);
    bool characterDevice = false;
    uint32_t size = 0x400u;
    if (static_cast<int32_t>(g.ld32(file + 0x38u)) >= 0)
    {
        const uint32_t st = stackFrame.at(0);
        call(rdram, ctx, runtime, g.ld32(g.ld32(file + 0x50u) + 0x8Cu), {file, st});
        if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
        {
            characterDevice = (g.ld32(st + 4u) & 0xF000u) == 0x2000u;
            const int64_t blockSize = static_cast<int64_t>(g.ld64(st + 0x48u));
            if (blockSize >= 1)
                size = static_cast<uint32_t>(blockSize);
        }
    }
    const uint32_t area = call(rdram, ctx, runtime, 0x3151C8u, {size});
    if (area == 0)
        return ret(ctx, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x29CB80u, {file, area, area + size, 1});
    if (characterDevice && call(rdram, ctx, runtime, 0x321AC8u, {g.ld32(file + 0x38u)}) != 0)
        g.st32(file, g.ld32(file) | 0x200u);
    return ret(ctx, 1);
}
} // namespace fn_0029f7f0

// ===== 0x29F8D8 InitHeader (was 0029f8d8_InitHeader.cpp) =====
// 0x29F8D8 InitHeader(h): +0xC (16-bit) = 1, +4 = 3, +8 = 8, +0x10 = 0, +0xE (16-bit) = 0; returns h.
#include "ps2x_decomp.h"
namespace fn_0029f8d8 {
PS2X_DECOMP(0x29F8D8, InitHeader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t h = arg(ctx, 0);
    g.st16(h + 0xC, 1);
    g.st32(h + 4, 3);
    g.st32(h + 8, 8);
    g.st32(h + 0x10, 0);
    g.st16(h + 0xE, 0);
    ret(ctx, h);
}
} // namespace fn_0029f8d8

// ===== 0x29F900 Balloc (was 0029f900_Balloc.cpp) =====
// 0x29F900 Balloc(k) (C library, dtoa's big-integer allocator): k is at least 3; allocates 0x14 + 4 * (1 << k)
// bytes (0x3151C8 malloc) and sets k (+4), maxwds = 1 << k (+8), sign (+0xC) and the two halfwords / wds (+0xE,
// +0x10) to 0. No check that malloc worked, as in the game. Returns the block.
#include "ps2x_decomp.h"
namespace fn_0029f900 {
PS2X_DECOMP(0x29F900, Balloc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t requested = reg64(ctx, 4);
    const uint64_t k = 2 < static_cast<int64_t>(requested) ? requested : 3; // slt on the whole register
    const uint32_t maxWords = 1u << (static_cast<uint32_t>(k) & 31);
    call(rdram, ctx, runtime, 0x3151C8u, {(maxWords << 2) + 0x14u});
    const uint32_t block = reg(ctx, 2);
    g.st32(block + 4u, static_cast<uint32_t>(k));
    g.st32(block + 8u, maxWords);
    g.st32(block + 0x10u, 0);
    g.st16(block + 0xEu, 0);
    g.st16(block + 0xCu, 0);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits): the block
}
} // namespace fn_0029f900

// ===== 0x29F960 FreeIfUnused (was 0029f960_FreeIfUnused.cpp) =====
// 0x29F960 FreeIfUnused(block) (C++ library): when block isn't null and its halfword +0x0C (a use count) is 0, tail-
// calls 0x315218 (free) on it; otherwise returns at once.
#include "ps2x_decomp.h"
namespace fn_0029f960 {
PS2X_DECOMP(0x29F960, FreeIfUnused, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0);
    if (block == 0)
        return retVoid(ctx);
    const int16_t uses = static_cast<int16_t>(g.ld16(block + 0x0Cu));
    setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(uses)));
    if (uses != 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x315218u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f960

// ===== 0x29F988 BigintCopy (was 0029f988_BigintCopy.cpp) =====
// 0x29F988 BigintCopy(dst, src): copies a big integer (sign short at +0xE, word count at +0x10, words from +0x14).
#include "ps2x_decomp.h"
namespace fn_0029f988 {
PS2X_DECOMP(0x29F988, BigintCopy, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const int32_t count = static_cast<int32_t>(g.ld32(src + 0x10u));
    uint32_t last = g.ld16(src + 0xEu);
    g.st32(dst + 0x10u, static_cast<uint32_t>(count));
    g.st16(dst + 0xEu, static_cast<uint16_t>(last));
    uint32_t from = src + 0x14u, to = dst + 0x14u;
    int32_t left = count - 1;
    while (left >= 0)
    {
        last = g.ld32(from);
        left--;
        from += 4u;
        g.st32(to, last);
        to += 4u;
    }
    setReg(ctx, 3, static_cast<uint32_t>(left));
    setReg(ctx, 5, from);
    setReg(ctx, 6, to);
    return ret(ctx, last);
}
} // namespace fn_0029f988

// ===== 0x29F9D0 BigintEnsureSize (was 0029f9d0_BigintEnsureSize.cpp) =====
// 0x29F9D0 BigintEnsureSize(b, k) (C library, dtoa): with no b returns Balloc(k); when b's k (+4) is smaller than k
// (signed, whole registers) returns a new Balloc(k) with b copied in (0x29F988) and b freed (0x29F960 Bfree);
// otherwise returns b.
#include "ps2x_decomp.h"
namespace fn_0029f9d0 {
PS2X_DECOMP(0x29F9D0, BigintEnsureSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t b = reg64(ctx, 4), k = reg64(ctx, 5);
    setReg64(ctx, 4, k);
    if (b == 0)
    {
        call(rdram, ctx, runtime, 0x29F900u);
        return retVoid(ctx);
    }
    const int64_t bk = static_cast<int32_t>(g.ld32(static_cast<uint32_t>(b) + 4u));
    if (!(bk < static_cast<int64_t>(k)))
    {
        setReg64(ctx, 2, b);
        return retVoid(ctx);
    }
    call(rdram, ctx, runtime, 0x29F900u);
    const uint64_t grown = reg64(ctx, 2);
    setReg64(ctx, 4, grown);
    setReg64(ctx, 5, b);
    call(rdram, ctx, runtime, 0x29F988u);
    setReg64(ctx, 4, b);
    call(rdram, ctx, runtime, 0x29F960u);
    setReg64(ctx, 2, grown);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029f9d0

// ===== 0x29FA48 BigintMultAdd (was 0029fa48_BigintMultAdd.cpp) =====
// 0x29FA48 BigintMultAdd(b, m, a) (dtoa): b = b * m + a on the big integer b (word count +0x10, max words +8, size
// class +4, words from +0x14), 16 bits at a time; a carry left over goes in a new top word, after 0x29F9D0(b, k + 1)
// has made a bigger copy when b is full. Returns b (or the copy).
#include "ps2x_decomp.h"
namespace fn_0029fa48 {
PS2X_DECOMP(0x29FA48, BigintMultAdd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    uint32_t b = arg(ctx, 0);
    const uint32_t m = arg(ctx, 1);
    uint32_t carry = arg(ctx, 2);
    const int32_t words = static_cast<int32_t>(g.ld32(b + 0x10u));
    uint32_t x = b + 0x14u;
    int32_t i = 0;
    do // at least one word, as in the game
    {
        const uint32_t xi = g.ld32(x);
        const uint32_t y = (xi & 0xFFFFu) * m + carry;
        const uint32_t z = (xi >> 16) * m + (y >> 16);
        carry = z >> 16;
        g.st32(x, (z << 16) + (y & 0xFFFFu));
        x += 4;
    } while (++i < words);
    if (carry != 0)
    {
        if (words >= static_cast<int32_t>(g.ld32(b + 8u)))
        {
            // the loop's registers as the game leaves them: a2 = the last loop test, a3 = past the words, t0..t3
            setReg(ctx, 6, 0);
            setReg(ctx, 7, x);
            setReg(ctx, 8, b);
            setReg(ctx, 9, m);
            setReg(ctx, 10, static_cast<uint32_t>(i));
            setReg(ctx, 11, b + 0x14u);
            b = call(rdram, ctx, runtime, 0x29F9D0u, {b, g.ld32(b + 4u) + 1u});
        }
        g.st32(b + 0x14u + static_cast<uint32_t>(words) * 4u, carry);
        g.st32(b + 0x10u, static_cast<uint32_t>(words + 1));
    }
    return ret(ctx, b);
}
} // namespace fn_0029fa48

// ===== 0x29FB18 BigintFromDecimal29FB18 (was 0029fb18_BigintFromDecimal29FB18.cpp) =====
// 0x29FB18 BigintFromDecimal29FB18(reent, s, nd0, nd, y9) (C library dtoa s2b; y9 in t0): allocates a big integer
// with room for (nd + 8) / 9 words (0x29F9D0 Balloc(reent, k) with the smallest k where 1 << k reaches that), sets
// it to y9 (one word), then multiplies in the remaining digits (0x29FA48 multadd(b, 10, digit)): those of s after
// the first 9 up to nd0, then, past the decimal point (one byte skipped), up to nd digits in all. Returns it.
#include "ps2x_decomp.h"
namespace fn_0029fb18 {
PS2X_DECOMP(0x29FB18, BigintFromDecimal29FB18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame
    uint32_t s = arg(ctx, 1);
    const int32_t nd0 = static_cast<int32_t>(arg(ctx, 2)), nd = static_cast<int32_t>(arg(ctx, 3));
    const uint32_t y9 = arg(ctx, 4);
    const int32_t words = (nd + 8) / 9;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(words));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>((nd + 8) % 9));
    int32_t k = 0, y = 1;
    while (y < words)
    {
        y <<= 1;
        ++k;
    }
    setReg(ctx, 7, static_cast<uint32_t>(y));
    setReg(ctx, 5, static_cast<uint32_t>(k));
    uint32_t b = call(rdram, ctx, runtime, 0x29F9D0u, {});
    g.st32(b + 0x14u, y9);
    g.st32(b + 0x10u, 1);
    const auto digit = [&](uint32_t at) {
        return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(at))) - 0x30);
    };
    int32_t i = 9;
    if (!(nd0 < 10))
    {
        s += 9;
        do
        {
            const uint32_t d = digit(s);
            ++i;
            ++s;
            b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10u, d});
        } while (i < nd0);
        ++s;
    }
    else
        s += 10;
    if (i < nd)
    {
        for (int32_t left = nd - i; left != 0; --left)
        {
            const uint32_t d = digit(s);
            ++s;
            b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10u, d});
        }
    }
    setReg(ctx, 4, b);
    return ret(ctx, b);
}
} // namespace fn_0029fb18

// ===== 0x29FC50 CountLeadingZeros (was 0029fc50_CountLeadingZeros.cpp) =====
// 0x29FC50 CountLeadingZeros(x): the number of leading zero bits of the 32-bit x (32 for 0), by halving steps.
#include "ps2x_decomp.h"
namespace fn_0029fc50 {
PS2X_DECOMP(0x29FC50, CountLeadingZeros, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t x = arg(ctx, 0), n = 0;
    if ((x & 0xFFFF0000u) == 0) { n = 16; x <<= 16; }
    if ((x & 0xFF000000u) == 0) { n += 8; x <<= 8; }
    if ((x & 0xF0000000u) == 0) { n += 4; x <<= 4; }
    if ((x & 0xC0000000u) == 0) { n += 2; x <<= 2; }
    setReg(ctx, 3, 0x40000000u);
    if (x & 0x80000000u)
        return ret(ctx, n);
    ++n;
    setReg(ctx, 3, x & 0x40000000u);
    return ret(ctx, (x & 0x40000000u) ? n : 32u);
}
} // namespace fn_0029fc50

// ===== 0x29FCD8 Lo0Bits (was 0029fcd8_Lo0Bits.cpp) =====
// 0x29FCD8 Lo0Bits(y): newlib's lo0bits (mprec): the number of zero bits at the bottom of *y, which is shifted right
// by that much; 32 (and *y kept) if *y is 0.
#include "ps2x_decomp.h"
namespace fn_0029fcd8 {
PS2X_DECOMP(0x29FCD8, Lo0Bits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t y = arg(ctx, 0);
    uint32_t x = g.ld32(y);
    if (x & 7u)
    {
        if (x & 1u)
            return ret(ctx, 0);
        if (x & 2u)
        {
            g.st32(y, x >> 1);
            return ret(ctx, 1);
        }
        g.st32(y, x >> 2);
        return ret(ctx, 2);
    }
    uint32_t k = 0;
    if (!(x & 0xFFFFu))
    {
        k = 16;
        x >>= 16;
    }
    if (!(x & 0xFFu))
    {
        k += 8;
        x >>= 8;
    }
    if (!(x & 0xFu))
    {
        k += 4;
        x >>= 4;
    }
    if (!(x & 3u))
    {
        k += 2;
        x >>= 2;
    }
    if (!(x & 1u))
    {
        ++k;
        x >>= 1;
        if (x == 0)
            return ret(ctx, 32);
    }
    g.st32(y, x);
    ret(ctx, k);
}
} // namespace fn_0029fcd8

// ===== 0x29FD98 NewNodeWithValue (was 0029fd98_NewNodeWithValue.cpp) =====
// 0x29FD98 NewNodeWithValue(a, value): node = 0x29F9D0(a, 1); node->word_14 = value; node->word_10 = 1. Returns node.
#include "ps2x_decomp.h"
namespace fn_0029fd98 {
PS2X_DECOMP(0x29FD98, NewNodeWithValue, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t value = arg(ctx, 1);
    const uint32_t node = call(rdram, ctx, runtime, 0x29F9D0u, {arg(ctx, 0), 1});
    g.st32(node + 0x14u, value);
    g.st32(node + 0x10u, 1);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029fd98

// ===== 0x29FDD0 BigintMultiply (was 0029fdd0_BigintMultiply.cpp) =====
// 0x29FDD0 BigintMultiply(reent, a, b) (C library dtoa, mult): the product of two Bigints {next, k +4, maxwds +8,
// sign +0xC, wds +0x10, x[] +0x14}, worked in 16-bit halves. The longer one goes first; the result comes from
// 0x29F9D0 Balloc(reent, k + (wds total > maxwds)), is cleared, accumulated row by row, and its length trimmed of
// high zero words.
#include "ps2x_decomp.h"
#include <utility>
namespace fn_0029fdd0 {
PS2X_DECOMP(0x29FDD0, BigintMultiply, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t reent = arg(ctx, 0);
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);

    if (static_cast<int32_t>(g.ld32(a + 0x10u)) < static_cast<int32_t>(g.ld32(b + 0x10u)))
        std::swap(a, b);
    const int32_t wa = static_cast<int32_t>(g.ld32(a + 0x10u)), wb = static_cast<int32_t>(g.ld32(b + 0x10u));
    int32_t wc = wa + wb;
    const uint32_t k = g.ld32(a + 4u) + (static_cast<int32_t>(g.ld32(a + 8u)) < wc ? 1u : 0u);
    const uint32_t c = call(rdram, ctx, runtime, 0x29F9D0u, {reent, k});

    const uint32_t cx = c + 0x14u, cEnd = cx + static_cast<uint32_t>(wc) * 4u;
    for (uint32_t x = cx; x < cEnd; x += 4u)
        g.st32(x, 0);
    const uint32_t xa = a + 0x14u, xae = xa + static_cast<uint32_t>(wa) * 4u;
    const uint32_t xbStart = b + 0x14u, xbe = xbStart + static_cast<uint32_t>(wb) * 4u;
    uint32_t xc0 = cx;
    for (uint32_t xb = xbStart; xb < xbe; xb += 4u, xc0 += 4u)
    {
        if (const uint32_t y = g.ld32(xb) & 0xFFFFu; y != 0)
        {
            uint32_t x = xa, xc = xc0, carry = 0;
            do
            {
                const uint32_t word = g.ld32(x), sum = g.ld32(xc);
                x += 4u;
                const uint32_t z = (word & 0xFFFFu) * y + (sum & 0xFFFFu) + carry;
                carry = z >> 16;
                g.st16(xc, static_cast<uint16_t>(z));
                const uint32_t z2 = (word >> 16) * y + (sum >> 16) + carry;
                g.st16(xc + 2u, static_cast<uint16_t>(z2));
                carry = z2 >> 16;
                xc += 4u;
            } while (x < xae);
            g.st32(xc, carry);
        }
        if (const uint32_t y = g.ld32(xb) >> 16; y != 0)
        {
            uint32_t x = xa, xc = xc0, carry = 0;
            uint32_t z2 = g.ld32(xc), sum = z2;
            do
            {
                const uint32_t word = g.ld32(x);
                g.st16(xc, static_cast<uint16_t>(z2));
                x += 4u;
                const uint32_t z = (word & 0xFFFFu) * y + (sum >> 16) + carry;
                g.st16(xc + 2u, static_cast<uint16_t>(z));
                carry = z >> 16;
                xc += 4u;
                sum = g.ld32(xc);
                z2 = (word >> 16) * y + (sum & 0xFFFFu) + carry;
                carry = z2 >> 16;
            } while (x < xae);
            g.st32(xc, z2);
        }
    }
    for (uint32_t xc = cx + static_cast<uint32_t>(wc) * 4u; wc > 0;)
    {
        xc -= 4u;
        if (g.ld32(xc) != 0)
            break;
        --wc;
    }
    g.st32(c + 0x10u, static_cast<uint32_t>(wc));
    return ret(ctx, c);
}
} // namespace fn_0029fdd0

// ===== 0x2A0008 MultiplyByPowerOf5 (was 002a0008_MultiplyByPowerOf5.cpp) =====
// 0x2A0008 MultiplyByPowerOf5 (x, n): big-number helper: x = 0x29FA48(x, 15625, 0) (times 5^6) while n >= 7, n -= 6 each time; then
// times the n-th entry of the table at 0x682C78 (5^n) unless n is 0; returns the result
#include "decomp_d.h"
namespace fn_002a0008 {
PS2X_DECOMP(0x2A0008, MultiplyByPowerOf5, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    int64_t n = static_cast<int64_t>(reg64(ctx, 5));
    while (n >= 7)
    {
        setReg(ctx, 5, 0x3D09u);
        setReg(ctx, 6, 0);
        jal(rdram, ctx, runtime, 0x29FA48u);
        setReg64(ctx, 4, reg64(ctx, 2));
        n -= 6;
    }
    if (n == 0)
    {
        setReg64(ctx, 2, reg64(ctx, 4));
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, g.ld32(0x682C78u + (static_cast<uint32_t>(n - 1) << 2)));
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x29FA48u);
    retVoid(ctx);
}
} // namespace fn_002a0008

// ===== 0x2A0080 ShiftBigintLeft (was 002a0080_ShiftBigintLeft.cpp) =====
// 0x2A0080 ShiftBigintLeft (b, k): newlib's lshift, in place: b shifted left by k bits. Asks 0x29F9D0 (b, size class) for room (the size class
// +4 grows while +8 max words is below the words needed) and shifts its words (+0x10 count, +0x14 words) up by k/32 words and
// k%32 bits, from the top down, zeroing the words below; returns the Bigint (b itself when k is 0)
#include "decomp_d.h"
namespace fn_002a0080 {
PS2X_DECOMP(0x2A0080, ShiftBigintLeft, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = arg(ctx, 0), k = arg(ctx, 1);
    if (k == 0)
    {
        ret(ctx, b);
        return;
    }
    const int32_t n = static_cast<int32_t>(k) >> 5;
    const uint32_t words = g.ld32(b + 0x10);
    int32_t k1 = n + static_cast<int32_t>(words) + 1;
    uint32_t sizeClass = g.ld32(b + 4);
    for (int32_t i = static_cast<int32_t>(g.ld32(b + 8)); i < k1;)
    {
        i <<= 1;
        ++sizeClass;
    }
    const uint32_t b1 = jal(rdram, ctx, runtime, 0x29F9D0u, {b, sizeClass}); // Balloc
    const uint32_t x = b1 + 0x14;
    uint32_t from = x + words * 4, to = from + static_cast<uint32_t>(n) * 4;
    const uint32_t bits = k & 31;
    if (bits != 0)
    {
        const uint32_t back = 32 - bits;
        from -= 4;
        uint32_t w = g.ld32(from);
        const uint32_t carry = w >> back;
        if (carry != 0)
            ++k1;
        g.st32(to, carry);
        while (x < from)
        {
            from -= 4;
            const uint32_t lower = g.ld32(from);
            to -= 4;
            g.st32(to, (w << bits) | (lower >> back));
            w = lower;
        }
        to -= 4;
        g.st32(to, w << bits);
    }
    else
    {
        do
        {
            from -= 4;
            to -= 4;
            g.st32(to, g.ld32(from));
        } while (x < from);
    }
    while (x < to)
    {
        to -= 4;
        g.st32(to, 0);
    }
    g.st32(b1 + 0x10, static_cast<uint32_t>(k1 - 1));
    ret(ctx, b1);
}
} // namespace fn_002a0080

// ===== 0x2A0200 BigintCompare (was 002a0200_BigintCompare.cpp) =====
// 0x2A0200 BigintCompare(a, b): newlib's __mcmp: compares two big integers (word count at +0x10, words from +0x14,
// lowest first). Returns the count difference if the counts differ, else -1 / 0 / 1.
#include "ps2x_decomp.h"
namespace fn_002a0200 {
PS2X_DECOMP(0x2A0200, BigintCompare, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const uint32_t nb = g.ld32(b + 0x10);
    const uint32_t d = g.ld32(a + 0x10) - nb;
    if (d != 0)
        return ret(ctx, d);
    const uint32_t first = a + 0x14;
    uint32_t pa = first + nb * 4, pb = b + 0x14 + nb * 4;
    do
    {
        pa -= 4;
        pb -= 4;
        const uint32_t wa = g.ld32(pa), wb = g.ld32(pb);
        if (wa != wb)
            return ret(ctx, wa < wb ? 0xFFFFFFFFu : 1u);
    } while (first < pa);
    ret(ctx, 0);
}
} // namespace fn_002a0200

// ===== 0x2A0268 SubtractBigints (was 002a0268_SubtractBigints.cpp) =====
// 0x2A0268 SubtractBigints (ptr, a, b): newlib's mdiff, |a - b| as a new Bigint. Compares them with 0x2A0200 (cmp); equal gives a one-word 0
// from Balloc (0x29F9D0 (ptr, 0)); otherwise the larger one's size class is asked for, its sign (+0xE, halfword) is 1 when b was
// larger, and the words (+0x10 count, +0x14 words) are subtracted 16 bits at a time with borrow, then the top zero words trimmed
#include "decomp_d.h"
namespace fn_002a0268 {
PS2X_DECOMP(0x2A0268, SubtractBigints, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ptr = arg(ctx, 0);
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    const int32_t order = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2A0200u, {a, b}));
    if (order == 0)
    {
        jal(rdram, ctx, runtime, 0x29F9D0u, {ptr, 0});
        const uint64_t zero = reg64(ctx, 2);
        const uint32_t c = static_cast<uint32_t>(zero);
        g.st32(c + 0x14, 0);
        g.st32(c + 0x10, 1);
        setReg64(ctx, 2, zero);
        retVoid(ctx);
        return;
    }
    uint16_t negative = 0;
    if (order < 0)
    {
        std::swap(a, b);
        negative = 1;
    }
    jal(rdram, ctx, runtime, 0x29F9D0u, {ptr, g.ld32(a + 4)});
    const uint64_t result = reg64(ctx, 2);
    const uint32_t c = static_cast<uint32_t>(result);
    uint32_t words = g.ld32(a + 0x10);
    g.st16(c + 0xE, negative);
    uint32_t xa = a + 0x14, xb = b + 0x14, xc = c + 0x14;
    const uint32_t xae = xa + words * 4, xbe = xb + g.ld32(b + 0x10) * 4;
    int32_t borrow = 0;
    do
    {
        const uint32_t wa = g.ld32(xa), wb = g.ld32(xb);
        xa += 4;
        xb += 4;
        const int32_t lo = static_cast<int32_t>((wa & 0xFFFF) - (wb & 0xFFFF) + static_cast<uint32_t>(borrow));
        borrow = lo >> 16;
        const int32_t hi = static_cast<int32_t>((wa >> 16) - (wb >> 16) + static_cast<uint32_t>(borrow));
        borrow = hi >> 16;
        g.st16(xc, static_cast<uint16_t>(lo));
        g.st16(xc + 2, static_cast<uint16_t>(hi));
        xc += 4;
    } while (xb < xbe);
    while (xa < xae)
    {
        const uint32_t wa = g.ld32(xa);
        xa += 4;
        const int32_t lo = static_cast<int32_t>((wa & 0xFFFF) + static_cast<uint32_t>(borrow));
        borrow = lo >> 16;
        const int32_t hi = static_cast<int32_t>((wa >> 16) + static_cast<uint32_t>(borrow));
        borrow = hi >> 16;
        g.st16(xc, static_cast<uint16_t>(lo));
        g.st16(xc + 2, static_cast<uint16_t>(hi));
        xc += 4;
    }
    while (g.ld32(xc -= 4) == 0) // drop the zero words at the top
        --words;
    g.st32(c + 0x10, words);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002a0268

// ===== 0x2A03F8 Ulp (was 002a03f8_Ulp.cpp) =====
// 0x2A03F8 Ulp(x): newlib's ulp() (mprec): the value of one unit in the last place of the double x (64-bit a0); the
// double comes back in v0.
#include "ps2x_decomp.h"
namespace fn_002a03f8 {
PS2X_DECOMP(0x2A03F8, Ulp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t hi = static_cast<uint32_t>(reg64(ctx, 4) >> 32);
    const int32_t l = static_cast<int32_t>((hi & 0x7FF00000u) + 0xFCC00000u); // exponent - 52
    uint64_t d;
    if (l > 0)
        d = static_cast<uint64_t>(static_cast<uint32_t>(l)) << 32;
    else
    {
        int32_t k = -l >> 20;
        if (k < 20)
            d = static_cast<uint64_t>(0x80000u >> k) << 32;
        else
        {
            k -= 20;
            d = k < 31 ? 1u << (31 - k) : 1u;
        }
    }
    setReg64(ctx, 2, d);
    retVoid(ctx);
}
} // namespace fn_002a03f8

// ===== 0x2A0490 BigintToDouble (was 002a0490_BigintToDouble.cpp) =====
// 0x2A0490 BigintToDouble (b, &e): the top 53 bits of big number b (word count +0x10, words from +0x14) as a double's bits (returned as
// a 64-bit value, exponent field 0x3FF), using 0x29FC50 for the leading zero count k of the top word; e = 32 - k
#include "decomp_d.h"
namespace fn_002a0490 {
PS2X_DECOMP(0x2A0490, BigintToDouble, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = arg(ctx, 0), e = arg(ctx, 1);
    const uint32_t first = b + 0x14;
    uint32_t at = first + g.ld32(b + 0x10) * 4 - 4;
    const uint32_t top = g.ld32(at);
    setReg(ctx, 4, top);
    jal(rdram, ctx, runtime, 0x29FC50u);
    const int64_t k64 = static_cast<int64_t>(reg64(ctx, 2));
    const uint32_t k = static_cast<uint32_t>(k64);
    g.st32(e, 32u - k);
    uint32_t hi, lo;
    if (k64 < 11)
    {
        hi = (top >> ((11u - k) & 31)) | 0x3FF00000u;
        const uint32_t next = first < at ? g.ld32(at - 4) : 0;
        lo = (top << ((k + 21u) & 31)) | (next >> ((11u - k) & 31));
    }
    else
    {
        uint32_t z = 0;
        if (first < at)
        {
            at -= 4;
            z = g.ld32(at);
        }
        const uint32_t sh = k - 11u;
        if (sh != 0)
        {
            hi = (top << (sh & 31)) | ((z >> ((0u - sh) & 31)) | 0x3FF00000u);
            const uint32_t y = first < at ? g.ld32(at - 4) : 0;
            lo = (z << (sh & 31)) | (y >> ((0u - sh) & 31));
        }
        else
        {
            hi = top | 0x3FF00000u;
            lo = z;
        }
    }
    setReg64(ctx, 2, (static_cast<uint64_t>(hi) << 32) | lo);
    retVoid(ctx);
}
} // namespace fn_002a0490

// ===== 0x2A05C0 DoubleToBigint (was 002a05c0_DoubleToBigint.cpp) =====
// 0x2A05C0 DoubleToBigint (ptr, d (a1, 64 bits), e*, bits*): newlib's d2b: a Bigint (0x29F9D0 Balloc (ptr, 1)) holding d's mantissa
// without its trailing zero bits (0x29FCD8 lo0bits), *e the binary exponent and *bits the significant bits (0x29FC50 hi0bits for
// denormals). Returns the Bigint
#include "decomp_d.h"
namespace fn_002a05c0 {
PS2X_DECOMP(0x2A05C0, DoubleToBigint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = frame.at(0);
    const uint64_t d = reg64(ctx, 5);
    const uint32_t e = arg(ctx, 2), bitsOut = arg(ctx, 3);
    const uint32_t hi = static_cast<uint32_t>(d >> 32), lo = static_cast<uint32_t>(d);
    const uint32_t b = jal(rdram, ctx, runtime, 0x29F9D0u, {arg(ctx, 0), 1}); // Balloc
    const uint32_t x = b + 0x14;
    const uint32_t z = hi & 0xFFFFF, de = (hi >> 20) & 0x7FF;
    g.st32(sp + 4, de != 0 ? z | 0x100000 : z); // the hidden bit
    g.st32(sp, lo);
    uint32_t k, words;
    if (lo != 0)
    {
        k = jal(rdram, ctx, runtime, 0x29FCD8u, {sp}); // lo0bits (y)
        if (k != 0)
        {
            g.st32(x, g.ld32(sp) | (g.ld32(sp + 4) << ((0u - k) & 31)));
            g.st32(sp + 4, g.ld32(sp + 4) >> (k & 31));
        }
        else
            g.st32(x, g.ld32(sp));
        const uint32_t high = g.ld32(sp + 4);
        words = high != 0 ? 2 : 1;
        g.st32(x + 4, high);
        g.st32(b + 0x10, words);
    }
    else
    {
        k = jal(rdram, ctx, runtime, 0x29FCD8u, {sp | 4}) + 32; // lo0bits (z)
        words = 1;
        g.st32(b + 0x10, 1);
        g.st32(x, g.ld32(sp + 4));
    }
    if (de != 0)
    {
        g.st32(e, de + k - 0x433);
        g.st32(bitsOut, 0x35 - k);
    }
    else
    {
        g.st32(e, k - 0x432);
        g.st32(bitsOut, (words << 5) - jal(rdram, ctx, runtime, 0x29FC50u, {g.ld32(x + words * 4 - 4)})); // hi0bits
    }
    ret(ctx, b);
}
} // namespace fn_002a05c0

// ===== 0x2A0730 ratio2A0730 (was 002a0730_ratio2A0730.cpp) =====
// 0x2A0730 ratio2A0730 (a, b): newlib mprec's ratio() for two bigints: da = 0x2A0490(a, &ka), db = 0x2A0490(b, &kb) (doubles in 64-bit
// registers), k = ka - kb + ((a->+0x10 - b->+0x10) << 5); k > 0 adds k << 20 to da's high word, else takes it from
// db's; returns __divdf3 (0x1F7970)(da, db)
#include "decomp_d.h"
namespace fn_002a0730 {
PS2X_DECOMP(0x2A0730, ratio2A0730, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t sp = frame.at(0);
    jal(rdram, ctx, runtime, 0x2A0490u, {a, sp});
    uint64_t da = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x2A0490u, {b, sp | 4u});
    uint64_t db = reg64(ctx, 2);
    const uint32_t k = (g.ld32(sp) - g.ld32(sp + 4)) + ((g.ld32(a + 0x10) - g.ld32(b + 0x10)) << 5);
    auto addHi = [](uint64_t d, uint32_t v) { return (d & 0xFFFFFFFFull) | (static_cast<uint64_t>(static_cast<uint32_t>(d >> 32) + v) << 32); };
    if (static_cast<int32_t>(k) > 0)
        da = addHi(da, k << 20);
    else
        db = addHi(db, 0u - (k << 20));
    setReg64(ctx, 4, da);
    setReg64(ctx, 5, db);
    jal(rdram, ctx, runtime, 0x1F7970u);
    retVoid(ctx);
}
} // namespace fn_002a0730

// ===== 0x2A0800 StrToDouble_2A0800 (was 002a0800_StrToDouble_2A0800.cpp) =====
// 0x2A0800 StrToDouble_2A0800(s00, se): newlib's _strtod_r (David Gay's netlib strtod, an older version) with
// soft doubles: SoftIntToDouble 0x1F7C40, SoftDoubleToInt 0x1F7CF8, add 0x1F7608, sub 0x1F7660, mul 0x1F76C8, div
// 0x1F7970, compare 0x1F7BF0; the big numbers live in six 0x40-byte stack headers (InitHeader 0x29F8D8) instead of
// Balloc. Skips white space (9-13, 32), takes a sign, the digits (the first 9 in y, the next 7 in z), a fraction
// and an exponent (9 or more exponent digits: 9999999). Few digits and a small exponent: one multiply or divide by
// tens (0x6ADF90). Else a first guess scaled by tens, bigtens (0x6AE048) / tinytens (0x6AE070), then Gay's
// correction loop with the bigints (BigintFromDecimal 0x29FB18, DoubleToBigint 0x2A05C0, pow5 0x2A0008, shifts
// 0x2A0080, SubtractBigints 0x2A0268, BigintCompare 0x2A0200, ratio 0x2A0730, Ulp 0x2A03F8). Out of range: errno
// (getreent 0x312268) = 34 (ERANGE), inf or 0. *se = the end (s00 when nothing was read). Returns the double in v0
// (negated by sub(0, x) for a minus sign).
#include "ps2x_decomp.h"
namespace fn_002a0800 {
PS2X_DECOMP(0x2A0800, StrToDouble_2A0800, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s00 = arg(ctx, 0), se = arg(ctx, 1);
    const Frame frame(ctx, 0x290);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // soft doubles: the bits in a 64-bit register; hi / lo words as netlib's word0 / word1
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto add = [&](uint64_t a, uint64_t b) { return dcall(0x1F7608u, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return dcall(0x1F7660u, a, b); };
    auto mul = [&](uint64_t a, uint64_t b) { return dcall(0x1F76C8u, a, b); };
    auto div = [&](uint64_t a, uint64_t b) { return dcall(0x1F7970u, a, b); };
    auto cmp = [&](uint64_t a, uint64_t b) { return static_cast<int64_t>(dcall(0x1F7BF0u, a, b)); };
    auto fromInt = [&](uint32_t i) {
        setReg(ctx, 4, i);
        call(rdram, ctx, runtime, 0x1F7C40u, {});
        return reg64(ctx, 2);
    };
    // (double)(int)x: the int comes back in v0 and goes on whole as the next call's a0
    auto truncated = [&](uint64_t x) {
        setReg64(ctx, 4, x);
        call(rdram, ctx, runtime, 0x1F7CF8u, {});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7C40u, {});
        return reg64(ctx, 2);
    };
    auto ulp = [&](uint64_t x) {
        setReg64(ctx, 4, x);
        call(rdram, ctx, runtime, 0x2A03F8u, {});
        return reg64(ctx, 2);
    };
    auto hi = [](uint64_t x) { return static_cast<uint32_t>(x >> 32); };
    auto lo = [](uint64_t x) { return static_cast<uint32_t>(x); };
    auto withHi = [](uint64_t x, uint32_t h) { return (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(h) << 32); };
    auto lowSigned = [](uint64_t x) { return static_cast<int64_t>(static_cast<int32_t>(x)); };
    const uint64_t two32 = 0x41F0000000000000ull, one = 0x3FF0000000000000ull, half = 0x3FE0000000000000ull;
    const uint64_t two = 0x4000000000000000ull, minusOne = 0xBFF0000000000000ull;
    const uint32_t tens = 0x6ADF90u, bigtens = 0x6AE048u, tinytens = 0x6AE070u;
    auto s8 = [&](uint32_t p) { return static_cast<int32_t>(static_cast<int8_t>(g.ld8(p))); };
    // the stack: bigint headers at +0, +0x80, +0xC0, +0x100, +0x40, +0x140 (bb, bd, bd0, bs, bb1, delta at +0x19C ..
    // +0x1B0), bbe / bbbits at +0x180 / +0x184, se +0x188, e +0x18C, sign +0x190, the digits' start +0x194, y +0x198
    const uint32_t BB = at(0x19C), BD = at(0x1A0), BD0 = at(0x1A4), BS = at(0x1A8), BB1 = at(0x1AC), DELTA = at(0x1B0);
    const uint32_t E = at(0x18C), Y = at(0x198), SIGN = at(0x190);
    g.st32(at(0x188), se);
    g.st32(SIGN, 0);
    const uint32_t headers[6] = {at(0x00), at(0x80), at(0xC0), at(0x100), at(0x40), at(0x140)};
    for (int k = 0; k < 6; ++k)
        g.st32(BB + 4 * k, call(rdram, ctx, runtime, 0x29F8D8u, {headers[k]}));

    uint32_t s = s00, start = s00;
    uint64_t rv = 0;
    uint32_t nz = 0, nz0 = 0, nf = 0, nd = 0, nd0 = 0, z = 0;
    bool dsign = false;
    uint64_t aadj = 0, aadj1 = 0;
    int32_t c;
    for (;;)
    {
        c = s8(s);
        if (c == '-' || c == '+')
        {
            if (c == '-')
                g.st32(SIGN, 1);
            c = s8(++s);
            if (c == 0)
                goto ret0;
            break;
        }
        if (c == 0)
            goto ret0;
        if ((c >= 9 && c <= 13) || c == ' ')
        {
            ++s;
            continue;
        }
        break;
    }
    if (c == '0')
    {
        nz0 = 1;
        while ((c = s8(++s)) == '0')
        {
        }
        if (c == 0)
            goto ret;
    }
    g.st32(at(0x194), s);
    g.st32(Y, 0);
    for (nd = 0; c >= '0' && c <= '9'; c = s8(++s), ++nd)
    {
        if (static_cast<int32_t>(nd) < 9)
            g.st32(Y, g.ld32(Y) * 10 + c - '0');
        else if (static_cast<int32_t>(nd) < 16)
            z = z * 10 + c - '0';
    }
    nd0 = nd;
    if (c == '.')
    {
        c = s8(++s);
        if (nd == 0)
        {
            for (; c == '0'; c = s8(++s))
                ++nz;
            if (c > '0' && c <= '9')
            {
                nf = nz;
                g.st32(at(0x194), s);
                nz = 0;
                goto have_dig;
            }
            goto dig_done;
        }
        if (static_cast<uint32_t>(c - '0') >= 10)
            goto dig_done;
        for (;;)
        {
        have_dig:
            ++nz;
            if (c - '0' != 0)
            {
                const uint32_t digit = static_cast<uint32_t>(c - '0');
                nf += nz;
                uint32_t i = 1; // a2 in the game, which the first SoftIntToDouble compares
                for (; static_cast<int32_t>(i) < static_cast<int32_t>(nz);)
                {
                    if (static_cast<int32_t>(nd++) < 9)
                        g.st32(Y, g.ld32(Y) * 10);
                    else if (static_cast<int32_t>(nd) < 17)
                        z *= 10;
                    ++i;
                }
                setReg(ctx, 6, i);
                if (static_cast<int32_t>(nd++) < 9)
                    g.st32(Y, g.ld32(Y) * 10 + digit);
                else if (static_cast<int32_t>(nd) < 17)
                    z = z * 10 + digit;
                nz = 0;
            }
            c = s8(++s);
            if (static_cast<uint32_t>(c - '0') >= 10)
                break;
        }
    }
    dig_done:
    g.st32(E, 0);
    if (c == 'e' || c == 'E')
    {
        if (nd == 0 && nz == 0 && nz0 == 0)
        {
            s = s00;
            goto ret;
        }
        start = s; // s00 = s: where to back up to without exponent digits
        bool esign = false;
        c = s8(++s);
        if (c == '+' || c == '-')
        {
            esign = c == '-';
            c = s8(++s);
        }
        if (static_cast<uint32_t>(c - '0') < 10)
        {
            while (c == '0')
                c = s8(++s);
            if (c > '0' && c <= '9')
            {
                const uint32_t first = s;
                setReg(ctx, 6, first);
                g.st32(E, static_cast<uint32_t>(c - '0'));
                c = s8(++s);
                while (c >= '0' && c <= '9')
                {
                    g.st32(E, g.ld32(E) * 10 + c - '0');
                    c = s8(++s);
                }
                uint32_t L = g.ld32(E);
                if (!(static_cast<int32_t>(s - first) < 9))
                    L = 9999999;
                g.st32(E, esign ? 0u - L : L);
            }
            else
                g.st32(E, 0);
        }
        else
            s = start;
    }
    if (nd == 0)
    {
        if (nz == 0 && nz0 == 0)
            s = start;
        goto ret;
    }
    {
        const uint32_t k = static_cast<int32_t>(nd) < 17 ? nd : 16;
        g.st32(E, g.ld32(E) - nf);
        if (nd0 == 0)
            nd0 = nd;
        const uint32_t y = g.ld32(Y);
        rv = fromInt(y);
        if (static_cast<int32_t>(y) < 0)
            rv = add(rv, two32);
        if (static_cast<int32_t>(k) > 9)
        {
            const uint64_t scaled = mul(g.ld64(tens + 8 * (k - 9)), rv);
            uint64_t t = fromInt(z);
            if (static_cast<int32_t>(z) < 0)
                t = add(t, two32);
            rv = add(scaled, t);
        }
        int32_t e = static_cast<int32_t>(g.ld32(E));
        if (static_cast<int32_t>(nd) < 16)
        {
            if (e == 0)
                goto ret;
            if (e > 0)
            {
                if (e < 23)
                {
                    rv = mul(rv, g.ld64(tens + 8 * e));
                    goto ret;
                }
                const int32_t i = 15 - static_cast<int32_t>(nd);
                if (!(i + 22 < e))
                {
                    g.st32(E, static_cast<uint32_t>(e - i));
                    rv = mul(rv, g.ld64(tens + 8 * i));
                    rv = mul(rv, g.ld64(tens + 8 * static_cast<int32_t>(g.ld32(E))));
                    goto ret;
                }
            }
            else if (e >= -22)
            {
                rv = div(rv, g.ld64(tens - 8 * e));
                goto ret;
            }
        }
        int32_t e1 = e + static_cast<int32_t>(nd - k);
        if (e1 > 0)
        {
            if ((e1 & 15) != 0)
                rv = mul(rv, g.ld64(tens + 8 * (e1 & 15)));
            e1 &= ~15;
            if (e1 != 0)
            {
                if (!(e1 < 309))
                    goto ovfl;
                e1 >>= 4;
                int32_t j = 0;
                for (; e1 > 1; ++j, e1 >>= 1)
                    if (e1 & 1)
                        rv = mul(rv, g.ld64(bigtens + 8 * j));
                rv = withHi(rv, hi(rv) - 0x3500000u);
                rv = mul(rv, g.ld64(bigtens + 8 * j));
                const uint32_t zx = hi(rv) & 0x7FF00000u;
                if (zx > 0x7CA00000u)
                    goto ovfl;
                if (zx > 0x7C900000u)
                    rv = 0x7FEFFFFFFFFFFFFFull;
                else
                    rv = withHi(rv, hi(rv) + 0x3500000u);
            }
        }
        else if (e1 < 0)
        {
            e1 = -e1;
            if ((e1 & 15) != 0)
                rv = div(rv, g.ld64(tens + 8 * (e1 & 15)));
            e1 &= ~15;
            if (e1 != 0)
            {
                e1 >>= 4;
                int32_t j = 0;
                for (; e1 > 1; ++j, e1 >>= 1)
                    if (e1 & 1)
                        rv = mul(rv, g.ld64(tinytens + 8 * j));
                const uint64_t rv0 = rv, tiny = g.ld64(tinytens + 8 * j);
                rv = mul(rv0, tiny);
                if (cmp(rv, 0) == 0)
                {
                    if (cmp(mul(add(rv0, rv0), tiny), 0) == 0)
                        goto undfl;
                    rv = 1; // Tiny0 / Tiny1: the smallest denormal
                }
            }
        }

        // the correction loop: bd0 = the digits as a bigint
        g.st32(BD0, call(rdram, ctx, runtime, 0x29FB18u, {g.ld32(BD0), g.ld32(at(0x194)), nd0, nd, g.ld32(Y)}));
        g.st32(BD, call(rdram, ctx, runtime, 0x29F9D0u, {g.ld32(BD), g.ld32(g.ld32(BD0) + 4)}));
        g.st32(at(0x1E8), at(0x180));
        g.st32(at(0x1EC), at(0x184));
        for (;;)
        {
            call(rdram, ctx, runtime, 0x29F988u, {g.ld32(BD), g.ld32(BD0)});
            // bb = DoubleToBigint(bb, rv (a1, whole), &bbe, &bbbits)
            setReg64(ctx, 5, rv);
            setReg(ctx, 6, g.ld32(at(0x1E8)));
            setReg(ctx, 7, g.ld32(at(0x1EC)));
            g.st32(BB, call(rdram, ctx, runtime, 0x2A05C0u, {g.ld32(BB)}));
            g.st32(BS, call(rdram, ctx, runtime, 0x29FD98u, {g.ld32(BS), 1}));
            // (32-bit sums that wrap, as the game's addu / subu do: bbe / bbbits can be anything a fake left)
            auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
            const uint32_t eu = g.ld32(E);
            uint32_t bb2, bb5, bd2, bd5;
            if (!lt(eu, 0))
            {
                bb2 = bb5 = 0;
                bd2 = bd5 = eu;
            }
            else
            {
                bb2 = bb5 = 0u - eu;
                bd2 = bd5 = 0;
            }
            const uint32_t bbe = g.ld32(at(0x180));
            if (!lt(bbe, 0))
                bb2 += bbe;
            else
                bd2 -= bbe;
            uint32_t bs2 = bb2;
            const uint32_t bbbits = g.ld32(at(0x184));
            uint32_t j;
            if (lt(bbe + bbbits - 1, 0u - 1022))
                j = bbe + 1075;
            else
                j = 54 - bbbits;
            bb2 += j;
            bd2 += j;
            uint32_t i = lt(bb2, bd2) ? bb2 : bd2;
            if (lt(bs2, i))
                i = bs2;
            if (lt(0, i))
            {
                bb2 -= i;
                bd2 -= i;
                bs2 -= i;
            }
            if (lt(0, bb5))
            {
                g.st32(BS, call(rdram, ctx, runtime, 0x2A0008u, {g.ld32(BS), bb5}));
                const uint32_t bb1 = call(rdram, ctx, runtime, 0x29FDD0u, {g.ld32(BB1), g.ld32(BS), g.ld32(BB)});
                g.st32(BB1, g.ld32(BB)); // the old bb is the spare now
                g.st32(BB, bb1);
            }
            if (lt(0, bb2))
                g.st32(BB, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(BB), bb2}));
            if (lt(0, bd5))
                g.st32(BD, call(rdram, ctx, runtime, 0x2A0008u, {g.ld32(BD), bd5}));
            if (lt(0, bd2))
                g.st32(BD, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(BD), bd2}));
            if (lt(0, bs2))
                g.st32(BS, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(BS), bs2}));
            const uint32_t delta = call(rdram, ctx, runtime, 0x2A0268u, {g.ld32(DELTA), g.ld32(BB), g.ld32(BD)});
            g.st32(DELTA, delta);
            dsign = static_cast<int16_t>(g.ld16(delta + 0xE)) != 0;
            g.st16(delta + 0xE, 0);
            call(rdram, ctx, runtime, 0x2A0200u, {delta, g.ld32(BS)});
            const int64_t order = static_cast<int64_t>(reg64(ctx, 2));
            if (order < 0)
            {
                // less than half an ulp off: done, unless the mantissa is a power of two
                if (dsign || lowSigned(rv) != 0 || (hi(rv) & 0xFFFFFu) != 0)
                    break;
                g.st32(DELTA, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(DELTA), 1}));
                if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x2A0200u, {g.ld32(DELTA), g.ld32(BS)})) > 0)
                    goto drop_down;
                break;
            }
            if (order == 0)
            {
                // exactly half-way between
                if (dsign)
                {
                    if ((hi(rv) & 0xFFFFFu) == 0xFFFFFu && lowSigned(rv) == -1)
                    {
                        rv = static_cast<uint64_t>((hi(rv) & 0x7FF00000u) + 0x100000u) << 32;
                        break;
                    }
                }
                else if ((hi(rv) & 0xFFFFFu) == 0 && lowSigned(rv) == 0)
                {
                drop_down:
                    // the boundary: one exponent down, all mantissa bits set (the game's union at +0x1D8 keeps its
                    // low word)
                    const uint32_t h = ((hi(rv) & 0x7FF00000u) + 0xFFF00000u) | 0xFFFFFu;
                    g.st64(at(0x1D8), g.ld64(at(0x1D8)) & 0xFFFFFFFFull);
                    rv = (static_cast<uint64_t>(h) << 32) | 0xFFFFFFFFull;
                    break;
                }
                if ((lowSigned(rv) & 1) == 0)
                    break;
                if (dsign)
                    rv = add(rv, ulp(rv));
                else
                {
                    rv = sub(rv, ulp(rv));
                    if (cmp(rv, 0) == 0)
                        goto undfl;
                }
                break;
            }
            call(rdram, ctx, runtime, 0x2A0730u, {g.ld32(DELTA), g.ld32(BS)});
            aadj = reg64(ctx, 2);
            if (cmp(aadj, two) <= 0)
            {
                if (dsign)
                    aadj = aadj1 = one;
                else if (lowSigned(rv) != 0 || (hi(rv) & 0xFFFFFu) != 0)
                {
                    if (lowSigned(rv) == 1 && static_cast<int32_t>(hi(rv)) == 0)
                        goto undfl;
                    aadj = one;
                    aadj1 = minusOne;
                }
                else
                {
                    // a power of two to round down: the next one is half as far
                    if (cmp(aadj, one) < 0)
                        aadj = half;
                    else
                        aadj = mul(aadj, half);
                    aadj1 = sub(0, aadj);
                }
            }
            else
            {
                aadj = mul(aadj, half);
                aadj1 = dsign ? aadj : sub(0, aadj);
            }
            const uint32_t yExp = hi(rv) & 0x7FF00000u;
            g.st32(Y, yExp);
            const uint64_t rv0 = rv;
            if (yExp == 0x7FE00000u)
            {
                // near overflow: correct at a lower exponent
                rv = withHi(rv, hi(rv) - 0x3500000u);
                rv = add(rv, mul(aadj1, ulp(rv)));
                if ((hi(rv) & 0x7FF00000u) > 0x7C9FFFFFu)
                {
                    if (static_cast<int32_t>(hi(rv0)) == 0x7FEFFFFF && lowSigned(rv0) == -1)
                        goto ovfl;
                    // the largest double (built in the game's union at +0x1E0)
                    g.st64(at(0x1E0), 0x7FEFFFFFFFFFFFFFull);
                    rv = 0x7FEFFFFFFFFFFFFFull;
                    continue;
                }
                rv = withHi(rv, hi(rv) + 0x3500000u);
            }
            else
            {
                if (!(0x3400000u < yExp))
                {
                    if (cmp(aadj, one) >= 0)
                    {
                        aadj1 = truncated(add(aadj, half));
                        if (!dsign)
                            aadj1 = sub(0, aadj1);
                    }
                }
                else
                    setReg(ctx, 5, yExp); // a1 at Ulp (its mask has it)
                rv = add(rv, mul(aadj1, ulp(rv)));
            }
            if (g.ld32(Y) == (hi(rv) & 0x7FF00000u))
            {
                // can we stop now? (the tolerances are conservative)
                aadj = sub(aadj, truncated(aadj));
                if (dsign || lowSigned(rv) != 0 || (hi(rv) & 0xFFFFFu) != 0)
                {
                    if (cmp(aadj, g.ld64(0x6AE158u)) < 0 || cmp(aadj, g.ld64(0x6AE160u)) > 0)
                        break;
                }
                else if (cmp(aadj, g.ld64(0x6AE168u)) < 0)
                    break;
            }
        }
        for (const uint32_t place : {BB, BD, BS, BD0, DELTA, BB1})
            call(rdram, ctx, runtime, 0x29F960u, {g.ld32(place)});
        goto ret;
    ovfl:
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), 34);
        rv = g.ld64(0x6ACB50u); // inf
        goto ret;
    undfl:
        rv = 0;
        g.st32(call(rdram, ctx, runtime, 0x312268u, {}), 34);
        goto ret;
    }
    ret0:
    s = s00;
    g.st32(SIGN, 0);
    ret:
    if (g.ld32(at(0x188)) != 0)
        g.st32(g.ld32(at(0x188)), s);
    if (g.ld32(SIGN) != 0)
    {
        dcall(0x1F7660u, 0, rv);
        retVoid(ctx);
        return;
    }
    setReg64(ctx, 2, rv);
    retVoid(ctx);
}
} // namespace fn_002a0800

// ===== 0x2A1758 BigintQuotientDigit (was 002a1758_BigintQuotientDigit.cpp) =====
// 0x2A1758 BigintQuotientDigit (b, S): newlib's quorem for dtoa: one decimal digit q = b / S (0 when b has fewer words), b -= q * S. q starts as
// b's top word / (S's top word + 1) (the game's divide-by-zero trap when that is 0), the words (+0x10 count, +0x14 words)
// are done 16 bits at a time with carry and borrow, then, while b >= S (0x2A0200 cmp), once more with q + 1; zero top words
// are trimmed. Returns q
#include "decomp_d.h"
namespace fn_002a1758 {
PS2X_DECOMP(0x2A1758, BigintQuotientDigit, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = arg(ctx, 0), S = arg(ctx, 1);
    int32_t n = static_cast<int32_t>(g.ld32(S + 0x10));
    if (static_cast<int32_t>(g.ld32(b + 0x10)) < n)
    {
        ret(ctx, 0);
        return;
    }
    --n;
    const uint32_t sx0 = S + 0x14, sxe = sx0 + n * 4, bx0 = b + 0x14;
    uint32_t bxe = bx0 + n * 4;
    const uint32_t top = g.ld32(bxe), divisor = g.ld32(sxe) + 1;
    uint32_t q = divuLo(ctx, top, divisor);
    if (divisor == 0)
        divZeroBreak(rdram, ctx, runtime);
    const auto trim = [&](uint32_t at) { // drop zero top words (b's count becomes n)
        while (bx0 < (at -= 4))
        {
            if (g.ld32(at) != 0)
                break;
            --n;
        }
        g.st32(b + 0x10, n);
    };
    if (q != 0)
    {
        uint32_t carry = 0, sx = sx0, bx = bx0;
        int32_t borrow = 0;
        do
        {
            const uint32_t si = g.ld32(sx), bi = g.ld32(bx);
            sx += 4;
            const uint32_t ys = (si & 0xFFFF) * q + carry;
            const uint32_t z = (si >> 16) * q + (ys >> 16);
            carry = z >> 16;
            const int32_t lo = static_cast<int32_t>((bi & 0xFFFF) - (ys & 0xFFFF) + static_cast<uint32_t>(borrow));
            borrow = lo >> 16;
            const int32_t hi = static_cast<int32_t>((bi >> 16) - (z & 0xFFFF) + static_cast<uint32_t>(borrow));
            borrow = hi >> 16;
            g.st16(bx, static_cast<uint16_t>(lo));
            g.st16(bx + 2, static_cast<uint16_t>(hi));
            bx += 4;
        } while (sxe >= sx);
        if (top == 0) // (the top word as it was before; only possible after the divide trap)
            trim(bxe);
    }
    setReg(ctx, 4, b);
    setReg(ctx, 5, S);
    jal(rdram, ctx, runtime, 0x2A0200u); // cmp
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        ret(ctx, q);
        return;
    }
    ++q;
    uint32_t carry = 0, sx = sx0, bx = bx0;
    int32_t borrow = 0;
    do
    {
        const uint32_t si = g.ld32(sx), bi = g.ld32(bx);
        sx += 4;
        const uint32_t ys = (si & 0xFFFF) + carry;
        const uint32_t z = (si >> 16) + (ys >> 16);
        carry = z >> 16;
        const int32_t lo = static_cast<int32_t>((bi & 0xFFFF) - (ys & 0xFFFF) + static_cast<uint32_t>(borrow));
        borrow = lo >> 16;
        const int32_t hi = static_cast<int32_t>((bi >> 16) - (z & 0xFFFF) + static_cast<uint32_t>(borrow));
        borrow = hi >> 16;
        g.st16(bx, static_cast<uint16_t>(lo));
        g.st16(bx + 2, static_cast<uint16_t>(hi));
        bx += 4;
    } while (sxe >= sx);
    bxe = bx0 + n * 4;
    if (g.ld32(bxe) == 0)
        trim(bxe);
    ret(ctx, q);
}
} // namespace fn_002a1758

// ===== 0x2A1970 DoubleToDecimal_2A1970 (was 002a1970_DoubleToDecimal_2A1970.cpp) =====
// 0x2A1970 DoubleToDecimal_2A1970(d, mode, ndigits, decpt, sign, rve): newlib's _dtoa_r (David Gay's netlib
// dtoa, an older version) with soft doubles (as in StrToDouble_2A0800) and the result buffer in globals (0x682C90,
// its size class at 0x707BF4, which starts at 3 here; Balloc 0x29F900) instead of the reent. The sign goes to
// *sign and is dropped; Infinity / NaN (*decpt 9999) and 0 (*decpt 1) answer constant strings (0x6AE170 / 0x6AE180
// / 0x6AE188). Else k ~ log10(d) from d2b (0x2A05C0); modes 0-9 (6-9: no quick try) set the digit count; a quick
// try with doubles (up to 14 digits), the small-integer case (k <= 14), else the bigint digit loop (QuotientDigit
// 0x2A1758, MultAdd 0x29FA48, Steele & White's shortest digits when "left-right"), rounding the last digit. *decpt
// = k + 1; *rve = the end; returns the digits (the result buffer).
#include "ps2x_decomp.h"
namespace fn_002a1970 {
PS2X_DECOMP(0x2A1970, DoubleToDecimal_2A1970, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t d0 = reg64(ctx, 4);
    const uint32_t decpt = arg(ctx, 3), sign = arg(ctx, 4), rve = arg(ctx, 5);
    const Frame frame(ctx, 0x250);
    auto at = [&](uint32_t o) { return frame.at(o); };
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    auto add = [&](uint64_t a, uint64_t b) { return dcall(0x1F7608u, a, b); };
    auto sub = [&](uint64_t a, uint64_t b) { return dcall(0x1F7660u, a, b); };
    auto mul = [&](uint64_t a, uint64_t b) { return dcall(0x1F76C8u, a, b); };
    auto div = [&](uint64_t a, uint64_t b) { return dcall(0x1F7970u, a, b); };
    auto cmp = [&](uint64_t a, uint64_t b) { return static_cast<int64_t>(dcall(0x1F7BF0u, a, b)); };
    auto fromInt = [&](uint64_t i) {
        setReg64(ctx, 4, i);
        call(rdram, ctx, runtime, 0x1F7C40u, {});
        return reg64(ctx, 2);
    };
    auto toInt = [&](uint64_t x) {
        setReg64(ctx, 4, x);
        call(rdram, ctx, runtime, 0x1F7CF8u, {});
        return reg64(ctx, 2);
    };
    auto hi = [](uint64_t x) { return static_cast<uint32_t>(x >> 32); };
    auto lo = [](uint64_t x) { return static_cast<uint32_t>(x); };
    auto withHi = [](uint64_t x, uint32_t h) { return (x & 0xFFFFFFFFull) | (static_cast<uint64_t>(h) << 32); };
    auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    auto s8 = [&](uint32_t p) { return static_cast<int32_t>(static_cast<int8_t>(g.ld8(p))); };
    const uint64_t one = 0x3FF0000000000000ull, half = 0x3FE0000000000000ull, ten = 0x4024000000000000ull;
    const uint32_t tens = 0x6ADF90u, bigtens = 0x6AE048u;
    const uint32_t RESULT = 0x682C90u, RESULT_K = 0x707BF4u;
    // the stack: be / bbits +0x140 / +0x144, mode +0x148, ndigits +0x14C, decpt +0x150, rve +0x154, b2 +0x158, b5
    // +0x15C, ilim +0x160, ilim0 +0x164, ilim1 +0x168, k0 +0x16C, k_check +0x170, leftright +0x174, s5 +0x178,
    // spec_case +0x17C, try_quick +0x180, denorm +0x184, the spare bigint +0x188, S +0x18C, mhi +0x190, mlo +0x194,
    // d2 +0x198, s0 (the digits) +0x1A0, mode < 2 +0x1A4
    const uint32_t MODE = at(0x148), NDIGITS = at(0x14C), B2 = at(0x158), B5 = at(0x15C), ILIM = at(0x160);
    const uint32_t ILIM0 = at(0x164), ILIM1 = at(0x168), K0 = at(0x16C), KCHECK = at(0x170), LEFTRIGHT = at(0x174);
    const uint32_t S5 = at(0x178), SPEC = at(0x17C), QUICK = at(0x180), DENORM = at(0x184), SPARE = at(0x188);
    const uint32_t SS = at(0x18C), MHI = at(0x190), MLO = at(0x194), D2 = at(0x198), S0 = at(0x1A0), MODE2 = at(0x1A4);
    g.st32(MODE, arg(ctx, 1));
    g.st32(NDIGITS, arg(ctx, 2));
    g.st32(at(0x150), decpt);
    g.st32(at(0x154), rve);
    g.st32(SPARE, call(rdram, ctx, runtime, 0x29F8D8u, {at(0x00)}));
    uint32_t b = call(rdram, ctx, runtime, 0x29F8D8u, {at(0x40)}); // s7 in the game
    g.st32(MHI, 0);
    g.st32(SS, call(rdram, ctx, runtime, 0x29F8D8u, {at(0x100)}));
    g.st32(MLO, 0);
    uint64_t d = d0, ds = 0, eps = 0;
    uint32_t s = 0, k = 0, i = 0, j = 0, ieps = 0, L = 0, s2 = 0, m2 = 0, m5 = 0, dig = 0;
    int64_t jj = 0, j1 = 0;
    if (const uint32_t result = g.ld32(RESULT); result != 0)
    {
        g.st16(result + 0xC, 0);
        const uint32_t rk = g.ld32(RESULT_K);
        g.st32(result + 4, rk);
        g.st32(result + 8, 1u << (rk & 31));
    }
    if (static_cast<int32_t>(hi(d)) < 0)
    {
        g.st32(sign, 1);
        d = withHi(d, hi(d) & 0x7FFFFFFFu);
    }
    else
        g.st32(sign, 0);
    if ((hi(d) & 0x7FF00000u) == 0x7FF00000u)
    {
        // Infinity or NaN
        g.st32(decpt, 9999);
        const bool inf = lo(d) == 0 && (hi(d) & 0xFFFFFu) == 0;
        const uint32_t str = inf ? 0x6AE170u : 0x6AE180u;
        if (rve != 0)
            g.st32(rve, str + (inf ? 8 : 3));
        ret(ctx, str);
        return;
    }
    if (cmp(d, 0) == 0)
    {
        g.st32(decpt, 1);
        if (rve != 0)
            g.st32(rve, 0x6AE188u + 1);
        ret(ctx, 0x6AE188u);
        return;
    }
    setReg(ctx, 6, at(0x140));
    setReg(ctx, 7, at(0x144));
    setReg64(ctx, 5, d);
    b = call(rdram, ctx, runtime, 0x2A05C0u, {b});
    {
        uint32_t bbits;
        i = static_cast<uint32_t>(d >> 52) & 0x7FF;
        if (i != 0)
        {
            g.st64(D2, (d & 0xFFFFFFFFull) | (static_cast<uint64_t>((hi(d) & 0xFFFFFu) | 0x3FF00000u) << 32));
            i -= 1023;
            g.st32(DENORM, 0);
            bbits = g.ld32(at(0x144));
        }
        else
        {
            // a denormal: the top bits as an integer
            bbits = g.ld32(at(0x144));
            const uint32_t sum = bbits + g.ld32(at(0x140));
            i = sum + 1074;
            uint64_t x;
            if (!lt(i, 33))
                x = sx(hi(d) << ((0u - i) & 31)) | sx(lo(d) >> ((sum + 1042) & 31));
            else
                x = sx(lo(d) << ((0u - i) & 31));
            uint64_t d2 = fromInt(x);
            g.st64(D2, d2);
            if (static_cast<int64_t>(x) < 0)
            {
                d2 = add(d2, 0x41F0000000000000ull);
                g.st64(D2, d2);
            }
            i -= 1075;
            g.st32(DENORM, 1);
            d2 = g.ld64(D2);
            g.st64(D2, withHi(d2, hi(d2) + 0xFE100000u));
        }
        // k ~ log10(d): (d2 - 1.5) * log10(e) / 2 ... + i * log10(2)
        const uint64_t t = add(mul(sub(g.ld64(D2), 0x3FF8000000000000ull), g.ld64(0x6AE190u)), g.ld64(0x6AE198u));
        ds = add(t, mul(fromInt(sx(i)), g.ld64(0x6AE1A0u)));
        uint64_t kv = toInt(ds);
        if (cmp(ds, 0) < 0)
        {
            const int64_t c = cmp(ds, fromInt(kv));
            if (c != 0)
                kv = sx(lo(kv) - 1);
        }
        k = lo(kv);
        g.st32(KCHECK, 1);
        if (k < 23)
        {
            g.st32(KCHECK, 0);
            if (cmp(d, g.ld64(tens + 8 * k)) < 0)
                --k;
        }
        j = bbits - i - 1;
        if (!lt(j, 0))
        {
            g.st32(B2, 0);
            s2 = j;
        }
        else
        {
            g.st32(B2, 0u - j);
            s2 = 0;
        }
        if (!lt(k, 0))
        {
            g.st32(B5, 0);
            s2 += k;
            g.st32(S5, k);
        }
        else
        {
            g.st32(B5, 0u - k);
            g.st32(B2, g.ld32(B2) - k);
            g.st32(S5, 0);
        }
    }
    // the mode: 6-9 like 2-5 without the quick try, others 0
    g.st32(QUICK, 1);
    if (g.ld32(MODE) > 9)
        g.st32(MODE, 0);
    if (!lt(g.ld32(MODE), 6))
    {
        g.st32(QUICK, 0);
        g.st32(MODE, g.ld32(MODE) - 4);
    }
    g.st32(LEFTRIGHT, 1);
    switch (g.ld32(MODE))
    {
    case 0:
    case 1:
        g.st32(ILIM1, 0xFFFFFFFFu);
        i = 18;
        g.st32(ILIM, 0xFFFFFFFFu);
        g.st32(NDIGITS, 0);
        break;
    case 2:
        g.st32(LEFTRIGHT, 0);
        [[fallthrough]];
    case 4:
        i = lt(0, g.ld32(NDIGITS)) ? g.ld32(NDIGITS) : 1;
        g.st32(NDIGITS, i);
        g.st32(ILIM1, i);
        g.st32(ILIM, i);
        break;
    case 3:
        g.st32(LEFTRIGHT, 0);
        [[fallthrough]];
    case 5:
        i = g.ld32(NDIGITS) + k + 1;
        g.st32(ILIM1, i - 1);
        g.st32(ILIM, i);
        if (!lt(0, i))
            i = 1;
        break;
    default: // modes 6-9 came down to 2-5; a negative one keeps i as it was
        break;
    }
    // the result buffer: big enough for i digits (size class from 3)
    {
        g.st32(RESULT_K, 3);
        if (!(i < 0x34))
        {
            uint32_t size = 0x20;
            do
            {
                size <<= 1;
                g.st32(RESULT_K, g.ld32(RESULT_K) + 1);
            } while (!(i < size + 20));
        }
        const bool quickOk = g.ld32(ILIM) < 15;
        const uint32_t result = g.ld32(RESULT);
        if (result == 0 || lt(g.ld32(result + 4), g.ld32(RESULT_K)))
        {
            call(rdram, ctx, runtime, 0x29F960u, {result});
            g.st32(RESULT, call(rdram, ctx, runtime, 0x29F900u, {g.ld32(RESULT_K)}));
        }
        s = g.ld32(RESULT);
        g.st32(S0, s);
        if (!quickOk || g.ld32(QUICK) == 0)
            goto small_int;
    }
    // the quick try with doubles
    ieps = 2;
    g.st64(D2, d);
    g.st32(K0, k);
    g.st32(ILIM0, g.ld32(ILIM));
    if (lt(0, k))
    {
        ds = g.ld64(tens + 8 * (k & 15));
        j = static_cast<uint32_t>(static_cast<int32_t>(k) >> 4);
        if (j & 16)
        {
            // prevent overflows
            j &= 15;
            ieps = 3;
            d = div(d, g.ld64(bigtens + 0x20));
        }
        for (uint32_t t = bigtens; j != 0; j = static_cast<uint32_t>(static_cast<int32_t>(j) >> 1), t += 8)
            if (j & 1)
            {
                ++ieps;
                ds = mul(ds, g.ld64(t));
            }
        d = div(d, ds);
    }
    else if (const uint32_t j1u = 0u - k; j1u != 0)
    {
        d = mul(d, g.ld64(tens + 8 * (j1u & 15)));
        j = static_cast<uint32_t>(static_cast<int32_t>(j1u) >> 4);
        for (uint32_t t = bigtens; j != 0; j = static_cast<uint32_t>(static_cast<int32_t>(j) >> 1), t += 8)
            if (j & 1)
            {
                ++ieps;
                d = mul(d, g.ld64(t));
            }
    }
    if (g.ld32(KCHECK) != 0 && cmp(d, one) < 0 && lt(0, g.ld32(ILIM)))
    {
        if (!lt(0, g.ld32(ILIM1)))
            goto fast_failed;
        g.st32(ILIM, g.ld32(ILIM1));
        --k;
        d = mul(d, ten);
        ++ieps;
    }
    eps = add(mul(fromInt(sx(ieps)), d), 0x401C000000000000ull);
    eps = withHi(eps, hi(eps) - 0x3400000u);
    if (g.ld32(ILIM) == 0)
    {
        d = sub(d, 0x4014000000000000ull);
        if (cmp(d, eps) > 0)
            goto one_digit;
        if (cmp(d, sub(0, eps)) < 0)
            goto no_digits;
        goto fast_failed;
    }
    if (g.ld32(LEFTRIGHT) != 0)
    {
        // Steele & White: only the digits needed
        eps = sub(div(half, g.ld64(tens + 8 * (g.ld32(ILIM) - 1))), eps);
        for (i = 0;;)
        {
            L = lo(toInt(d));
            d = sub(d, fromInt(sx(L)));
            g.st8(s++, static_cast<uint8_t>('0' + L));
            if (cmp(d, eps) < 0)
            {
                ++k;
                goto ret1;
            }
            if (cmp(sub(one, d), eps) < 0)
                goto bump_up_k;
            if (!lt(++i, g.ld32(ILIM)))
                break;
            eps = mul(eps, ten);
            d = mul(d, ten);
        }
    }
    else
    {
        // ilim digits, then fix them up
        eps = mul(eps, g.ld64(tens + 8 * (g.ld32(ILIM) - 1)));
        for (i = 1;; ++i)
        {
            L = lo(toInt(d));
            d = sub(d, fromInt(sx(L)));
            g.st8(s++, static_cast<uint8_t>('0' + L));
            if (i == g.ld32(ILIM))
                break;
            d = mul(d, ten);
        }
        if (cmp(d, add(eps, half)) > 0)
        {
            ++k;
            goto bump_up;
        }
        ++k; // (the game counts it before the test that gives up)
        if (cmp(d, sub(half, eps)) < 0)
        {
            while (s8(--s) == '0')
            {
            }
            ++s;
            goto ret1;
        }
    }
    fast_failed:
    d = g.ld64(D2);
    k = g.ld32(K0);
    g.st32(ILIM, g.ld32(ILIM0));
    s = g.ld32(S0);

    small_int:
    // a "small" integer: one digit at a time with doubles
    if (!lt(g.ld32(at(0x140)), 0) && lt(k, 15))
    {
        ds = g.ld64(tens + 8 * k);
        if (lt(g.ld32(NDIGITS), 0) && !lt(0, g.ld32(ILIM)))
        {
            if (lt(g.ld32(ILIM), 0))
                goto no_digits;
            if (cmp(d, mul(ds, 0x4014000000000000ull)) <= 0)
                goto no_digits;
            goto one_digit;
        }
        ++k;
        for (i = 1;;)
        {
            L = lo(toInt(div(d, ds)));
            d = sub(d, mul(fromInt(sx(L)), ds));
            g.st8(s++, static_cast<uint8_t>('0' + L));
            if (i == g.ld32(ILIM))
                break;
            d = mul(d, ten);
            const bool zero = cmp(d, 0) == 0;
            ++i;
            if (zero)
                goto ret1;
        }
        d = add(d, d);
        if (cmp(d, ds) > 0)
            goto bump_up;
        if (cmp(d, ds) != 0 || (L & 1) == 0)
            goto ret1;
        goto bump_up;
    }
    {
        m2 = g.ld32(B2);
        m5 = g.ld32(B5);
        g.st32(MODE2, lt(g.ld32(MODE), 2) ? 1 : 0);
        if (g.ld32(LEFTRIGHT) != 0)
        {
            if (g.ld32(MODE2) != 0)
                i = g.ld32(DENORM) != 0 ? g.ld32(at(0x140)) + 1075 : 54 - g.ld32(at(0x144));
            else
            {
                j = g.ld32(ILIM) - 1;
                if (!lt(g.ld32(B5), j))
                    m5 = g.ld32(B5) - j;
                else
                {
                    m5 = 0;
                    const uint32_t more = j - g.ld32(B5);
                    g.st32(B5, g.ld32(B5) + more);
                    g.st32(S5, g.ld32(S5) + more);
                }
                i = g.ld32(ILIM);
                if (lt(i, 0))
                {
                    m2 = g.ld32(B2) - i;
                    i = 0;
                }
            }
            s2 += i;
            const uint32_t header = call(rdram, ctx, runtime, 0x29F8D8u, {at(0x80)});
            g.st32(B2, g.ld32(B2) + i);
            g.st32(MHI, call(rdram, ctx, runtime, 0x29FD98u, {header, 1}));
        }
        if (lt(0, m2) && lt(0, s2))
        {
            i = lt(m2, s2) ? m2 : s2;
            s2 -= i;
            m2 -= i;
            g.st32(B2, g.ld32(B2) - i);
        }
        if (lt(0, g.ld32(B5)))
        {
            if (g.ld32(LEFTRIGHT) != 0)
            {
                if (lt(0, m5))
                {
                    g.st32(MHI, call(rdram, ctx, runtime, 0x2A0008u, {g.ld32(MHI), m5}));
                    const uint32_t b1 = call(rdram, ctx, runtime, 0x29FDD0u, {g.ld32(SPARE), g.ld32(MHI), b});
                    g.st32(SPARE, b);
                    b = b1;
                }
                if (const uint32_t rest = g.ld32(B5) - m5; rest != 0)
                    b = call(rdram, ctx, runtime, 0x2A0008u, {b, rest});
            }
            else
                b = call(rdram, ctx, runtime, 0x2A0008u, {b, g.ld32(B5)});
        }
        g.st32(SS, call(rdram, ctx, runtime, 0x29FD98u, {g.ld32(SS), 1}));
        if (lt(0, g.ld32(S5)))
            g.st32(SS, call(rdram, ctx, runtime, 0x2A0008u, {g.ld32(SS), g.ld32(S5)}));
        // d a normalized power of two (modes 0 / 1 only; the game leaves spec_case as it was otherwise)
        if (g.ld32(MODE2) != 0)
        {
            if (lo(d) == 0 && (hi(d) & 0xFFFFFu) == 0 && (hi(d) & 0x7FF00000u) != 0)
            {
                ++s2;
                g.st32(SPEC, 1);
                g.st32(B2, g.ld32(B2) + 1);
            }
            else
                g.st32(SPEC, 0);
        }
        // shift so the divisor has 4 leading zero bits
        if (g.ld32(S5) != 0)
        {
            const uint32_t S = g.ld32(SS);
            i = s2 - call(rdram, ctx, runtime, 0x29FC50u, {g.ld32(S + 0x14 + 4 * (g.ld32(S + 0x10) - 1))});
        }
        else
            i = s2 + 1;
        i &= 31;
        if (i != 0)
            i = 32 - i;
        if (lt(4, i))
        {
            i -= 4;
            s2 += i;
            m2 += i;
            g.st32(B2, g.ld32(B2) + i);
        }
        else if (lt(i, 4))
        {
            i += 28;
            s2 += i;
            m2 += i;
            g.st32(B2, g.ld32(B2) + i);
        }
        if (lt(0, g.ld32(B2)))
            b = call(rdram, ctx, runtime, 0x2A0080u, {b, g.ld32(B2)});
        if (lt(0, s2))
            g.st32(SS, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(SS), s2}));
        if (g.ld32(KCHECK) != 0)
        {
            if (static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SS)}))) < 0)
            {
                --k;
                b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10, 0});
                if (g.ld32(LEFTRIGHT) != 0)
                    g.st32(MHI, call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(MHI), 10, 0}));
                g.st32(ILIM, g.ld32(ILIM1));
            }
        }
        if (!lt(0, g.ld32(ILIM)) && !lt(g.ld32(MODE), 3))
        {
            if (lt(g.ld32(ILIM), 0))
                goto no_digits;
            g.st32(SS, call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(SS), 5, 0}));
            if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SS)})) > 0)
                goto one_digit;
            goto no_digits;
        }
        if (g.ld32(LEFTRIGHT) != 0)
        {
            if (lt(0, m2))
                g.st32(MHI, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(MHI), m2}));
            // mlo: mhi, or for the power-of-two case a copy with mhi doubled
            if (g.ld32(SPEC) != 0)
            {
                const uint32_t header = call(rdram, ctx, runtime, 0x29F8D8u, {at(0xC0)});
                g.st32(MLO, call(rdram, ctx, runtime, 0x29F9D0u, {header, g.ld32(g.ld32(MHI) + 4)}));
                call(rdram, ctx, runtime, 0x29F988u, {g.ld32(MLO), g.ld32(MHI)});
                g.st32(MHI, call(rdram, ctx, runtime, 0x2A0080u, {g.ld32(MHI), 1}));
            }
            else
                g.st32(MLO, g.ld32(MHI));
            ++k;
            for (i = 1;; ++i)
            {
                dig = call(rdram, ctx, runtime, 0x2A1758u, {b, g.ld32(SS)}) + '0';
                // do we yet have the shortest decimal string that will round to d?
                jj = static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(MLO)})));
                const uint32_t delta = call(rdram, ctx, runtime, 0x2A0268u, {g.ld32(SPARE), g.ld32(SS), g.ld32(MHI)});
                g.st32(SPARE, delta);
                j1 = 1;
                if (g.ld16(delta + 0xE) == 0)
                    j1 = static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SPARE)})));
                if (j1 == 0 && g.ld32(MODE) == 0 && (lo(d) & 1) == 0)
                {
                    if (dig == '9')
                        goto round_9_up;
                    if (jj > 0)
                        ++dig;
                    g.st8(s++, static_cast<uint8_t>(dig));
                    goto ret;
                }
                if (jj < 0 || (jj == 0 && g.ld32(MODE) == 0 && (lo(d) & 1) == 0))
                {
                    if (j1 > 0)
                    {
                        b = call(rdram, ctx, runtime, 0x2A0080u, {b, 1});
                        j1 = static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SS)})));
                        if (j1 > 0 || (j1 == 0 && (dig & 1) != 0))
                        {
                            if (dig++ == '9')
                                goto round_9_up;
                        }
                    }
                    g.st8(s++, static_cast<uint8_t>(dig));
                    goto ret;
                }
                if (j1 > 0)
                {
                    if (dig == '9')
                        goto round_9_up;
                    g.st8(s++, static_cast<uint8_t>(dig + 1));
                    goto ret;
                }
                g.st8(s++, static_cast<uint8_t>(dig));
                if (i == g.ld32(ILIM))
                    break;
                b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10, 0});
                if (g.ld32(MLO) == g.ld32(MHI))
                {
                    const uint32_t m = call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(MHI), 10, 0});
                    g.st32(MHI, m);
                    g.st32(MLO, m);
                }
                else
                {
                    g.st32(MLO, call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(MLO), 10, 0}));
                    g.st32(MHI, call(rdram, ctx, runtime, 0x29FA48u, {g.ld32(MHI), 10, 0}));
                }
            }
        }
        else
        {
            ++k;
            for (i = 1;; ++i)
            {
                dig = call(rdram, ctx, runtime, 0x2A1758u, {b, g.ld32(SS)}) + '0';
                g.st8(s++, static_cast<uint8_t>(dig));
                if (!lt(i, g.ld32(ILIM)))
                    break;
                b = call(rdram, ctx, runtime, 0x29FA48u, {b, 10, 0});
            }
        }
        // round off the last digit
        b = call(rdram, ctx, runtime, 0x2A0080u, {b, 1});
        jj = static_cast<int64_t>(sx(call(rdram, ctx, runtime, 0x2A0200u, {b, g.ld32(SS)})));
        if (jj > 0 || (jj == 0 && (dig & 1) != 0))
            goto roundoff;
        while (s8(--s) == '0')
        {
        }
        ++s;
        goto ret;
    }

    round_9_up:
    g.st8(s++, '9');
    roundoff:
    // (the digits before end in 9s: carry)
    while (s8(--s) == '9')
        if (s == g.ld32(S0))
        {
            ++k;
            g.st8(s++, '1');
            goto ret;
        }
    g.st8(s, static_cast<uint8_t>(g.ld8(s) + 1));
    ++s;
    goto ret;

    bump_up_k:
    ++k;
    bump_up:
    // round the quick digits up: 9s carry, all 9s become "1" with k one up
    while (s8(--s) == '9')
        if (s == g.ld32(S0))
        {
            ++k;
            g.st8(s, '0');
            break;
        }
    g.st8(s, static_cast<uint8_t>(g.ld8(s) + 1));
    ++s;
    goto ret1;

    no_digits:
    k = ~g.ld32(NDIGITS) + 1;
    goto ret;
    one_digit:
    k += 2;
    s = g.ld32(S0);
    g.st8(s++, '1');

    ret:
    call(rdram, ctx, runtime, 0x29F960u, {g.ld32(SPARE)});
    call(rdram, ctx, runtime, 0x29F960u, {g.ld32(SS)});
    if (g.ld32(MHI) != 0)
    {
        if (g.ld32(MLO) != 0 && g.ld32(MLO) != g.ld32(MHI))
            call(rdram, ctx, runtime, 0x29F960u, {g.ld32(MLO)});
        call(rdram, ctx, runtime, 0x29F960u, {g.ld32(MHI)});
    }
    ret1:
    call(rdram, ctx, runtime, 0x29F960u, {b});
    g.st8(s, 0);
    g.st32(g.ld32(at(0x150)), k);
    if (g.ld32(at(0x154)) != 0)
        g.st32(g.ld32(at(0x154)), s);
    ret(ctx, g.ld32(S0));
}
} // namespace fn_002a1970

// ===== 0x2A2B30 ResetState2A2B30 (was 002a2b30_ResetState2A2B30.cpp) =====
// 0x2A2B30 ResetState2A2B30 (obj): obj->+0x40 = -1 (64-bit), obj->+0 |= 0x240C, 0x29C620(obj), obj->+0x38 = -1; returns -1
#include "decomp_d.h"
namespace fn_002a2b30 {
PS2X_DECOMP(0x2A2B30, ResetState2A2B30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st64(obj + 0x40, 0xFFFFFFFFFFFFFFFFull);
    g.st32(obj, g.ld32(obj) | 0x240Cu);
    jal(rdram, ctx, runtime, 0x29C620u, {obj});
    g.st32(obj + 0x38, 0xFFFFFFFFu);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_002a2b30

// ===== 0x2A2B70 CloseStream (was 002a2b70_CloseStream.cpp) =====
// 0x2A2B70 CloseStream (s): -1 when it is not open (+0x38 negative); else flushes (0x2A2E98(s, +0x10, +0x14 - +0x10)), 0x29D558(s),
// closes the file with the vtable (+0x50) +0x84 slot, 0x29CB80(s, 0, 0, 0), clears the buffer fields, 0x29C5C0(s), and marks
// it closed (+0 = 0xFBAD240C, +0x38 = -1, the 64-bit +0x40 = -1); returns the close result, or the flush result when that was 0
#include "decomp_d.h"
namespace fn_002a2b70 {
PS2X_DECOMP(0x2A2B70, CloseStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    if (static_cast<int32_t>(g.ld32(s + 0x38)) < 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t start = g.ld32(s + 0x10);
    setReg64(ctx, 4, s64);
    setReg(ctx, 5, start);
    setReg(ctx, 6, g.ld32(s + 0x14) - start);
    jal(rdram, ctx, runtime, 0x2A2E98u);
    const uint64_t flushed = reg64(ctx, 2);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x29D558u);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x84));
    const uint64_t closed = reg64(ctx, 2);
    setReg64(ctx, 4, s64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    jal(rdram, ctx, runtime, 0x29CB80u);
    g.st32(s + 0xC, 0);
    g.st32(s + 4, 0);
    g.st32(s + 8, 0);
    g.st32(s + 0x14, 0);
    g.st32(s + 0x10, 0);
    g.st32(s + 0x18, 0);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x29C5C0u);
    g.st64(s + 0x40, ~0ull);
    g.st32(s, 0xFBAD240Cu);
    g.st32(s + 0x38, 0xFFFFFFFFu);
    setReg64(ctx, 2, closed != 0 ? closed : flushed);
    retVoid(ctx);
}
} // namespace fn_002a2b70

// ===== 0x2A2C48 OpenStreamFile (was 002a2c48_OpenStreamFile.cpp) =====
// 0x2A2C48 OpenStreamFile (fp, name, mode): opens name for the stream fp (newlib fopen's second half). Returns 0 if fp already has a file
// (+0x38 >= 0). Mode "r" / "w" / "a" (else errno EINVAL, 0): open flags 0 / 1|0x600 / 1|0x208, stream flags 8 / 4 / 0x1004;
// a '+' (or "b+") makes them 2|... and keeps only the append flag. open is 0x3219E0 (name, flags, 0666); on success fp gets
// the file and its flags (+0 & ~0x100D | the new ones); an append stream seeks to the end through its seek method
// ([fp+0x50] +0x44: fp, 0, SEEK_END, 3), failing unless errno is ESPIPE (0x1D); then 0x29C620 (fp) and returns fp
#include "decomp_d.h"
namespace fn_002a2c48 {
PS2X_DECOMP(0x2A2C48, OpenStreamFile, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), name = arg(ctx, 1);
    uint32_t mode = arg(ctx, 2);
    if (static_cast<int32_t>(g.ld32(fp + 0x38)) >= 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, name); // a0 = the name from here on (the errno call sees it)
    setReg(ctx, 8, 0);    // t0
    uint32_t openFlags, extra = 0, streamFlags;
    switch (static_cast<int8_t>(g.ld8(mode)))
    {
    case 'r': openFlags = 0; streamFlags = 8; break;
    case 'w': openFlags = 1; extra = 0x600; streamFlags = 4; break;
    case 'a': openFlags = 1; extra = 0x208; streamFlags = 0x1004; break;
    default:
        setReg(ctx, 5, 1);        // a1
        setReg(ctx, 6, mode + 1); // a2
        g.st32(jal(rdram, ctx, runtime, 0x312268u), 22); // errno = EINVAL
        ret(ctx, 0);
        return;
    }
    ++mode;
    const int8_t next = static_cast<int8_t>(g.ld8(mode));
    if (next == '+' || (next == 'b' && static_cast<int8_t>(g.ld8(mode + 1)) == '+'))
    {
        openFlags = 2; // read and write
        streamFlags &= 0x1000;
    }
    openFlags |= extra;
    const int32_t file = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x3219E0u, {name, openFlags, 0x1B6}));
    if (file < 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(fp + 0x38, static_cast<uint32_t>(file));
    g.st32(fp, (g.ld32(fp) & 0xFFFFEFF3u) | streamFlags);
    if ((streamFlags & 0x1000) != 0) // append: start at the end
    {
        const uint32_t seek = g.ld32(g.ld32(fp + 0x50) + 0x44);
        if (jal(rdram, ctx, runtime, seek, {fp, 0, 2, 3}) == 0xFFFFFFFFu &&
            g.ld32(jal(rdram, ctx, runtime, 0x312268u)) != 0x1D) // only ESPIPE is all right
        {
            ret(ctx, 0);
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x29C620u, {fp});
    ret(ctx, fp);
}
} // namespace fn_002a2c48

// ===== 0x2A2DB0 OpenStreamOnce (was 002a2db0_OpenStreamOnce.cpp) =====
// 0x2A2DB0 OpenStreamOnce (s, handle): only when s->+0x38 is negative (not open yet): s->+0x38 = handle, the flags +0 lose bits 2-3
// and gain 0x40, the 64-bit +0x40 = -1, then s's vtable (+0x50) +0x44 slot is called as (s, 0, 1, 3) (a seek); returns s
// unless that gave -1 and the error code (*0x312268()) is not 0x1D (then 0); 0 when already open
#include "decomp_d.h"
namespace fn_002a2db0 {
PS2X_DECOMP(0x2A2DB0, OpenStreamOnce, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    if (static_cast<int32_t>(g.ld32(s + 0x38)) >= 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t flags = (g.ld32(s) & ~0xCu) | 0x40u;
    const uint32_t vtable = g.ld32(s + 0x50);
    g.st32(s + 0x38, arg(ctx, 1));
    const uint32_t seek = g.ld32(vtable + 0x44);
    g.st64(s + 0x40, ~0ull);
    g.st32(s, flags);
    setReg64(ctx, 4, s64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 1);
    setReg(ctx, 7, 3);
    jal(rdram, ctx, runtime, seek);
    if (reg64(ctx, 2) != ~0ull)
    {
        setReg64(ctx, 2, s64);
        retVoid(ctx);
        return;
    }
    const uint32_t err = jal(rdram, ctx, runtime, 0x312268u);
    if (g.ld32(err) != 0x1D)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, s64);
    retVoid(ctx);
}
} // namespace fn_002a2db0

// ===== 0x2A2E48 ResetPointers (was 002a2e48_ResetPointers.cpp) =====
// 0x2A2E48 ResetPointers (obj): 0 when 0x29CF40(obj) fails, else sets the words at +4, +8, +0xC, +0x10, +0x14 and +0x18 to
// obj->+0x1C and returns obj
#include "decomp_d.h"
namespace fn_002a2e48 {
PS2X_DECOMP(0x2A2E48, ResetPointers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x29CF40u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t start = g.ld32(obj + 0x1C);
    for (uint32_t off : {0x8u, 0x18u, 0x14u, 0x10u, 0xCu, 0x4u})
        g.st32(obj + off, start);
    ret(ctx, obj);
}
} // namespace fn_002a2e48

// ===== 0x2A2E98 StreamWriteRaw (was 002a2e98_StreamWriteRaw.cpp) =====
// 0x2A2E98 StreamWriteRaw (s, buf, n): writes n bytes straight to the stream's file: with flag 0x1000 the position (+0x40) becomes -1,
// else when the buffer is not at its start (+8 != +0x10) it seeks back by the difference with the vtable (+0x50) +0x7C
// call (-1 is returned on failure) and notes the new position; writes with vtable +0x74, adds the bytes to the checksum
// (+0x48, 0x29D228) when one is kept, resets the buffer pointers to +0x1C (end +0x1C or +0x20); returns 0 when all was
// written, else -1 (0 for n = 0)
#include "decomp_d.h"
namespace fn_002a2e98 {
PS2X_DECOMP(0x2A2E98, StreamWriteRaw, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4), buf64 = reg64(ctx, 5), n64 = reg64(ctx, 6);
    const uint32_t s = static_cast<uint32_t>(s64);
    if (n64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    if ((g.ld32(s) & 0x1000) != 0)
        g.st64(s + 0x40, 0xFFFFFFFFFFFFFFFFull);
    else
    {
        const uint32_t start = g.ld32(s + 8), cur = g.ld32(s + 0x10);
        setReg(ctx, 5, cur - start);
        if (start != cur)
        {
            setReg64(ctx, 4, s64);
            setReg(ctx, 6, 1);
            jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x7C));
            const uint64_t pos = reg64(ctx, 2);
            if (pos == 0xFFFFFFFFFFFFFFFFull)
            {
                ret(ctx, -1);
                return;
            }
            g.st64(s + 0x40, pos);
        }
    }
    setReg64(ctx, 6, n64 & 0xFFFFFFFFull);
    setReg64(ctx, 4, s64);
    setReg64(ctx, 5, buf64);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x74));
    const uint64_t wrote = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(reg64(ctx, 2))));
    const uint32_t sum = g.ld16(s + 0x48);
    setReg(ctx, 4, sum);
    if (sum != 0)
    {
        setReg(ctx, 4, sum - 1);
        setReg64(ctx, 5, buf64);
        setReg64(ctx, 6, n64);
        jal(rdram, ctx, runtime, 0x29D228u);
        g.st16(s + 0x48, static_cast<uint16_t>(static_cast<uint32_t>(reg64(ctx, 2)) + 1));
    }
    const uint32_t base = g.ld32(s + 0x1C);
    const uint32_t flags = g.ld32(s);
    setReg(ctx, 4, base);
    g.st32(s + 0xC, base);
    g.st32(s + 4, base);
    g.st32(s + 8, base);
    g.st32(s + 0x14, base);
    g.st32(s + 0x10, base);
    if ((flags & 0x202) == 0)
        setReg(ctx, 4, g.ld32(s + 0x20));
    g.st32(s + 0x18, arg(ctx, 0));
    ret(ctx, wrote == n64 ? 0 : -1);
}
} // namespace fn_002a2e98

// ===== 0x2A2FB8 StreamRefill (was 002a2fb8_StreamRefill.cpp) =====
// 0x2A2FB8 StreamRefill (s): the next byte of a read stream, refilling the buffer when it is used up: not readable (flag 4 clear)
// sets errno (0x312268) to 9 and gives -1; with a byte left (+4 < +8) returns it; else makes a buffer when there is none
// (0x29CC08), flushes line-buffered output (0x29D2F0 when flags 0x202), drops pending output (0x29C708), resets the
// pointers to the buffer (+0x1C) and reads into it with the vtable (+0x50) +0x6C call; on 0 it marks end of file (0x10),
// on failure an error (0x20), both giving -1; on success it moves the end (+8) and the file position (+0x40, unless
// -1) and returns the first byte
#include "decomp_d.h"
namespace fn_002a2fb8 {
PS2X_DECOMP(0x2A2FB8, StreamRefill, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    const uint32_t flags = g.ld32(s);
    if ((flags & 4) != 0)
    {
        jal(rdram, ctx, runtime, 0x312268u);
        g.st32(static_cast<uint32_t>(reg64(ctx, 2)), 9);
        ret(ctx, -1);
        return;
    }
    const uint32_t cur = g.ld32(s + 4);
    setReg(ctx, 4, cur);
    if (cur < g.ld32(s + 8))
    {
        ret(ctx, g.ld8(cur));
        return;
    }
    uint32_t mode = flags & 0x202;
    if (g.ld32(s + 0x1C) == 0)
    {
        setReg64(ctx, 4, s64);
        jal(rdram, ctx, runtime, 0x29CC08u);
        mode = g.ld32(s) & 0x202;
    }
    if (mode != 0)
        jal(rdram, ctx, runtime, 0x29D2F0u);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x29C708u);
    const uint32_t base = g.ld32(s + 0x1C), vt = g.ld32(s + 0x50), end = g.ld32(s + 0x20);
    const uint32_t read = g.ld32(vt + 0x6C);
    setReg64(ctx, 4, s64);
    setReg(ctx, 5, base);
    setReg(ctx, 6, end - base);
    setReg(ctx, 7, vt);
    g.st32(s + 4, base);
    g.st32(s + 0xC, base);
    g.st32(s + 8, base);
    g.st32(s + 0x18, base);
    g.st32(s + 0x14, base);
    g.st32(s + 0x10, base);
    jal(rdram, ctx, runtime, read);
    uint64_t got = reg64(ctx, 2);
    // the read call returns an int, so only its low 32 bits are tested
    if (static_cast<int32_t>(static_cast<uint32_t>(got)) <= 0)
    {
        g.st32(s, g.ld32(s) | (got != 0 ? 0x20u : 0x10u));
        got = 0;
    }
    g.st32(s + 8, g.ld32(s + 8) + static_cast<uint32_t>(got));
    if (got == 0)
    {
        ret(ctx, -1);
        return;
    }
    const uint64_t pos = g.ld64(s + 0x40);
    if (pos != 0xFFFFFFFFFFFFFFFFull)
        g.st64(s + 0x40, pos + got);
    ret(ctx, g.ld8(g.ld32(s + 4)));
}
} // namespace fn_002a2fb8

// ===== 0x2A30E8 StreamPutcFlush (was 002a30e8_StreamPutcFlush.cpp) =====
// 0x2A30E8 StreamPutcFlush (fp, c): newlib's __swbuf: puts c into the stream fp's write buffer, setting the buffer up first (0x29CC08
// __smakebuf when there is none; +0x1C buffer, +0x10 base, +0x14 next, +0x18 room, +0x20 end, flags +0 | 0x800) and flushing
// through 0x2A2E98 (fp, base, length) when it is full, when the stream is unbuffered (flags & 2) or line buffered (0x200) at a
// newline, and when c is -1 (just a flush). A read-only stream (flags & 8) gets EBADF. Returns c & 0xFF, or -1 on an error
#include "decomp_d.h"
namespace fn_002a30e8 {
PS2X_DECOMP(0x2A30E8, StreamPutcFlush, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    const int64_t c = static_cast<int64_t>(reg64(ctx, 5));
    uint32_t flags = g.ld32(fp);
    if ((flags & 8) != 0)
    {
        g.st32(fp, flags | 0x20); // error
        g.st32(jal(rdram, ctx, runtime, 0x312268u), 9); // errno = EBADF
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const auto flush = [&](uint32_t next) {
        const uint32_t base = g.ld32(fp + 0x10);
        return jal(rdram, ctx, runtime, 0x2A2E98u, {fp, base, next - base});
    };
    if ((flags & 0x800) == 0) // set the buffer up for writing
    {
        uint32_t next;
        if (g.ld32(fp + 0x10) == 0)
        {
            jal(rdram, ctx, runtime, 0x29CC08u, {fp, flags}); // __smakebuf
            const uint32_t buffer = g.ld32(fp + 0x1C);
            flags = g.ld32(fp);
            g.st32(fp + 8, buffer);
            g.st32(fp + 0xC, buffer);
            g.st32(fp + 4, buffer);
        }
        next = g.ld32(fp + 4);
        const uint32_t end = g.ld32(fp + 0x20);
        if (next == end)
        {
            next = g.ld32(fp + 0x1C);
            g.st32(fp + 4, next);
            g.st32(fp + 8, next);
        }
        const uint32_t size = g.ld32(fp + 8);
        g.st32(fp + 0x18, end);
        g.st32(fp + 0xC, size);
        g.st32(fp + 0x14, next);
        g.st32(fp + 0x10, next);
        g.st32(fp + 4, size);
        if ((flags & 0x202) != 0)
            g.st32(fp + 0x18, next);
        g.st32(fp, flags | 0x800);
    }
    uint32_t next = g.ld32(fp + 0x14);
    if (c == -1)
    {
        ret(ctx, flush(next));
        return;
    }
    if (next == g.ld32(fp + 0x20)) // full
    {
        if (flush(next) == 0xFFFFFFFFu)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        next = g.ld32(fp + 0x14);
    }
    g.st8(next, static_cast<uint32_t>(c));
    ++next;
    g.st32(fp + 0x14, next);
    const uint32_t now = g.ld32(fp);
    if ((now & 2) != 0 || ((now & 0x200) != 0 && c == 10))
    {
        if (flush(next) == 0xFFFFFFFFu)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    ret(ctx, static_cast<uint32_t>(c) & 0xFF);
}
} // namespace fn_002a30e8

// ===== 0x2A3260 FlushStream (was 002a3260_FlushStream.cpp) =====
// 0x2A3260 FlushStream (s): writes out what is buffered (+0x10 .. +0x14) with 0x2A2E98(s, start, n) (failure gives -1); then when the
// read buffer has unread data (+4 - +8) seeks back over it with the vtable (+0x50) +0x7C slot (s, n, 1); a failed seek gives -1
// unless the error is 0x1D; 0 otherwise; the 64-bit position +0x40 is reset to -1 unless the result is -1
#include "decomp_d.h"
namespace fn_002a3260 {
PS2X_DECOMP(0x2A3260, FlushStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    const uint32_t end = g.ld32(s + 0x14), start = g.ld32(s + 0x10);
    uint64_t result = 0;
    if (start < end)
    {
        setReg64(ctx, 4, s64);
        setReg(ctx, 5, start);
        setReg(ctx, 6, end - start);
        jal(rdram, ctx, runtime, 0x2A2E98u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    const uint32_t unread = g.ld32(s + 4) - g.ld32(s + 8);
    if (unread != 0)
    {
        const uint32_t seek = g.ld32(g.ld32(s + 0x50) + 0x7C);
        setReg64(ctx, 4, s64);
        setReg64(ctx, 5, unread); // zero-extended
        setReg(ctx, 6, 1);
        jal(rdram, ctx, runtime, seek);
        if (reg64(ctx, 2) != ~0ull)
            g.st32(s + 8, g.ld32(s + 4));
        else
        {
            const uint32_t err = jal(rdram, ctx, runtime, 0x312268u);
            result = g.ld32(err) == 0x1D ? 0 : ~0ull;
        }
    }
    if (result != ~0ull)
        g.st64(s + 0x40, ~0ull);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_002a3260

// ===== 0x2A3318 StreamSeek (was 002a3318_StreamSeek.cpp) =====
// 0x2A3318 StreamSeek (stream, offset, whence, seek): moves a buffered stream (+0 flags, +4 read pointer, +8 end, +0xC/+0x10/+0x14/+0x18
// buffer marks, +0x1C buffer, +0x20 buffer end, +0x40 64-bit file position, +0x50 operations: +0x6C read, +0x7C seek, +0x8C
// stat). seek 0 means "where am I" (offset 0 from the current place). Pending writes are flushed (0x29C708), a missing
// buffer is made (0x29CC08); a target inside the buffer just moves the pointer, else (unless flag 4) the file is moved to
// the buffer-aligned spot and the rest read in; anything else drops the buffer (0x29D558) and seeks directly. Returns the
// new position or -1
#include "decomp_d.h"
namespace fn_002a3318 {
PS2X_DECOMP(0x2A3318, StreamSeek, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t s = arg(ctx, 0);
    int64_t offset = static_cast<int64_t>(reg64(ctx, 5)), whence = static_cast<int64_t>(reg64(ctx, 6));
    const uint32_t sp = frame.at(0);
    const bool unread = g.ld32(s + 0xC) == g.ld32(s + 8) && g.ld32(s + 0x10) == g.ld32(s + 0x14);
    const bool writing = g.ld32(s + 0x10) < g.ld32(s + 0x14);
    if (reg64(ctx, 7) == 0)
    {
        whence = 1;
        offset = 0;
    }
    const auto ret64 = [&](int64_t v) { setReg64(ctx, 2, static_cast<uint64_t>(v)); retVoid(ctx); };
    if (writing || (g.ld32(s) & 0x800) != 0)
    {
        jal(rdram, ctx, runtime, 0x29C708u, {s});
        if (reg64(ctx, 2) != 0)
        {
            ret64(-1);
            return;
        }
    }
    if (g.ld32(s + 0x1C) == 0)
    {
        jal(rdram, ctx, runtime, 0x29CC08u, {s});
        const uint32_t buf = g.ld32(s + 0x1C);
        for (uint32_t at : {8u, 0x14u, 0x10u, 0x18u, 0xCu, 4u})
            g.st32(s + at, buf);
    }
    // every mark back on the buffer start
    const auto resetMarks = [&](uint32_t buf) {
        for (uint32_t at : {0x18u, 0xCu, 4u, 8u, 0x14u, 0x10u})
            g.st32(s + at, buf);
    };
    bool direct = false;
    int64_t pos = 0;
    // what a1 / a2 / a3 still hold when the direct seek starts (the game passes them on to 0x29D558)
    bool keepA1 = false, keepA2 = false, keepA3 = false;
    uint64_t a1 = 0, a2 = 0, a3 = 0;
    if (whence == 1)
    {
        offset -= static_cast<int32_t>(g.ld32(s + 8) - g.ld32(s + 4));
        pos = static_cast<int64_t>(g.ldu64(s + 0x40));
        if (pos == -1)
        {
            direct = true;
            keepA1 = true;
            a1 = ~0ull;
        }
        else
        {
            offset += pos;
            whence = 0;
        }
    }
    else if (whence == 2)
    {
        jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x8C), {s, sp});
        if (reg64(ctx, 2) != 0 || (g.ld32(sp + 4) & 0xF000) != 0x8000)
            direct = true;
        else
        {
            whence = 0;
            pos = static_cast<int64_t>(g.ldu64(s + 0x40));
            offset += static_cast<int64_t>(g.ldu64(sp + 0x10));
        }
    }
    else
        pos = static_cast<int64_t>(g.ldu64(s + 0x40));
    if (!direct)
    {
        const uint32_t flags = g.ld32(s);
        const uint32_t start = g.ld32(s + 0xC);
        if (pos != -1 && start != 0 && (flags & 0x100) == 0)
        {
            // inside what the buffer holds?
            const int64_t held = static_cast<int32_t>(g.ld32(s + 8) - start);
            const int64_t into = offset - pos + held;
            if (into >= 0 && !(held < into))
            {
                const uint32_t buf = g.ld32(s + 0x1C);
                g.st32(s + 0x18, buf);
                g.st32(s + 4, buf + static_cast<uint32_t>(into));
                g.st32(s + 0xC, buf);
                g.st32(s + 0x14, buf);
                g.st32(s + 0x10, buf);
                ret64(offset);
                return;
            }
        }
        if ((flags & 4) != 0)
        {
            direct = true;
            keepA1 = true;
            a1 = static_cast<uint64_t>(pos);
            if (pos != -1)
            {
                keepA2 = true;
                a2 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(start)));
            }
        }
        else
        {
            // seek to the buffer-aligned spot and read the rest in
            const uint32_t size = g.ld32(s + 0x20) - g.ld32(s + 0x1C);
            int64_t aligned = offset & static_cast<int64_t>(static_cast<int32_t>(g.ld32(s + 0x1C) - g.ld32(s + 0x20)));
            int64_t rest = offset - aligned;
            if (static_cast<int64_t>(static_cast<int32_t>(size)) < rest)
            {
                aligned = offset;
                rest = 0;
            }
            setReg(ctx, 4, s);
            setReg64(ctx, 5, static_cast<uint64_t>(aligned));
            setReg(ctx, 6, 0);
            jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x7C));
            const int64_t at = static_cast<int64_t>(reg64(ctx, 2));
            if (at < 0)
            {
                ret64(-1);
                return;
            }
            int64_t got = 0;
            if (rest != 0)
            {
                const uint32_t ops = g.ld32(s + 0x50);
                setReg(ctx, 4, s);
                setReg(ctx, 5, g.ld32(s + 0x1C));
                setReg(ctx, 7, 0);
                if (unread)
                    setReg64(ctx, 6, static_cast<uint64_t>(rest));
                else
                    setReg(ctx, 6, g.ld32(s + 0x20) - g.ld32(s + 0x1C));
                jal(rdram, ctx, runtime, g.ld32(ops + 0x6C));
                got = static_cast<int64_t>(reg64(ctx, 2));
                if (got < rest)
                {
                    // short read: seek straight to the rest from where the read stopped
                    offset = got != -1 ? rest - got : rest;
                    whence = 1;
                    direct = true;
                    keepA3 = true;
                    a3 = static_cast<uint64_t>(got);
                }
            }
            if (!direct)
            {
                const uint32_t newFlags = g.ld32(s) & ~0x10u, buf = g.ld32(s + 0x1C);
                g.st32(s, newFlags);
                g.st32(s + 4, buf + static_cast<uint32_t>(rest));
                g.st32(s + 8, buf + static_cast<uint32_t>(got));
                g.st32(s + 0x18, buf);
                g.stu64(s + 0x40, static_cast<uint64_t>(at + got));
                g.st32(s + 0xC, buf);
                g.st32(s + 0x14, buf);
                g.st32(s + 0x10, buf);
                ret64(offset);
                return;
            }
        }
    }
    // drop the buffer and seek directly
    if (keepA1)
        setReg64(ctx, 5, a1);
    if (keepA2)
        setReg64(ctx, 6, a2);
    if (keepA3)
        setReg64(ctx, 7, a3);
    jal(rdram, ctx, runtime, 0x29D558u, {s});
    setReg(ctx, 4, s);
    setReg64(ctx, 5, static_cast<uint64_t>(offset));
    setReg64(ctx, 6, static_cast<uint64_t>(whence));
    jal(rdram, ctx, runtime, g.ld32(g.ld32(s + 0x50) + 0x7C));
    const int64_t at = static_cast<int64_t>(reg64(ctx, 2));
    if (at != -1)
        g.st32(s, g.ld32(s) & ~0x10u);
    const uint32_t buf = g.ld32(s + 0x1C);
    g.stu64(s + 0x40, static_cast<uint64_t>(at));
    resetMarks(buf);
    ret64(at);
}
} // namespace fn_002a3318

// ===== 0x2A3648 ForwardField38To321968 (was 002a3648_ForwardField38To321968.cpp) =====
// 0x2A3648 ForwardField38To321968 (obj, b, c): returns 0x321968(obj->+0x38, b, c sign-extended to 64 bits)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002a3648 {
PS2X_DECOMP(0x2A3648, ForwardField38To321968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 6, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(arg(ctx, 2)))));
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321968u, {g.ld32(obj + 0x38)})), retVoid(ctx));
}
} // namespace fn_002a3648

// ===== 0x2A3670 StreamCall321A10 (was 002a3670_StreamCall321A10.cpp) =====
// 0x2A3670 StreamCall321A10 (obj, ...): calls 0x321A10 with obj->+0x38 in place of obj (the other arguments as they came) and
// returns what it returns
#include "decomp_d.h"
namespace fn_002a3670 {
PS2X_DECOMP(0x2A3670, StreamCall321A10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x321A10u, {g.ld32(arg(ctx, 0) + 0x38)});
    retVoid(ctx); // v0: the callee's
}
} // namespace fn_002a3670

// ===== 0x2A3690 StreamCall321AD0 (was 002a3690_StreamCall321AD0.cpp) =====
// 0x2A3690 StreamCall321AD0 (obj, ...): calls 0x321AD0 with obj->+0x38 in place of obj (the other arguments as they came) and
// returns what it returns
#include "decomp_d.h"
namespace fn_002a3690 {
PS2X_DECOMP(0x2A3690, StreamCall321AD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x321AD0u, {g.ld32(arg(ctx, 0) + 0x38)});
    retVoid(ctx); // v0: the callee's
}
} // namespace fn_002a3690

// ===== 0x2A36B0 StreamCall321A08 (was 002a36b0_StreamCall321A08.cpp) =====
// 0x2A36B0 StreamCall321A08 (obj, ...): calls 0x321A08 with obj->+0x38 in place of obj (the other arguments as they came) and
// returns what it returns
#include "decomp_d.h"
namespace fn_002a36b0 {
PS2X_DECOMP(0x2A36B0, StreamCall321A08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x321A08u, {g.ld32(arg(ctx, 0) + 0x38)});
    retVoid(ctx); // v0: the callee's
}
} // namespace fn_002a36b0

// ===== 0x2A36D0 StreamWrite (was 002a36d0_StreamWrite.cpp) =====
// 0x2A36D0 StreamWrite (s, buf, n): writes with 0x3218E8(s->+0x38, buf, left) until all n are out (-1 sets the error flag 0x20 in
// +0 and stops); the 64-bit position +0x40, when valid, grows by what was written; returns that count
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_002a36d0 {
PS2X_DECOMP(0x2A36D0, StreamWrite, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 6);
    uint64_t buf = reg64(ctx, 5);
    uint64_t left = n;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) blez on the 64-bit count left tests only its low 32 bits in PS2Recomp; the real EE tests all 64
    while (br64(left) > 0)
    {
        setReg(ctx, 4, g.ld32(s + 0x38));
        setReg64(ctx, 5, buf);
        setReg(ctx, 6, static_cast<uint32_t>(left));
        jal(rdram, ctx, runtime, 0x3218E8u);
        const uint64_t wrote = reg64(ctx, 2);
        if (wrote == ~0ull)
        {
            g.st32(s, g.ld32(s) | 0x20u);
            break;
        }
        left -= wrote;
        buf = sext(static_cast<uint32_t>(buf) + static_cast<uint32_t>(wrote));
    }
    const uint64_t pos = g.ld64(s + 0x40);
    const uint64_t done = n - left;
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on the 64-bit position tests only its low 32 bits in PS2Recomp; the real EE tests all 64
    if (br64(pos) >= 0)
        g.st64(s + 0x40, pos + done);
    setReg64(ctx, 2, done);
    retVoid(ctx);
}
} // namespace fn_002a36d0
