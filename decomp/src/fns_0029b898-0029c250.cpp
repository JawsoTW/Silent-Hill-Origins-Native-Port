// Hand-written game functions 0x29B898 to 0x29C250 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x29B898 CallStreambufSungetc
//   0x29B8B8 IoCall29D228ForSlot48
//   0x29B8F8 StreambufSetColumn
//   0x29B908 CallIoFlushAll
//   0x29B928 PassTo29D2F0
//   0x29B948 SetErrnoEioAndFail
//   0x29B970 Return0_29B970
//   0x29B978 Return0_29B978
//   0x29B980 ReturnEof_29B980
//   0x29B988 Return0_29B988
//   0x29B990 StreammarkerInitWrapper
//   0x29B9B8 StreammarkerDestroy
//   0x29BA00 CallCompareField8
//   0x29BA20 CallStreamTell
//   0x29BA40 CallSeekFile
//   0x29BA60 CallIoUnsaveMarkers
//   0x29BA80 StreambufReadable
//   0x29BA98 StreambufWritable
//   0x29BAB0 StreambufIsOpenViaHolder
//   0x29BAD8 PassTo29D3B8
//   0x29BAF8 DoNothing_29BAF8
//   0x29BB00 FilebufDestroy
//   0x29BB60 IoInitFileWithVtable
//   0x29BBC0 IoInitFileFields
//   0x29BC08 StreambufEGptr_29BC08
//   0x29BC28 IoAreaEndOrBase
//   0x29BC70 IoHasReadData
//   0x29BCA0 FilebufFd
//   0x29BCB8 FilebufIsOpen
//   0x29BCC8 InitStaticObject735EC0
//   0x29BD18 StreambufStossc
//   0x29BD38 StreambufSnextc
//   0x29BDB8 StreambufSgetc
//   0x29BE08 CallStreambufSbumpc
//   0x29BE28 CallSwapped29EF40
//   0x29BE50 SeekWrapper29CE00
//   0x29BE80 CharArgTo29E550
//   0x29BEA0 StreambufVcall30
//   0x29BEC8 StreambufOutWaiting
//   0x29BED8 StreambufInAvail
//   0x29BEE8 IoDoallocbufIfNone
//   0x29BF10 StreambufSyncIfIdle
//   0x29BF60 StreambufSetLinebuffered
//   0x29BF88 StreambufSetUnbuffered
//   0x29BFB0 StreambufLinebuffered
//   0x29BFC0 StreambufUnbuffered
//   0x29BFD0 CallFilebufSetbuf_29BFD0
//   0x29BFF0 CallIoSeekoff_29BFF0
//   0x29C010 StreambufPutMode
//   0x29C020 StreambufHaveMarkers
//   0x29C030 StreambufHaveBackup
//   0x29C040 StreambufSaveEnd
//   0x29C048 StreambufSaveBase
//   0x29C050 StreambufBend
//   0x29C070 StreambufBptr
//   0x29C078 StreambufBbase
//   0x29C098 StreambufEGptr_29C098
//   0x29C0B8 StreambufGbase_29C0B8
//   0x29C0D8 StreambufInBackup
//   0x29C0E8 StreambufShortbuf
//   0x29C0F0 IoSetg
//   0x29C158 StreambufSetp
//   0x29C168 StreambufPbump
//   0x29C178 IoAdvanceGet
//   0x29C1A8 StreambufXsetflagsMasked
//   0x29C1C8 StreambufXsetflags
//   0x29C1D8 StreambufSetXflags
//   0x29C1E8 StreambufXflags
//   0x29C1F0 StreambufPutByte
//   0x29C208 StreambufBlen
//   0x29C218 StreambufEbuf
//   0x29C220 StreambufBase
//   0x29C228 StreambufGbase_29C228
//   0x29C248 StreambufPbase
//   0x29C250 StreambufEpptr

// ===== 0x29B898 CallStreambufSungetc (was 0029b898_CallStreambufSungetc.cpp) =====
// 0x29B898 CallStreambufSungetc(...): C++ library, a wrapper of StreambufSungetc: calls 0x29D1B0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b898 {
PS2X_DECOMP(0x29B898, CallStreambufSungetc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D1B0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b898

// ===== 0x29B8B8 IoCall29D228ForSlot48 (was 0029b8b8_IoCall29D228ForSlot48.cpp) =====
// 0x29B8B8 IoCall29D228ForSlot48(sb): -1 when the number at +0x48 is 0; else 0x29D228(that - 1, the start at +0x10,
// the size +0x14 - +0x10).
#include "ps2x_decomp.h"
namespace fn_0029b8b8 {
PS2X_DECOMP(0x29B8B8, IoCall29D228ForSlot48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t slot = g.ld16(sb + 0x48u);
    if (slot == 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t start = g.ld32(sb + 0x10u);
    setReg(ctx, 2, slot);
    call(rdram, ctx, runtime, 0x29D228u, {slot - 1u, start, g.ld32(sb + 0x14u) - start});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b8b8

// ===== 0x29B8F8 StreambufSetColumn (was 0029b8f8_StreambufSetColumn.cpp) =====
// 0x29B8F8 StreambufSetColumn(sb, column) (C++ library, libio): _cur_column (+0x48, halfword) = column + 1;
// returns 0.
#include "ps2x_decomp.h"
namespace fn_0029b8f8 {
PS2X_DECOMP(0x29B8F8, StreambufSetColumn, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t column = arg(ctx, 1) + 1u;
    setReg(ctx, 5, column);
    g.st16(arg(ctx, 0) + 0x48u, static_cast<uint16_t>(column));
    return ret(ctx, 0);
}
} // namespace fn_0029b8f8

// ===== 0x29B908 CallIoFlushAll (was 0029b908_CallIoFlushAll.cpp) =====
// 0x29B908 CallIoFlushAll(...): C++ library, a wrapper of IoFlushAll: calls 0x29D270 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b908 {
PS2X_DECOMP(0x29B908, CallIoFlushAll, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D270u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b908

// ===== 0x29B928 PassTo29D2F0 (was 0029b928_PassTo29D2F0.cpp) =====
// 0x29B928 PassTo29D2F0(...): C++ library, a wrapper: calls 0x29D2F0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029b928 {
PS2X_DECOMP(0x29B928, PassTo29D2F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D2F0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b928

// ===== 0x29B948 SetErrnoEioAndFail (was 0029b948_SetErrnoEioAndFail.cpp) =====
// 0x29B948 SetErrnoEioAndFail() (C++ library): sets errno (0x312268 __errno) to 5 (EIO) and returns -1.
#include "ps2x_decomp.h"
namespace fn_0029b948 {
PS2X_DECOMP(0x29B948, SetErrnoEioAndFail, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x312268u);
    g.st32(reg(ctx, 2), 5);
    setReg(ctx, 3, 5);
    return ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_0029b948

// ===== 0x29B970 Return0_29B970 (was 0029b970_Return0_29B970.cpp) =====
// 0x29B970 Return0(): returns 0: a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"
namespace fn_0029b970 {
PS2X_DECOMP(0x29B970, Return0_29B970, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
} // namespace fn_0029b970

// ===== 0x29B978 Return0_29B978 (was 0029b978_Return0_29B978.cpp) =====
// 0x29B978 Return0(): returns 0: a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"
namespace fn_0029b978 {
PS2X_DECOMP(0x29B978, Return0_29B978, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
} // namespace fn_0029b978

// ===== 0x29B980 ReturnEof_29B980 (was 0029b980_ReturnEof_29B980.cpp) =====
// 0x29B980 ReturnEof(): returns -1 (EOF): a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"
namespace fn_0029b980 {
PS2X_DECOMP(0x29B980, ReturnEof_29B980, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, static_cast<uint32_t>(-1));
}
} // namespace fn_0029b980

// ===== 0x29B988 Return0_29B988 (was 0029b988_Return0_29B988.cpp) =====
// 0x29B988 Return0(): returns 0: a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"
namespace fn_0029b988 {
PS2X_DECOMP(0x29B988, Return0_29B988, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
} // namespace fn_0029b988

// ===== 0x29B990 StreammarkerInitWrapper (was 0029b990_StreammarkerInitWrapper.cpp) =====
// 0x29B990 StreammarkerInitWrapper(x): calls 0x29D3D8 StreammarkerInit with the same arguments (C++ library). Returns x.
#include "ps2x_decomp.h"
namespace fn_0029b990 {
PS2X_DECOMP(0x29B990, StreammarkerInitWrapper, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x29D3D8u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b990

// ===== 0x29B9B8 StreammarkerDestroy (was 0029b9b8_StreammarkerDestroy.cpp) =====
// 0x29B9B8 StreammarkerDestroy(marker, flags) (libio streammarker destructor): unlinks it (0x29D450) and, with bit 0
// of flags, frees it (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_0029b9b8 {
PS2X_DECOMP(0x29B9B8, StreammarkerDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t marker = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x29D450u);
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {marker});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029b9b8

// ===== 0x29BA00 CallCompareField8 (was 0029ba00_CallCompareField8.cpp) =====
// 0x29BA00 CallCompareField8(...): C++ library, a wrapper of CompareField8: calls 0x29D488 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029ba00 {
PS2X_DECOMP(0x29BA00, CallCompareField8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D488u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029ba00

// ===== 0x29BA20 CallStreamTell (was 0029ba20_CallStreamTell.cpp) =====
// 0x29BA20 CallStreamTell(...): C++ library, a wrapper of StreamTell: calls 0x29D498 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029ba20 {
PS2X_DECOMP(0x29BA20, CallStreamTell, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D498u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029ba20

// ===== 0x29BA40 CallSeekFile (was 0029ba40_CallSeekFile.cpp) =====
// 0x29BA40 CallSeekFile(...): C++ library, a wrapper of SeekFile: calls 0x29D4D0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029ba40 {
PS2X_DECOMP(0x29BA40, CallSeekFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D4D0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029ba40

// ===== 0x29BA60 CallIoUnsaveMarkers (was 0029ba60_CallIoUnsaveMarkers.cpp) =====
// 0x29BA60 CallIoUnsaveMarkers(...): C++ library, a wrapper of IoUnsaveMarkers: calls 0x29D558 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029ba60 {
PS2X_DECOMP(0x29BA60, CallIoUnsaveMarkers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D558u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029ba60

// ===== 0x29BA80 StreambufReadable (was 0029ba80_StreambufReadable.cpp) =====
// 0x29BA80 StreambufReadable(holder) (C++ library, libio): 1 unless the streambuf the holder points to (+0) has _IO_NO_READS (0x4) set
// in its _flags.
#include "ps2x_decomp.h"
namespace fn_0029ba80 {
PS2X_DECOMP(0x29BA80, StreambufReadable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, sb);
    const int32_t flags = static_cast<int32_t>(g.ld32(sb));
    return ret(ctx, (static_cast<uint32_t>(flags >> 2) ^ 1u) & 1u);
}
} // namespace fn_0029ba80

// ===== 0x29BA98 StreambufWritable (was 0029ba98_StreambufWritable.cpp) =====
// 0x29BA98 StreambufWritable(holder) (C++ library, libio): 1 unless the streambuf the holder points to (+0) has _IO_NO_WRITES (0x8) set
// in its _flags.
#include "ps2x_decomp.h"
namespace fn_0029ba98 {
PS2X_DECOMP(0x29BA98, StreambufWritable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = g.ld32(arg(ctx, 0));
    setReg(ctx, 3, sb);
    const int32_t flags = static_cast<int32_t>(g.ld32(sb));
    return ret(ctx, (static_cast<uint32_t>(flags >> 3) ^ 1u) & 1u);
}
} // namespace fn_0029ba98

// ===== 0x29BAB0 StreambufIsOpenViaHolder (was 0029bab0_StreambufIsOpenViaHolder.cpp) =====
// 0x29BAB0 StreambufIsOpenViaHolder(holder) (C++ library): 1 when the holder's streambuf (+0) exists and isn't closed
// (its _flags don't have both _IO_NO_READS and _IO_NO_WRITES, 0xC), else 0.
#include "ps2x_decomp.h"
namespace fn_0029bab0 {
PS2X_DECOMP(0x29BAB0, StreambufIsOpenViaHolder, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = g.ld32(arg(ctx, 0));
    uint32_t open = 0;
    if (sb != 0)
    {
        const uint32_t bits = (g.ld32(sb) & 0xCu) ^ 0xCu;
        setReg(ctx, 2, bits);
        open = bits != 0 ? 1u : 0u;
    }
    setReg(ctx, 4, open);
    if (sb == 0)
        setReg(ctx, 2, 0);
    return ret(ctx, open);
}
} // namespace fn_0029bab0

// ===== 0x29BAD8 PassTo29D3B8 (was 0029bad8_PassTo29D3B8.cpp) =====
// 0x29BAD8 PassTo29D3B8(...): C++ library, a wrapper: calls 0x29D3B8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029bad8 {
PS2X_DECOMP(0x29BAD8, PassTo29D3B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D3B8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029bad8

// ===== 0x29BAF8 DoNothing_29BAF8 (was 0029baf8_DoNothing_29BAF8.cpp) =====
// 0x29BAF8 DoNothing(): an empty function (a C++ library virtual that does nothing).
#include "ps2x_decomp.h"
namespace fn_0029baf8 {
PS2X_DECOMP(0x29BAF8, DoNothing_29BAF8, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    return retVoid(ctx);
}
} // namespace fn_0029baf8

// ===== 0x29BB00 FilebufDestroy (was 0029bb00_FilebufDestroy.cpp) =====
// 0x29BB00 FilebufDestroy(fb, flags): puts the base vtable 0x6ADA40 back at +0x28, frees the buffer at +0x20
// (0x202350) when there is one and, with bit 0 of flags, frees fb itself (0x2022E0).
#include "ps2x_decomp.h"
namespace fn_0029bb00 {
PS2X_DECOMP(0x29BB00, FilebufDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(fb + 0x28u, 0x6ADA40u);
    const uint32_t buffer = g.ld32(fb + 0x20u);
    setReg(ctx, 2, 0x6ADA40u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
        call(rdram, ctx, runtime, 0x202350u);
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1u));
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {fb});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029bb00

// ===== 0x29BB60 IoInitFileWithVtable (was 0029bb60_IoInitFileWithVtable.cpp) =====
// 0x29BB60 IoInitFileWithVtable(f, a, b): like 0x29BBC0 IoInitFileFields (+0 = a, +4 = b, +8 = 0, +0x10 = 0x11,
// +0x18 = 0x20, +0x1A = 4 when a is 0 else 0, +0x1B = 0, +0x1C = 6, +0x20 = 0), and the vtable 0x6ADA40 at +0x28;
// returns f.
#include "ps2x_decomp.h"
namespace fn_0029bb60 {
PS2X_DECOMP(0x29BB60, IoInitFileWithVtable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t f = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5);
    g.st32(f + 0x28u, 0x6ADA40u);
    g.st8(f + 0x1Au, a == 0 ? 4u : 0u);
    g.st32(f, static_cast<uint32_t>(a));
    g.st32(f + 4u, arg(ctx, 2));
    g.st16(f + 0x18u, 0x20);
    g.st64(f + 0x10u, 0x11);
    g.st32(f + 0x1Cu, 6);
    g.st8(f + 0x1Bu, 0);
    g.st32(f + 8u, 0);
    g.st32(f + 0x20u, 0);
    setReg64(ctx, 7, reg64(ctx, 4));
    setReg64(ctx, 8, a);
    setReg(ctx, 3, 0x20);
    setReg(ctx, 4, 0x11);
    setReg(ctx, 5, 6);
    return ret(ctx, f);
}
} // namespace fn_0029bb60

// ===== 0x29BBC0 IoInitFileFields (was 0029bbc0_IoInitFileFields.cpp) =====
// 0x29BBC0 IoInitFileFields(f, a, b): sets up a file block: +0 = a, +4 = b, +8 = 0, +0x10 = 0x11 (64-bit), +0x18 =
// 0x20 (short), +0x1A = 4 when a is 0 else 0, +0x1B = 0, +0x1C = 6, +0x20 = 0.
#include "ps2x_decomp.h"
namespace fn_0029bbc0 {
PS2X_DECOMP(0x29BBC0, IoInitFileFields, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t f = arg(ctx, 0);
    g.st8(f + 0x1Au, reg64(ctx, 5) == 0 ? 4u : 0u);
    g.st32(f, arg(ctx, 1));
    g.st32(f + 4u, arg(ctx, 2));
    g.st16(f + 0x18u, 0x20);
    g.st64(f + 0x10u, 0x11);
    g.st32(f + 0x1Cu, 6);
    g.st32(f + 0x20u, 0);
    g.st8(f + 0x1Bu, 0);
    g.st32(f + 8u, 0);
    setReg64(ctx, 7, reg64(ctx, 4));
    setReg(ctx, 3, 0x11);
    setReg(ctx, 4, 6);
    return ret(ctx, 0x20);
}
} // namespace fn_0029bbc0

// ===== 0x29BC08 StreambufEGptr_29BC08 (was 0029bc08_StreambufEGptr_29BC08.cpp) =====
// 0x29BC08 StreambufEGptr_29BC08(sb) (C++ library, streambuf): eGptr(): save end or read end: the word at +0x2C while reading from the backup area (_flags & 0x100),
// else the word at +0x8.
#include "ps2x_decomp.h"
namespace fn_0029bc08 {
PS2X_DECOMP(0x29BC08, StreambufEGptr_29BC08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x2Cu : 0x8u)));
}
} // namespace fn_0029bc08

// ===== 0x29BC28 IoAreaEndOrBase (was 0029bc28_IoAreaEndOrBase.cpp) =====
// 0x29BC28 IoAreaEndOrBase(sb): with the backup flag (0x100) the backup pointers (+0x24 / +0x2C) are compared,
// else the main get pointers (+0xC / +8); when equal returns +0x14, else +0x24 (backup) or +4.
#include "ps2x_decomp.h"
namespace fn_0029bc28 {
PS2X_DECOMP(0x29BC28, IoAreaEndOrBase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t flags = g.ld32(sb);
    const bool backup = (flags & 0x100u) != 0;
    const uint32_t a = g.ld32(sb + (backup ? 0x24u : 0xCu));
    const uint32_t b = g.ld32(sb + (backup ? 0x2Cu : 8u));
    setReg(ctx, 3, flags);
    setReg(ctx, 5, a);
    if (a == b)
        return ret(ctx, g.ld32(sb + 0x14u));
    return ret(ctx, g.ld32(sb + (backup ? 0x24u : 4u)));
}
} // namespace fn_0029bc28

// ===== 0x29BC70 IoHasReadData (was 0029bc70_IoHasReadData.cpp) =====
// 0x29BC70 IoHasReadData(fp) (C++ library, libio): 1 if the current get area is not empty: the save area's base
// (+0x24) against its end (+0x2C) while reading from the backup area (flags +0 & 0x100), else eback (+0xC) against
// read end (+8); 0 if they are equal.
#include "ps2x_decomp.h"
namespace fn_0029bc70 {
PS2X_DECOMP(0x29BC70, IoHasReadData, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    const uint32_t flags = g.ld32(fp);
    setReg(ctx, 3, flags);
    const bool backup = (flags & 0x100u) != 0;
    const uint32_t start = g.ld32(fp + (backup ? 0x24u : 0xCu)), end = g.ld32(fp + (backup ? 0x2Cu : 8u));
    setReg(ctx, 5, start);
    return ret(ctx, start != end ? 1u : 0u);
}
} // namespace fn_0029bc70

// ===== 0x29BCA0 FilebufFd (was 0029bca0_FilebufFd.cpp) =====
// 0x29BCA0 FilebufFd(fb) (C++ library): fd(), the file number (+0x38), or -1 when it is negative (closed).
#include "ps2x_decomp.h"
namespace fn_0029bca0 {
PS2X_DECOMP(0x29BCA0, FilebufFd, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fileno = g.ld32(arg(ctx, 0) + 0x38u);
    const uint32_t open = (~fileno) >> 31;
    setReg(ctx, 4, static_cast<uint32_t>(-1));
    setReg(ctx, 3, open);
    return ret(ctx, open ? fileno : static_cast<uint32_t>(-1));
}
} // namespace fn_0029bca0

// ===== 0x29BCB8 FilebufIsOpen (was 0029bcb8_FilebufIsOpen.cpp) =====
// 0x29BCB8 FilebufIsOpen(fb) (C++ library): is_open(), 1 when the file number (+0x38) is not negative.
#include "ps2x_decomp.h"
namespace fn_0029bcb8 {
PS2X_DECOMP(0x29BCB8, FilebufIsOpen, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, (~g.ld32(arg(ctx, 0) + 0x38u)) >> 31);
}
} // namespace fn_0029bcb8

// ===== 0x29BCC8 InitStaticObject735EC0 (was 0029bcc8_InitStaticObject735EC0.cpp) =====
// 0x29BCC8 InitStaticObject735EC0(): the first time (word at 0x735EC0 still 0) runs the constructor 0x29C2B0() and registers 0x735EC0 with
// 0x1FAC18(0x735EC0, 0x6ADA50, 0x735ED0) (its destructor); returns 0x735EC0.
#include "ps2x_decomp.h"
namespace fn_0029bcc8 {
PS2X_DECOMP(0x29BCC8, InitStaticObject735EC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735EC0u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29C2B0u);
        call(rdram, ctx, runtime, 0x1FAC18u, {kObject, 0x6ADA50u, 0x735ED0u});
    }
    return ret(ctx, kObject);
}
} // namespace fn_0029bcc8

// ===== 0x29BD18 StreambufStossc (was 0029bd18_StreambufStossc.cpp) =====
// 0x29BD18 StreambufStossc(sb) (C++ library): stossc(), moves gptr (+4) on by one when it is below egptr (+8);
// returns gptr + 1 either way (the game's delay slot).
#include "ps2x_decomp.h"
namespace fn_0029bd18 {
PS2X_DECOMP(0x29BD18, StreambufStossc, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 4u);
    setReg(ctx, 3, gptr);
    if (gptr < g.ld32(sb + 8u))
        g.st32(sb + 4u, gptr + 1u);
    return ret(ctx, gptr + 1u);
}
} // namespace fn_0029bd18

// ===== 0x29BD38 StreambufSnextc (was 0029bd38_StreambufSnextc.cpp) =====
// 0x29BD38 StreambufSnextc(sb) (C++ library): snextc(): steps past the current character and returns the next one
// (unsigned), refilling with underflow (0x29C9D0) when the buffer (gptr +4 .. egptr +8) runs out; EOF (-1) when it
// can't.
#include "ps2x_decomp.h"
namespace fn_0029bd38 {
PS2X_DECOMP(0x29BD38, StreambufSnextc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    uint32_t gptr = g.ld32(sb + 4u);
    uint32_t egptr = g.ld32(sb + 8u);
    if (gptr >= egptr)
    {
        call(rdram, ctx, runtime, 0x29C9D0u, {sb});
        if (reg64(ctx, 2) == sext(0xFFFFFFFFu))
            return ret(ctx, 0xFFFFFFFFu);
        gptr = g.ld32(sb + 4u);
        egptr = g.ld32(sb + 8u);
    }
    ++gptr;
    g.st32(sb + 4u, gptr);
    if (gptr >= egptr)
    {
        call(rdram, ctx, runtime, 0x29C9D0u, {sb});
        if (reg64(ctx, 2) == sext(0xFFFFFFFFu))
            return ret(ctx, 0xFFFFFFFFu);
    }
    return ret(ctx, g.ld8(g.ld32(sb + 4u)));
}
} // namespace fn_0029bd38

// ===== 0x29BDB8 StreambufSgetc (was 0029bdb8_StreambufSgetc.cpp) =====
// 0x29BDB8 StreambufSgetc(buffer) (C++ library, reached through a pointer): the next character without taking it:
// the byte at the get pointer (+4) while it is below the get end (+8), else StreambufUnderflow (0x29C9D0), whose -1
// gives -1, and otherwise the byte at the (new) get pointer.
#include "ps2x_decomp.h"
namespace fn_0029bdb8 {
PS2X_DECOMP(0x29BDB8, StreambufSgetc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t buffer = arg(ctx, 0);
    const uint32_t next = g.ld32(buffer + 4u);
    if (next < g.ld32(buffer + 8u))
        return ret(ctx, g.ld8(next));
    if (call(rdram, ctx, runtime, 0x29C9D0u, {buffer}) == 0xFFFFFFFFu)
        return ret(ctx, 0xFFFFFFFFu);
    return ret(ctx, g.ld8(g.ld32(buffer + 4u)));
}
} // namespace fn_0029bdb8

// ===== 0x29BE08 CallStreambufSbumpc (was 0029be08_CallStreambufSbumpc.cpp) =====
// 0x29BE08 CallStreambufSbumpc(...): C++ library, a wrapper of StreambufSbumpc: calls 0x29EEF8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029be08 {
PS2X_DECOMP(0x29BE08, CallStreambufSbumpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29EEF8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029be08

// ===== 0x29BE28 CallSwapped29EF40 (was 0029be28_CallSwapped29EF40.cpp) =====
// 0x29BE28 CallSwapped29EF40(a, b, ...) (C++ library): calls 0x29EF40(b, a, ...) and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029be28 {
PS2X_DECOMP(0x29BE28, CallSwapped29EF40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 4, b);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x29EF40u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029be28

// ===== 0x29BE50 SeekWrapper29CE00 (was 0029be50_SeekWrapper29CE00.cpp) =====
// 0x29BE50 SeekWrapper29CE00(a, b, n) (C++ library): calls 0x29CE00 with n made a proper 32-bit value and returns its result
// zero-extended from 32 bits.
#include "ps2x_decomp.h"
namespace fn_0029be50 {
PS2X_DECOMP(0x29BE50, SeekWrapper29CE00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 6, reg(ctx, 6));
    call(rdram, ctx, runtime, 0x29CE00u);
    setReg64(ctx, 2, reg(ctx, 2));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029be50

// ===== 0x29BE80 CharArgTo29E550 (was 0029be80_CharArgTo29E550.cpp) =====
// 0x29BE80 CharArgTo29E550(...): C++ library, a streambuf wrapper taking a char: sign-extends the low 8 bits of argument register 5, then calls 0x29E550 with the arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029be80 {
PS2X_DECOMP(0x29BE80, CharArgTo29E550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 5)))));
    call(rdram, ctx, runtime, 0x29E550u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029be80

// ===== 0x29BEA0 StreambufVcall30 (was 0029bea0_StreambufVcall30.cpp) =====
// 0x29BEA0 StreambufVcall30(object, ...) (C++ library, an old-g++ virtual call): the virtual table (object+0x50) holds {this
// adjustment (halfword +0x30), function (+0x30+4)}; calls the function with object plus the adjustment and the other
// arguments as given (the adjustment is left in the register the game used for it), returning what it returns.
#include "ps2x_decomp.h"
namespace fn_0029bea0 {
PS2X_DECOMP(0x29BEA0, StreambufVcall30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t vtable = g.ld32(object + 0x50u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x30u));
    setReg(ctx, 3, vtable);
    setReg(ctx, 7, static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    setReg(ctx, 4, object + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x30u + 4u));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029bea0

// ===== 0x29BEC8 StreambufOutWaiting (was 0029bec8_StreambufOutWaiting.cpp) =====
// 0x29BEC8 StreambufOutWaiting(sb) (C++ library, streambuf): out_waiting(), pptr - pbase: the word at +0x14 minus the word at +0x10.
#include "ps2x_decomp.h"
namespace fn_0029bec8 {
PS2X_DECOMP(0x29BEC8, StreambufOutWaiting, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t start = g.ld32(sb + 0x10u);
    setReg(ctx, 3, start);
    return ret(ctx, g.ld32(sb + 0x14u) - start);
}
} // namespace fn_0029bec8

// ===== 0x29BED8 StreambufInAvail (was 0029bed8_StreambufInAvail.cpp) =====
// 0x29BED8 StreambufInAvail(sb) (C++ library, streambuf): in_avail(), egptr - gptr: the word at +0x8 minus the word at +0x4.
#include "ps2x_decomp.h"
namespace fn_0029bed8 {
PS2X_DECOMP(0x29BED8, StreambufInAvail, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t start = g.ld32(sb + 0x4u);
    setReg(ctx, 3, start);
    return ret(ctx, g.ld32(sb + 0x8u) - start);
}
} // namespace fn_0029bed8

// ===== 0x29BEE8 IoDoallocbufIfNone (was 0029bee8_IoDoallocbufIfNone.cpp) =====
// 0x29BEE8 IoDoallocbufIfNone(fp) (C++ library): gives the stream a buffer (0x29B7A0 _IO_doallocbuf) unless it
// already has one (+0x1C).
#include "ps2x_decomp.h"
namespace fn_0029bee8 {
PS2X_DECOMP(0x29BEE8, IoDoallocbufIfNone, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 2, g.ld32(arg(ctx, 0) + 0x1Cu));
    if (reg64(ctx, 2) == 0)
        call(rdram, ctx, runtime, 0x29B7A0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029bee8

// ===== 0x29BF10 StreambufSyncIfIdle (was 0029bf10_StreambufSyncIfIdle.cpp) =====
// 0x29BF10 StreambufSyncIfIdle(sb): 0 when +0x1C is set or flag bit 1 of +0 is set; else the virtual call in
// the vtable slot at +0x60 (this delta at +0x60, function at +0x64) of sb's vtable (+0x50).
#include "ps2x_decomp.h"
namespace fn_0029bf10 {
PS2X_DECOMP(0x29BF10, StreambufSyncIfIdle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    setReg64(ctx, 5, reg64(ctx, 4));
    if (g.ld32(sb + 0x1Cu) != 0)
        return ret(ctx, 0);
    if ((static_cast<int32_t>(g.ld32(sb)) >> 1) & 1)
        return ret(ctx, 0);
    const uint32_t vtable = g.ld32(sb + 0x50u);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x60u));
    const uint32_t fn = g.ld32(vtable + 0x64u);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, fn);
    setReg(ctx, 4, sb + static_cast<uint32_t>(delta));
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029bf10

// ===== 0x29BF60 StreambufSetLinebuffered (was 0029bf60_StreambufSetLinebuffered.cpp) =====
// 0x29BF60 StreambufSetLinebuffered(sb, on) (C++ library): linebuffered(on), sets or clears _flags bit 0x200; returns
// the new flags.
#include "ps2x_decomp.h"
namespace fn_0029bf60 {
PS2X_DECOMP(0x29BF60, StreambufSetLinebuffered, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    uint32_t flags = g.ld32(sb);
    if (arg(ctx, 1) != 0)
        flags |= 0x200u;
    else
    {
        setReg(ctx, 3, ~0x200u);
        flags &= ~0x200u;
    }
    g.st32(sb, flags);
    return ret(ctx, flags);
}
} // namespace fn_0029bf60

// ===== 0x29BF88 StreambufSetUnbuffered (was 0029bf88_StreambufSetUnbuffered.cpp) =====
// 0x29BF88 StreambufSetUnbuffered(sb, on) (C++ library): unbuffered(on), sets or clears _flags bit 0x2; returns
// the new flags.
#include "ps2x_decomp.h"
namespace fn_0029bf88 {
PS2X_DECOMP(0x29BF88, StreambufSetUnbuffered, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    uint32_t flags = g.ld32(sb);
    if (arg(ctx, 1) != 0)
        flags |= 0x2u;
    else
    {
        setReg(ctx, 3, ~0x2u);
        flags &= ~0x2u;
    }
    g.st32(sb, flags);
    return ret(ctx, flags);
}
} // namespace fn_0029bf88

// ===== 0x29BFB0 StreambufLinebuffered (was 0029bfb0_StreambufLinebuffered.cpp) =====
// 0x29BFB0 StreambufLinebuffered(sb) (C++ library, streambuf): 1 when _flags has _IO_LINE_BUF (0x200) set, else 0.
#include "ps2x_decomp.h"
namespace fn_0029bfb0 {
PS2X_DECOMP(0x29BFB0, StreambufLinebuffered, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, (g.ld32(arg(ctx, 0)) >> 9) & 1u);
}
} // namespace fn_0029bfb0

// ===== 0x29BFC0 StreambufUnbuffered (was 0029bfc0_StreambufUnbuffered.cpp) =====
// 0x29BFC0 StreambufUnbuffered(sb) (C++ library, streambuf): 1 when _flags has _IO_UNBUFFERED (0x2) set, else 0.
#include "ps2x_decomp.h"
namespace fn_0029bfc0 {
PS2X_DECOMP(0x29BFC0, StreambufUnbuffered, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, (g.ld32(arg(ctx, 0)) >> 1) & 1u);
}
} // namespace fn_0029bfc0

// ===== 0x29BFD0 CallFilebufSetbuf_29BFD0 (was 0029bfd0_CallFilebufSetbuf_29BFD0.cpp) =====
// 0x29BFD0 CallFilebufSetbuf_29BFD0(...): C++ library, a wrapper of FilebufSetbuf (twin of 0x29B740): calls 0x29E8A8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029bfd0 {
PS2X_DECOMP(0x29BFD0, CallFilebufSetbuf_29BFD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29E8A8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029bfd0

// ===== 0x29BFF0 CallIoSeekoff_29BFF0 (was 0029bff0_CallIoSeekoff_29BFF0.cpp) =====
// 0x29BFF0 CallIoSeekoff_29BFF0(...): C++ library, a wrapper of IoSeekoff (twin of 0x29B858): calls 0x29E808 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029bff0 {
PS2X_DECOMP(0x29BFF0, CallIoSeekoff_29BFF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29E808u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029bff0

// ===== 0x29C010 StreambufPutMode (was 0029c010_StreambufPutMode.cpp) =====
// 0x29C010 StreambufPutMode(sb) (C++ library): put_mode(), _flags & _IO_CURRENTLY_PUTTING (0x800).
#include "ps2x_decomp.h"
namespace fn_0029c010 {
PS2X_DECOMP(0x29C010, StreambufPutMode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0)) & 0x800u);
}
} // namespace fn_0029c010

// ===== 0x29C020 StreambufHaveMarkers (was 0029c020_StreambufHaveMarkers.cpp) =====
// 0x29C020 StreambufHaveMarkers(sb) (C++ library): have_markers(), 1 when the marker list (+0x30) isn't empty.
#include "ps2x_decomp.h"
namespace fn_0029c020 {
PS2X_DECOMP(0x29C020, StreambufHaveMarkers, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x30u) != 0 ? 1u : 0u);
}
} // namespace fn_0029c020

// ===== 0x29C030 StreambufHaveBackup (was 0029c030_StreambufHaveBackup.cpp) =====
// 0x29C030 StreambufHaveBackup(sb) (C++ library): have_backup(), 1 when there is a save area (+0x24 not null).
#include "ps2x_decomp.h"
namespace fn_0029c030 {
PS2X_DECOMP(0x29C030, StreambufHaveBackup, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x24u) != 0 ? 1u : 0u);
}
} // namespace fn_0029c030

// ===== 0x29C040 StreambufSaveEnd (was 0029c040_StreambufSaveEnd.cpp) =====
// 0x29C040 StreambufSaveEnd(sb) (C++ library, streambuf): _IO_save_end, the end of the save area (the word at +0x2C).
#include "ps2x_decomp.h"
namespace fn_0029c040 {
PS2X_DECOMP(0x29C040, StreambufSaveEnd, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x2Cu));
}
} // namespace fn_0029c040

// ===== 0x29C048 StreambufSaveBase (was 0029c048_StreambufSaveBase.cpp) =====
// 0x29C048 StreambufSaveBase(sb) (C++ library, streambuf): _IO_save_base, the start of the save area (the word at +0x24).
#include "ps2x_decomp.h"
namespace fn_0029c048 {
PS2X_DECOMP(0x29C048, StreambufSaveBase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x24u));
}
} // namespace fn_0029c048

// ===== 0x29C050 StreambufBend (was 0029c050_StreambufBend.cpp) =====
// 0x29C050 StreambufBend(sb) (C++ library, streambuf): Bend(): read end or save end: the word at +0x8 while reading from the backup area (_flags & 0x100),
// else the word at +0x2C.
#include "ps2x_decomp.h"
namespace fn_0029c050 {
PS2X_DECOMP(0x29C050, StreambufBend, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x8u : 0x2Cu)));
}
} // namespace fn_0029c050

// ===== 0x29C070 StreambufBptr (was 0029c070_StreambufBptr.cpp) =====
// 0x29C070 StreambufBptr(sb) (C++ library, streambuf): Bptr(): _IO_backup_base (the word at +0x28).
#include "ps2x_decomp.h"
namespace fn_0029c070 {
PS2X_DECOMP(0x29C070, StreambufBptr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x28u));
}
} // namespace fn_0029c070

// ===== 0x29C078 StreambufBbase (was 0029c078_StreambufBbase.cpp) =====
// 0x29C078 StreambufBbase(sb) (C++ library, streambuf): Bbase(): read base or save base: the word at +0xC while reading from the backup area (_flags & 0x100),
// else the word at +0x24.
#include "ps2x_decomp.h"
namespace fn_0029c078 {
PS2X_DECOMP(0x29C078, StreambufBbase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0xCu : 0x24u)));
}
} // namespace fn_0029c078

// ===== 0x29C098 StreambufEGptr_29C098 (was 0029c098_StreambufEGptr_29C098.cpp) =====
// 0x29C098 StreambufEGptr_29C098(sb) (C++ library, streambuf): eGptr() (twin of 0x29BC08): the word at +0x2C while reading from the backup area (_flags & 0x100),
// else the word at +0x8.
#include "ps2x_decomp.h"
namespace fn_0029c098 {
PS2X_DECOMP(0x29C098, StreambufEGptr_29C098, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x2Cu : 0x8u)));
}
} // namespace fn_0029c098

// ===== 0x29C0B8 StreambufGbase_29C0B8 (was 0029c0b8_StreambufGbase_29C0B8.cpp) =====
// 0x29C0B8 StreambufGbase_29C0B8(sb) (C++ library, streambuf): Gbase(): save base or read base: the word at +0x24 while reading from the backup area (_flags & 0x100),
// else the word at +0xC.
#include "ps2x_decomp.h"
namespace fn_0029c0b8 {
PS2X_DECOMP(0x29C0B8, StreambufGbase_29C0B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x24u : 0xCu)));
}
} // namespace fn_0029c0b8

// ===== 0x29C0D8 StreambufInBackup (was 0029c0d8_StreambufInBackup.cpp) =====
// 0x29C0D8 StreambufInBackup(sb) (C++ library): in_backup(), _flags & _IO_IN_BACKUP (0x100).
#include "ps2x_decomp.h"
namespace fn_0029c0d8 {
PS2X_DECOMP(0x29C0D8, StreambufInBackup, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0)) & 0x100u);
}
} // namespace fn_0029c0d8

// ===== 0x29C0E8 StreambufShortbuf (was 0029c0e8_StreambufShortbuf.cpp) =====
// 0x29C0E8 StreambufShortbuf(sb) (C++ library): the address of the one-byte _shortbuf (+0x4B) used when unbuffered.
#include "ps2x_decomp.h"
namespace fn_0029c0e8 {
PS2X_DECOMP(0x29C0E8, StreambufShortbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, arg(ctx, 0) + 0x4Bu);
}
} // namespace fn_0029c0e8

// ===== 0x29C0F0 IoSetg (was 0029c0f0_IoSetg.cpp) =====
// 0x29C0F0 IoSetg(fp, eback, gptr, egptr) (libio setg): leaves the backup area first when in it (flag 0x100,
// 0x29C7B8), then sets the get pointers: +0xC = eback, +4 = gptr, +8 = egptr.
#include "ps2x_decomp.h"
namespace fn_0029c0f0 {
PS2X_DECOMP(0x29C0F0, IoSetg, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t fp = arg(ctx, 0), eback = arg(ctx, 1), gptr = arg(ctx, 2), egptr = arg(ctx, 3);
    const uint32_t backup = g.ld32(fp) & 0x100u;
    setReg(ctx, 2, backup);
    if (backup != 0)
        call(rdram, ctx, runtime, 0x29C7B8u);
    g.st32(fp + 8u, egptr);
    g.st32(fp + 0xCu, eback);
    g.st32(fp + 4u, gptr);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029c0f0

// ===== 0x29C158 StreambufSetp (was 0029c158_StreambufSetp.cpp) =====
// 0x29C158 StreambufSetp(sb, begin, end) (C++ library): setp(), the put area: pbase = pptr = begin, epptr = end.
#include "ps2x_decomp.h"
namespace fn_0029c158 {
PS2X_DECOMP(0x29C158, StreambufSetp, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0), begin = arg(ctx, 1), end = arg(ctx, 2);
    g.st32(sb + 0x18u, end);
    g.st32(sb + 0x10u, begin);
    g.st32(sb + 0x14u, begin);
    return retVoid(ctx);
}
} // namespace fn_0029c158

// ===== 0x29C168 StreambufPbump (was 0029c168_StreambufPbump.cpp) =====
// 0x29C168 StreambufPbump(sb, n) (C++ library): pbump(n), moves pptr (+0x14) on by n; returns the new pptr.
#include "ps2x_decomp.h"
namespace fn_0029c168 {
PS2X_DECOMP(0x29C168, StreambufPbump, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t pptr = g.ld32(sb + 0x14u) + arg(ctx, 1);
    g.st32(sb + 0x14u, pptr);
    return ret(ctx, pptr);
}
} // namespace fn_0029c168

// ===== 0x29C178 IoAdvanceGet (was 0029c178_IoAdvanceGet.cpp) =====
// 0x29C178 IoAdvanceGet(fp, n) (C++ library, libio): moves the read position on by n: the save area's base (+0x24)
// while reading from the backup area (flags +0 & 0x100), else gptr (+4).
#include "ps2x_decomp.h"
namespace fn_0029c178 {
PS2X_DECOMP(0x29C178, IoAdvanceGet, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), n = arg(ctx, 1);
    const uint32_t field = fp + ((g.ld32(fp) & 0x100u) ? 0x24u : 4u);
    const uint32_t moved = g.ld32(field) + n;
    g.st32(field, moved);
    return ret(ctx, moved);
}
} // namespace fn_0029c178

// ===== 0x29C1A8 StreambufXsetflagsMasked (was 0029c1a8_StreambufXsetflagsMasked.cpp) =====
// 0x29C1A8 StreambufXsetflagsMasked(sb, flags, mask) (C++ library): xsetflags(f, mask), _flags = (_flags & ~mask) |
// (f & mask); returns the new flags.
#include "ps2x_decomp.h"
namespace fn_0029c1a8 {
PS2X_DECOMP(0x29C1A8, StreambufXsetflagsMasked, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0), mask = arg(ctx, 2);
    const uint32_t bits = arg(ctx, 1) & mask;
    setReg(ctx, 3, ~mask);
    setReg(ctx, 5, bits);
    const uint32_t flags = (g.ld32(sb) & ~mask) | bits;
    g.st32(sb, flags);
    return ret(ctx, flags);
}
} // namespace fn_0029c1a8

// ===== 0x29C1C8 StreambufXsetflags (was 0029c1c8_StreambufXsetflags.cpp) =====
// 0x29C1C8 StreambufXsetflags(sb, flags) (C++ library): xsetflags(f), _flags |= f; returns the new flags.
#include "ps2x_decomp.h"
namespace fn_0029c1c8 {
PS2X_DECOMP(0x29C1C8, StreambufXsetflags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t flags = g.ld32(sb) | arg(ctx, 1);
    g.st32(sb, flags);
    return ret(ctx, flags);
}
} // namespace fn_0029c1c8

// ===== 0x29C1D8 StreambufSetXflags (was 0029c1d8_StreambufSetXflags.cpp) =====
// 0x29C1D8 StreambufSetXflags(sb, flags) (C++ library): xflags(f), sets _flags and returns the old ones.
#include "ps2x_decomp.h"
namespace fn_0029c1d8 {
PS2X_DECOMP(0x29C1D8, StreambufSetXflags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t old = g.ld32(sb);
    g.st32(sb, arg(ctx, 1));
    return ret(ctx, old);
}
} // namespace fn_0029c1d8

// ===== 0x29C1E8 StreambufXflags (was 0029c1e8_StreambufXflags.cpp) =====
// 0x29C1E8 StreambufXflags(sb) (C++ library, streambuf): xflags(): the _flags word (the word at +0x0).
#include "ps2x_decomp.h"
namespace fn_0029c1e8 {
PS2X_DECOMP(0x29C1E8, StreambufXflags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x0u));
}
} // namespace fn_0029c1e8

// ===== 0x29C1F0 StreambufPutByte (was 0029c1f0_StreambufPutByte.cpp) =====
// 0x29C1F0 StreambufPutByte(sb, c) (C++ library): stores c at pptr (+0x14) and moves pptr on by one, without a
// room check; returns the new pptr.
#include "ps2x_decomp.h"
namespace fn_0029c1f0 {
PS2X_DECOMP(0x29C1F0, StreambufPutByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t pptr = g.ld32(sb + 0x14u);
    g.st8(pptr, static_cast<uint8_t>(arg(ctx, 1)));
    g.st32(sb + 0x14u, pptr + 1u);
    return ret(ctx, pptr + 1u);
}
} // namespace fn_0029c1f0

// ===== 0x29C208 StreambufBlen (was 0029c208_StreambufBlen.cpp) =====
// 0x29C208 StreambufBlen(sb) (C++ library, streambuf): blen(), ebuf - base: the word at +0x20 minus the word at +0x1C.
#include "ps2x_decomp.h"
namespace fn_0029c208 {
PS2X_DECOMP(0x29C208, StreambufBlen, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t start = g.ld32(sb + 0x1Cu);
    setReg(ctx, 3, start);
    return ret(ctx, g.ld32(sb + 0x20u) - start);
}
} // namespace fn_0029c208

// ===== 0x29C218 StreambufEbuf (was 0029c218_StreambufEbuf.cpp) =====
// 0x29C218 StreambufEbuf(sb) (C++ library, streambuf): ebuf(): _IO_buf_end (the word at +0x20).
#include "ps2x_decomp.h"
namespace fn_0029c218 {
PS2X_DECOMP(0x29C218, StreambufEbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x20u));
}
} // namespace fn_0029c218

// ===== 0x29C220 StreambufBase (was 0029c220_StreambufBase.cpp) =====
// 0x29C220 StreambufBase(sb) (C++ library, streambuf): base(): _IO_buf_base (the word at +0x1C).
#include "ps2x_decomp.h"
namespace fn_0029c220 {
PS2X_DECOMP(0x29C220, StreambufBase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x1Cu));
}
} // namespace fn_0029c220

// ===== 0x29C228 StreambufGbase_29C228 (was 0029c228_StreambufGbase_29C228.cpp) =====
// 0x29C228 StreambufGbase_29C228(sb) (C++ library, streambuf): Gbase() (twin of 0x29C0B8): the word at +0x24 while reading from the backup area (_flags & 0x100),
// else the word at +0xC.
#include "ps2x_decomp.h"
namespace fn_0029c228 {
PS2X_DECOMP(0x29C228, StreambufGbase_29C228, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x24u : 0xCu)));
}
} // namespace fn_0029c228

// ===== 0x29C248 StreambufPbase (was 0029c248_StreambufPbase.cpp) =====
// 0x29C248 StreambufPbase(sb) (C++ library, streambuf): pbase(): _IO_write_base (the word at +0x10).
#include "ps2x_decomp.h"
namespace fn_0029c248 {
PS2X_DECOMP(0x29C248, StreambufPbase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x10u));
}
} // namespace fn_0029c248

// ===== 0x29C250 StreambufEpptr (was 0029c250_StreambufEpptr.cpp) =====
// 0x29C250 StreambufEpptr(sb) (C++ library, streambuf): epptr(): _IO_write_end (the word at +0x18).
#include "ps2x_decomp.h"
namespace fn_0029c250 {
PS2X_DECOMP(0x29C250, StreambufEpptr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x18u));
}
} // namespace fn_0029c250
