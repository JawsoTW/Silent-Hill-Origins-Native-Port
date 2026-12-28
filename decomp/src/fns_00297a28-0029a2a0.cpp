// Hand-written game functions 0x297A28 to 0x29A2A0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x297A28 SentryGetChar
//   0x297AE8 IstreamPeek
//   0x297BA0 IstreamIgnore297BA0
//   0x297CA8 IstreamRead
//   0x297D70 IostreamSync
//   0x297DD8 IstreamSeekCur
//   0x297E28 IostreamSeekCur
//   0x297E78 IostreamTellp
//   0x297ED0 IstreamExtractChar
//   0x297F90 IstreamExtractWord
//   0x2980F0 IstreamReadInteger
//   0x298390 IstreamReadShort298390
//   0x2983F0 IstreamReadShort2983F0
//   0x298450 IstreamReadInt298450
//   0x2984B0 IstreamReadInt2984B0
//   0x298510 IstreamReadLong298510
//   0x298570 IstreamReadLong298570
//   0x2985D0 IstreamReadLong2985D0
//   0x298630 IstreamReadLong298630
//   0x298690 IstreamReadBool
//   0x2986F0 IstreamExtractLongDouble
//   0x298798 IstreamExtractDouble
//   0x298838 IstreamExtractFloat
//   0x2988D8 IstreamExtractStreambuf2988D8
//   0x2989C8 OstreamPutChar
//   0x298A78 OstreamWriteInteger
//   0x298E18 OstreamPrintInt
//   0x298EB8 OstreamPrefixThen298A78U
//   0x298F30 OstreamPutLong
//   0x298FC0 OstreamPrefixThen298A78_298FC0
//   0x299030 OstreamPutLongLong
//   0x2990C0 OstreamPrefixThen298A78_2990C0
//   0x299130 OstreamPutDouble
//   0x299248 OstreamPutCString
//   0x2993C8 OstreamPutStreambuf
//   0x2994A8 OstreamConstructWithBuffer
//   0x299588 IstreamSeekEnd
//   0x2995D8 IostreamSeekEnd
//   0x299628 IostreamTellg
//   0x299680 OstreamCallVirtual5C
//   0x2996D8 CallOstreamCallVirtual5C
//   0x2996F8 IstreamSkipWs
//   0x2997B0 IstreamPeekCheck
//   0x299818 StreamCall29EF40
//   0x299850 OstreamEndl
//   0x299888 ReturnSelf_299888
//   0x299890 ReturnSelf_299890
//   0x299898 ReturnSelf_299898
//   0x2998A0 ReturnSelf_2998A0
//   0x2998A8 OstreamWrite
//   0x299960 OstreamOsfx
//   0x2999C8 IostreamConstructWithBuffer
//   0x299B28 IosCloseStreambuf
//   0x299B88 IoSetFlagBit0
//   0x299BC0 IosManipOct
//   0x299BE0 IosManipHex
//   0x299C00 IosManipDec
//   0x299C20 PassTo29F5B8
//   0x299C40 InitStaticObject735E60
//   0x299C98 IostreamDestroyToOstream
//   0x299D78 CallResetStreamFrom
//   0x299D98 InitStaticObject735E80
//   0x299DF0 IostreamDestroyToIstream
//   0x299ED0 IostreamConstruct
//   0x299FF0 InitStaticObject735EA0
//   0x29A050 IostreamDestroy
//   0x29A168 CallManipulator_29A168
//   0x29A188 IstreamApplyManipulator
//   0x29A1B8 PassTo297ED0_29A1B8
//   0x29A1D8 PassTo297ED0_29A1D8
//   0x29A1F8 PassTo297F90_29A1F8
//   0x29A218 PassTo297F90_29A218
//   0x29A238 IstreamRdbuf
//   0x29A248 OstreamPutIfGood29A248
//   0x29A2A0 IstreamSyncIfGood

// ===== 0x297A28 SentryGetChar (was 00297a28_SentryGetChar.cpp) =====
// 0x297A28 SentryGetChar(result, out) (C++ library): istream::get(char&)'s body, working on a {stream, count} pair
// (`result`, the stream's ios at its +0): a stream in a bad state gets failbit (2) and count 0; else, once the tied
// ostream (ios +4) is flushed (0x299680) when the get area is empty, takes one character (0x29EEF8): stored in *out
// with count 1, or eof|fail (3) and count 0 at the end. Returns `result`.
#include "ps2x_decomp.h"
namespace fn_00297a28 {
PS2X_DECOMP(0x297A28, SentryGetChar, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t result = arg(ctx, 0), out = arg(ctx, 1);
    uint32_t ios = g.ld32(result);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        g.st32(result + 4u, 0);
        return ret(ctx, result);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie != 0)
    {
        const uint32_t buffer = g.ld32(ios);
        if (g.ld32(buffer + 8u) == g.ld32(buffer + 4u)) // nothing left to read: flush the tied stream first
            call(rdram, ctx, runtime, 0x299680u, {tie});
    }
    const int32_t c = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EEF8u, {g.ld32(g.ld32(result))}));
    if (c != -1)
    {
        g.st8(out, static_cast<uint8_t>(c));
        g.st32(result + 4u, 1);
        return ret(ctx, result);
    }
    ios = g.ld32(result);
    g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 3u));
    g.st32(result + 4u, 0);
    return ret(ctx, result);
}
} // namespace fn_00297a28

// ===== 0x297AE8 IstreamPeek (was 00297ae8_IstreamPeek.cpp) =====
// 0x297AE8 IstreamPeek(stream) (C++ library): istream::peek(): -1 for a stream in a bad state (left as it is); else,
// once the tied ostream (ios +4) is flushed (0x299680) when the get area is empty, the next character without taking
// it (from the get area, or after 0x29C9D0 underflow); at the end gets eofbit (1) and returns -1.
#include "ps2x_decomp.h"
namespace fn_00297ae8 {
PS2X_DECOMP(0x297AE8, IstreamPeek, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t ios = g.ld32(stream);
    setReg(ctx, 5, ios);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 6, tie);
    if (tie != 0)
    {
        const uint32_t buffer = g.ld32(ios);
        setReg(ctx, 4, g.ld32(buffer + 4u));
        if (g.ld32(buffer + 8u) == g.ld32(buffer + 4u))
        {
            call(rdram, ctx, runtime, 0x299680u, {tie});
            ios = g.ld32(stream);
            setReg(ctx, 5, ios);
        }
    }
    const uint32_t buffer = g.ld32(ios);
    int32_t c;
    const uint32_t next = g.ld32(buffer + 4u);
    if (next < g.ld32(buffer + 8u))
        c = g.ld8(next);
    else if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x29C9D0u, {buffer})) == -1)
        c = -1;
    else
        c = g.ld8(g.ld32(buffer + 4u));
    if (c == -1)
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 1u));
    }
    return ret(ctx, static_cast<uint32_t>(c));
}
} // namespace fn_00297ae8

// ===== 0x297BA0 IstreamIgnore297BA0 (was 00297ba0_IstreamIgnore297BA0.cpp) =====
// 0x297BA0 IstreamIgnore297BA0(is, n, delim) (C++ library, istream::ignore): gcount (+4) = 0. A stream in a bad
// state gets failbit and returns; else the tied stream (+4 of the ios) is flushed (0x299680) when the buffer's get
// area is empty. With delim -1 it is 0x29B580(sb, n) streambuf::ignore, its result the gcount. Otherwise up to n
// bytes are taken (0x29EEF8 sbumpc), counted, stopping after delim; running out sets eofbit and failbit (3).
// Returns is.
#include "ps2x_decomp.h"
namespace fn_00297ba0 {
PS2X_DECOMP(0x297BA0, IstreamIgnore297BA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame
    const uint64_t is64 = reg64(ctx, 4);
    const uint32_t is = static_cast<uint32_t>(is64);
    int32_t n = static_cast<int32_t>(arg(ctx, 1));
    const uint32_t delim = arg(ctx, 2);
    g.st32(is + 4u, 0);
    const uint32_t ios = g.ld32(is);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        setReg64(ctx, 2, is64);
        return retVoid(ctx);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie); // the game's a1 from here on
    if (tie != 0)
    {
        const uint32_t buf = g.ld32(ios);
        if (g.ld32(buf + 8u) == g.ld32(buf + 4u))
            call(rdram, ctx, runtime, 0x299680u, {tie, tie});
    }
    const uint32_t sb = g.ld32(g.ld32(is));
    if (delim == 0xFFFFFFFFu)
    {
        g.st32(is + 4u, call(rdram, ctx, runtime, 0x29B580u, {sb, static_cast<uint32_t>(n)}));
        setReg64(ctx, 2, is64);
        return retVoid(ctx);
    }
    while (--n >= 0)
    {
        const uint32_t c = call(rdram, ctx, runtime, 0x29EEF8u, {sb});
        if (c == 0xFFFFFFFFu)
        {
            const uint32_t at = g.ld32(is);
            g.st8(at + 0x1Au, static_cast<uint8_t>(g.ld8(at + 0x1Au) | 3u));
            break;
        }
        g.st32(is + 4u, g.ld32(is + 4u) + 1u);
        if (c == delim)
            break;
    }
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00297ba0

// ===== 0x297CA8 IstreamRead (was 00297ca8_IstreamRead.cpp) =====
// 0x297CA8 IstreamRead(stream, buffer, count) (C++ library): istream::read(): a stream in a bad state gets failbit
// (2) and a gcount (+4) of 0; else, once the tied ostream (ios +4) is flushed (0x299680) when the get area is empty,
// reads up to count characters (0x29CE00 sgetn) and stores how many in the gcount, with eof|fail (3) when fewer came.
// Returns the stream.
#include "ps2x_decomp.h"
namespace fn_00297ca8 {
PS2X_DECOMP(0x297CA8, IstreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), buffer = arg(ctx, 1);
    const uint64_t count = reg64(ctx, 6);
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        setReg(ctx, 5, buffer);
        g.st32(stream + 4u, 0);
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        const uint32_t sb = g.ld32(ios);
        if (g.ld32(sb + 8u) == g.ld32(sb + 4u)) // nothing left to read: flush the tied stream first
            call(rdram, ctx, runtime, 0x299680u, {tie, tie});
    }
    const uint32_t got =
        call(rdram, ctx, runtime, 0x29CE00u, {g.ld32(g.ld32(stream)), buffer, static_cast<uint32_t>(count)});
    g.st32(stream + 4u, got);
    if (sext(got) != count)
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 3u));
    }
    return ret(ctx, stream);
}
} // namespace fn_00297ca8

// ===== 0x297D70 IostreamSync (was 00297d70_IostreamSync.cpp) =====
// 0x297D70 IostreamSync(stream): -1 when there is no streambuf; else its virtual sync (vtable slot at +0x58: this
// delta at +0x58, function at +0x5C): 0 when that gives 0, else sets the fail bit (4) of the ios state (+0x1A) and
// returns -1.
#include "ps2x_decomp.h"
namespace fn_00297d70 {
PS2X_DECOMP(0x297D70, IostreamSync, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    const uint32_t sb = g.ld32(ios);
    setReg(ctx, 2, ios);
    setReg(ctx, 5, sb);
    if (sb == 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t vtable = g.ld32(sb + 0x50u);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58u));
    const uint32_t fn = g.ld32(vtable + 0x5Cu);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    setReg(ctx, 4, sb + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, fn);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t state = g.ld32(stream);
    const uint32_t bits = g.ld8(state + 0x1Au) | 4u;
    g.st8(state + 0x1Au, static_cast<uint8_t>(bits));
    setReg(ctx, 4, state);
    setReg(ctx, 3, bits);
    return ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00297d70

// ===== 0x297DD8 IstreamSeekCur (was 00297dd8_IstreamSeekCur.cpp) =====
// 0x297DD8 IstreamSeekCur(stream, off...): 0x29E8A8(the stream's streambuf, the arguments as given, 1 in the last argument) (a seek
// with direction 1); when that gives -1 sets the fail bit (4) of the ios state byte (+0x1A); returns stream.
#include "ps2x_decomp.h"
namespace fn_00297dd8 {
PS2X_DECOMP(0x297DD8, IstreamSeekCur, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 6, 1);
    setReg(ctx, 2, ios);
    setReg(ctx, 4, g.ld32(ios));
    call(rdram, ctx, runtime, 0x29E8A8u);
    const bool failed = reg64(ctx, 2) == ~0ull;
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (failed)
    {
        const uint32_t state = g.ld32(stream);
        g.st8(state + 0x1Au, g.ld8(state + 0x1Au) | 4u);
        setReg(ctx, 3, state);
    }
    return ret(ctx, stream);
}
} // namespace fn_00297dd8

// ===== 0x297E28 IostreamSeekCur (was 00297e28_IostreamSeekCur.cpp) =====
// 0x297E28 IostreamSeekCur(stream, off...): 0x29E808(the stream's streambuf, the arguments as given, 1 in the last argument) (a seek
// with direction 1); when that gives -1 sets the fail bit (4) of the ios state byte (+0x1A); returns stream.
#include "ps2x_decomp.h"
namespace fn_00297e28 {
PS2X_DECOMP(0x297E28, IostreamSeekCur, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 7, 1);
    setReg(ctx, 2, ios);
    setReg(ctx, 4, g.ld32(ios));
    call(rdram, ctx, runtime, 0x29E808u);
    const bool failed = reg64(ctx, 2) == ~0ull;
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (failed)
    {
        const uint32_t state = g.ld32(stream);
        g.st8(state + 0x1Au, g.ld8(state + 0x1Au) | 4u);
        setReg(ctx, 3, state);
    }
    return ret(ctx, stream);
}
} // namespace fn_00297e28

// ===== 0x297E78 IostreamTellp (was 00297e78_IostreamTellp.cpp) =====
// 0x297E78 IostreamTellp(stream): 0x29E808(the stream's streambuf, 0, 1, 1) (seek by 0 from the current place, which = 1); sets the
// fail bit (4) of the ios state byte (+0x1A) when that gives -1; returns the position.
#include "ps2x_decomp.h"
namespace fn_00297e78 {
PS2X_DECOMP(0x297E78, IostreamTellp, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 2, ios);
    call(rdram, ctx, runtime, 0x29E808u, {g.ld32(ios), 0, 1, 1});
    const uint64_t pos = reg64(ctx, 2);
    setReg64(ctx, 4, pos);
    if (pos == ~0ull)
    {
        const uint32_t state = g.ld32(stream);
        g.st8(state + 0x1Au, g.ld8(state + 0x1Au) | 4u);
        setReg(ctx, 3, state);
    }
    setReg64(ctx, 2, pos);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00297e78

// ===== 0x297ED0 IstreamExtractChar (was 00297ed0_IstreamExtractChar.cpp) =====
// 0x297ED0 IstreamExtractChar(stream, out) (C++ library): istream::operator>>(char&): a stream in a bad state gets
// failbit (2); else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0,
// 0x2997B0; 0 stops), and one character is taken (0x29EEF8): stored in *out, or eof|fail (3) at the end. Returns the
// stream.
#include "ps2x_decomp.h"
namespace fn_00297ed0 {
PS2X_DECOMP(0x297ED0, IstreamExtractChar, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        call(rdram, ctx, runtime, 0x299680u, {tie});
        ios = g.ld32(stream);
    }
    if (g.ld64(ios + 0x10u) & 1u)
    {
        setReg(ctx, 4, stream);
        if (call(rdram, ctx, runtime, 0x2997B0u) == 0)
            return ret(ctx, stream);
    }
    const int32_t c = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EEF8u, {g.ld32(g.ld32(stream))}));
    if (c != -1)
        g.st8(out, static_cast<uint8_t>(c));
    else
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 3u));
    }
    return ret(ctx, stream);
}
} // namespace fn_00297ed0

// ===== 0x297F90 IstreamExtractWord (was 00297f90_IstreamExtractWord.cpp) =====
// 0x297F90 IstreamExtractWord(istream, buffer) (libio, istream >> char*): takes the width (ios +8) as the limit and
// clears it. When the state (ios +0x1A) is already set, adds failbit (2). Else flushes the tie (0x299680) and skips
// white space when skipws is set (0x2997B0; 0 = stop). Then reads characters from the streambuf (0x29EEF8 sbumpc)
// into the buffer until white space (ctype table 0x6B11D1, bit 8) or the limit (a width of 1 means no more room),
// where the character is put back (0x29B878), or the end of the input, which adds eofbit (1). Nothing read adds
// failbit. The buffer always ends with a 0. Returns the istream.
#include "ps2x_decomp.h"
namespace fn_00297f90 {
PS2X_DECOMP(0x297F90, IstreamExtractWord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kCtype = 0x6B11D1u; // the character classes, indexed by c (EOF -1 at the table's start)
    const uint32_t stream = arg(ctx, 0), start = arg(ctx, 1);
    auto addState = [&](uint8_t bit) {
        const uint32_t ios = g.ld32(stream);
        g.st8(ios + 0x1Au, g.ld8(ios + 0x1Au) | bit);
    };
    uint32_t ios = g.ld32(stream);
    uint32_t room = g.ld32(ios + 8u);
    g.st32(ios + 8u, 0);
    uint32_t out = start;
    bool go;
    if (g.ld8(ios + 0x1Au) != 0)
    {
        addState(2);
        go = false;
    }
    else
    {
        const uint32_t tie = g.ld32(ios + 4u);
        if (tie != 0)
        {
            call(rdram, ctx, runtime, 0x299680u, {tie});
            ios = g.ld32(stream);
        }
        go = true;
        if (g.ld64(ios + 0x10u) & 1u)
            go = call(rdram, ctx, runtime, 0x2997B0u, {stream}) != 0;
    }
    if (!go)
    {
        g.st8(out, 0);
        return ret(ctx, stream);
    }
    const uint32_t sb = g.ld32(g.ld32(stream));
    uint32_t previous = 0;
    for (bool first = true;; first = false)
    {
        if (!first)
            setReg(ctx, 5, previous); // the game leaves the last character in a1
        const uint32_t c = call(rdram, ctx, runtime, 0x29EEF8u, {sb});
        previous = c;
        if (static_cast<int32_t>(c) == -1)
        {
            addState(1);
            break;
        }
        if ((g.ld8(c + kCtype) & 8u) != 0 || room == 1u)
        {
            call(rdram, ctx, runtime, 0x29B878u, {sb, static_cast<uint32_t>(static_cast<int8_t>(c))});
            break;
        }
        g.st8(out, static_cast<uint8_t>(c));
        --room;
        ++out;
    }
    if (out == start)
        addState(2);
    g.st8(out, 0);
    return ret(ctx, stream);
}
} // namespace fn_00297f90

// ===== 0x2980F0 IstreamReadInteger (was 002980f0_IstreamReadInteger.cpp) =====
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
namespace fn_002980f0 {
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
} // namespace fn_002980f0

// ===== 0x298390 IstreamReadShort298390 (was 00298390_IstreamReadShort298390.cpp) =====
// 0x298390 IstreamReadShort298390(stream, out): istream >> short: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores the value as a short (its -value when negative) at out; returns stream.
#include "ps2x_decomp.h"
namespace fn_00298390 {
PS2X_DECOMP(0x298390, IstreamReadShort298390, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st16(out, g.ld16(value));
    return ret(ctx, stream);
}
} // namespace fn_00298390

// ===== 0x2983F0 IstreamReadShort2983F0 (was 002983f0_IstreamReadShort2983F0.cpp) =====
// 0x2983F0 IstreamReadShort2983F0(stream, out): istream >> unsigned short: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores the value as a short (its -value when negative) at out; returns stream.
#include "ps2x_decomp.h"
namespace fn_002983f0 {
PS2X_DECOMP(0x2983F0, IstreamReadShort2983F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st16(out, g.ld16(value));
    return ret(ctx, stream);
}
} // namespace fn_002983f0

// ===== 0x298450 IstreamReadInt298450 (was 00298450_IstreamReadInt298450.cpp) =====
// 0x298450 IstreamReadInt298450(stream, out): istream >> int: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores the value as a 32-bit word (its -value when negative) at out; returns stream.
#include "ps2x_decomp.h"
namespace fn_00298450 {
PS2X_DECOMP(0x298450, IstreamReadInt298450, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st32(out, g.ld32(value));
    return ret(ctx, stream);
}
} // namespace fn_00298450

// ===== 0x2984B0 IstreamReadInt2984B0 (was 002984b0_IstreamReadInt2984B0.cpp) =====
// 0x2984B0 IstreamReadInt2984B0(stream, out): istream >> unsigned int: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores the value as a 32-bit word (its -value when negative) at out; returns stream.
#include "ps2x_decomp.h"
namespace fn_002984b0 {
PS2X_DECOMP(0x2984B0, IstreamReadInt2984B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st32(out, g.ld32(value));
    return ret(ctx, stream);
}
} // namespace fn_002984b0

// ===== 0x298510 IstreamReadLong298510 (was 00298510_IstreamReadLong298510.cpp) =====
// 0x298510 IstreamReadLong298510(stream, out): istream >> long: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores the 64-bit value (its -value when negative) at out; returns stream.
#include "ps2x_decomp.h"
namespace fn_00298510 {
PS2X_DECOMP(0x298510, IstreamReadLong298510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st64(out, g.ld64(value));
    return ret(ctx, stream);
}
} // namespace fn_00298510

// ===== 0x298570 IstreamReadLong298570 (was 00298570_IstreamReadLong298570.cpp) =====
// 0x298570 IstreamReadLong298570(stream, out): istream >> unsigned long: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores the 64-bit value (its -value when negative) at out; returns stream.
#include "ps2x_decomp.h"
namespace fn_00298570 {
PS2X_DECOMP(0x298570, IstreamReadLong298570, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st64(out, g.ld64(value));
    return ret(ctx, stream);
}
} // namespace fn_00298570

// ===== 0x2985D0 IstreamReadLong2985D0 (was 002985d0_IstreamReadLong2985D0.cpp) =====
// 0x2985D0 IstreamReadLong2985D0(stream, out): istream >> long long: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores the 64-bit value (its -value when negative) at out; returns stream.
#include "ps2x_decomp.h"
namespace fn_002985d0 {
PS2X_DECOMP(0x2985D0, IstreamReadLong2985D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st64(out, g.ld64(value));
    return ret(ctx, stream);
}
} // namespace fn_002985d0

// ===== 0x298630 IstreamReadLong298630 (was 00298630_IstreamReadLong298630.cpp) =====
// 0x298630 IstreamReadLong298630(stream, out): istream >> unsigned long long: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores the 64-bit value (its -value when negative) at out; returns stream.
#include "ps2x_decomp.h"
namespace fn_00298630 {
PS2X_DECOMP(0x298630, IstreamReadLong298630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st64(out, g.ld64(value));
    return ret(ctx, stream);
}
} // namespace fn_00298630

// ===== 0x298690 IstreamReadBool (was 00298690_IstreamReadBool.cpp) =====
// 0x298690 IstreamReadBool(stream, out): istream >> bool: reads a number with 0x2980F0(stream, &value, &negative) and, when that
// worked, stores 1 when the value (its -value when negative) is non-zero, else 0, as a word at out; returns stream.
#include "ps2x_decomp.h"
namespace fn_00298690 {
PS2X_DECOMP(0x298690, IstreamReadBool, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x2980F0u, {stream, value, value | 8u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, stream);
    if (g.ld32(value + 8u) != 0)
        g.st64(value, 0 - g.ld64(value));
    g.st32(out, g.ld64(value) != 0 ? 1u : 0u);
    return ret(ctx, stream);
}
} // namespace fn_00298690

// ===== 0x2986F0 IstreamExtractLongDouble (was 002986f0_IstreamExtractLongDouble.cpp) =====
// 0x2986F0 IstreamExtractLongDouble(stream, out) (C++ library): istream::operator>>(long double&) (8 bytes on the EE): a stream in a bad state gets failbit (2);
// else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0, 0x2997B0;
// 0 stops), and the number is scanned with 0x29B1E0(stream, "%lg", a stack temporary, then copied to *out). Returns the stream.
#include "ps2x_decomp.h"
namespace fn_002986f0 {
PS2X_DECOMP(0x2986F0, IstreamExtractLongDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the number is scanned to its +0
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        call(rdram, ctx, runtime, 0x299680u, {tie});
        ios = g.ld32(stream);
    }
    if (g.ld64(ios + 0x10u) & 1u)
    {
        setReg(ctx, 4, stream);
        if (call(rdram, ctx, runtime, 0x2997B0u) == 0)
            return ret(ctx, stream);
    }
    const uint32_t value = stackFrame.at(0);
    call(rdram, ctx, runtime, 0x29B1E0u, {stream, 0x6AD7E8u, value});
    g.st64(out, g.ld64(value));
    return ret(ctx, stream);
}
} // namespace fn_002986f0

// ===== 0x298798 IstreamExtractDouble (was 00298798_IstreamExtractDouble.cpp) =====
// 0x298798 IstreamExtractDouble(stream, out) (C++ library): istream::operator>>(double&): a stream in a bad state gets failbit (2);
// else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0, 0x2997B0;
// 0 stops), and the number is scanned with 0x29B1E0(stream, "%lg", out). Returns the stream.
#include "ps2x_decomp.h"
namespace fn_00298798 {
PS2X_DECOMP(0x298798, IstreamExtractDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        call(rdram, ctx, runtime, 0x299680u, {tie});
        ios = g.ld32(stream);
    }
    if (g.ld64(ios + 0x10u) & 1u)
    {
        setReg(ctx, 4, stream);
        if (call(rdram, ctx, runtime, 0x2997B0u) == 0)
            return ret(ctx, stream);
    }
    call(rdram, ctx, runtime, 0x29B1E0u, {stream, 0x6AD7E8u, out});
    return ret(ctx, stream);
}
} // namespace fn_00298798

// ===== 0x298838 IstreamExtractFloat (was 00298838_IstreamExtractFloat.cpp) =====
// 0x298838 IstreamExtractFloat(stream, out) (C++ library): istream::operator>>(float&): a stream in a bad state gets failbit (2);
// else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0, 0x2997B0;
// 0 stops), and the number is scanned with 0x29B1E0(stream, "%g", out). Returns the stream.
#include "ps2x_decomp.h"
namespace fn_00298838 {
PS2X_DECOMP(0x298838, IstreamExtractFloat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), out = arg(ctx, 1);
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        call(rdram, ctx, runtime, 0x299680u, {tie});
        ios = g.ld32(stream);
    }
    if (g.ld64(ios + 0x10u) & 1u)
    {
        setReg(ctx, 4, stream);
        if (call(rdram, ctx, runtime, 0x2997B0u) == 0)
            return ret(ctx, stream);
    }
    call(rdram, ctx, runtime, 0x29B1E0u, {stream, 0x6AD7F0u, out});
    return ret(ctx, stream);
}
} // namespace fn_00298838

// ===== 0x2988D8 IstreamExtractStreambuf2988D8 (was 002988d8_IstreamExtractStreambuf2988D8.cpp) =====
// 0x2988D8 IstreamExtractStreambuf2988D8(is, sb) (C++ library, istream& operator>>(streambuf*)): a stream already in
// a bad state (ios state byte +0x1A) gets failbit (2) and returns. Otherwise the tied stream (+4) is flushed
// (0x299680) and, with skipws (flags +0x10 bit 0), leading white space is skipped (0x2997B0; 0 = return). Then bytes
// move from is's buffer (0x29EEF8 sbumpc) into sb (0x29EF40) until the source ends (eofbit, 1) or sb refuses one
// (failbit). Returns is.
#include "ps2x_decomp.h"
namespace fn_002988d8 {
PS2X_DECOMP(0x2988D8, IstreamExtractStreambuf2988D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame
    const uint64_t is64 = reg64(ctx, 4);
    const uint32_t is = static_cast<uint32_t>(is64), sb = arg(ctx, 1);
    const auto setState = [&](uint32_t bits) {
        const uint32_t ios = g.ld32(is);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | bits));
        setReg(ctx, 3, ios);
    };
    uint32_t ios = g.ld32(is);
    const uint32_t state = g.ld8(ios + 0x1Au);
    bool ok;
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        ok = false;
    }
    else
    {
        if (g.ld32(ios + 4u) != 0)
        {
            call(rdram, ctx, runtime, 0x299680u, {g.ld32(ios + 4u)});
            ios = g.ld32(is);
        }
        if (g.ld64(ios + 0x10u) & 1u)
            ok = call(rdram, ctx, runtime, 0x2997B0u, {is}) != 0;
        else
            ok = true;
    }
    if (ok)
    {
        const uint32_t from = g.ld32(g.ld32(is));
        for (;;)
        {
            const uint32_t c = call(rdram, ctx, runtime, 0x29EEF8u, {from});
            if (c == 0xFFFFFFFFu)
            {
                setState(1);
                break;
            }
            if (call(rdram, ctx, runtime, 0x29EF40u, {c, sb}) == 0xFFFFFFFFu)
            {
                setState(2);
                break;
            }
        }
    }
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002988d8

// ===== 0x2989C8 OstreamPutChar (was 002989c8_OstreamPutChar.cpp) =====
// 0x2989C8 OstreamPutChar(stream, c) (C++ library): ostream::operator<<(char): nothing for a stream in a bad state;
// else the tied ostream (ios +4) is flushed (0x299680), the character is written (0x29EF40 sputc; failing sets badbit
// 4), and the stream is flushed (0x299960) with unitbuf or stdio (flags 0x6000). Returns the stream.
#include "ps2x_decomp.h"
namespace fn_002989c8 {
PS2X_DECOMP(0x2989C8, OstreamPutChar, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t c = static_cast<int8_t>(arg(ctx, 1));
    setReg(ctx, 5, arg(ctx, 1) << 24); // the game's a1 while it works out c
    const uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EF40u, {static_cast<uint32_t>(c), g.ld32(g.ld32(stream))})) == -1)
    {
        const uint32_t now = g.ld32(stream);
        g.st8(now + 0x1Au, static_cast<uint8_t>(g.ld8(now + 0x1Au) | 4u));
    }
    if (g.ld64(g.ld32(stream) + 0x10u) & 0x6000u)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}
} // namespace fn_002989c8

// ===== 0x298A78 OstreamWriteInteger (was 00298a78_OstreamWriteInteger.cpp) =====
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
namespace fn_00298a78 {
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
} // namespace fn_00298a78

// ===== 0x298E18 OstreamPrintInt (was 00298e18_OstreamPrintInt.cpp) =====
// 0x298E18 OstreamPrintInt(os, n) (C++ library, ostream::operator<<(int)): if the stream's state (ios at +0, byte
// +0x1A) is not good, does nothing. Otherwise flushes the tied stream (ios +4) if any (0x299680), then writes n
// with 0x298A78(os, magnitude, sign): as unsigned with sign 1 when n >= 0 or the base is octal/hex (flags +0x10 &
// 0x60), else -n with sign -1. Returns os.
#include "ps2x_decomp.h"
namespace fn_00298e18 {
PS2X_DECOMP(0x298E18, OstreamPrintInt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t os = reg64(ctx, 4), n = reg64(ctx, 5);
    const uint32_t ios = g.ld32(static_cast<uint32_t>(os));
    if (g.ld8(ios + 0x1Au) != 0)
    {
        setReg64(ctx, 2, os);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 4, tie);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u);
    uint64_t magnitude = n;
    int32_t sign = 1;
    if (static_cast<int64_t>(n) < 0 && (g.ld32(g.ld32(static_cast<uint32_t>(os)) + 0x10u) & 0x60u) == 0)
    {
        magnitude = static_cast<uint64_t>(static_cast<int64_t>(-static_cast<int32_t>(static_cast<uint32_t>(n))));
        sign = -1;
    }
    setReg64(ctx, 4, os);
    setReg64(ctx, 5, static_cast<uint32_t>(magnitude));
    setReg(ctx, 6, static_cast<uint32_t>(sign));
    call(rdram, ctx, runtime, 0x298A78u);
    setReg64(ctx, 2, os);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00298e18

// ===== 0x298EB8 OstreamPrefixThen298A78U (was 00298eb8_OstreamPrefixThen298A78U.cpp) =====
// 0x298EB8 OstreamPrefixThen298A78U(stream, x): like 0x298FC0, with x zero-extended from 32 bits: when the ios state
// byte (+0x1A) is 0, flushes the tied stream (+4) if there is one (0x299680), then 0x298A78(stream, x, 0); returns
// stream.
#include "ps2x_decomp.h"
namespace fn_00298eb8 {
PS2X_DECOMP(0x298EB8, OstreamPrefixThen298A78U, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 4, ios);
    if (g.ld8(ios + 0x1Au) != 0)
    {
        setReg64(ctx, 5, x << 32); // the dsll32 in the branch delay slot
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 4, tie);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u);
    setReg(ctx, 2, 1);
    setReg(ctx, 4, stream);
    setReg64(ctx, 5, x & 0xFFFFFFFFull);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x298A78u);
    return ret(ctx, stream);
}
} // namespace fn_00298eb8

// ===== 0x298F30 OstreamPutLong (was 00298f30_OstreamPutLong.cpp) =====
// 0x298F30 OstreamPutLong(stream, n) (C++ library): ostream::operator<<(long): nothing for a stream in a bad state; else
// the tied ostream (ios +4) is flushed (0x299680) and the 64-bit number is written by 0x298A78(stream, magnitude, sign):
// a negative number goes as its magnitude with sign -1 in decimal, but as it is (sign 1) with oct or hex (flags 0x60).
// Returns the stream.
#include "ps2x_decomp.h"
namespace fn_00298f30 {
PS2X_DECOMP(0x298F30, OstreamPutLong, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int64_t n = static_cast<int64_t>(reg64(ctx, 5));
    const uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    uint64_t magnitude = static_cast<uint64_t>(n);
    int32_t sign = 1;
    if (n < 0 && (g.ld64(g.ld32(stream) + 0x10u) & 0x60u) == 0)
    {
        magnitude = 0 - magnitude; // dsubu: wraps for the most negative number
        sign = -1;
    }
    setReg64(ctx, 5, magnitude);
    setReg(ctx, 6, static_cast<uint32_t>(sign));
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x298A78u);
    return ret(ctx, stream);
}
} // namespace fn_00298f30

// ===== 0x298FC0 OstreamPrefixThen298A78_298FC0 (was 00298fc0_OstreamPrefixThen298A78_298FC0.cpp) =====
// 0x298FC0 OstreamPrefixThen298A78_298FC0(stream, x): when the ios state byte (+0x1A) is 0, flushes the tied stream (+4) if
// there is one (0x299680) and then 0x298A78(stream, x, 0); returns stream. (0x298FC0 and 0x2990C0 are the same code.)
#include "ps2x_decomp.h"
namespace fn_00298fc0 {
PS2X_DECOMP(0x298FC0, OstreamPrefixThen298A78_298FC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 4, ios);
    if (g.ld8(ios + 0x1Au) == 0)
    {
        const uint32_t tie = g.ld32(ios + 4u);
        setReg(ctx, 4, tie);
        if (tie != 0)
            call(rdram, ctx, runtime, 0x299680u);
        setReg64(ctx, 5, x);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x298A78u, {stream, static_cast<uint32_t>(x), 0});
    }
    setReg64(ctx, 5, x);
    return ret(ctx, stream);
}
} // namespace fn_00298fc0

// ===== 0x299030 OstreamPutLongLong (was 00299030_OstreamPutLongLong.cpp) =====
// 0x299030 OstreamPutLongLong(stream, n) (C++ library): ostream::operator<<(long long): nothing for a stream in a bad state; else
// the tied ostream (ios +4) is flushed (0x299680) and the 64-bit number is written by 0x298A78(stream, magnitude, sign):
// a negative number goes as its magnitude with sign -1 in decimal, but as it is (sign 1) with oct or hex (flags 0x60).
// Returns the stream.
#include "ps2x_decomp.h"
namespace fn_00299030 {
PS2X_DECOMP(0x299030, OstreamPutLongLong, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int64_t n = static_cast<int64_t>(reg64(ctx, 5));
    const uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    uint64_t magnitude = static_cast<uint64_t>(n);
    int32_t sign = 1;
    if (n < 0 && (g.ld64(g.ld32(stream) + 0x10u) & 0x60u) == 0)
    {
        magnitude = 0 - magnitude; // dsubu: wraps for the most negative number
        sign = -1;
    }
    setReg64(ctx, 5, magnitude);
    setReg(ctx, 6, static_cast<uint32_t>(sign));
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x298A78u);
    return ret(ctx, stream);
}
} // namespace fn_00299030

// ===== 0x2990C0 OstreamPrefixThen298A78_2990C0 (was 002990c0_OstreamPrefixThen298A78_2990C0.cpp) =====
// 0x2990C0 OstreamPrefixThen298A78_2990C0(stream, x): when the ios state byte (+0x1A) is 0, flushes the tied stream (+4) if
// there is one (0x299680) and then 0x298A78(stream, x, 0); returns stream. (0x298FC0 and 0x2990C0 are the same code.)
#include "ps2x_decomp.h"
namespace fn_002990c0 {
PS2X_DECOMP(0x2990C0, OstreamPrefixThen298A78_2990C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 4, ios);
    if (g.ld8(ios + 0x1Au) == 0)
    {
        const uint32_t tie = g.ld32(ios + 4u);
        setReg(ctx, 4, tie);
        if (tie != 0)
            call(rdram, ctx, runtime, 0x299680u);
        setReg64(ctx, 5, x);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x298A78u, {stream, static_cast<uint32_t>(x), 0});
    }
    setReg64(ctx, 5, x);
    return ret(ctx, stream);
}
} // namespace fn_002990c0

// ===== 0x299130 OstreamPutDouble (was 00299130_OstreamPutDouble.cpp) =====
// 0x299130 OstreamPutDouble(stream, value) (C++ library): ostream::operator<<(double): nothing for a stream in a bad
// state; else the tied ostream (ios +4) is flushed (0x299680) and the number is formatted by 0x29E908(value,
// streambuf, conversion, width, precision, flags, sign, fill): 'f' for fixed (flags 0x1800 = 0x1000), 'e' for
// scientific (0x800), else 'g', upper case with flag 0x200 (not 'f'); precision +0x1C, 6 when not above 0 unless
// fixed; '+' with showpos (0x400); the width (+8) is used up. A failure sets badbit|failbit (6). Flushes the stream
// (0x299960) with unitbuf or stdio (flags 0x6000); returns it.
#include "ps2x_decomp.h"
namespace fn_00299130 {
PS2X_DECOMP(0x299130, OstreamPutDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5); // the double's bits
    uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    ios = g.ld32(stream);
    const uint64_t flags = g.ld64(ios + 0x10u);
    uint32_t conversion;
    switch (flags & 0x1800u)
    {
    case 0x1000u: conversion = 'f'; break;
    case 0x800u: conversion = (flags & 0x200u) ? 'E' : 'e'; break;
    default: conversion = (flags & 0x200u) ? 'G' : 'g'; break;
    }
    int32_t precision = static_cast<int32_t>(g.ld32(ios + 0x1Cu));
    const uint64_t flagsNow = g.ld64(ios + 0x10u);
    if (precision <= 0 && (flagsNow & 0x1000u) == 0)
        precision = 6;
    const uint32_t width = g.ld32(ios + 8u);
    const uint32_t sign = (flagsNow & 0x400u) ? '+' : 0u;
    const int32_t fill = static_cast<int16_t>(g.ld16(ios + 0x18u));
    g.st32(ios + 8u, 0);
    setReg64(ctx, 4, value);
    setReg(ctx, 5, g.ld32(ios));
    setReg(ctx, 6, conversion);
    setReg(ctx, 7, width);
    setReg(ctx, 8, static_cast<uint32_t>(precision));
    setReg(ctx, 9, static_cast<uint32_t>(flagsNow));
    setReg(ctx, 10, sign);
    setReg(ctx, 11, static_cast<uint32_t>(fill));
    call(rdram, ctx, runtime, 0x29E908u);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        const uint32_t now = g.ld32(stream);
        g.st8(now + 0x1Au, static_cast<uint8_t>(g.ld8(now + 0x1Au) | 6u));
    }
    if (g.ld64(g.ld32(stream) + 0x10u) & 0x6000u)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}
} // namespace fn_00299130

// ===== 0x299248 OstreamPutCString (was 00299248_OstreamPutCString.cpp) =====
// 0x299248 OstreamPutCString(ostream, text) (libio, ostream << const char*): nothing when the state (ios +0x1A) is
// set. Else flushes the tie (0x299680), takes "(null)" (0x6AD830) for no text, and writes it (the streambuf's
// xsputn, vtable (+0x50) +0x34) padded with the fill character (ios +0x18) to the width (ios +8, then cleared):
// the padding (0x29E550(sb, fill, n)) before the text, or after it when the left flag (2) is set. A short write adds
// badbit (4) and (except for a short padding after the text) ends there; else the stream is flushed (0x299960) when
// unitbuf / stdio flags (0x6000) are set. Returns the ostream.
#include "ps2x_decomp.h"
namespace fn_00299248 {
PS2X_DECOMP(0x299248, OstreamPutCString, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t text = arg(ctx, 1);
    auto addBad = [&] {
        const uint32_t ios = g.ld32(stream);
        g.st8(ios + 0x1Au, g.ld8(ios + 0x1Au) | 4u);
    };
    uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    if (g.ld32(ios + 4u) != 0)
        call(rdram, ctx, runtime, 0x299680u, {g.ld32(ios + 4u)});
    if (text == 0)
        text = 0x6AD830u;
    const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {text});
    ios = g.ld32(stream);
    const int32_t width = static_cast<int32_t>(g.ld32(ios + 8u));
    const uint64_t flags = g.ld64(ios + 0x10u);
    const uint32_t fill = static_cast<uint32_t>(static_cast<int8_t>(g.ld8(ios + 0x18u)));
    const uint32_t sb = g.ld32(ios);
    const int32_t pad = static_cast<int32_t>(length) < width ? width - static_cast<int32_t>(length) : 0;
    g.st32(ios + 8u, 0);
    if ((flags & 2u) == 0 && pad > 0)
    {
        if (call(rdram, ctx, runtime, 0x29E550u, {sb, fill, static_cast<uint32_t>(pad)}) != static_cast<uint32_t>(pad))
        {
            addBad();
            return ret(ctx, stream);
        }
    }
    const uint32_t xsputn = g.ld32(g.ld32(sb + 0x50u) + 0x34u);
    if (call(rdram, ctx, runtime, xsputn, {sb, text, length}) != length)
    {
        addBad();
        return ret(ctx, stream);
    }
    ios = g.ld32(stream);
    if ((g.ld64(ios + 0x10u) & 2u) != 0 && pad > 0)
    {
        if (call(rdram, ctx, runtime, 0x29E550u, {sb, fill, static_cast<uint32_t>(pad)}) != static_cast<uint32_t>(pad))
            addBad();
    }
    if ((g.ld64(g.ld32(stream) + 0x10u) & 0x6000u) != 0)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}
} // namespace fn_00299248

// ===== 0x2993C8 OstreamPutStreambuf (was 002993c8_OstreamPutStreambuf.cpp) =====
// 0x2993C8 OstreamPutStreambuf(stream, source) (C++ library): ostream::operator<<(streambuf*): nothing for a stream
// in a bad state; else the tied ostream (ios +4) is flushed (0x299680), then the source is copied 0x400 bytes at a
// time (0x29CE00 sgetn into a stack buffer, the stream's xsputn: vtable +0x50, slot +0x34) until it gives nothing;
// a short write sets badbit (4). Flushes the stream (0x299960) with unitbuf or stdio (flags 0x6000); returns it.
#include "ps2x_decomp.h"
namespace fn_002993c8 {
PS2X_DECOMP(0x2993C8, OstreamPutStreambuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x450); // the game's stack frame: the copy buffer is at its +0
    const uint32_t stream = arg(ctx, 0), source = arg(ctx, 1);
    const uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    const uint32_t target = g.ld32(g.ld32(stream));
    const uint32_t chunk = stackFrame.at(0);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x29CE00u, {source, chunk, 0x400u});
        const uint64_t got = reg64(ctx, 2); // the game keeps and compares all 64 bits
        if (got == 0)
            break;
        setReg64(ctx, 6, got);
        call(rdram, ctx, runtime, g.ld32(g.ld32(target + 0x50u) + 0x34u), {target, chunk});
        if (reg64(ctx, 2) != got)
        {
            const uint32_t now = g.ld32(stream);
            g.st8(now + 0x1Au, static_cast<uint8_t>(g.ld8(now + 0x1Au) | 4u));
            break;
        }
    }
    if (g.ld64(g.ld32(stream) + 0x10u) & 0x6000u)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}
} // namespace fn_002993c8

// ===== 0x2994A8 OstreamConstructWithBuffer (was 002994a8_OstreamConstructWithBuffer.cpp) =====
// 0x2994A8 OstreamConstructWithBuffer(object, mostDerived, buffer, tie) (C++ library): ostream::ostream(streambuf*,
// ostream* tie): when mostDerived is set, first builds the virtual ios base at +8 (as OstreamBaseConstruct); points
// the ios at the ostream vtable 0x6AD878 (a this-adjusted stack copy for a base-class construction), then sets the
// ios up for the buffer (ios::init): state 0, or badbit (4) without a buffer, the buffer and tie, flags 0x11, fill
// ' ', precision 6, no word array. Returns the object.
#include "ps2x_decomp.h"
namespace fn_002994a8 {
PS2X_DECOMP(0x2994A8, OstreamConstructWithBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: the vtable copy is at its +0
    constexpr uint32_t kVtable = 0x6AD878u;
    const uint32_t object = arg(ctx, 0), mostDerived = arg(ctx, 1), buffer = arg(ctx, 2), tie = arg(ctx, 3);
    if (mostDerived != 0)
    {
        const uint32_t base = object + 8u;
        g.st32(object, base);
        g.st8(base + 0x1Au, 4);
        g.st8(base + 0x1Bu, 0);
        g.st32(base + 0x28u, 0x6ADA40u);
        g.st16(base + 0x18u, 0x20);
        g.st64(base + 0x10u, 0x11);
        g.st32(base + 0x1Cu, 6);
        g.st32(base + 0x20u, 0);
        g.st32(object + 8u, 0);
        g.st32(base + 4u, 0);
        g.st32(base + 8u, 0);
    }
    const uint32_t ios = g.ld32(object);
    g.st32(ios + 0x28u, kVtable);
    if (mostDerived == 0)
    {
        const uint32_t copy = stackFrame.at(0);
        const uint64_t first = g.ld64(kVtable), second = g.ld64(kVtable + 8u);
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kVtable + 8u) + (object - (ios - 8u)));
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, delta);
        g.st32(ios + 0x28u, copy);
    }
    g.st8(ios + 0x1Au, buffer != 0 ? 0 : 4);
    g.st32(ios, buffer);
    g.st32(ios + 4u, tie);
    g.st16(ios + 0x18u, 0x20);
    g.st64(ios + 0x10u, 0x11);
    g.st32(ios + 0x1Cu, 6);
    g.st32(ios + 0x20u, 0);
    g.st8(ios + 0x1Bu, 0);
    g.st32(ios + 8u, 0);
    return ret(ctx, object);
}
} // namespace fn_002994a8

// ===== 0x299588 IstreamSeekEnd (was 00299588_IstreamSeekEnd.cpp) =====
// 0x299588 IstreamSeekEnd(stream, off...): 0x29E8A8(the stream's streambuf, the arguments as given, 2 in the last argument) (a seek
// with direction 2); when that gives -1 sets the fail bit (4) of the ios state byte (+0x1A); returns stream.
#include "ps2x_decomp.h"
namespace fn_00299588 {
PS2X_DECOMP(0x299588, IstreamSeekEnd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 6, 2);
    setReg(ctx, 2, ios);
    setReg(ctx, 4, g.ld32(ios));
    call(rdram, ctx, runtime, 0x29E8A8u);
    const bool failed = reg64(ctx, 2) == ~0ull;
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (failed)
    {
        const uint32_t state = g.ld32(stream);
        g.st8(state + 0x1Au, g.ld8(state + 0x1Au) | 4u);
        setReg(ctx, 3, state);
    }
    return ret(ctx, stream);
}
} // namespace fn_00299588

// ===== 0x2995D8 IostreamSeekEnd (was 002995d8_IostreamSeekEnd.cpp) =====
// 0x2995D8 IostreamSeekEnd(stream, off...): 0x29E808(the stream's streambuf, the arguments as given, 2 in the last argument) (a seek
// with direction 2); when that gives -1 sets the fail bit (4) of the ios state byte (+0x1A); returns stream.
#include "ps2x_decomp.h"
namespace fn_002995d8 {
PS2X_DECOMP(0x2995D8, IostreamSeekEnd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 7, 2);
    setReg(ctx, 2, ios);
    setReg(ctx, 4, g.ld32(ios));
    call(rdram, ctx, runtime, 0x29E808u);
    const bool failed = reg64(ctx, 2) == ~0ull;
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (failed)
    {
        const uint32_t state = g.ld32(stream);
        g.st8(state + 0x1Au, g.ld8(state + 0x1Au) | 4u);
        setReg(ctx, 3, state);
    }
    return ret(ctx, stream);
}
} // namespace fn_002995d8

// ===== 0x299628 IostreamTellg (was 00299628_IostreamTellg.cpp) =====
// 0x299628 IostreamTellg(stream): 0x29E808(the stream's streambuf, 0, 1, 2) (seek by 0 from the current place, which = 2); sets the
// fail bit (4) of the ios state byte (+0x1A) when that gives -1; returns the position.
#include "ps2x_decomp.h"
namespace fn_00299628 {
PS2X_DECOMP(0x299628, IostreamTellg, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 2, ios);
    call(rdram, ctx, runtime, 0x29E808u, {g.ld32(ios), 0, 1, 2});
    const uint64_t pos = reg64(ctx, 2);
    setReg64(ctx, 4, pos);
    if (pos == ~0ull)
    {
        const uint32_t state = g.ld32(stream);
        g.st8(state + 0x1Au, g.ld8(state + 0x1Au) | 4u);
        setReg(ctx, 3, state);
    }
    setReg64(ctx, 2, pos);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299628

// ===== 0x299680 OstreamCallVirtual5C (was 00299680_OstreamCallVirtual5C.cpp) =====
// 0x299680 OstreamCallVirtual5C(os) (C++ library): sb = the streambuf of os's ios (os->ios->sb); calls sb's virtual
// function at +0x5C of its vtable (+0x50), this adjusted by the signed halfword delta at +0x58; if that returns
// nonzero, sets flag 4 (badbit) in the ios state byte (+0x1A). Returns os (the whole register).
#include "ps2x_decomp.h"
namespace fn_00299680 {
PS2X_DECOMP(0x299680, OstreamCallVirtual5C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t os = reg64(ctx, 4);
    const uint32_t sb = g.ld32(g.ld32(static_cast<uint32_t>(os)));
    const uint32_t vtable = g.ld32(sb + 0x50u);
    const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58u));
    const uint32_t fn = g.ld32(vtable + 0x5Cu);
    setReg(ctx, 5, sb);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {sb + static_cast<uint32_t>(static_cast<int32_t>(delta))});
    if (reg64(ctx, 2) != 0)
    {
        const uint32_t ios = g.ld32(static_cast<uint32_t>(os));
        setReg(ctx, 3, ios);
        g.st8(ios + 0x1Au, g.ld8(ios + 0x1Au) | 4u);
    }
    setReg64(ctx, 2, os);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299680

// ===== 0x2996D8 CallOstreamCallVirtual5C (was 002996d8_CallOstreamCallVirtual5C.cpp) =====
// 0x2996D8 CallOstreamCallVirtual5C(...): C++ library, a wrapper of 0x299680: calls 0x299680 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_002996d8 {
PS2X_DECOMP(0x2996D8, CallOstreamCallVirtual5C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x299680u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002996d8

// ===== 0x2996F8 IstreamSkipWs (was 002996f8_IstreamSkipWs.cpp) =====
// 0x2996F8 IstreamSkipWs(stream) (C++ library): the ws manipulator: a stream in a bad state gets failbit (2); else,
// once the tied ostream (ios +4) is flushed (0x299680) when the get area is empty, skips white space (0x2979C0) and
// puts back the first other character (0x29B878 sputbackc), or sets eofbit (1) at the end. Returns the stream.
#include "ps2x_decomp.h"
namespace fn_002996f8 {
PS2X_DECOMP(0x2996F8, IstreamSkipWs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, stream);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie != 0)
    {
        const uint32_t buffer = g.ld32(ios);
        if (g.ld32(buffer + 8u) == g.ld32(buffer + 4u)) // nothing left to read: flush the tied stream first
            call(rdram, ctx, runtime, 0x299680u, {tie});
    }
    const int32_t c = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2979C0u, {g.ld32(g.ld32(stream))}));
    if (c == -1)
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 1u));
        return ret(ctx, stream);
    }
    call(rdram, ctx, runtime, 0x29B878u, {g.ld32(g.ld32(stream)), static_cast<uint32_t>(static_cast<int8_t>(c))});
    return ret(ctx, stream);
}
} // namespace fn_002996f8

// ===== 0x2997B0 IstreamPeekCheck (was 002997b0_IstreamPeekCheck.cpp) =====
// 0x2997B0 IstreamPeekCheck(is) (C++ library): takes the next character from the stream's buffer (ios at +0, its
// streambuf at ios+0) with 0x2979C0 and puts it straight back (0x29B878 sputbackc, with the character as a signed
// byte). At end of file (-1) sets eof|fail (3) in the ios state byte (+0x1A) and returns 0; otherwise returns 1.
#include "ps2x_decomp.h"
namespace fn_002997b0 {
PS2X_DECOMP(0x2997B0, IstreamPeekCheck, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t is = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x2979C0u, {g.ld32(g.ld32(is))});
    const uint64_t c = reg64(ctx, 2);
    setReg64(ctx, 5, c);
    if (c == ~0ull)
    {
        const uint32_t ios = g.ld32(is);
        g.st8(ios + 0x1Au, g.ld8(ios + 0x1Au) | 3u);
        return ret(ctx, 0);
    }
    const uint32_t ios = g.ld32(is);
    setReg(ctx, 2, ios);
    call(rdram, ctx, runtime, 0x29B878u,
         {g.ld32(ios), static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(static_cast<uint8_t>(c))))});
    return ret(ctx, 1);
}
} // namespace fn_002997b0

// ===== 0x299818 StreamCall29EF40 (was 00299818_StreamCall29EF40.cpp) =====
// 0x299818 StreamCall29EF40(s) (C++ library): calls 0x29EF40(0, the streambuf of the stream's ios (s+0, then +0))
// and returns s.
#include "ps2x_decomp.h"
namespace fn_00299818 {
PS2X_DECOMP(0x299818, StreamCall29EF40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t s = reg64(ctx, 4);
    const uint32_t ios = g.ld32(static_cast<uint32_t>(s));
    setReg(ctx, 2, ios);
    call(rdram, ctx, runtime, 0x29EF40u, {0u, g.ld32(ios)});
    setReg64(ctx, 2, s);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299818

// ===== 0x299850 OstreamEndl (was 00299850_OstreamEndl.cpp) =====
// 0x299850 OstreamEndl(os) (C++ library, std::endl): puts '\n' into os's streambuf (0x29EF40(10, os->ios->sb)), then
// flushes os (0x2996D8). Returns what the flush returns.
#include "ps2x_decomp.h"
namespace fn_00299850 {
PS2X_DECOMP(0x299850, OstreamEndl, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t os = arg(ctx, 0);
    const uint32_t ios = g.ld32(os);
    setReg(ctx, 2, ios);
    call(rdram, ctx, runtime, 0x29EF40u, {10, g.ld32(ios)});
    call(rdram, ctx, runtime, 0x2996D8u, {os});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299850

// ===== 0x299888 ReturnSelf_299888 (was 00299888_ReturnSelf_299888.cpp) =====
// 0x299888 ReturnSelf(object): returns its first argument unchanged (the whole 64-bit register, as daddu copies it).
#include "ps2x_decomp.h"
namespace fn_00299888 {
PS2X_DECOMP(0x299888, ReturnSelf_299888, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00299888

// ===== 0x299890 ReturnSelf_299890 (was 00299890_ReturnSelf_299890.cpp) =====
// 0x299890 ReturnSelf(object): returns its first argument unchanged (the whole 64-bit register, as daddu copies it).
#include "ps2x_decomp.h"
namespace fn_00299890 {
PS2X_DECOMP(0x299890, ReturnSelf_299890, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00299890

// ===== 0x299898 ReturnSelf_299898 (was 00299898_ReturnSelf_299898.cpp) =====
// 0x299898 ReturnSelf(object): returns its first argument unchanged (the whole 64-bit register, as daddu copies it).
#include "ps2x_decomp.h"
namespace fn_00299898 {
PS2X_DECOMP(0x299898, ReturnSelf_299898, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00299898

// ===== 0x2998A0 ReturnSelf_2998A0 (was 002998a0_ReturnSelf_2998A0.cpp) =====
// 0x2998A0 ReturnSelf(object): returns its first argument unchanged (the whole 64-bit register, as daddu copies it).
#include "ps2x_decomp.h"
namespace fn_002998a0 {
PS2X_DECOMP(0x2998A0, ReturnSelf_2998A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_002998a0

// ===== 0x2998A8 OstreamWrite (was 002998a8_OstreamWrite.cpp) =====
// 0x2998A8 OstreamWrite(stream, data, count) (C++ library): ostream::write(): nothing for a stream in a bad state;
// else the tied ostream (ios +4) is flushed (0x299680), the bytes go out through the streambuf's xsputn (vtable +0x50,
// slot +0x34), with failbit (2) when fewer went, and the stream is flushed (0x299960) with unitbuf or stdio (flags
// 0x6000). Returns the stream.
#include "ps2x_decomp.h"
namespace fn_002998a8 {
PS2X_DECOMP(0x2998A8, OstreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), data = arg(ctx, 1);
    const uint64_t count = reg64(ctx, 6);
    const uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    const uint32_t buffer = g.ld32(g.ld32(stream));
    setReg(ctx, 4, buffer);
    setReg(ctx, 5, data);
    setReg64(ctx, 6, count);
    call(rdram, ctx, runtime, g.ld32(g.ld32(buffer + 0x50u) + 0x34u));
    if (reg64(ctx, 2) != count) // the game compares all 64 bits of v0 with the count
    {
        const uint32_t now = g.ld32(stream);
        g.st8(now + 0x1Au, static_cast<uint8_t>(g.ld8(now + 0x1Au) | 2u));
    }
    if (g.ld64(g.ld32(stream) + 0x10u) & 0x6000u)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}
} // namespace fn_002998a8

// ===== 0x299960 OstreamOsfx (was 00299960_OstreamOsfx.cpp) =====
// 0x299960 OstreamOsfx(stream) (libio ostream::osfx): with the unitbuf flag (0x2000 of the ios flags +0x10) flushes
// the stream (0x299680); with the stdio flag (0x4000) flushes the C files in the stdio block at 0x686CCC (+8 and +0xC,
// 0x313228 fflush).
#include "ps2x_decomp.h"
namespace fn_00299960 {
PS2X_DECOMP(0x299960, OstreamOsfx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t ios = g.ld32(stream);
    uint64_t flags = g.ld64(ios + 0x10u);
    setReg(ctx, 3, ios);
    if (flags & 0x2000u)
    {
        call(rdram, ctx, runtime, 0x299680u);
        ios = g.ld32(stream);
        flags = g.ld64(ios + 0x10u);
        setReg(ctx, 3, ios);
    }
    const uint32_t stdioBit = static_cast<uint32_t>(flags) & 0x4000u;
    setReg(ctx, 2, stdioBit);
    if (stdioBit != 0)
    {
        const uint32_t files = g.ld32(0x686CCCu);
        setReg(ctx, 2, files);
        call(rdram, ctx, runtime, 0x313228u, {g.ld32(files + 8u)});
        const uint32_t files2 = g.ld32(0x686CCCu);
        setReg(ctx, 3, files2);
        call(rdram, ctx, runtime, 0x313228u, {g.ld32(files2 + 0xCu)});
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299960

// ===== 0x2999C8 IostreamConstructWithBuffer (was 002999c8_IostreamConstructWithBuffer.cpp) =====
// 0x2999C8 IostreamConstructWithBuffer(object, mostDerived, streambuf, tie) (C++ library): iostream(streambuf*, tie)
// constructor: the same as 0x299ED0 (iostream's constructor: when mostDerived is set,
// first builds the virtual ios base at +0x10 (both the istream part, +0, and the ostream part, +8, point to it): no
// streambuf, state badbit (4), flags 0x11, fill ' ', precision 6, ios vtable 0x6ADA40. Then constructs the parts:
// the ios gets the istream vtable 0x6AD868 and the ostream vtable 0x6AD878 (this-adjusted copies of their first 16
// bytes on this function's own stack, as the game does), the gcount (+4) is cleared, and last the iostream vtable
// 0x6AD858 (a stack copy too for a base-class construction)), then the ios is set up again for the streambuf:
// streambuf, tie, state 0 (4 when there is no streambuf), flags 0x11, fill ' ', precision 6, width 0. Returns the
// object.
#include "ps2x_decomp.h"
namespace fn_002999c8 {
PS2X_DECOMP(0x2999C8, IostreamConstructWithBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: the vtable copies are at its +0, +0x10 and +0x20
    constexpr uint32_t kIstream = 0x6AD868u, kOstream = 0x6AD878u, kIostream = 0x6AD858u;
    const uint32_t object = arg(ctx, 0), mostDerived = arg(ctx, 1), streambuf = arg(ctx, 2), tie = arg(ctx, 3);
    if (mostDerived != 0)
    {
        const uint32_t base = object + 0x10u;
        g.st32(object + 8u, base);
        g.st32(object, base);
        g.st8(base + 0x1Au, 4);
        g.st8(base + 0x1Bu, 0);
        g.st32(base + 0x28u, 0x6ADA40u);
        g.st16(base + 0x18u, 0x20);
        g.st64(base + 0x10u, 0x11);
        g.st32(base + 0x1Cu, 6);
        g.st32(base + 0x20u, 0);
        g.st32(object + 0x10u, 0);
        g.st32(base + 4u, 0);
        g.st32(base + 8u, 0);
    }
    const uint32_t ios = g.ld32(object), iosOfOstream = g.ld32(object + 8u);
    const uint32_t copy0 = stackFrame.at(0), copy1 = stackFrame.at(0x10), copy2 = stackFrame.at(0x20);
    // the istream part
    g.st32(ios + 0x28u, kIstream);
    const uint16_t istreamDelta = static_cast<uint16_t>(g.ld16(kIstream + 8u) + (object - (ios - 8u)));
    g.st64(copy0 + 8u, g.ld64(kIstream + 8u));
    g.st64(copy0, g.ld64(kIstream));
    g.st32(ios + 0x28u, copy0);
    // the ostream part
    g.st32(iosOfOstream + 0x28u, kOstream);
    g.st32(object + 4u, 0);
    const uint16_t ostreamDelta = static_cast<uint16_t>(g.ld16(kOstream + 8u) + (object - iosOfOstream + 0x10u));
    g.st64(copy1 + 8u, g.ld64(kOstream + 8u));
    g.st64(copy1, g.ld64(kOstream));
    g.st32(iosOfOstream + 0x28u, copy1);
    g.st16(copy0 + 8u, istreamDelta);
    g.st16(copy1 + 8u, ostreamDelta);
    // the iostream itself
    g.st32(ios + 0x28u, kIostream);
    if (mostDerived == 0)
    {
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kIostream + 8u) + (object - (ios - 0x10u)));
        g.st64(copy2 + 8u, g.ld64(kIostream + 8u));
        g.st64(copy2, g.ld64(kIostream));
        g.st32(ios + 0x28u, copy2);
        g.st16(copy2 + 8u, delta);
    }
    // ios::init(streambuf, tie)
    g.st8(ios + 0x1Au, streambuf != 0 ? 0 : 4);
    g.st32(ios, streambuf);
    g.st32(ios + 4u, tie);
    g.st16(ios + 0x18u, 0x20);
    g.st64(ios + 0x10u, 0x11);
    g.st32(ios + 0x1Cu, 6);
    g.st32(ios + 0x20u, 0);
    g.st8(ios + 0x1Bu, 0);
    g.st32(ios + 8u, 0);
    return ret(ctx, object);
}
} // namespace fn_002999c8

// ===== 0x299B28 IosCloseStreambuf (was 00299b28_IosCloseStreambuf.cpp) =====
// 0x299B28 IosCloseStreambuf(ios): closes the streambuf at +0 (0x29F438 when its flag 0x2000 is set, else its
// virtual close in the vtable slot at +0x58: this delta at +0x58, function at +0x5C), then +0 = NULL and the state
// byte +0x1A = 4.
#include "ps2x_decomp.h"
namespace fn_00299b28 {
PS2X_DECOMP(0x299B28, IosCloseStreambuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t ios = arg(ctx, 0);
    const uint32_t sb = g.ld32(ios);
    setReg(ctx, 5, sb);
    if (g.ld32(sb) & 0x2000u)
        call(rdram, ctx, runtime, 0x29F438u, {sb});
    else
    {
        const uint32_t vtable = g.ld32(sb + 0x50u);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58u));
        const uint32_t fn = g.ld32(vtable + 0x5Cu);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        setReg(ctx, 4, sb + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, fn);
    }
    g.st32(ios, 0);
    g.st8(ios + 0x1Au, 4);
    return ret(ctx, 4);
}
} // namespace fn_00299b28

// ===== 0x299B88 IoSetFlagBit0 (was 00299b88_IoSetFlagBit0.cpp) =====
// 0x299B88 IoSetFlagBit0(stream, on): sets (on) or clears bit 0 of the 64-bit flags at +0x10 of the stream's object
// (+0); returns the bit as it was.
#include "ps2x_decomp.h"
namespace fn_00299b88 {
PS2X_DECOMP(0x299B88, IoSetFlagBit0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = g.ld32(arg(ctx, 0));
    const uint64_t flags = g.ld64(obj + 0x10u);
    const uint64_t old = flags & 1u;
    const uint64_t updated = reg64(ctx, 5) == 0 ? (flags & ~1ull) : (flags | 1u);
    g.st64(obj + 0x10u, updated);
    setReg(ctx, 4, obj);
    setReg64(ctx, 3, flags);
    setReg64(ctx, 6, old);
    setReg64(ctx, 2, old);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299b88

// ===== 0x299BC0 IosManipOct (was 00299bc0_IosManipOct.cpp) =====
// 0x299BC0 IosManipOct(ios) (C++ library): the ios manipulator oct: the 64-bit flags (+0x10) lose the
// basefield bits (0x70) and get 0x20; returns ios.
#include "ps2x_decomp.h"
namespace fn_00299bc0 {
PS2X_DECOMP(0x299BC0, IosManipOct, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t flags = (g.ld64(ios + 0x10u) & ~static_cast<uint64_t>(0x70)) | 0x20u;
    setReg(ctx, 6, static_cast<uint32_t>(-0x71));
    setReg(ctx, 5, 0x20u);
    setReg64(ctx, 3, flags);
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st64(ios + 0x10u, flags);
    return retVoid(ctx);
}
} // namespace fn_00299bc0

// ===== 0x299BE0 IosManipHex (was 00299be0_IosManipHex.cpp) =====
// 0x299BE0 IosManipHex(ios) (C++ library): the ios manipulator hex: the 64-bit flags (+0x10) lose the
// basefield bits (0x70) and get 0x40; returns ios.
#include "ps2x_decomp.h"
namespace fn_00299be0 {
PS2X_DECOMP(0x299BE0, IosManipHex, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t flags = (g.ld64(ios + 0x10u) & ~static_cast<uint64_t>(0x70)) | 0x40u;
    setReg(ctx, 6, static_cast<uint32_t>(-0x71));
    setReg(ctx, 5, 0x40u);
    setReg64(ctx, 3, flags);
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st64(ios + 0x10u, flags);
    return retVoid(ctx);
}
} // namespace fn_00299be0

// ===== 0x299C00 IosManipDec (was 00299c00_IosManipDec.cpp) =====
// 0x299C00 IosManipDec(ios) (C++ library): the ios manipulator dec: the 64-bit flags (+0x10) lose the
// basefield bits (0x70) and get 0x10; returns ios.
#include "ps2x_decomp.h"
namespace fn_00299c00 {
PS2X_DECOMP(0x299C00, IosManipDec, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t flags = (g.ld64(ios + 0x10u) & ~static_cast<uint64_t>(0x70)) | 0x10u;
    setReg(ctx, 6, static_cast<uint32_t>(-0x71));
    setReg(ctx, 5, 0x10u);
    setReg64(ctx, 3, flags);
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st64(ios + 0x10u, flags);
    return retVoid(ctx);
}
} // namespace fn_00299c00

// ===== 0x299C20 PassTo29F5B8 (was 00299c20_PassTo29F5B8.cpp) =====
// 0x299C20 PassTo29F5B8(...): C++ library, a wrapper: calls 0x29F5B8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_00299c20 {
PS2X_DECOMP(0x299C20, PassTo29F5B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29F5B8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299c20

// ===== 0x299C40 InitStaticObject735E60 (was 00299c40_InitStaticObject735E60.cpp) =====
// 0x299C40 InitStaticObject735E60(): the first time (word at 0x735E60 still 0) runs the constructor 0x29ABF8() and registers 0x735E60
// with 0x1FABF0(0x735E60, 0x6AD888, 0x6AD8A8, 1); returns 0x735E60.
#include "ps2x_decomp.h"
namespace fn_00299c40 {
PS2X_DECOMP(0x299C40, InitStaticObject735E60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735E60u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29ABF8u);
        call(rdram, ctx, runtime, 0x1FABF0u, {kObject, 0x6AD888u, 0x6AD8A8u, 1});
    }
    return ret(ctx, kObject);
}
} // namespace fn_00299c40

// ===== 0x299C98 IostreamDestroyToOstream (was 00299c98_IostreamDestroyToOstream.cpp) =====
// 0x299C98 IostreamDestroyToOstream(object, flags) (C++ library): an iostream-family destructor: points the ios (object +0) at
// its vtable 0x6AD838 (with flags 0, a base-class destruction, at a this-adjusted copy of its first 16 bytes on this
// function's own stack), then always at a this-adjusted stack copy of the base's vtable 0x6AD878, as the game does; with
// flags bit 1 also destroys the virtual ios base (vtable 0x6ADA40, its +0x20 array freed by 0x202350 when set), and
// with bit 0 frees the object (0x2022E0). Returns the last call's result, else 0.
#include "ps2x_decomp.h"
namespace fn_00299c98 {
PS2X_DECOMP(0x299C98, IostreamDestroyToOstream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the vtable copies are at its +0 and +0x10
    constexpr uint32_t kVtable = 0x6AD838u, kBaseVtable = 0x6AD878u;
    const uint32_t object = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t ios = g.ld32(object);
    // a this-adjusted copy of a vtable's first 16 bytes
    auto adjustedCopy = [&](uint32_t vtable, uint32_t copy)
    {
        const uint64_t first = g.ld64(vtable), second = g.ld64(vtable + 8u);
        const uint16_t delta = static_cast<uint16_t>(g.ld16(vtable + 8u) + (object - (ios - 8u)));
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, delta);
        g.st32(ios + 0x28u, copy);
        return second;
    };
    g.st32(ios + 0x28u, kVtable);
    if (flags == 0)
        adjustedCopy(kVtable, stackFrame.at(0x10));
    g.st32(ios + 0x28u, kBaseVtable);
    const uint64_t baseSecond = adjustedCopy(kBaseVtable, stackFrame.at(0));
    // the registers the game leaves for the calls
    setReg64(ctx, 5, g.ld64(kBaseVtable));
    setReg64(ctx, 6, baseSecond);
    setReg(ctx, 7, 0x6B0000u);
    setReg(ctx, 8, flags & 2u);
    setReg(ctx, 9, ios);
    if (flags & 2u)
    {
        g.st32(ios + 0x28u, 0x6ADA40u);
        const uint32_t words = g.ld32(ios + 0x20u);
        if (words != 0)
            call(rdram, ctx, runtime, 0x202350u, {words});
    }
    if ((flags & 1u) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {object});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299c98

// ===== 0x299D78 CallResetStreamFrom (was 00299d78_CallResetStreamFrom.cpp) =====
// 0x299D78 CallResetStreamFrom(...): C++ library, a wrapper of ResetStreamFrom: calls 0x29F558 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_00299d78 {
PS2X_DECOMP(0x299D78, CallResetStreamFrom, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29F558u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299d78

// ===== 0x299D98 InitStaticObject735E80 (was 00299d98_InitStaticObject735E80.cpp) =====
// 0x299D98 InitStaticObject735E80(): the first time (word at 0x735E80 still 0) runs the constructor 0x29A758() and registers 0x735E80
// with 0x1FABF0(0x735E80, 0x6AD8B0, 0x6AD8D0, 1); returns 0x735E80.
#include "ps2x_decomp.h"
namespace fn_00299d98 {
PS2X_DECOMP(0x299D98, InitStaticObject735E80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735E80u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29A758u);
        call(rdram, ctx, runtime, 0x1FABF0u, {kObject, 0x6AD8B0u, 0x6AD8D0u, 1});
    }
    return ret(ctx, kObject);
}
} // namespace fn_00299d98

// ===== 0x299DF0 IostreamDestroyToIstream (was 00299df0_IostreamDestroyToIstream.cpp) =====
// 0x299DF0 IostreamDestroyToIstream(object, flags) (C++ library): an iostream-family destructor: points the ios (object +0) at
// its vtable 0x6AD848 (with flags 0, a base-class destruction, at a this-adjusted copy of its first 16 bytes on this
// function's own stack), then always at a this-adjusted stack copy of the base's vtable 0x6AD868, as the game does; with
// flags bit 1 also destroys the virtual ios base (vtable 0x6ADA40, its +0x20 array freed by 0x202350 when set), and
// with bit 0 frees the object (0x2022E0). Returns the last call's result, else 0.
#include "ps2x_decomp.h"
namespace fn_00299df0 {
PS2X_DECOMP(0x299DF0, IostreamDestroyToIstream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the vtable copies are at its +0 and +0x10
    constexpr uint32_t kVtable = 0x6AD848u, kBaseVtable = 0x6AD868u;
    const uint32_t object = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t ios = g.ld32(object);
    // a this-adjusted copy of a vtable's first 16 bytes
    auto adjustedCopy = [&](uint32_t vtable, uint32_t copy)
    {
        const uint64_t first = g.ld64(vtable), second = g.ld64(vtable + 8u);
        const uint16_t delta = static_cast<uint16_t>(g.ld16(vtable + 8u) + (object - (ios - 8u)));
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, delta);
        g.st32(ios + 0x28u, copy);
        return second;
    };
    g.st32(ios + 0x28u, kVtable);
    if (flags == 0)
        adjustedCopy(kVtable, stackFrame.at(0x10));
    g.st32(ios + 0x28u, kBaseVtable);
    const uint64_t baseSecond = adjustedCopy(kBaseVtable, stackFrame.at(0));
    // the registers the game leaves for the calls
    setReg64(ctx, 5, g.ld64(kBaseVtable));
    setReg64(ctx, 6, baseSecond);
    setReg(ctx, 7, 0x6B0000u);
    setReg(ctx, 8, flags & 2u);
    setReg(ctx, 9, ios);
    if (flags & 2u)
    {
        g.st32(ios + 0x28u, 0x6ADA40u);
        const uint32_t words = g.ld32(ios + 0x20u);
        if (words != 0)
            call(rdram, ctx, runtime, 0x202350u, {words});
    }
    if ((flags & 1u) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {object});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00299df0

// ===== 0x299ED0 IostreamConstruct (was 00299ed0_IostreamConstruct.cpp) =====
// 0x299ED0 IostreamConstruct(object, mostDerived) (C++ library): iostream's constructor: when mostDerived is set,
// first builds the virtual ios base at +0x10 (both the istream part, +0, and the ostream part, +8, point to it): no
// streambuf, state badbit (4), flags 0x11, fill ' ', precision 6, ios vtable 0x6ADA40. Then constructs the parts:
// the ios gets the istream vtable 0x6AD868 and the ostream vtable 0x6AD878 (this-adjusted copies of their first 16
// bytes on this function's own stack, as the game does), the gcount (+4) is cleared, and last the iostream vtable
// 0x6AD858 (a stack copy too for a base-class construction). Returns the object.
#include "ps2x_decomp.h"
namespace fn_00299ed0 {
PS2X_DECOMP(0x299ED0, IostreamConstruct, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: the vtable copies are at its +0, +0x10 and +0x20
    constexpr uint32_t kIstream = 0x6AD868u, kOstream = 0x6AD878u, kIostream = 0x6AD858u;
    const uint32_t object = arg(ctx, 0), mostDerived = arg(ctx, 1);
    if (mostDerived != 0)
    {
        const uint32_t base = object + 0x10u;
        g.st32(object + 8u, base);
        g.st32(object, base);
        g.st8(base + 0x1Au, 4);
        g.st8(base + 0x1Bu, 0);
        g.st32(base + 0x28u, 0x6ADA40u);
        g.st16(base + 0x18u, 0x20);
        g.st64(base + 0x10u, 0x11);
        g.st32(base + 0x1Cu, 6);
        g.st32(base + 0x20u, 0);
        g.st32(object + 0x10u, 0);
        g.st32(base + 4u, 0);
        g.st32(base + 8u, 0);
    }
    const uint32_t ios = g.ld32(object), iosOfOstream = g.ld32(object + 8u);
    const uint32_t copy0 = stackFrame.at(0), copy1 = stackFrame.at(0x10), copy2 = stackFrame.at(0x20);
    // the istream part
    g.st32(ios + 0x28u, kIstream);
    const uint16_t istreamDelta = static_cast<uint16_t>(g.ld16(kIstream + 8u) + (object - (ios - 8u)));
    g.st64(copy0 + 8u, g.ld64(kIstream + 8u));
    g.st64(copy0, g.ld64(kIstream));
    g.st32(ios + 0x28u, copy0);
    // the ostream part
    g.st32(iosOfOstream + 0x28u, kOstream);
    g.st32(object + 4u, 0);
    const uint16_t ostreamDelta = static_cast<uint16_t>(g.ld16(kOstream + 8u) + (object - iosOfOstream + 0x10u));
    g.st64(copy1 + 8u, g.ld64(kOstream + 8u));
    g.st64(copy1, g.ld64(kOstream));
    g.st32(iosOfOstream + 0x28u, copy1);
    g.st16(copy0 + 8u, istreamDelta);
    g.st16(copy1 + 8u, ostreamDelta);
    // the iostream itself
    g.st32(ios + 0x28u, kIostream);
    if (mostDerived == 0)
    {
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kIostream + 8u) + (object - (ios - 0x10u)));
        g.st64(copy2 + 8u, g.ld64(kIostream + 8u));
        g.st64(copy2, g.ld64(kIostream));
        g.st32(ios + 0x28u, copy2);
        g.st16(copy2 + 8u, delta);
    }
    return ret(ctx, object);
}
} // namespace fn_00299ed0

// ===== 0x299FF0 InitStaticObject735EA0 (was 00299ff0_InitStaticObject735EA0.cpp) =====
// 0x299FF0 InitStaticObject735EA0(): the first time (word at 0x735EA0 still 0) runs the constructors 0x29ABF8() and
// 0x29A758() and registers 0x735EA0 with 0x1FABF0(0x735EA0, 0x6AD8D8, 0x6AD8E8, 2); returns 0x735EA0.
#include "ps2x_decomp.h"
namespace fn_00299ff0 {
PS2X_DECOMP(0x299FF0, InitStaticObject735EA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735EA0u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29ABF8u);
        call(rdram, ctx, runtime, 0x29A758u);
        call(rdram, ctx, runtime, 0x1FABF0u, {kObject, 0x6AD8D8u, 0x6AD8E8u, 2});
    }
    return ret(ctx, kObject);
}
} // namespace fn_00299ff0

// ===== 0x29A050 IostreamDestroy (was 0029a050_IostreamDestroy.cpp) =====
// 0x29A050 IostreamDestroy(object, flags) (C++ library): iostream's destructor: points the ios back at the
// iostream vtable 0x6AD858 (with flags 0, a base-class destruction, at a this-adjusted stack copy), then destroys
// the parts: the ostream part's ios (+8) at a stack copy of the ostream vtable 0x6AD878 and the ios at one of the
// istream vtable 0x6AD868 (written over the first, as the game does); with flags bit 1 also destroys the virtual ios
// base (vtable 0x6ADA40, its +0x20 array freed by 0x202350 when set), and with bit 0 frees the object (0x2022E0).
// Returns the last call's result, else 0.
#include "ps2x_decomp.h"
namespace fn_0029a050 {
PS2X_DECOMP(0x29A050, IostreamDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: the vtable copies are at its +0 and +0x10
    constexpr uint32_t kIstream = 0x6AD868u, kOstream = 0x6AD878u, kIostream = 0x6AD858u;
    const uint32_t object = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t ios = g.ld32(object);
    const uint32_t copy0 = stackFrame.at(0), copy1 = stackFrame.at(0x10);
    g.st32(ios + 0x28u, kIostream);
    if (flags == 0)
    {
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kIostream + 8u) + (object - (ios - 0x10u)));
        g.st64(copy1, g.ld64(kIostream));
        g.st64(copy1 + 8u, g.ld64(kIostream + 8u));
        g.st32(ios + 0x28u, copy1);
        g.st16(copy1 + 8u, delta);
    }
    // the ostream part
    const uint32_t iosOfOstream = g.ld32(object + 8u);
    g.st32(iosOfOstream + 0x28u, kOstream);
    const uint32_t ostreamDelta = g.ld16(kOstream + 8u) + (object - iosOfOstream + 0x10u);
    g.st64(copy0, g.ld64(kOstream));
    g.st64(copy0 + 8u, g.ld64(kOstream + 8u));
    g.st32(iosOfOstream + 0x28u, copy0);
    // the istream part, its copy in the same place
    g.st32(ios + 0x28u, kIstream);
    const uint16_t istreamDelta = static_cast<uint16_t>(g.ld16(kIstream + 8u) + (object - (ios - 8u)));
    g.st16(copy0 + 8u, static_cast<uint16_t>(ostreamDelta));
    g.st64(copy0 + 8u, g.ld64(kIstream + 8u));
    g.st64(copy0, g.ld64(kIstream));
    g.st16(copy0 + 8u, istreamDelta);
    g.st32(ios + 0x28u, copy0);
    // the registers the game leaves for the calls
    setReg(ctx, 5, kIstream);
    setReg(ctx, 6, ostreamDelta);
    setReg64(ctx, 7, g.ld64(kIstream));
    setReg(ctx, 8, flags & 2u);
    setReg(ctx, 9, 0x6B0000u);
    setReg(ctx, 10, ios);
    if (flags & 2u)
    {
        g.st32(ios + 0x28u, 0x6ADA40u);
        const uint32_t words = g.ld32(ios + 0x20u);
        if (words != 0)
            call(rdram, ctx, runtime, 0x202350u, {words});
    }
    if ((flags & 1u) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2022E0u, {object});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a050

// ===== 0x29A168 CallManipulator_29A168 (was 0029a168_CallManipulator_29A168.cpp) =====
// 0x29A168 CallManipulator(stream, manipulator) (C++ library, stream << / >> a stream manipulator such as endl):
// calls manipulator(stream) and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a168 {
PS2X_DECOMP(0x29A168, CallManipulator_29A168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, arg(ctx, 1));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a168

// ===== 0x29A188 IstreamApplyManipulator (was 0029a188_IstreamApplyManipulator.cpp) =====
// 0x29A188 IstreamApplyManipulator(s, manipulator) (C++ library, istream << / >> an ios manipulator): calls manipulator(the stream's ios at
// s+0) and returns s.
#include "ps2x_decomp.h"
namespace fn_0029a188 {
PS2X_DECOMP(0x29A188, IstreamApplyManipulator, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t s = reg64(ctx, 4);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(s)));
    call(rdram, ctx, runtime, arg(ctx, 1));
    setReg64(ctx, 2, s);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a188

// ===== 0x29A1B8 PassTo297ED0_29A1B8 (was 0029a1b8_PassTo297ED0_29A1B8.cpp) =====
// 0x29A1B8 PassTo297ED0_29A1B8(...): C++ library, an istream operator>> wrapper: calls 0x297ED0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a1b8 {
PS2X_DECOMP(0x29A1B8, PassTo297ED0_29A1B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297ED0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a1b8

// ===== 0x29A1D8 PassTo297ED0_29A1D8 (was 0029a1d8_PassTo297ED0_29A1D8.cpp) =====
// 0x29A1D8 PassTo297ED0_29A1D8(...): C++ library, an istream operator>> wrapper (signed / unsigned twin of 0x29A1B8): calls 0x297ED0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a1d8 {
PS2X_DECOMP(0x29A1D8, PassTo297ED0_29A1D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297ED0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a1d8

// ===== 0x29A1F8 PassTo297F90_29A1F8 (was 0029a1f8_PassTo297F90_29A1F8.cpp) =====
// 0x29A1F8 PassTo297F90_29A1F8(...): C++ library, an istream operator>> wrapper: calls 0x297F90 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a1f8 {
PS2X_DECOMP(0x29A1F8, PassTo297F90_29A1F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297F90u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a1f8

// ===== 0x29A218 PassTo297F90_29A218 (was 0029a218_PassTo297F90_29A218.cpp) =====
// 0x29A218 PassTo297F90_29A218(...): C++ library, an istream operator>> wrapper (twin of 0x29A1F8): calls 0x297F90 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a218 {
PS2X_DECOMP(0x29A218, PassTo297F90_29A218, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297F90u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a218

// ===== 0x29A238 IstreamRdbuf (was 0029a238_IstreamRdbuf.cpp) =====
// 0x29A238 IstreamRdbuf(stream) (C++ library): the stream's streambuf, read through the pointer to its virtual base
// ios (+0) and then ios::_strbuf (+0).
#include "ps2x_decomp.h"
namespace fn_0029a238 {
PS2X_DECOMP(0x29A238, IstreamRdbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, ios);
    return ret(ctx, g.ld32(ios));
}
} // namespace fn_0029a238

// ===== 0x29A248 OstreamPutIfGood29A248 (was 0029a248_OstreamPutIfGood29A248.cpp) =====
// 0x29A248 OstreamPutIfGood29A248(stream, c): when the ios state byte (+0x1A) is 0, 0x29B878(the streambuf, c as a signed char); if that
// gives -1 the state becomes 4 (fail); returns stream. (0x29A248 and 0x29A2F0 are the same code.)
#include "ps2x_decomp.h"
namespace fn_0029a248 {
PS2X_DECOMP(0x29A248, OstreamPutIfGood29A248, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t c = static_cast<int8_t>(reg(ctx, 5));
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 5, static_cast<uint32_t>(c));
    setReg(ctx, 4, ios);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    call(rdram, ctx, runtime, 0x29B878u, {g.ld32(ios)});
    const bool failed = reg64(ctx, 2) == ~0ull;
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (failed)
    {
        const uint32_t state = g.ld32(stream);
        setReg(ctx, 3, state);
        setReg(ctx, 4, 4);
        g.st8(state + 0x1Au, 4);
    }
    return ret(ctx, stream);
}
} // namespace fn_0029a248

// ===== 0x29A2A0 IstreamSyncIfGood (was 0029a2a0_IstreamSyncIfGood.cpp) =====
// 0x29A2A0 IstreamSyncIfGood(stream): when the ios state byte (+0x1A) is 0, 0x29B898(the streambuf); if that gives
// -1 the state becomes 4 (fail); returns stream.
#include "ps2x_decomp.h"
namespace fn_0029a2a0 {
PS2X_DECOMP(0x29A2A0, IstreamSyncIfGood, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint32_t ios = g.ld32(stream);
    setReg(ctx, 4, ios);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    call(rdram, ctx, runtime, 0x29B898u, {g.ld32(ios)});
    const bool failed = reg64(ctx, 2) == ~0ull;
    setReg(ctx, 3, 0xFFFFFFFFu);
    if (failed)
    {
        const uint32_t state = g.ld32(stream);
        setReg(ctx, 3, state);
        setReg(ctx, 4, 4);
        g.st8(state + 0x1Au, 4);
    }
    return ret(ctx, stream);
}
} // namespace fn_0029a2a0
