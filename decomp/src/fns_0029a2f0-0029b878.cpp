// Hand-written game functions 0x29A2F0 to 0x29B878 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x29A2F0 OstreamPutIfGood29A2F0
//   0x29A348 IstreamGcount
//   0x29A350 IstreamGet
//   0x29A3F0 DoNothing_29A3F0
//   0x29A3F8 IstreamPrefix
//   0x29A458 IstreamIpfx
//   0x29A4D8 IstreamIpfxNeed
//   0x29A590 PassTo297CA8_29A590
//   0x29A5B0 PassTo297CA8_29A5B0
//   0x29A5D0 PassTo297CA8_29A5D0
//   0x29A5F0 CharArgTo29ACF0_29A5F0
//   0x29A610 CharArgTo29AE78_29A610
//   0x29A630 PassTo297A28_29A630
//   0x29A650 CharArgTo29ACF0_29A650
//   0x29A670 PassTo297A28_29A670
//   0x29A690 CharArgTo29AE78_29A690
//   0x29A6B0 IstreamBaseConstruct
//   0x29A758 InitStaticObject735E90
//   0x29A7B0 IstreamDestroy
//   0x29A850 OstreamRdbuf
//   0x29A860 OstreamApplyManipulator
//   0x29A890 CallManipulator_29A890
//   0x29A8B0 PassTo299130
//   0x29A8D0 CallWithLength299130
//   0x29A900 CallOstreamPrintInt_29A900
//   0x29A920 UshortArgTo298EB8
//   0x29A940 OstreamPrintShort
//   0x29A960 PassTo299248_29A960
//   0x29A980 PassTo299248_29A980
//   0x29A9A0 CharArgTo2989C8_29A9A0
//   0x29A9C0 CharArgTo2989C8_29A9C0
//   0x29A9E0 PassTo2998A8_29A9E0
//   0x29AA00 PassTo2998A8_29AA00
//   0x29AA20 PassTo2998A8_29AA20
//   0x29AA40 StreamPutc29AA40
//   0x29AA78 StreamPutc29AA78
//   0x29AAB0 StreamPutc29AAB0
//   0x29AAE8 FlushIfFlags6000
//   0x29AB18 OstreamOpfx
//   0x29AB58 OstreamBaseConstruct
//   0x29ABF8 InitStaticObject735E70
//   0x29AC50 OstreamDestroy
//   0x29ACF0 IstreamGetline29ACF0
//   0x29AE78 IstreamGetLine
//   0x29AF88 StreambufReadUntil
//   0x29B0C8 IstreamGetToken29B0C8
//   0x29B1E0 IstreamScan
//   0x29B298 IstreamVScan
//   0x29B348 ScanAndSetState
//   0x29B390 IoVaCall29D6D0
//   0x29B3C8 SyncWithStdio
//   0x29B448 PassTo29C5C0
//   0x29B468 PassTo29C620
//   0x29B488 CallIoSwitchToGetMode
//   0x29B4A8 CallFilebufReleaseBuffer
//   0x29B4C8 StreambufVcall10
//   0x29B4F0 ReturnEof_29B4F0
//   0x29B4F8 CallStreambufUflow
//   0x29B518 ReturnEof_29B518
//   0x29B520 StreambufXsputnUnsigned29B520
//   0x29B550 StreambufXsgetnUnsigned29B550
//   0x29B580 StreambufIgnore29B580
//   0x29B608 Return0_29B608
//   0x29B610 PassTo29D580
//   0x29B630 StreambufSetbufVirtual
//   0x29B710 StreambufVcall40
//   0x29B740 CallFilebufSetbuf_29B740
//   0x29B760 CallIoSetb
//   0x29B780 CallFilebufDoallocate
//   0x29B7A0 PassTo29CC08
//   0x29B7C0 InitFileWithOps
//   0x29B7F8 StreambufDestructor
//   0x29B850 ReturnEof_29B850
//   0x29B858 CallIoSeekoff_29B858
//   0x29B878 StreambufSputbackc

// ===== 0x29A2F0 OstreamPutIfGood29A2F0 (was 0029a2f0_OstreamPutIfGood29A2F0.cpp) =====
// 0x29A2F0 OstreamPutIfGood29A2F0(stream, c): when the ios state byte (+0x1A) is 0, 0x29B878(the streambuf, c as a signed char); if that
// gives -1 the state becomes 4 (fail); returns stream. (0x29A248 and 0x29A2F0 are the same code.)
#include "ps2x_decomp.h"
namespace fn_0029a2f0 {
PS2X_DECOMP(0x29A2F0, OstreamPutIfGood29A2F0, ps2x_decomp::Calls)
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
} // namespace fn_0029a2f0

// ===== 0x29A348 IstreamGcount (was 0029a348_IstreamGcount.cpp) =====
// 0x29A348 IstreamGcount(stream) (C++ library): istream::gcount(), the count of characters the last read took (+4).
#include "ps2x_decomp.h"
namespace fn_0029a348 {
PS2X_DECOMP(0x29A348, IstreamGcount, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 4u));
}
} // namespace fn_0029a348

// ===== 0x29A350 IstreamGet (was 0029a350_IstreamGet.cpp) =====
// 0x29A350 IstreamGet(stream) (C++ library): istream::get(): a stream in a bad state gets failbit (2) and gives -1;
// else, once the tied ostream (ios +4) is flushed (0x299680) when the get area is empty, takes one character
// (0x29EEF8) and returns it, setting eofbit (1) when it is -1.
#include "ps2x_decomp.h"
namespace fn_0029a350 {
PS2X_DECOMP(0x29A350, IstreamGet, ps2x_decomp::Calls)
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
        return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie != 0)
    {
        const uint32_t buffer = g.ld32(ios);
        if (g.ld32(buffer + 8u) == g.ld32(buffer + 4u)) // nothing left to read: flush the tied stream first
            call(rdram, ctx, runtime, 0x299680u, {tie});
    }
    const int32_t c = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EEF8u, {g.ld32(g.ld32(stream))}));
    if (c == -1)
    {
        ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 1u));
    }
    return ret(ctx, static_cast<uint32_t>(c));
}
} // namespace fn_0029a350

// ===== 0x29A3F0 DoNothing_29A3F0 (was 0029a3f0_DoNothing_29A3F0.cpp) =====
// 0x29A3F0 DoNothing(): an empty function (a C++ library virtual that does nothing).
#include "ps2x_decomp.h"
namespace fn_0029a3f0 {
PS2X_DECOMP(0x29A3F0, DoNothing_29A3F0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    return retVoid(ctx);
}
} // namespace fn_0029a3f0

// ===== 0x29A3F8 IstreamPrefix (was 0029a3f8_IstreamPrefix.cpp) =====
// 0x29A3F8 IstreamPrefix(stream) (libio istream::ipfx(1)): when the ios state byte (+0x1A) is not 0, adds bit 2 to it
// and returns 0; else, when there is a tied stream (+4) and the streambuf has nothing to read (+4 == +8), flushes it
// (0x299680); returns 1.
#include "ps2x_decomp.h"
namespace fn_0029a3f8 {
PS2X_DECOMP(0x29A3F8, IstreamPrefix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t ios = g.ld32(arg(ctx, 0));
    const uint32_t state = g.ld8(ios + 0x1Au);
    setReg(ctx, 4, ios);
    setReg(ctx, 3, state | 2u);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, 0);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie == 0)
        return ret(ctx, 1);
    const uint32_t sb = g.ld32(ios);
    const uint32_t get = g.ld32(sb + 4u), end = g.ld32(sb + 8u);
    setReg(ctx, 4, get);
    setReg(ctx, 3, end);
    if (end != get)
        return ret(ctx, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x299680u, {tie});
    return ret(ctx, 1);
}
} // namespace fn_0029a3f8

// ===== 0x29A458 IstreamIpfx (was 0029a458_IstreamIpfx.cpp) =====
// 0x29A458 IstreamIpfx(stream) (C++ library): istream's input prefix. A stream in a bad state gets failbit (2) and
// returns 0; else the tied ostream (ios +4) is flushed (0x299680), and with skipws (flags bit 0) white space is skipped
// (0x2997B0, whose result is returned); else returns 1.
#include "ps2x_decomp.h"
namespace fn_0029a458 {
PS2X_DECOMP(0x29A458, IstreamIpfx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    uint32_t ios = g.ld32(stream);
    setReg(ctx, 5, ios);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, 0);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
    {
        call(rdram, ctx, runtime, 0x299680u, {tie});
        ios = g.ld32(stream);
        setReg(ctx, 5, ios);
    }
    if ((g.ld64(ios + 0x10u) & 1u) == 0)
        return ret(ctx, 1);
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x2997B0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a458

// ===== 0x29A4D8 IstreamIpfxNeed (was 0029a4d8_IstreamIpfxNeed.cpp) =====
// 0x29A4D8 IstreamIpfxNeed(stream, need) (C++ library): istream::ipfx(int need): a stream in a bad state gets failbit
// (2) and returns 0; else the tied ostream (ios +4) is flushed (0x299680) when need is 0 or fewer than need characters
// are waiting; with need 0 and skipws (flags bit 0) white space is skipped (0x2997B0, whose result is returned); else
// returns 1.
#include "ps2x_decomp.h"
namespace fn_0029a4d8 {
PS2X_DECOMP(0x29A4D8, IstreamIpfxNeed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t need = static_cast<int32_t>(arg(ctx, 1));
    const uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        return ret(ctx, 0);
    }
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 5, tie);
    if (tie != 0)
    {
        bool flush = true;
        if (need != 0)
        {
            const uint32_t buffer = g.ld32(ios);
            setReg(ctx, 4, g.ld32(buffer + 4u));
            flush = static_cast<int32_t>(g.ld32(buffer + 8u) - g.ld32(buffer + 4u)) < need;
        }
        if (flush)
            call(rdram, ctx, runtime, 0x299680u, {tie});
    }
    if (need != 0 || (g.ld64(g.ld32(stream) + 0x10u) & 1u) == 0)
        return ret(ctx, 1);
    setReg(ctx, 4, stream);
    call(rdram, ctx, runtime, 0x2997B0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a4d8

// ===== 0x29A590 PassTo297CA8_29A590 (was 0029a590_PassTo297CA8_29A590.cpp) =====
// 0x29A590 PassTo297CA8_29A590(...): C++ library, an istream wrapper: calls 0x297CA8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a590 {
PS2X_DECOMP(0x29A590, PassTo297CA8_29A590, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297CA8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a590

// ===== 0x29A5B0 PassTo297CA8_29A5B0 (was 0029a5b0_PassTo297CA8_29A5B0.cpp) =====
// 0x29A5B0 PassTo297CA8_29A5B0(...): C++ library, an istream wrapper (twin): calls 0x297CA8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a5b0 {
PS2X_DECOMP(0x29A5B0, PassTo297CA8_29A5B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297CA8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a5b0

// ===== 0x29A5D0 PassTo297CA8_29A5D0 (was 0029a5d0_PassTo297CA8_29A5D0.cpp) =====
// 0x29A5D0 PassTo297CA8_29A5D0(...): C++ library, an istream wrapper (twin): calls 0x297CA8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a5d0 {
PS2X_DECOMP(0x29A5D0, PassTo297CA8_29A5D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297CA8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a5d0

// ===== 0x29A5F0 CharArgTo29ACF0_29A5F0 (was 0029a5f0_CharArgTo29ACF0_29A5F0.cpp) =====
// 0x29A5F0 CharArgTo29ACF0_29A5F0(...): C++ library, an istream get / getline wrapper taking a char delimiter: sign-extends the low 8 bits of argument register 7, then calls 0x29ACF0 with the arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a5f0 {
PS2X_DECOMP(0x29A5F0, CharArgTo29ACF0_29A5F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 7, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 7)))));
    call(rdram, ctx, runtime, 0x29ACF0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a5f0

// ===== 0x29A610 CharArgTo29AE78_29A610 (was 0029a610_CharArgTo29AE78_29A610.cpp) =====
// 0x29A610 CharArgTo29AE78_29A610(...): C++ library, an istream get / getline wrapper taking a char delimiter: sign-extends the low 8 bits of argument register 7, then calls 0x29AE78 with the arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a610 {
PS2X_DECOMP(0x29A610, CharArgTo29AE78_29A610, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 7, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 7)))));
    call(rdram, ctx, runtime, 0x29AE78u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a610

// ===== 0x29A630 PassTo297A28_29A630 (was 0029a630_PassTo297A28_29A630.cpp) =====
// 0x29A630 PassTo297A28_29A630(...): C++ library, an istream wrapper: calls 0x297A28 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a630 {
PS2X_DECOMP(0x29A630, PassTo297A28_29A630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297A28u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a630

// ===== 0x29A650 CharArgTo29ACF0_29A650 (was 0029a650_CharArgTo29ACF0_29A650.cpp) =====
// 0x29A650 CharArgTo29ACF0_29A650(...): C++ library, an istream get / getline wrapper taking a char delimiter (twin): sign-extends the low 8 bits of argument register 7, then calls 0x29ACF0 with the arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a650 {
PS2X_DECOMP(0x29A650, CharArgTo29ACF0_29A650, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 7, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 7)))));
    call(rdram, ctx, runtime, 0x29ACF0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a650

// ===== 0x29A670 PassTo297A28_29A670 (was 0029a670_PassTo297A28_29A670.cpp) =====
// 0x29A670 PassTo297A28_29A670(...): C++ library, an istream wrapper (twin): calls 0x297A28 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a670 {
PS2X_DECOMP(0x29A670, PassTo297A28_29A670, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297A28u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a670

// ===== 0x29A690 CharArgTo29AE78_29A690 (was 0029a690_CharArgTo29AE78_29A690.cpp) =====
// 0x29A690 CharArgTo29AE78_29A690(...): C++ library, an istream get / getline wrapper taking a char delimiter (twin): sign-extends the low 8 bits of argument register 7, then calls 0x29AE78 with the arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a690 {
PS2X_DECOMP(0x29A690, CharArgTo29AE78_29A690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 7, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 7)))));
    call(rdram, ctx, runtime, 0x29AE78u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a690

// ===== 0x29A6B0 IstreamBaseConstruct (was 0029a6b0_IstreamBaseConstruct.cpp) =====
// 0x29A6B0 IstreamBaseConstruct(object, mostDerived) (C++ library): the istream constructor's base part: when mostDerived is set, first
// builds the virtual ios base at +8 (object +0 points to it): no streambuf, state badbit (4), flags 0x11
// (skipws|dec), fill ' ', precision 6, ios vtable 0x6ADA40; then points the ios at the istream vtable 0x6AD868. A base-class
// construction (mostDerived 0) instead gets a copy of that vtable's first 16 bytes on this function's own stack, the
// this-adjustment in it moved by where the ios really is (the game's code, kept: the copy dies on return). Clears the gcount (+4); returns the object.
#include "ps2x_decomp.h"
namespace fn_0029a6b0 {
PS2X_DECOMP(0x29A6B0, IstreamBaseConstruct, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: the vtable copy is at its +0
    constexpr uint32_t kVtable = 0x6AD868u;
    const uint32_t object = arg(ctx, 0), mostDerived = arg(ctx, 1);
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
    g.st32(object + 4u, 0);
    return ret(ctx, object);
}
} // namespace fn_0029a6b0

// ===== 0x29A758 InitStaticObject735E90 (was 0029a758_InitStaticObject735E90.cpp) =====
// 0x29A758 InitStaticObject735E90(): the first time (word at 0x735E90 still 0) runs the constructor 0x29C4F0() and registers 0x735E90
// with 0x1FABF0(0x735E90, 0x6AD8F8, 0x6AD908, 1); returns 0x735E90.
#include "ps2x_decomp.h"
namespace fn_0029a758 {
PS2X_DECOMP(0x29A758, InitStaticObject735E90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735E90u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29C4F0u);
        call(rdram, ctx, runtime, 0x1FABF0u, {kObject, 0x6AD8F8u, 0x6AD908u, 1});
    }
    return ret(ctx, kObject);
}
} // namespace fn_0029a758

// ===== 0x29A7B0 IstreamDestroy (was 0029a7b0_IstreamDestroy.cpp) =====
// 0x29A7B0 IstreamDestroy(object, flags) (C++ library): the istream destructor: points the ios (object +0) back at the istream vtable
// 0x6AD868 (with flags 0, a base-class destruction, at a this-adjusted copy of its first 16 bytes on this function's
// own stack, as the game does); with flags bit 1 also destroys the virtual ios base (vtable 0x6ADA40, its +0x20
// array freed by 0x202350 when set), and with bit 0 frees the object (0x2022E0). Returns the last call's result,
// else 0.
#include "ps2x_decomp.h"
namespace fn_0029a7b0 {
PS2X_DECOMP(0x29A7B0, IstreamDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the vtable copy is at its +0
    constexpr uint32_t kVtable = 0x6AD868u;
    const uint32_t object = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t ios = g.ld32(object);
    setReg(ctx, 6, ios);
    g.st32(ios + 0x28u, kVtable);
    if (flags == 0)
    {
        const uint32_t copy = stackFrame.at(0);
        const uint64_t first = g.ld64(kVtable), second = g.ld64(kVtable + 8u);
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kVtable + 8u) + (object - (ios - 8u)));
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, delta);
        g.st32(ios + 0x28u, copy);
    }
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
} // namespace fn_0029a7b0

// ===== 0x29A850 OstreamRdbuf (was 0029a850_OstreamRdbuf.cpp) =====
// 0x29A850 OstreamRdbuf(stream) (C++ library): the stream's streambuf, read through the pointer to its virtual base
// ios (+0) and then ios::_strbuf (+0).
#include "ps2x_decomp.h"
namespace fn_0029a850 {
PS2X_DECOMP(0x29A850, OstreamRdbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, ios);
    return ret(ctx, g.ld32(ios));
}
} // namespace fn_0029a850

// ===== 0x29A860 OstreamApplyManipulator (was 0029a860_OstreamApplyManipulator.cpp) =====
// 0x29A860 OstreamApplyManipulator(s, manipulator) (C++ library, ostream << / >> an ios manipulator): calls manipulator(the stream's ios at
// s+0) and returns s.
#include "ps2x_decomp.h"
namespace fn_0029a860 {
PS2X_DECOMP(0x29A860, OstreamApplyManipulator, ps2x_decomp::Calls)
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
} // namespace fn_0029a860

// ===== 0x29A890 CallManipulator_29A890 (was 0029a890_CallManipulator_29A890.cpp) =====
// 0x29A890 CallManipulator(stream, manipulator) (C++ library, stream << / >> a stream manipulator such as endl):
// calls manipulator(stream) and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a890 {
PS2X_DECOMP(0x29A890, CallManipulator_29A890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, arg(ctx, 1));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a890

// ===== 0x29A8B0 PassTo299130 (was 0029a8b0_PassTo299130.cpp) =====
// 0x29A8B0 PassTo299130(...): C++ library, an ostream operator<< wrapper: calls 0x299130 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a8b0 {
PS2X_DECOMP(0x29A8B0, PassTo299130, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x299130u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a8b0

// ===== 0x29A8D0 CallWithLength299130 (was 0029a8d0_CallWithLength299130.cpp) =====
// 0x29A8D0 CallWithLength299130(s): 0x299130(s, 0x1F8150(s)) (0x1F8150 = strlen).
#include "ps2x_decomp.h"
namespace fn_0029a8d0 {
PS2X_DECOMP(0x29A8D0, CallWithLength299130, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t s = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1F8150u);
    setReg64(ctx, 4, s);
    setReg64(ctx, 5, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x299130u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a8d0

// ===== 0x29A900 CallOstreamPrintInt_29A900 (was 0029a900_CallOstreamPrintInt_29A900.cpp) =====
// 0x29A900 CallOstreamPrintInt_29A900(...): C++ library, ostream operator<<(int) for another int type: calls 0x298E18 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a900 {
PS2X_DECOMP(0x29A900, CallOstreamPrintInt_29A900, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x298E18u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a900

// ===== 0x29A920 UshortArgTo298EB8 (was 0029a920_UshortArgTo298EB8.cpp) =====
// 0x29A920 UshortArgTo298EB8(...): C++ library, ostream operator<<(unsigned short): keeps the low 16 bits of argument register 5, then calls 0x298EB8 with the arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a920 {
PS2X_DECOMP(0x29A920, UshortArgTo298EB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, reg(ctx, 5) & 0xFFFFu);
    call(rdram, ctx, runtime, 0x298EB8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a920

// ===== 0x29A940 OstreamPrintShort (was 0029a940_OstreamPrintShort.cpp) =====
// 0x29A940 OstreamPrintShort(...): C++ library, ostream operator<<(short) through OstreamPrintInt: sign-extends the low 16 bits of argument register 5, then calls 0x298E18 with the arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a940 {
PS2X_DECOMP(0x29A940, OstreamPrintShort, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(reg(ctx, 5)))));
    call(rdram, ctx, runtime, 0x298E18u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a940

// ===== 0x29A960 PassTo299248_29A960 (was 0029a960_PassTo299248_29A960.cpp) =====
// 0x29A960 PassTo299248_29A960(...): C++ library, an ostream operator<< wrapper: calls 0x299248 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a960 {
PS2X_DECOMP(0x29A960, PassTo299248_29A960, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x299248u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a960

// ===== 0x29A980 PassTo299248_29A980 (was 0029a980_PassTo299248_29A980.cpp) =====
// 0x29A980 PassTo299248_29A980(...): C++ library, an ostream operator<< wrapper (twin): calls 0x299248 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a980 {
PS2X_DECOMP(0x29A980, PassTo299248_29A980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x299248u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a980

// ===== 0x29A9A0 CharArgTo2989C8_29A9A0 (was 0029a9a0_CharArgTo2989C8_29A9A0.cpp) =====
// 0x29A9A0 CharArgTo2989C8_29A9A0(...): C++ library, ostream operator<< of a char type: sign-extends the low 8 bits of argument register 5, then calls 0x2989C8 with the arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a9a0 {
PS2X_DECOMP(0x29A9A0, CharArgTo2989C8_29A9A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 5)))));
    call(rdram, ctx, runtime, 0x2989C8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a9a0

// ===== 0x29A9C0 CharArgTo2989C8_29A9C0 (was 0029a9c0_CharArgTo2989C8_29A9C0.cpp) =====
// 0x29A9C0 CharArgTo2989C8_29A9C0(...): C++ library, ostream operator<< of a char type (twin): sign-extends the low 8 bits of argument register 5, then calls 0x2989C8 with the arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a9c0 {
PS2X_DECOMP(0x29A9C0, CharArgTo2989C8_29A9C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 5)))));
    call(rdram, ctx, runtime, 0x2989C8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a9c0

// ===== 0x29A9E0 PassTo2998A8_29A9E0 (was 0029a9e0_PassTo2998A8_29A9E0.cpp) =====
// 0x29A9E0 PassTo2998A8_29A9E0(...): C++ library, an ostream operator<< wrapper: calls 0x2998A8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029a9e0 {
PS2X_DECOMP(0x29A9E0, PassTo2998A8_29A9E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2998A8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029a9e0

// ===== 0x29AA00 PassTo2998A8_29AA00 (was 0029aa00_PassTo2998A8_29AA00.cpp) =====
// 0x29AA00 PassTo2998A8_29AA00(...): C++ library, an ostream operator<< wrapper (twin): calls 0x2998A8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029aa00 {
PS2X_DECOMP(0x29AA00, PassTo2998A8_29AA00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2998A8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029aa00

// ===== 0x29AA20 PassTo2998A8_29AA20 (was 0029aa20_PassTo2998A8_29AA20.cpp) =====
// 0x29AA20 PassTo2998A8_29AA20(...): C++ library, an ostream operator<< wrapper (twin): calls 0x2998A8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029aa20 {
PS2X_DECOMP(0x29AA20, PassTo2998A8_29AA20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2998A8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029aa20

// ===== 0x29AA40 StreamPutc29AA40 (was 0029aa40_StreamPutc29AA40.cpp) =====
// 0x29AA40 StreamPutc29AA40(stream, c): 0x29EF40(c as a signed char, the stream's streambuf (the word at stream's +0));
// returns stream. (0x29AA40, 0x29AA78 and 0x29AAB0 are the same code.)
#include "ps2x_decomp.h"
namespace fn_0029aa40 {
PS2X_DECOMP(0x29AA40, StreamPutc29AA40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t c = static_cast<int8_t>(reg(ctx, 5));
    const uint32_t obj = g.ld32(stream);
    setReg(ctx, 2, obj);
    call(rdram, ctx, runtime, 0x29EF40u, {static_cast<uint32_t>(c), g.ld32(obj)});
    return ret(ctx, stream);
}
} // namespace fn_0029aa40

// ===== 0x29AA78 StreamPutc29AA78 (was 0029aa78_StreamPutc29AA78.cpp) =====
// 0x29AA78 StreamPutc29AA78(stream, c): 0x29EF40(c as a signed char, the stream's streambuf (the word at stream's +0));
// returns stream. (0x29AA40, 0x29AA78 and 0x29AAB0 are the same code.)
#include "ps2x_decomp.h"
namespace fn_0029aa78 {
PS2X_DECOMP(0x29AA78, StreamPutc29AA78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t c = static_cast<int8_t>(reg(ctx, 5));
    const uint32_t obj = g.ld32(stream);
    setReg(ctx, 2, obj);
    call(rdram, ctx, runtime, 0x29EF40u, {static_cast<uint32_t>(c), g.ld32(obj)});
    return ret(ctx, stream);
}
} // namespace fn_0029aa78

// ===== 0x29AAB0 StreamPutc29AAB0 (was 0029aab0_StreamPutc29AAB0.cpp) =====
// 0x29AAB0 StreamPutc29AAB0(stream, c): 0x29EF40(c as a signed char, the stream's streambuf (the word at stream's +0));
// returns stream. (0x29AA40, 0x29AA78 and 0x29AAB0 are the same code.)
#include "ps2x_decomp.h"
namespace fn_0029aab0 {
PS2X_DECOMP(0x29AAB0, StreamPutc29AAB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const int32_t c = static_cast<int8_t>(reg(ctx, 5));
    const uint32_t obj = g.ld32(stream);
    setReg(ctx, 2, obj);
    call(rdram, ctx, runtime, 0x29EF40u, {static_cast<uint32_t>(c), g.ld32(obj)});
    return ret(ctx, stream);
}
} // namespace fn_0029aab0

// ===== 0x29AAE8 FlushIfFlags6000 (was 0029aae8_FlushIfFlags6000.cpp) =====
// 0x29AAE8 FlushIfFlags6000(stream): when the stream's object (+0) has a bit of 0x6000 set in its flags at +0x10,
// returns 0x299960(stream); else 0.
#include "ps2x_decomp.h"
namespace fn_0029aae8 {
PS2X_DECOMP(0x29AAE8, FlushIfFlags6000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, obj);
    const uint32_t bits = static_cast<uint32_t>(g.ld64(obj + 0x10u)) & 0x6000u;
    setReg(ctx, 2, bits);
    if (bits == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x299960u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029aae8

// ===== 0x29AB18 OstreamOpfx (was 0029ab18_OstreamOpfx.cpp) =====
// 0x29AB18 OstreamOpfx(stream) (C++ library): ostream's output prefix: 0 when the stream's state (ios +0x1A) isn't
// good; else flushes the tied ostream (ios +4, 0x299680) if any and returns 1.
#include "ps2x_decomp.h"
namespace fn_0029ab18 {
PS2X_DECOMP(0x29AB18, OstreamOpfx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t ios = g.ld32(arg(ctx, 0));
    setReg(ctx, 4, ios);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, 0);
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 4, tie);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u);
    return ret(ctx, 1);
}
} // namespace fn_0029ab18

// ===== 0x29AB58 OstreamBaseConstruct (was 0029ab58_OstreamBaseConstruct.cpp) =====
// 0x29AB58 OstreamBaseConstruct(object, mostDerived) (C++ library): the ostream constructor's base part: when mostDerived is set, first
// builds the virtual ios base at +8 (object +0 points to it): no streambuf, state badbit (4), flags 0x11
// (skipws|dec), fill ' ', precision 6, ios vtable 0x6ADA40; then points the ios at the ostream vtable 0x6AD878. A base-class
// construction (mostDerived 0) instead gets a copy of that vtable's first 16 bytes on this function's own stack, the
// this-adjustment in it moved by where the ios really is (the game's code, kept: the copy dies on return). Returns the object.
#include "ps2x_decomp.h"
namespace fn_0029ab58 {
PS2X_DECOMP(0x29AB58, OstreamBaseConstruct, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: the vtable copy is at its +0
    constexpr uint32_t kVtable = 0x6AD878u;
    const uint32_t object = arg(ctx, 0), mostDerived = arg(ctx, 1);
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
    return ret(ctx, object);
}
} // namespace fn_0029ab58

// ===== 0x29ABF8 InitStaticObject735E70 (was 0029abf8_InitStaticObject735E70.cpp) =====
// 0x29ABF8 InitStaticObject735E70(): the first time (word at 0x735E70 still 0) runs the constructor 0x29C4F0() and registers 0x735E70
// with 0x1FABF0(0x735E70, 0x6AD910, 0x6AD908, 1); returns 0x735E70.
#include "ps2x_decomp.h"
namespace fn_0029abf8 {
PS2X_DECOMP(0x29ABF8, InitStaticObject735E70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735E70u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29C4F0u);
        call(rdram, ctx, runtime, 0x1FABF0u, {kObject, 0x6AD910u, 0x6AD908u, 1});
    }
    return ret(ctx, kObject);
}
} // namespace fn_0029abf8

// ===== 0x29AC50 OstreamDestroy (was 0029ac50_OstreamDestroy.cpp) =====
// 0x29AC50 OstreamDestroy(object, flags) (C++ library): the ostream destructor: points the ios (object +0) back at the ostream vtable
// 0x6AD878 (with flags 0, a base-class destruction, at a this-adjusted copy of its first 16 bytes on this function's
// own stack, as the game does); with flags bit 1 also destroys the virtual ios base (vtable 0x6ADA40, its +0x20
// array freed by 0x202350 when set), and with bit 0 frees the object (0x2022E0). Returns the last call's result,
// else 0.
#include "ps2x_decomp.h"
namespace fn_0029ac50 {
PS2X_DECOMP(0x29AC50, OstreamDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the vtable copy is at its +0
    constexpr uint32_t kVtable = 0x6AD878u;
    const uint32_t object = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t ios = g.ld32(object);
    setReg(ctx, 6, ios);
    g.st32(ios + 0x28u, kVtable);
    if (flags == 0)
    {
        const uint32_t copy = stackFrame.at(0);
        const uint64_t first = g.ld64(kVtable), second = g.ld64(kVtable + 8u);
        const uint16_t delta = static_cast<uint16_t>(g.ld16(kVtable + 8u) + (object - (ios - 8u)));
        g.st64(copy, first);
        g.st64(copy + 8u, second);
        g.st16(copy + 8u, delta);
        g.st32(ios + 0x28u, copy);
    }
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
} // namespace fn_0029ac50

// ===== 0x29ACF0 IstreamGetline29ACF0 (was 0029acf0_IstreamGetline29ACF0.cpp) =====
// 0x29ACF0 IstreamGetline29ACF0(is, buf, n, delim) (C++ library, istream::getline): gcount (+4) = 0; n <= 0 or a
// stream in a bad state sets failbit. Else (the tied stream flushed by 0x299680 when the get area is empty) up to n-1
// characters are read by 0x29E670(sb, buf, n-1, delim, -1, &last), gcount = what it returns. When it stopped on a
// character, the next one is taken (0x29EEF8); not the delimiter, it is put back (0x29B898) with failbit. At the end
// eofbit is set (and failbit when nothing was read). buf is ended with a 0 and the delimiter counted in gcount.
// Returns is.
#include "ps2x_decomp.h"
namespace fn_0029acf0 {
PS2X_DECOMP(0x29ACF0, IstreamGetline29ACF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    // the game's own frame holds what its prologue saved (the callee is handed a pointer into it)
    for (int i = 0; i < 5; ++i) // s0 at +0x10 up to s4 at +0x50 (sd)
        st<uint64_t>(rdram, frame.at(0x10u + 0x10u * i), reg64(ctx, 16 + i));
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    const uint64_t is64 = reg64(ctx, 4);
    const uint32_t is = static_cast<uint32_t>(is64), buf = arg(ctx, 1), last = frame.at(0);
    const int32_t n = static_cast<int32_t>(arg(ctx, 2));
    const uint32_t delim = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(arg(ctx, 3))));
    const uint32_t delimByte = delim & 0xFFu;
    const auto setState = [&](uint32_t bits) {
        const uint32_t ios = g.ld32(is);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | bits));
    };
    g.st32(is + 4u, 0);
    if (n <= 0)
    {
        setState(2);
        setReg64(ctx, 2, is64);
        return retVoid(ctx);
    }
    const uint32_t ios = g.ld32(is);
    uint32_t lastChar;
    if (g.ld8(ios + 0x1Au) != 0)
    {
        setState(2);
        setReg(ctx, 6, static_cast<uint32_t>(n - 1));
        g.st32(last, 0xFFFFFFFFu);
        lastChar = 0xFFFFFFFFu;
    }
    else
    {
        const uint32_t tie = g.ld32(ios + 4u);
        setReg(ctx, 5, tie);
        if (tie != 0)
        {
            const uint32_t area = g.ld32(ios);
            if (g.ld32(area + 8u) == g.ld32(area + 4u))
                call(rdram, ctx, runtime, 0x299680u, {tie, tie});
        }
        const uint32_t sb = g.ld32(g.ld32(is));
        g.st32(is + 4u, call(rdram, ctx, runtime, 0x29E670u,
                             {sb, buf, static_cast<uint32_t>(n - 1), delim, 0xFFFFFFFFu, last}));
        bool atEnd = g.ld32(last) == 0xFFFFFFFFu;
        if (!atEnd)
        {
            const uint32_t c = call(rdram, ctx, runtime, 0x29EEF8u, {sb});
            g.st32(last, c);
            if (c == 0xFFFFFFFFu)
                atEnd = true;
            else if (c != delimByte)
            {
                setState(2);
                call(rdram, ctx, runtime, 0x29B898u, {sb});
            }
        }
        if (atEnd)
        {
            const uint32_t gcount = g.ld32(is + 4u);
            setReg(ctx, 4, 3);
            setReg(ctx, 5, gcount);
            setReg(ctx, 6, g.ld32(is));
            setState(gcount == 0 ? 3u : 1u);
        }
        lastChar = g.ld32(last);
    }
    g.st8(buf + g.ld32(is + 4u), 0);
    if (lastChar == delimByte)
        g.st32(is + 4u, g.ld32(is + 4u) + 1u);
    setReg(ctx, 3, lastChar);
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029acf0

// ===== 0x29AE78 IstreamGetLine (was 0029ae78_IstreamGetLine.cpp) =====
// 0x29AE78 IstreamGetLine(stream, buffer, size, delimiter) (C++ library): istream::get(char*, int, char): the gcount
// (+4) starts at 0; a size under 1 or a stream in a bad state gets failbit (2); else, once the tied ostream (ios +4)
// is flushed (0x299680) when the get area is empty, reads up to size - 1 characters before the delimiter (0x29E670,
// _IO_getline_info, with the end-of-file report on the stack) into the buffer, the count in the gcount; nothing read
// at the end of the file gives eof|fail (3). The buffer is always 0-terminated after the count (not for size < 1).
// Returns the stream.
#include "ps2x_decomp.h"
namespace fn_0029ae78 {
PS2X_DECOMP(0x29AE78, IstreamGetLine, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the end-of-file report is at its +0
    const uint32_t stream = arg(ctx, 0), buffer = arg(ctx, 1);
    const int32_t size = static_cast<int32_t>(arg(ctx, 2));
    const int32_t delimiter = static_cast<int8_t>(arg(ctx, 3));
    setReg(ctx, 7, arg(ctx, 3) << 24); // the game's a3 while it works out the delimiter
    g.st32(stream + 4u, 0);
    if (size <= 0)
    {
        const uint32_t ios = g.ld32(stream);
        g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 2u));
        return ret(ctx, stream);
    }
    uint32_t ios = g.ld32(stream);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
    else
    {
        const uint32_t tie = g.ld32(ios + 4u);
        setReg(ctx, 5, tie);
        if (tie != 0)
        {
            const uint32_t sb = g.ld32(ios);
            if (g.ld32(sb + 8u) == g.ld32(sb + 4u)) // nothing left to read: flush the tied stream first
                call(rdram, ctx, runtime, 0x299680u, {tie});
        }
        const uint32_t eof = stackFrame.at(0);
        const uint32_t got = call(rdram, ctx, runtime, 0x29E670u,
                                  {g.ld32(g.ld32(stream)), buffer, static_cast<uint32_t>(size - 1),
                                   static_cast<uint32_t>(delimiter), 0xFFFFFFFFu, eof});
        g.st32(stream + 4u, got);
        if (got == 0 && g.ld32(eof) == 0xFFFFFFFFu)
        {
            ios = g.ld32(stream);
            g.st8(ios + 0x1Au, static_cast<uint8_t>(g.ld8(ios + 0x1Au) | 3u));
        }
    }
    setReg(ctx, 6, static_cast<uint32_t>(size - 1));
    g.st8(buffer + g.ld32(stream + 4u), 0);
    return ret(ctx, stream);
}
} // namespace fn_0029ae78

// ===== 0x29AF88 StreambufReadUntil (was 0029af88_StreambufReadUntil.cpp) =====
// 0x29AF88 StreambufReadUntil(streambuf, count, delimiter) (libio): reads up to the delimiter into a new buffer and
// returns it. Each call reads a chunk of up to 0x200 bytes into a stack buffer (0x29E670(sb, buffer, 0x200, delim,
// -1, &stop)); when 0x29E670 stopped on something (stop != -1) the next character is taken (0x29EEF8, sbumpc) into
// stop. The 64-bit *count grows by the chunk.
// If stop is -1 or the delimiter, the buffer is allocated (0x202220, *count + 1 bytes), ended with 0 at *count and
// the chunk copied to its end (0x1D7F70). Otherwise *count also counts stop, the rest is read by a recursive call,
// and the chunk plus stop's byte go in front of what it gave. Returns the buffer, or 0 when the allocation fails.
#include "ps2x_decomp.h"
namespace fn_0029af88 {
PS2X_DECOMP(0x29AF88, StreambufReadUntil, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x280); // the game's stack frame: the chunk buffer at +0, stop at +0x200
    const uint32_t sb = arg(ctx, 0), count = arg(ctx, 1);
    const int32_t delimiter = static_cast<int8_t>(arg(ctx, 2));
    const uint32_t buffer = stackFrame.at(0), stopAt = stackFrame.at(0x200);
    // the game's prologue saves (sd into its frame, after the chunk buffer) and epilogue loads: a callee writing
    // past the buffer changes what the game restores
    const int savedRegs[7] = {16, 17, 18, 19, 20, 21, 31};
    for (int i = 0; i < 7; ++i)
        g.st64(stackFrame.at(0x210u + i * 0x10u), reg64(ctx, savedRegs[i]));
    auto finish = [&](uint32_t value) {
        for (int i = 0; i < 7; ++i)
            setReg64(ctx, savedRegs[i], g.ld64(stackFrame.at(0x210u + i * 0x10u)));
        return ret(ctx, value);
    };
    setReg(ctx, 19, static_cast<uint32_t>(delimiter)); // the callees save these
    setReg(ctx, 17, sb);
    setReg(ctx, 16, count);
    const uint32_t length = call(rdram, ctx, runtime, 0x29E670u,
                                 {sb, buffer, 0x200u, static_cast<uint32_t>(delimiter), 0xFFFFFFFFu, stopAt});
    const uint64_t lengthBits = reg64(ctx, 2);
    setReg(ctx, 21, 0xFFFFFFFFu);
    setReg64(ctx, 18, lengthBits);
    int32_t stop;
    if (static_cast<int32_t>(g.ld32(stopAt)) != -1)
    {
        stop = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29EEF8u, {sb}));
        g.st32(stopAt, static_cast<uint32_t>(stop));
    }
    else
        stop = -1;
    const uint64_t before = g.ld64(count);
    setReg64(ctx, 20, before);
    const uint64_t total = before + length;
    g.st64(count, total);
    if (stop != -1 && stop != delimiter)
    {
        g.st64(count, total + 1u);
        const uint32_t rest = call(rdram, ctx, runtime, 0x29AF88u, {sb, count, static_cast<uint32_t>(delimiter)});
        if (rest == 0)
            return finish(0);
        const uint32_t at = static_cast<uint32_t>(before); // the chunk's place in the whole line
        call(rdram, ctx, runtime, 0x1D7F70u, {rest + at, buffer, length});
        g.st8(rest + at + length, g.ld8(stopAt));
        return finish(rest);
    }
    const uint32_t line = call(rdram, ctx, runtime, 0x202220u, {static_cast<uint32_t>(g.ld64(count) + 1u)});
    if (line == 0)
        return finish(0);
    g.st8(line + g.ld32(count), 0);
    call(rdram, ctx, runtime, 0x1D7F70u, {line + g.ld32(count) - length, buffer, length});
    return finish(line);
}
} // namespace fn_0029af88

// ===== 0x29B0C8 IstreamGetToken29B0C8 (was 0029b0c8_IstreamGetToken29B0C8.cpp) =====
// 0x29B0C8 IstreamGetToken29B0C8(is, out, delim) (C++ library istream reader): gcount (+4) cleared through the
// result. A stream in a bad state gets failbit, *out = 0 and gcount 0. Else the tied stream (+4 of the ios) is
// flushed (0x299680) when the get area is empty, then 0x29AF88(sb, &count, delim) reads; *out = its result and
// gcount = the count it left (0 when it returned NULL). When the streambuf is at its end (flag 0x10) eofbit is set,
// and failbit too when nothing was read. Returns is.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0029b0c8 {
PS2X_DECOMP(0x29B0C8, IstreamGetToken29B0C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (the callee is handed a pointer into it)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint64_t is64 = reg64(ctx, 4);
    const uint32_t is = static_cast<uint32_t>(is64), out = arg(ctx, 1);
    const uint32_t delim = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(arg(ctx, 2))));
    const uint32_t ios = g.ld32(is);
    const uint32_t state = g.ld8(ios + 0x1Au);
    if (state != 0)
    {
        g.st8(ios + 0x1Au, static_cast<uint8_t>(state | 2u));
        setReg(ctx, 4, 0);
        setReg(ctx, 6, delim);
        g.st32(out, 0);
        g.st32(is + 4u, 0);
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
    const uint32_t count = frame.at(0);
    st<uint64_t>(rdram, count, 0);
    const uint32_t sb = g.ld32(g.ld32(is));
    const uint32_t got = call(rdram, ctx, runtime, 0x29AF88u, {sb, count, delim});
    g.st32(out, got);
    g.st32(is + 4u, got != 0 ? g.ld32(count) : 0u);
    if ((g.ld32(sb) & 0x10u) != 0)
    {
        const uint32_t at = g.ld32(is);
        g.st8(at + 0x1Au, static_cast<uint8_t>(g.ld8(at + 0x1Au) | 1u));
        setReg(ctx, 4, g.ld32(is + 4u));
        if (g.ld32(is + 4u) == 0)
        {
            const uint32_t at2 = g.ld32(is);
            g.st8(at2 + 0x1Au, static_cast<uint8_t>(g.ld8(at2 + 0x1Au) | 2u));
        }
    }
    setReg64(ctx, 2, is64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b0c8

// ===== 0x29B1E0 IstreamScan (was 0029b1e0_IstreamScan.cpp) =====
// 0x29B1E0 IstreamScan(stream, format, ...) (C++ library): istream::scan(): a stream in a bad state gets failbit (2);
// else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0, 0x2997B0;
// 0 stops), and the values are read by 0x29B348(streambuf, format, arguments, ios) (vscan, the arguments saved on
// the stack as the varargs list). Returns the stream.
#include "ps2x_decomp.h"
namespace fn_0029b1e0 {
PS2X_DECOMP(0x29B1E0, IstreamScan, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: the varargs (a2..t3) are saved at its +0x70
    const uint32_t stream = arg(ctx, 0), format = arg(ctx, 1);
    const uint32_t args = stackFrame.at(0x70);
    for (int i = 0; i < 6; ++i)
        g.st64(args + 8u * i, reg64(ctx, 6 + i));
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
    ios = g.ld32(stream);
    call(rdram, ctx, runtime, 0x29B348u, {g.ld32(ios), format, args, ios});
    return ret(ctx, stream);
}
} // namespace fn_0029b1e0

// ===== 0x29B298 IstreamVScan (was 0029b298_IstreamVScan.cpp) =====
// 0x29B298 IstreamVScan(stream, format, arguments) (C++ library): istream::vscan(): a stream in a bad state gets failbit (2);
// else the tied ostream (ios +4) is flushed (0x299680), white space is skipped with skipws (flags bit 0, 0x2997B0;
// 0 stops), and the values are read by 0x29B348(streambuf, format, arguments, ios) (the caller's varargs list).
#include "ps2x_decomp.h"
namespace fn_0029b298 {
PS2X_DECOMP(0x29B298, IstreamVScan, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), format = arg(ctx, 1), args = arg(ctx, 2);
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
    ios = g.ld32(stream);
    call(rdram, ctx, runtime, 0x29B348u, {g.ld32(ios), format, args, ios});
    return ret(ctx, stream);
}
} // namespace fn_0029b298

// ===== 0x29B348 ScanAndSetState (was 0029b348_ScanAndSetState.cpp) =====
// 0x29B348 ScanAndSetState(a, b, c, ios) (C++ library): state = 0 (a stack word); result = 0x29D6D0(a, b, c,
// &state); when ios is set, ORs state into its state byte (+0x1A). Returns result.
#include "ps2x_decomp.h"
namespace fn_0029b348 {
PS2X_DECOMP(0x29B348, ScanAndSetState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t ios = reg64(ctx, 7);
    const uint32_t state = stackFrame.at(0);
    g.st32(state, 0);
    setReg(ctx, 7, state);
    call(rdram, ctx, runtime, 0x29D6D0u);
    const uint64_t result = reg64(ctx, 2);
    setReg64(ctx, 4, result);
    if (ios != 0)
    {
        const uint32_t i = static_cast<uint32_t>(ios);
        const uint32_t merged = g.ld8(i + 0x1Au) | g.ld32(state);
        setReg(ctx, 3, g.ld32(state));
        g.st8(i + 0x1Au, static_cast<uint8_t>(merged));
    }
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b348

// ===== 0x29B390 IoVaCall29D6D0 (was 0029b390_IoVaCall29D6D0.cpp) =====
// 0x29B390 IoVaCall29D6D0(a, b, ...): stores the variable arguments (a2..t3) on the stack and returns
// 0x29D6D0(a, b, the va_list, 0) (a vprintf / vscanf style wrapper).
#include "ps2x_decomp.h"
namespace fn_0029b390 {
PS2X_DECOMP(0x29B390, IoVaCall29D6D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x80); // the game's stack frame: callees see the same stack addresses
    for (int r = 6; r <= 11; r++)
        g.st64(stackFrame.at(0x50u + (r - 6) * 8u), reg64(ctx, r));
    setReg(ctx, 6, stackFrame.at(0x50u));
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x29D6D0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b390

// ===== 0x29B3C8 SyncWithStdio (was 0029b3c8_SyncWithStdio.cpp) =====
// 0x29B3C8 SyncWithStdio(on) (C++ library): ios::sync_with_stdio: sets the flag 0x681830 and points the four standard
// stream slots (0x6818C8, 0x681840, 0x681908, 0x681880) at either the stdio-synced buffers (on) or the plain ones;
// returns the old flag. Nothing changes when the flag already has that value.
#include "ps2x_decomp.h"
namespace fn_0029b3c8 {
PS2X_DECOMP(0x29B3C8, SyncWithStdio, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kFlag = 0x681830u;
    const uint32_t on = arg(ctx, 0);
    if (on == g.ld32(kFlag))
        return ret(ctx, on);
    uint32_t in, out, err;
    if (on != 0)
    {
        in = 0x682AF0u;
        out = 0x682B50u;
        err = 0x682BB0u;
    }
    else
    {
        in = 0x6829E8u;
        out = 0x682A40u;
        err = 0x682A98u;
    }
    setReg(ctx, 3, in);
    setReg(ctx, 4, out);
    g.st32(0x6818C8u, in);
    g.st32(0x681840u, out);
    g.st32(0x681908u, err);
    g.st32(0x681880u, err);
    const uint32_t old = g.ld32(kFlag);
    g.st32(kFlag, on);
    return ret(ctx, old);
}
} // namespace fn_0029b3c8

// ===== 0x29B448 PassTo29C5C0 (was 0029b448_PassTo29C5C0.cpp) =====
// 0x29B448 PassTo29C5C0(...): C++ library, a streambuf wrapper: calls 0x29C5C0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b448 {
PS2X_DECOMP(0x29B448, PassTo29C5C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29C5C0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b448

// ===== 0x29B468 PassTo29C620 (was 0029b468_PassTo29C620.cpp) =====
// 0x29B468 PassTo29C620(...): C++ library, a streambuf wrapper: calls 0x29C620 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b468 {
PS2X_DECOMP(0x29B468, PassTo29C620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29C620u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b468

// ===== 0x29B488 CallIoSwitchToGetMode (was 0029b488_CallIoSwitchToGetMode.cpp) =====
// 0x29B488 CallIoSwitchToGetMode(...): C++ library, a wrapper of IoSwitchToGetMode: calls 0x29C708 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b488 {
PS2X_DECOMP(0x29B488, CallIoSwitchToGetMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29C708u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b488

// ===== 0x29B4A8 CallFilebufReleaseBuffer (was 0029b4a8_CallFilebufReleaseBuffer.cpp) =====
// 0x29B4A8 CallFilebufReleaseBuffer(...): C++ library, a wrapper of FilebufReleaseBuffer: calls 0x29C7B8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b4a8 {
PS2X_DECOMP(0x29B4A8, CallFilebufReleaseBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29C7B8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b4a8

// ===== 0x29B4C8 StreambufVcall10 (was 0029b4c8_StreambufVcall10.cpp) =====
// 0x29B4C8 StreambufVcall10(object, ...) (C++ library, an old-g++ virtual call): the virtual table (object+0x50) holds {this
// adjustment (halfword +0x10), function (+0x10+4)}; calls the function with object plus the adjustment and the other
// arguments as given (the adjustment is left in the register the game used for it), returning what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b4c8 {
PS2X_DECOMP(0x29B4C8, StreambufVcall10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t vtable = g.ld32(object + 0x50u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x10u));
    setReg(ctx, 3, vtable);
    setReg(ctx, 6, static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    setReg(ctx, 4, object + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x10u + 4u));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b4c8

// ===== 0x29B4F0 ReturnEof_29B4F0 (was 0029b4f0_ReturnEof_29B4F0.cpp) =====
// 0x29B4F0 ReturnEof(): returns -1 (EOF): a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"
namespace fn_0029b4f0 {
PS2X_DECOMP(0x29B4F0, ReturnEof_29B4F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, static_cast<uint32_t>(-1));
}
} // namespace fn_0029b4f0

// ===== 0x29B4F8 CallStreambufUflow (was 0029b4f8_CallStreambufUflow.cpp) =====
// 0x29B4F8 CallStreambufUflow(...): C++ library, a wrapper of StreambufUflow: calls 0x29CC78 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b4f8 {
PS2X_DECOMP(0x29B4F8, CallStreambufUflow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29CC78u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b4f8

// ===== 0x29B518 ReturnEof_29B518 (was 0029b518_ReturnEof_29B518.cpp) =====
// 0x29B518 ReturnEof(): returns -1 (EOF): a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"
namespace fn_0029b518 {
PS2X_DECOMP(0x29B518, ReturnEof_29B518, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, static_cast<uint32_t>(-1));
}
} // namespace fn_0029b518

// ===== 0x29B520 StreambufXsputnUnsigned29B520 (was 0029b520_StreambufXsputnUnsigned29B520.cpp) =====
// 0x29B520 StreambufXsputnUnsigned29B520(sb, data, n): 0x29CCC8(sb, data, (int) n), the count it returns zero-extended
// from 32 bits (streambuf::sputn returning an unsigned size).
#include "ps2x_decomp.h"
namespace fn_0029b520 {
PS2X_DECOMP(0x29B520, StreambufXsputnUnsigned29B520, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    setReg64(ctx, 6, sext(reg(ctx, 6)));
    call(rdram, ctx, runtime, 0x29CCC8u);
    setReg64(ctx, 2, reg64(ctx, 2) & 0xFFFFFFFFull);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b520

// ===== 0x29B550 StreambufXsgetnUnsigned29B550 (was 0029b550_StreambufXsgetnUnsigned29B550.cpp) =====
// 0x29B550 StreambufXsgetnUnsigned29B550(sb, data, n): 0x29CE28(sb, data, (int) n), the count it returns zero-extended
// from 32 bits (streambuf::sgetn returning an unsigned size).
#include "ps2x_decomp.h"
namespace fn_0029b550 {
PS2X_DECOMP(0x29B550, StreambufXsgetnUnsigned29B550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    setReg64(ctx, 6, sext(reg(ctx, 6)));
    call(rdram, ctx, runtime, 0x29CE28u);
    setReg64(ctx, 2, reg64(ctx, 2) & 0xFFFFFFFFull);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b550

// ===== 0x29B580 StreambufIgnore29B580 (was 0029b580_StreambufIgnore29B580.cpp) =====
// 0x29B580 StreambufIgnore29B580(sb, n) (C++ library, streambuf::ignore): skips up to n characters, first what is
// left in the get area (+4 next, +8 end), then refilling it (0x29C9D0 underflow) until n are skipped or the refill
// gives -1. Returns how many were skipped.
#include "ps2x_decomp.h"
namespace fn_0029b580 {
PS2X_DECOMP(0x29B580, StreambufIgnore29B580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    const uint32_t sb = arg(ctx, 0), n = arg(ctx, 1);
    uint32_t left = n;
    for (;;)
    {
        const uint32_t next = g.ld32(sb + 4u);
        int32_t avail = static_cast<int32_t>(g.ld32(sb + 8u) - next);
        setReg(ctx, 4, static_cast<uint32_t>(avail));
        if (avail > 0)
        {
            if (static_cast<int32_t>(left) < avail)
                avail = static_cast<int32_t>(left);
            setReg(ctx, 4, static_cast<uint32_t>(avail));
            left -= static_cast<uint32_t>(avail);
            g.st32(sb + 4u, next + static_cast<uint32_t>(avail));
        }
        if (left == 0)
            break;
        if (call(rdram, ctx, runtime, 0x29C9D0u, {sb}) == 0xFFFFFFFFu)
            break;
    }
    return ret(ctx, n - left);
}
} // namespace fn_0029b580

// ===== 0x29B608 Return0_29B608 (was 0029b608_Return0_29B608.cpp) =====
// 0x29B608 Return0(): returns 0: a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"
namespace fn_0029b608 {
PS2X_DECOMP(0x29B608, Return0_29B608, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
} // namespace fn_0029b608

// ===== 0x29B610 PassTo29D580 (was 0029b610_PassTo29D580.cpp) =====
// 0x29B610 PassTo29D580(...): C++ library, a streambuf wrapper: calls 0x29D580 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b610 {
PS2X_DECOMP(0x29B610, PassTo29D580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D580u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b610

// ===== 0x29B630 StreambufSetbufVirtual (was 0029b630_StreambufSetbufVirtual.cpp) =====
// 0x29B630 StreambufSetbufVirtual(buffer, area, length) (C++ library): another streambuf::setbuf(): 0 when the
// buffer's sync (vtable +0x50: slot +0x5C, called on the buffer moved by the slot's this-offset at +0x58) gives -1;
// else uses the given area (clearing the unbuffered flag 2), or with no area or length goes unbuffered on its
// one-byte short buffer (+0x4B..+0x4C), through 0x29B760(buffer, start, end, 0); empties the put area, frees a
// backup area (0x29C7B8) when reading one (flag 0x100), empties the get area and returns the buffer.
#include "ps2x_decomp.h"
namespace fn_0029b630 {
PS2X_DECOMP(0x29B630, StreambufSetbufVirtual, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t buffer = arg(ctx, 0), area = arg(ctx, 1), length = arg(ctx, 2);
    const uint32_t vtable = g.ld32(buffer + 0x50u);
    const int32_t thisOffset = static_cast<int16_t>(g.ld16(vtable + 0x58u));
    setReg(ctx, 4, buffer + static_cast<uint32_t>(thisOffset));
    if (static_cast<int32_t>(call(rdram, ctx, runtime, g.ld32(vtable + 0x5Cu))) == -1)
        return ret(ctx, 0);
    const uint32_t flags = g.ld32(buffer);
    if (area == 0 || length == 0)
    {
        g.st32(buffer, flags | 2u);
        call(rdram, ctx, runtime, 0x29B760u, {buffer, buffer + 0x4Bu, buffer + 0x4Cu, 0});
    }
    else
    {
        g.st32(buffer, flags & ~2u);
        call(rdram, ctx, runtime, 0x29B760u, {buffer, area, area + length, 0});
    }
    g.st32(buffer + 0x14u, 0);
    g.st32(buffer + 0x10u, 0);
    g.st32(buffer + 0x18u, 0);
    if (g.ld32(buffer) & 0x100u)
        call(rdram, ctx, runtime, 0x29C7B8u, {buffer});
    g.st32(buffer + 0xCu, 0);
    g.st32(buffer + 4u, 0);
    g.st32(buffer + 8u, 0);
    return ret(ctx, buffer);
}
} // namespace fn_0029b630

// ===== 0x29B710 StreambufVcall40 (was 0029b710_StreambufVcall40.cpp) =====
// 0x29B710 StreambufVcall40(sb, a, b): the virtual call in the vtable slot at +0x40 (this delta at +0x40, function
// at +0x44): fn(sb + delta, a, 0, b).
#include "ps2x_decomp.h"
namespace fn_0029b710 {
PS2X_DECOMP(0x29B710, StreambufVcall40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t vtable = g.ld32(sb + 0x50u);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40u));
    const uint32_t fn = g.ld32(vtable + 0x44u);
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 0);
    setReg(ctx, 8, vtable);
    setReg(ctx, 3, static_cast<uint32_t>(delta));
    setReg(ctx, 2, fn);
    setReg(ctx, 4, sb + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b710

// ===== 0x29B740 CallFilebufSetbuf_29B740 (was 0029b740_CallFilebufSetbuf_29B740.cpp) =====
// 0x29B740 CallFilebufSetbuf_29B740(...): C++ library, a wrapper of FilebufSetbuf: calls 0x29E8A8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b740 {
PS2X_DECOMP(0x29B740, CallFilebufSetbuf_29B740, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29E8A8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b740

// ===== 0x29B760 CallIoSetb (was 0029b760_CallIoSetb.cpp) =====
// 0x29B760 CallIoSetb(...): C++ library, a wrapper of IoSetb: calls 0x29CB80 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b760 {
PS2X_DECOMP(0x29B760, CallIoSetb, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29CB80u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b760

// ===== 0x29B780 CallFilebufDoallocate (was 0029b780_CallFilebufDoallocate.cpp) =====
// 0x29B780 CallFilebufDoallocate(...): C++ library, a wrapper of FilebufDoallocate: calls 0x29D008 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b780 {
PS2X_DECOMP(0x29B780, CallFilebufDoallocate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D008u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b780

// ===== 0x29B7A0 PassTo29CC08 (was 0029b7a0_PassTo29CC08.cpp) =====
// 0x29B7A0 PassTo29CC08(...): calls 0x29CC08 with the same arguments and returns what it returns (its own stack frame
// only, so not a plain jump).
#include "ps2x_decomp.h"
namespace fn_0029b7a0 {
PS2X_DECOMP(0x29B7A0, PassTo29CC08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29CC08u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b7a0

// ===== 0x29B7C0 InitFileWithOps (was 0029b7c0_InitFileWithOps.cpp) =====
// 0x29B7C0 InitFileWithOps(file): file+0x50 = 0x6AD9B0 (an ops table), then 0x29D058 InitFile(file). Returns file.
#include "ps2x_decomp.h"
namespace fn_0029b7c0 {
PS2X_DECOMP(0x29B7C0, InitFileWithOps, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t file = arg(ctx, 0);
    g.st32(file + 0x50, 0x6AD9B0u);
    call(rdram, ctx, runtime, 0x29D058u, {file});
    ret(ctx, file);
}
} // namespace fn_0029b7c0

// ===== 0x29B7F8 StreambufDestructor (was 0029b7f8_StreambufDestructor.cpp) =====
// 0x29B7F8 StreambufDestructor(sb, flags) (C++ library, a streambuf destructor): sets sb's jump table (+0x50) back to
// 0x6AD9B0, runs the base destructor 0x29D0A0(sb, 0), and frees sb (0x2022E0 operator delete) when flags bit 0 is
// set. Returns what the last call returns.
#include "ps2x_decomp.h"
namespace fn_0029b7f8 {
PS2X_DECOMP(0x29B7F8, StreambufDestructor, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    setReg(ctx, 2, 0x6AD9B0u);
    g.st32(sb + 0x50u, 0x6AD9B0u);
    call(rdram, ctx, runtime, 0x29D0A0u, {sb, 0});
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {sb});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b7f8

// ===== 0x29B850 ReturnEof_29B850 (was 0029b850_ReturnEof_29B850.cpp) =====
// 0x29B850 ReturnEof(): returns -1 (EOF): a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"
namespace fn_0029b850 {
PS2X_DECOMP(0x29B850, ReturnEof_29B850, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, static_cast<uint32_t>(-1));
}
} // namespace fn_0029b850

// ===== 0x29B858 CallIoSeekoff_29B858 (was 0029b858_CallIoSeekoff_29B858.cpp) =====
// 0x29B858 CallIoSeekoff_29B858(...): C++ library, a wrapper of IoSeekoff: calls 0x29E808 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b858 {
PS2X_DECOMP(0x29B858, CallIoSeekoff_29B858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29E808u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b858

// ===== 0x29B878 StreambufSputbackc (was 0029b878_StreambufSputbackc.cpp) =====
// 0x29B878 StreambufSputbackc(sb, c) (C++ library, std::streambuf::sputbackc(char)): 0x29D130 with c as a signed
// char. Returns what that returns (the character, or EOF).
#include "ps2x_decomp.h"
namespace fn_0029b878 {
PS2X_DECOMP(0x29B878, StreambufSputbackc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const int8_t c = static_cast<int8_t>(arg(ctx, 1));
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(c)));
    call(rdram, ctx, runtime, 0x29D130u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b878
