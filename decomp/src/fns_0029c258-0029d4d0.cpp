// Hand-written game functions 0x29C258 to 0x29D4D0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x29C258 StreambufEGptr_29C258
//   0x29C278 StreambufPptr
//   0x29C280 StreambufGptrOrSaveBase
//   0x29C2A0 AddressOfField34
//   0x29C2A8 AddressOfField50
//   0x29C2B0 InitStaticObject735ED0
//   0x29C300 Return1_29C300
//   0x29C308 SetField08_29C308
//   0x29C310 ReturnSelf_29C310
//   0x29C318 IosClearBits
//   0x29C330 Call29B3C8With1
//   0x29C350 IosSetRdbuf
//   0x29C368 IosRdbuf
//   0x29C370 IosSetExceptions
//   0x29C378 IosExceptions
//   0x29C380 IosFail
//   0x29C390 IosOperatorVoidPtr
//   0x29C3A8 IosRdstate
//   0x29C3B0 IosBad
//   0x29C3C0 IosOperatorNot
//   0x29C3D0 IosEof
//   0x29C3E0 IosGood
//   0x29C3F0 IosSetBits_29C3F0
//   0x29C400 IosSetBits_29C400
//   0x29C410 IosClear
//   0x29C428 DoNothing_29C428
//   0x29C430 IosSetWidth
//   0x29C440 IosWidth
//   0x29C448 IosUnsetf
//   0x29C460 IosSetfMasked
//   0x29C480 IosSetf
//   0x29C490 IosSetPrecision
//   0x29C4A0 IosPrecision
//   0x29C4A8 IosSetFlags
//   0x29C4B8 IosFlags
//   0x29C4C0 IosSetFill
//   0x29C4D0 IosFill
//   0x29C4D8 IosSetTie
//   0x29C4E8 IosTie
//   0x29C4F0 GetStatic735EB0
//   0x29C540 GetStatic6B41D0
//   0x29C580 GetStatic6B41C8
//   0x29C5C0 IoUnlinkFile
//   0x29C620 IoLinkIn
//   0x29C650 IoLeastMarkerDelta
//   0x29C698 SwapBuffersOff
//   0x29C6D0 SwapBuffersOn
//   0x29C708 IoSwitchToGetMode
//   0x29C7B8 FilebufReleaseBuffer
//   0x29C808 JumpTableCall14
//   0x29C830 IoSaveForBackup29C830
//   0x29C9D0 StreambufUnderflow
//   0x29CAA0 StreambufUflow29CAA0
//   0x29CB80 IoSetb
//   0x29CC08 StreambufDoAllocBuf
//   0x29CC78 StreambufUflow
//   0x29CCC8 IoDefaultXsputn29CCC8
//   0x29CE00 JumpTableCall3C
//   0x29CE28 IoDefaultXsgetn29CE28
//   0x29CF40 StreambufSetbuf
//   0x29D008 FilebufDoallocate
//   0x29D058 InitFile
//   0x29D0A0 IoDefaultFinish
//   0x29D130 StreambufSputbackcImpl
//   0x29D1B0 StreambufSungetc
//   0x29D228 CharsAfterLastNewline
//   0x29D270 IoFlushAll
//   0x29D2F0 IoFlushAllLineBuffered
//   0x29D358 IoFlushAllFiles
//   0x29D3B8 StreambufFinish
//   0x29D3D8 StreammarkerInit
//   0x29D450 IoUnlinkMarker
//   0x29D488 CompareField8
//   0x29D498 StreamTell
//   0x29D4D0 SeekFile

// ===== 0x29C258 StreambufEGptr_29C258 (was 0029c258_StreambufEGptr_29C258.cpp) =====
// 0x29C258 StreambufEGptr_29C258(sb) (C++ library, streambuf): eGptr() (twin of 0x29BC08): the word at +0x2C while reading from the backup area (_flags & 0x100),
// else the word at +0x8.
#include "ps2x_decomp.h"
namespace fn_0029c258 {
PS2X_DECOMP(0x29C258, StreambufEGptr_29C258, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x2Cu : 0x8u)));
}
} // namespace fn_0029c258

// ===== 0x29C278 StreambufPptr (was 0029c278_StreambufPptr.cpp) =====
// 0x29C278 StreambufPptr(sb) (C++ library, streambuf): pptr(): _IO_write_ptr (the word at +0x14).
#include "ps2x_decomp.h"
namespace fn_0029c278 {
PS2X_DECOMP(0x29C278, StreambufPptr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x14u));
}
} // namespace fn_0029c278

// ===== 0x29C280 StreambufGptrOrSaveBase (was 0029c280_StreambufGptrOrSaveBase.cpp) =====
// 0x29C280 StreambufGptrOrSaveBase(sb) (C++ library, streambuf): save base when in backup, else gptr: the word at +0x24 while reading from the backup area (_flags & 0x100),
// else the word at +0x4.
#include "ps2x_decomp.h"
namespace fn_0029c280 {
PS2X_DECOMP(0x29C280, StreambufGptrOrSaveBase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const bool inBackup = (g.ld32(sb) & 0x100u) != 0;
    return ret(ctx, g.ld32(sb + (inBackup ? 0x24u : 0x4u)));
}
} // namespace fn_0029c280

// ===== 0x29C2A0 AddressOfField34 (was 0029c2a0_AddressOfField34.cpp) =====
// 0x29C2A0 AddressOfField34(object) (C++ library): object + 0x34 (only reached through a vtable).
#include "ps2x_decomp.h"
namespace fn_0029c2a0 {
PS2X_DECOMP(0x29C2A0, AddressOfField34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, arg(ctx, 0) + 0x34u);
}
} // namespace fn_0029c2a0

// ===== 0x29C2A8 AddressOfField50 (was 0029c2a8_AddressOfField50.cpp) =====
// 0x29C2A8 AddressOfField50(object) (C++ library): object + 0x50 (only reached through a vtable).
#include "ps2x_decomp.h"
namespace fn_0029c2a8 {
PS2X_DECOMP(0x29C2A8, AddressOfField50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, arg(ctx, 0) + 0x50u);
}
} // namespace fn_0029c2a8

// ===== 0x29C2B0 InitStaticObject735ED0 (was 0029c2b0_InitStaticObject735ED0.cpp) =====
// 0x29C2B0 InitStaticObject735ED0(): the first time (word at 0x735ED0 still 0) runs the constructor 0x29C580() and registers 0x735ED0 with
// 0x1FAC18(0x735ED0, 0x6ADA60, 0x6B41C8) (its destructor); returns 0x735ED0.
#include "ps2x_decomp.h"
namespace fn_0029c2b0 {
PS2X_DECOMP(0x29C2B0, InitStaticObject735ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kObject = 0x735ED0u;
    const uint32_t word = g.ld32(kObject);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, word);
    if (word == 0)
    {
        call(rdram, ctx, runtime, 0x29C580u);
        call(rdram, ctx, runtime, 0x1FAC18u, {kObject, 0x6ADA60u, 0x6B41C8u});
    }
    return ret(ctx, kObject);
}
} // namespace fn_0029c2b0

// ===== 0x29C300 Return1_29C300 (was 0029c300_Return1_29C300.cpp) =====
// 0x29C300 Return1(): returns 1 (a C++ library virtual).
#include "ps2x_decomp.h"
namespace fn_0029c300 {
PS2X_DECOMP(0x29C300, Return1_29C300, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 1);
}
} // namespace fn_0029c300

// ===== 0x29C308 SetField08_29C308 (was 0029c308_SetField08_29C308.cpp) =====
// 0x29C308 SetField08(object, value) (C++ library): object->+0x08 = value; returns nothing.
#include "ps2x_decomp.h"
namespace fn_0029c308 {
PS2X_DECOMP(0x29C308, SetField08_29C308, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x08u, arg(ctx, 1));
    return retVoid(ctx);
}
} // namespace fn_0029c308

// ===== 0x29C310 ReturnSelf_29C310 (was 0029c310_ReturnSelf_29C310.cpp) =====
// 0x29C310 ReturnSelf(object): returns its first argument unchanged (the whole 64-bit register, as daddu copies it).
#include "ps2x_decomp.h"
namespace fn_0029c310 {
PS2X_DECOMP(0x29C310, ReturnSelf_29C310, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_0029c310

// ===== 0x29C318 IosClearBits (was 0029c318_IosClearBits.cpp) =====
// 0x29C318 IosClearBits(ios, bits) (C++ library): _state (+0x1A) &= ~bits; returns the new state.
#include "ps2x_decomp.h"
namespace fn_0029c318 {
PS2X_DECOMP(0x29C318, IosClearBits, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t notBits = ~arg(ctx, 1);
    setReg(ctx, 5, notBits);
    const uint32_t state = g.ld8(ios + 0x1Au) & notBits;
    g.st8(ios + 0x1Au, static_cast<uint8_t>(state));
    return ret(ctx, state);
}
} // namespace fn_0029c318

// ===== 0x29C330 Call29B3C8With1 (was 0029c330_Call29B3C8With1.cpp) =====
// 0x29C330 Call29B3C8With1() (C++ library): calls 0x29B3C8(1) and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029c330 {
PS2X_DECOMP(0x29C330, Call29B3C8With1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 4, 1);
    call(rdram, ctx, runtime, 0x29B3C8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029c330

// ===== 0x29C350 IosSetRdbuf (was 0029c350_IosSetRdbuf.cpp) =====
// 0x29C350 IosSetRdbuf(ios, sb) (C++ library): rdbuf(sb), sets _strbuf (+0) and the state (+0x1A) to badbit (4) when
// sb is null, else 0; returns the old streambuf.
#include "ps2x_decomp.h"
namespace fn_0029c350 {
PS2X_DECOMP(0x29C350, IosSetRdbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0), sb = arg(ctx, 1);
    const uint32_t state = (sb == 0 ? 1u : 0u) << 2;
    setReg(ctx, 3, state);
    const uint32_t old = g.ld32(ios);
    g.st32(ios, sb);
    g.st8(ios + 0x1Au, static_cast<uint8_t>(state));
    return ret(ctx, old);
}
} // namespace fn_0029c350

// ===== 0x29C368 IosRdbuf (was 0029c368_IosRdbuf.cpp) =====
// 0x29C368 IosRdbuf(ios) (C++ library): rdbuf(), the stream's streambuf (_strbuf, +0).
#include "ps2x_decomp.h"
namespace fn_0029c368 {
PS2X_DECOMP(0x29C368, IosRdbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0)));
}
} // namespace fn_0029c368

// ===== 0x29C370 IosSetExceptions (was 0029c370_IosSetExceptions.cpp) =====
// 0x29C370 IosSetExceptions(ios, mask) (C++ library): exceptions(mask), stores the byte _exceptions (+0x1B).
#include "ps2x_decomp.h"
namespace fn_0029c370 {
PS2X_DECOMP(0x29C370, IosSetExceptions, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st8(arg(ctx, 0) + 0x1Bu, static_cast<uint8_t>(arg(ctx, 1)));
    return retVoid(ctx);
}
} // namespace fn_0029c370

// ===== 0x29C378 IosExceptions (was 0029c378_IosExceptions.cpp) =====
// 0x29C378 IosExceptions(ios) (C++ library): exceptions(), the byte _exceptions (+0x1B).
#include "ps2x_decomp.h"
namespace fn_0029c378 {
PS2X_DECOMP(0x29C378, IosExceptions, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Bu));
}
} // namespace fn_0029c378

// ===== 0x29C380 IosFail (was 0029c380_IosFail.cpp) =====
// 0x29C380 IosFail(ios) (C++ library): fail(), failbit | badbit: _state (+0x1A) & 0x6.
#include "ps2x_decomp.h"
namespace fn_0029c380 {
PS2X_DECOMP(0x29C380, IosFail, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au) & 0x6u);
}
} // namespace fn_0029c380

// ===== 0x29C390 IosOperatorVoidPtr (was 0029c390_IosOperatorVoidPtr.cpp) =====
// 0x29C390 IosOperatorVoidPtr(ios) (C++ library): operator void*(), 0 when failbit or badbit is set (_state + 0x1A
// & 6), else -1.
#include "ps2x_decomp.h"
namespace fn_0029c390 {
PS2X_DECOMP(0x29C390, IosOperatorVoidPtr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t failed = g.ld8(arg(ctx, 0) + 0x1Au) & 6u;
    setReg(ctx, 3, failed);
    return ret(ctx, failed ? 0u : 0xFFFFFFFFu);
}
} // namespace fn_0029c390

// ===== 0x29C3A8 IosRdstate (was 0029c3a8_IosRdstate.cpp) =====
// 0x29C3A8 IosRdstate(ios) (C++ library): rdstate(), the byte _state (+0x1A).
#include "ps2x_decomp.h"
namespace fn_0029c3a8 {
PS2X_DECOMP(0x29C3A8, IosRdstate, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au));
}
} // namespace fn_0029c3a8

// ===== 0x29C3B0 IosBad (was 0029c3b0_IosBad.cpp) =====
// 0x29C3B0 IosBad(ios) (C++ library): bad(), badbit: _state (+0x1A) & 0x4.
#include "ps2x_decomp.h"
namespace fn_0029c3b0 {
PS2X_DECOMP(0x29C3B0, IosBad, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au) & 0x4u);
}
} // namespace fn_0029c3b0

// ===== 0x29C3C0 IosOperatorNot (was 0029c3c0_IosOperatorNot.cpp) =====
// 0x29C3C0 IosOperatorNot(ios) (C++ library): operator!(), the same test as fail(): _state (+0x1A) & 0x6.
#include "ps2x_decomp.h"
namespace fn_0029c3c0 {
PS2X_DECOMP(0x29C3C0, IosOperatorNot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au) & 0x6u);
}
} // namespace fn_0029c3c0

// ===== 0x29C3D0 IosEof (was 0029c3d0_IosEof.cpp) =====
// 0x29C3D0 IosEof(ios) (C++ library): eof(), eofbit: _state (+0x1A) & 0x1.
#include "ps2x_decomp.h"
namespace fn_0029c3d0 {
PS2X_DECOMP(0x29C3D0, IosEof, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au) & 0x1u);
}
} // namespace fn_0029c3d0

// ===== 0x29C3E0 IosGood (was 0029c3e0_IosGood.cpp) =====
// 0x29C3E0 IosGood(ios) (C++ library): good(), 1 when no state bit (+0x1A) is set.
#include "ps2x_decomp.h"
namespace fn_0029c3e0 {
PS2X_DECOMP(0x29C3E0, IosGood, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Au) == 0 ? 1u : 0u);
}
} // namespace fn_0029c3e0

// ===== 0x29C3F0 IosSetBits_29C3F0 (was 0029c3f0_IosSetBits_29C3F0.cpp) =====
// 0x29C3F0 IosSetBits(ios, bits) (C++ library): setstate, _state (+0x1A) |= bits; returns the new state (the whole
// or of the byte and bits).
#include "ps2x_decomp.h"
namespace fn_0029c3f0 {
PS2X_DECOMP(0x29C3F0, IosSetBits_29C3F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t state = g.ld8(ios + 0x1Au) | arg(ctx, 1);
    g.st8(ios + 0x1Au, static_cast<uint8_t>(state));
    return ret(ctx, state);
}
} // namespace fn_0029c3f0

// ===== 0x29C400 IosSetBits_29C400 (was 0029c400_IosSetBits_29C400.cpp) =====
// 0x29C400 IosSetBits(ios, bits) (C++ library): setstate, _state (+0x1A) |= bits; returns the new state (the whole
// or of the byte and bits).
#include "ps2x_decomp.h"
namespace fn_0029c400 {
PS2X_DECOMP(0x29C400, IosSetBits_29C400, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t state = g.ld8(ios + 0x1Au) | arg(ctx, 1);
    g.st8(ios + 0x1Au, static_cast<uint8_t>(state));
    return ret(ctx, state);
}
} // namespace fn_0029c400

// ===== 0x29C410 IosClear (was 0029c410_IosClear.cpp) =====
// 0x29C410 IosClear(ios, state) (C++ library): clear(state), _state (+0x1A) = state, plus badbit (4) when there is
// no streambuf (+0); returns the streambuf.
#include "ps2x_decomp.h"
namespace fn_0029c410 {
PS2X_DECOMP(0x29C410, IosClear, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    uint32_t state = arg(ctx, 1);
    const uint32_t sb = g.ld32(ios);
    if (sb == 0)
        state |= 4u;
    setReg(ctx, 5, state);
    g.st8(ios + 0x1Au, static_cast<uint8_t>(state));
    return ret(ctx, sb);
}
} // namespace fn_0029c410

// ===== 0x29C428 DoNothing_29C428 (was 0029c428_DoNothing_29C428.cpp) =====
// 0x29C428 DoNothing(): an empty function (a C++ library virtual that does nothing).
#include "ps2x_decomp.h"
namespace fn_0029c428 {
PS2X_DECOMP(0x29C428, DoNothing_29C428, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    return retVoid(ctx);
}
} // namespace fn_0029c428

// ===== 0x29C430 IosSetWidth (was 0029c430_IosSetWidth.cpp) =====
// 0x29C430 IosSetWidth(ios, width) (C++ library): width(w), sets _width (+8) and returns the old one.
#include "ps2x_decomp.h"
namespace fn_0029c430 {
PS2X_DECOMP(0x29C430, IosSetWidth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t old = g.ld32(ios + 8u);
    g.st32(ios + 8u, arg(ctx, 1));
    return ret(ctx, old);
}
} // namespace fn_0029c430

// ===== 0x29C440 IosWidth (was 0029c440_IosWidth.cpp) =====
// 0x29C440 IosWidth(ios) (C++ library): width(), _width (+8).
#include "ps2x_decomp.h"
namespace fn_0029c440 {
PS2X_DECOMP(0x29C440, IosWidth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 8u));
}
} // namespace fn_0029c440

// ===== 0x29C448 IosUnsetf (was 0029c448_IosUnsetf.cpp) =====
// 0x29C448 IosUnsetf(ios, mask) (C++ library): unsetf(mask), the 64-bit _flags (+0x10) &= ~mask (the whole a1
// register); returns the old flags.
#include "ps2x_decomp.h"
namespace fn_0029c448 {
PS2X_DECOMP(0x29C448, IosUnsetf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t old = g.ld64(ios + 0x10u);
    const uint64_t flags = old & ~reg64(ctx, 5);
    setReg64(ctx, 5, flags);
    g.st64(ios + 0x10u, flags);
    setReg64(ctx, 2, old);
    return retVoid(ctx);
}
} // namespace fn_0029c448

// ===== 0x29C460 IosSetfMasked (was 0029c460_IosSetfMasked.cpp) =====
// 0x29C460 IosSetfMasked(ios, bits, mask) (C++ library): setf(bits, mask), the 64-bit flags (+0x10) = (flags & ~mask)
// | (bits & mask), whole registers; returns the old flags.
#include "ps2x_decomp.h"
namespace fn_0029c460 {
PS2X_DECOMP(0x29C460, IosSetfMasked, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t mask = reg64(ctx, 6);
    const uint64_t bits = reg64(ctx, 5) & mask;
    const uint64_t old = g.ld64(ios + 0x10u);
    const uint64_t flags = (old & ~mask) | bits;
    setReg64(ctx, 5, bits);
    setReg64(ctx, 3, flags);
    g.st64(ios + 0x10u, flags);
    setReg64(ctx, 2, old);
    return retVoid(ctx);
}
} // namespace fn_0029c460

// ===== 0x29C480 IosSetf (was 0029c480_IosSetf.cpp) =====
// 0x29C480 IosSetf(ios, bits) (C++ library): setf(bits), the 64-bit _flags (+0x10) |= bits (the whole a1
// register); returns the old flags.
#include "ps2x_decomp.h"
namespace fn_0029c480 {
PS2X_DECOMP(0x29C480, IosSetf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t old = g.ld64(ios + 0x10u);
    const uint64_t flags = old | reg64(ctx, 5);
    setReg64(ctx, 5, flags);
    g.st64(ios + 0x10u, flags);
    setReg64(ctx, 2, old);
    return retVoid(ctx);
}
} // namespace fn_0029c480

// ===== 0x29C490 IosSetPrecision (was 0029c490_IosSetPrecision.cpp) =====
// 0x29C490 IosSetPrecision(ios, n) (C++ library): precision(n), stores n & 0xFFFF as the word _precision (+0x1C);
// returns the low halfword of the old one.
#include "ps2x_decomp.h"
namespace fn_0029c490 {
PS2X_DECOMP(0x29C490, IosSetPrecision, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t n = arg(ctx, 1) & 0xFFFFu;
    setReg(ctx, 5, n);
    const uint32_t old = g.ld16(ios + 0x1Cu);
    g.st32(ios + 0x1Cu, n);
    return ret(ctx, old);
}
} // namespace fn_0029c490

// ===== 0x29C4A0 IosPrecision (was 0029c4a0_IosPrecision.cpp) =====
// 0x29C4A0 IosPrecision(ios) (C++ library): precision(), _precision (+0x1C).
#include "ps2x_decomp.h"
namespace fn_0029c4a0 {
PS2X_DECOMP(0x29C4A0, IosPrecision, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x1Cu));
}
} // namespace fn_0029c4a0

// ===== 0x29C4A8 IosSetFlags (was 0029c4a8_IosSetFlags.cpp) =====
// 0x29C4A8 IosSetFlags(ios, flags) (C++ library): flags(f), sets the 64-bit _flags (+0x10) to the whole a1 register
// and returns the old ones.
#include "ps2x_decomp.h"
namespace fn_0029c4a8 {
PS2X_DECOMP(0x29C4A8, IosSetFlags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint64_t old = g.ld64(ios + 0x10u);
    g.st64(ios + 0x10u, reg64(ctx, 5));
    setReg64(ctx, 2, old);
    return retVoid(ctx);
}
} // namespace fn_0029c4a8

// ===== 0x29C4B8 IosFlags (was 0029c4b8_IosFlags.cpp) =====
// 0x29C4B8 IosFlags(ios) (C++ library): flags(), the 64-bit _flags (+0x10).
#include "ps2x_decomp.h"
namespace fn_0029c4b8 {
PS2X_DECOMP(0x29C4B8, IosFlags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, g.ld64(arg(ctx, 0) + 0x10u));
    return retVoid(ctx);
}
} // namespace fn_0029c4b8

// ===== 0x29C4C0 IosSetFill (was 0029c4c0_IosSetFill.cpp) =====
// 0x29C4C0 IosSetFill(ios, ch) (C++ library): fill(c), sets the halfword _fill (+0x18) and returns the old one
// (sign-extended, lh).
#include "ps2x_decomp.h"
namespace fn_0029c4c0 {
PS2X_DECOMP(0x29C4C0, IosSetFill, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const int16_t old = static_cast<int16_t>(g.ld16(ios + 0x18u));
    g.st16(ios + 0x18u, static_cast<uint16_t>(arg(ctx, 1)));
    return ret(ctx, static_cast<uint32_t>(static_cast<int32_t>(old)));
}
} // namespace fn_0029c4c0

// ===== 0x29C4D0 IosFill (was 0029c4d0_IosFill.cpp) =====
// 0x29C4D0 IosFill(ios) (C++ library): fill(), the halfword _fill (+0x18), sign-extended (lh).
#include "ps2x_decomp.h"
namespace fn_0029c4d0 {
PS2X_DECOMP(0x29C4D0, IosFill, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int16_t fill = static_cast<int16_t>(g.ld16(arg(ctx, 0) + 0x18u));
    return ret(ctx, static_cast<uint32_t>(static_cast<int32_t>(fill)));
}
} // namespace fn_0029c4d0

// ===== 0x29C4D8 IosSetTie (was 0029c4d8_IosSetTie.cpp) =====
// 0x29C4D8 IosSetTie(ios, stream) (C++ library): tie(os), sets _tie (+4) and returns the old one.
#include "ps2x_decomp.h"
namespace fn_0029c4d8 {
PS2X_DECOMP(0x29C4D8, IosSetTie, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t old = g.ld32(ios + 4u);
    g.st32(ios + 4u, arg(ctx, 1));
    return ret(ctx, old);
}
} // namespace fn_0029c4d8

// ===== 0x29C4E8 IosTie (was 0029c4e8_IosTie.cpp) =====
// 0x29C4E8 IosTie(ios) (C++ library): tie(), _tie (+4).
#include "ps2x_decomp.h"
namespace fn_0029c4e8 {
PS2X_DECOMP(0x29C4E8, IosTie, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 4u));
}
} // namespace fn_0029c4e8

// ===== 0x29C4F0 GetStatic735EB0 (was 0029c4f0_GetStatic735EB0.cpp) =====
// 0x29C4F0 GetStatic735EB0(): the object at 0x735EB0, set up on first use: if its first word is still 0, makes sure
// 0x6B41D0 is set up (0x29C540) and runs 0x1FAC18(0x735EB0, 0x6ADA70, 0x6B41D0). Returns 0x735EB0.
#include "ps2x_decomp.h"
namespace fn_0029c4f0 {
PS2X_DECOMP(0x29C4F0, GetStatic735EB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = 0x735EB0u;
    setReg(ctx, 3, 0x730000u);
    const uint32_t first = g.ld32(object);
    setReg(ctx, 2, first);
    if (first == 0)
    {
        call(rdram, ctx, runtime, 0x29C540u);
        call(rdram, ctx, runtime, 0x1FAC18u, {object, 0x6ADA70u, 0x6B41D0u});
    }
    ret(ctx, object);
}
} // namespace fn_0029c4f0

// ===== 0x29C540 GetStatic6B41D0 (was 0029c540_GetStatic6B41D0.cpp) =====
// 0x29C540 GetStatic6B41D0(): the object at 0x6B41D0, set up on first use: if its first word is still 0, runs
// 0x1FAC38(0x6B41D0, 0x6ADA78). Returns 0x6B41D0.
#include "ps2x_decomp.h"
namespace fn_0029c540 {
PS2X_DECOMP(0x29C540, GetStatic6B41D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = 0x6B41D0u;
    setReg(ctx, 3, 0x6B0000u);
    const uint32_t first = g.ld32(object);
    setReg(ctx, 2, first);
    if (first == 0)
        call(rdram, ctx, runtime, 0x1FAC38u, {object, 0x6ADA78u});
    ret(ctx, object);
}
} // namespace fn_0029c540

// ===== 0x29C580 GetStatic6B41C8 (was 0029c580_GetStatic6B41C8.cpp) =====
// 0x29C580 GetStatic6B41C8(): the object at 0x6B41C8, set up on first use: if its first word is still 0, runs
// 0x1FAC38(0x6B41C8, 0x6ADA88). Returns 0x6B41C8.
#include "ps2x_decomp.h"
namespace fn_0029c580 {
PS2X_DECOMP(0x29C580, GetStatic6B41C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = 0x6B41C8u;
    setReg(ctx, 3, 0x6B0000u);
    const uint32_t first = g.ld32(object);
    setReg(ctx, 2, first);
    if (first == 0)
        call(rdram, ctx, runtime, 0x1FAC38u, {object, 0x6ADA88u});
    ret(ctx, object);
}
} // namespace fn_0029c580

// ===== 0x29C5C0 IoUnlinkFile (was 0029c5c0_IoUnlinkFile.cpp) =====
// 0x29C5C0 IoUnlinkFile(fp) (libio _IO_un_link): when the file is linked (flag 0x80), takes it out of the list of all
// files at 0x682C10 (chain at +0x34) and clears the flag.
#include "ps2x_decomp.h"
namespace fn_0029c5c0 {
PS2X_DECOMP(0x29C5C0, IoUnlinkFile, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kListAll = 0x682C10u;
    const uint32_t fp = arg(ctx, 0);
    const uint32_t flags = g.ld32(fp);
    setReg(ctx, 6, flags);
    setReg(ctx, 3, 0x680000u);
    if ((flags & 0x80u) == 0)
        return ret(ctx, 0);
    uint32_t cur = g.ld32(kListAll);
    setReg(ctx, 5, kListAll);
    if (cur != 0)
    {
        if (cur == fp)
            g.st32(kListAll, g.ld32(fp + 0x34u));
        else
        {
            uint32_t prev = cur; // v1
            for (;;)
            {
                cur = g.ld32(prev + 0x34u);
                setReg(ctx, 5, prev + 0x34u);
                setReg(ctx, 3, prev);
                if (cur == 0)
                    break;
                if (cur == fp)
                {
                    g.st32(prev + 0x34u, g.ld32(fp + 0x34u));
                    break;
                }
                prev = cur;
            }
        }
    }
    const uint32_t cleared = flags & ~0x80u;
    g.st32(fp, cleared);
    return ret(ctx, cleared);
}
} // namespace fn_0029c5c0

// ===== 0x29C620 IoLinkIn (was 0029c620_IoLinkIn.cpp) =====
// 0x29C620 IoLinkIn(fp) (libio _IO_link_in): if the file is not linked yet (flag 0x80), marks it and puts it at the
// head of the list of all files at 0x682C10 (its chain at +0x34).
#include "ps2x_decomp.h"
namespace fn_0029c620 {
PS2X_DECOMP(0x29C620, IoLinkIn, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kListAll = 0x682C10u;
    const uint32_t fp = arg(ctx, 0);
    const uint32_t flags = g.ld32(fp);
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 3, flags);
    setReg(ctx, 2, 0x680000u);
    if (flags & 0x80u)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t head = g.ld32(kListAll);
    g.st32(kListAll, fp);
    g.st32(fp, flags | 0x80u);
    g.st32(fp + 0x34u, head);
    setReg(ctx, 3, flags | 0x80u);
    setReg(ctx, 4, head);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029c620

// ===== 0x29C650 IoLeastMarkerDelta (was 0029c650_IoLeastMarkerDelta.cpp) =====
// 0x29C650 IoLeastMarkerDelta(sb) (libio _IO_least_marker): the smallest position among the read pointer - start
// (+8 - +0xC) and every marker's position (+8) in the chain at +0x30.
#include "ps2x_decomp.h"
namespace fn_0029c650 {
PS2X_DECOMP(0x29C650, IoLeastMarkerDelta, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 8u), base = g.ld32(sb + 0xCu);
    uint32_t marker = g.ld32(sb + 0x30u);
    int32_t least = static_cast<int32_t>(gptr - base);
    setReg(ctx, 3, gptr);
    while (marker != 0)
    {
        const int32_t pos = static_cast<int32_t>(g.ld32(marker + 8u));
        marker = g.ld32(marker);
        setReg(ctx, 3, static_cast<uint32_t>(pos));
        if (pos < least)
            least = pos;
    }
    setReg(ctx, 4, 0);
    setReg(ctx, 5, static_cast<uint32_t>(least));
    return ret(ctx, static_cast<uint32_t>(least));
}
} // namespace fn_0029c650

// ===== 0x29C698 SwapBuffersOff (was 0029c698_SwapBuffersOff.cpp) =====
// 0x29C698 SwapBuffersOff(obj): swaps the buffer fields back and clears flag 0x100 in obj+0; returns the flags.
#include "ps2x_decomp.h"
namespace fn_0029c698 {
PS2X_DECOMP(0x29C698, SwapBuffersOff, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 8);
    const uint32_t t2 = g.ld32(obj + 0x2C);
    const uint32_t t3 = g.ld32(obj);
    g.st32(obj + 0x2C, t1);
    const uint32_t t4 = g.ld32(obj + 0x24);
    const uint32_t t5 = g.ld32(obj + 0xC);
    g.st32(obj + 4, t4);
    g.st32(obj, t3 & 0xFFFFFEFFu);
    g.st32(obj + 8, t2);
    g.st32(obj + 0x24, t5);
    g.st32(obj + 0xC, t4);
    ret(ctx, t3 & 0xFFFFFEFFu);
}
} // namespace fn_0029c698

// ===== 0x29C6D0 SwapBuffersOn (was 0029c6d0_SwapBuffersOn.cpp) =====
// 0x29C6D0 SwapBuffersOn(obj): swaps two pairs of buffer fields and sets flag 0x100 in obj+0; returns the flags.
#include "ps2x_decomp.h"
namespace fn_0029c6d0 {
PS2X_DECOMP(0x29C6D0, SwapBuffersOn, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 8);
    const uint32_t t2 = g.ld32(obj + 0x2C);
    const uint32_t t3 = g.ld32(obj);
    g.st32(obj + 0x2C, t1);
    const uint32_t t4 = g.ld32(obj + 0xC);
    const uint32_t t5 = g.ld32(obj + 0x24);
    g.st32(obj + 4, t2);
    g.st32(obj, t3 | 0x100u);
    g.st32(obj + 0xC, t5);
    g.st32(obj + 0x24, t4);
    g.st32(obj + 8, t2);
    ret(ctx, t3 | 0x100u);
}
} // namespace fn_0029c6d0

// ===== 0x29C708 IoSwitchToGetMode (was 0029c708_IoSwitchToGetMode.cpp) =====
// 0x29C708 IoSwitchToGetMode(fp) (C++ library, libio _IO_switch_to_get_mode): flushes pending output first (write
// pointer +0x14 above write base +0x10: virtual overflow(fp, EOF), jump table +0x50 slot +0x14; EOF returns -1).
// Then the get area starts again at the write pointer: eback (+0xC) = the save area's base (+0x28) when reading
// from the backup area (flags +0 & 0x100), else the buffer base (+0x1C) with read end (+8) raised to the write
// pointer if below it; gptr (+4), write base, write end (+0x18) and write pointer all become the write pointer and
// _IO_CURRENTLY_PUTTING (0x800) is cleared. Returns 0.
#include "ps2x_decomp.h"
namespace fn_0029c708 {
PS2X_DECOMP(0x29C708, IoSwitchToGetMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t fpReg = reg64(ctx, 4);
    const uint32_t fp = static_cast<uint32_t>(fpReg);
    if (g.ld32(fp + 0x10u) < g.ld32(fp + 0x14u))
    {
        const uint32_t jumpTable = g.ld32(fp + 0x50u);
        setReg64(ctx, 4, fpReg);
        setReg64(ctx, 5, ~0ull);
        call(rdram, ctx, runtime, g.ld32(jumpTable + 0x14u));
        if (reg64(ctx, 2) == ~0ull)
            return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t writePtr = g.ld32(fp + 0x14u);
    const uint32_t flags = g.ld32(fp);
    if (flags & 0x100u)
        g.st32(fp + 0xCu, g.ld32(fp + 0x28u));
    else
    {
        const uint32_t base = g.ld32(fp + 0x1Cu);
        const bool raise = g.ld32(fp + 8u) < writePtr;
        g.st32(fp + 0xCu, base);
        if (raise)
            g.st32(fp + 8u, writePtr);
        setReg(ctx, 3, base);
    }
    g.st32(fp + 0x10u, writePtr);
    g.st32(fp + 4u, writePtr);
    g.st32(fp, flags & ~0x800u);
    g.st32(fp + 0x18u, writePtr);
    g.st32(fp + 0x14u, writePtr);
    setReg(ctx, 4, writePtr);
    setReg(ctx, 5, flags);
    return ret(ctx, 0);
}
} // namespace fn_0029c708

// ===== 0x29C7B8 FilebufReleaseBuffer (was 0029c7b8_FilebufReleaseBuffer.cpp) =====
// 0x29C7B8 FilebufReleaseBuffer(fb) (C++ library): if flag 0x100 of fb's first word is set, 0x29C698(fb) first;
// then frees the buffer at +0x24 (0x315218) and clears +0x28, +0x24 and +0x2C. Returns what the free returns.
#include "ps2x_decomp.h"
namespace fn_0029c7b8 {
PS2X_DECOMP(0x29C7B8, FilebufReleaseBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0);
    const uint32_t flagged = g.ld32(fb) & 0x100u;
    setReg(ctx, 2, flagged);
    if (flagged != 0)
        call(rdram, ctx, runtime, 0x29C698u);
    call(rdram, ctx, runtime, 0x315218u, {g.ld32(fb + 0x24u)});
    g.st32(fb + 0x28u, 0);
    g.st32(fb + 0x24u, 0);
    g.st32(fb + 0x2Cu, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029c7b8

// ===== 0x29C808 JumpTableCall14 (was 0029c808_JumpTableCall14.cpp) =====
// 0x29C808 JumpTableCall14(obj, ...): calls the function at +0x14 of obj's jump table (the pointer at obj+0x50)
// with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029c808 {
PS2X_DECOMP(0x29C808, JumpTableCall14, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t table = g.ld32(arg(ctx, 0) + 0x50u);
    const uint32_t fn = g.ld32(table + 0x14u);
    setReg(ctx, 3, table);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029c808

// ===== 0x29C830 IoSaveForBackup29C830 (was 0029c830_IoSaveForBackup29C830.cpp) =====
// 0x29C830 IoSaveForBackup29C830(fp) (C library, save_for_backup): keeps the bytes the stream's markers still need.
// least = 0x29C650(fp) (the lowest marker offset, negative when it reaches into the old backup area); needed =
// (egptr +8 - eback +0xC) - least. A backup area (+0x24 base, +0x2C end) too small is replaced by a new one of
// needed + 100 bytes (malloc 0x3151C8, -1 when it fails; the old one freed by 0x315218) holding the old backup tail
// and the get area; else the bytes are moved inside it (0x3123F8 memmove / 0x1D7F70 memcpy). +0x28 = base + the free
// room in front, and each marker (+0x30 list, +0 next) has its offset (+8) moved down by the get area's size.
// Returns 0.
#include "ps2x_decomp.h"
namespace fn_0029c830 {
PS2X_DECOMP(0x29C830, IoSaveForBackup29C830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t fp = arg(ctx, 0);
    const int32_t least = static_cast<int32_t>(call(rdram, ctx, runtime, 0x29C650u, {fp}));
    const uint32_t eback = g.ld32(fp + 0xCu), backupEnd = g.ld32(fp + 0x2Cu), backupBase = g.ld32(fp + 0x24u);
    const int32_t needed = static_cast<int32_t>(g.ld32(fp + 8u) - eback) - least;
    const int32_t have = static_cast<int32_t>(backupEnd - backupBase);
    uint32_t base, room;
    if (have < needed)
    {
        room = 100;
        // a1-t0 as the game's loads leave them (the malloc call sees them)
        const uint32_t area = call(rdram, ctx, runtime, 0x3151C8u,
                                   {static_cast<uint32_t>(needed) + 100u, eback, static_cast<uint32_t>(have),
                                    g.ld32(fp + 8u), backupEnd});
        if (area == 0)
            return ret(ctx, 0xFFFFFFFFu);
        const uint32_t start = area + 100u;
        if (least < 0)
        {
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {start, g.ld32(fp + 0x2Cu) + static_cast<uint32_t>(least), static_cast<uint32_t>(-least)});
            const uint32_t from = g.ld32(fp + 0xCu);
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {start - static_cast<uint32_t>(least), from, g.ld32(fp + 8u) - from});
        }
        else
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {start, g.ld32(fp + 0xCu) + static_cast<uint32_t>(least), static_cast<uint32_t>(needed)});
        const uint32_t old = g.ld32(fp + 0x24u);
        if (old != 0)
            call(rdram, ctx, runtime, 0x315218u, {old});
        g.st32(fp + 0x2Cu, start + static_cast<uint32_t>(needed));
        g.st32(fp + 0x24u, area);
        base = area;
    }
    else
    {
        room = static_cast<uint32_t>(have - needed);
        if (least < 0)
        {
            call(rdram, ctx, runtime, 0x3123F8u,
                 {backupBase + room, backupEnd + static_cast<uint32_t>(least), static_cast<uint32_t>(-least)});
            const uint32_t from = g.ld32(fp + 0xCu);
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {g.ld32(fp + 0x24u) + room - static_cast<uint32_t>(least), from, g.ld32(fp + 8u) - from});
        }
        else if (needed > 0)
            call(rdram, ctx, runtime, 0x1D7F70u,
                 {backupBase + room, eback + static_cast<uint32_t>(least), static_cast<uint32_t>(needed)});
        else
            setReg(ctx, 6, static_cast<uint32_t>(needed));
        base = g.ld32(fp + 0x24u);
    }
    const uint32_t shift = g.ld32(fp + 8u) - g.ld32(fp + 0xCu);
    setReg(ctx, 7, g.ld32(fp + 8u));
    setReg(ctx, 5, g.ld32(fp + 0xCu));
    setReg(ctx, 4, base);
    setReg(ctx, 3, shift);
    g.st32(fp + 0x28u, base + room);
    uint32_t marker = g.ld32(fp + 0x30u);
    while (marker != 0)
    {
        g.st32(marker + 8u, g.ld32(marker + 8u) - shift);
        marker = g.ld32(marker);
    }
    setReg(ctx, 6, 0);
    return ret(ctx, 0);
}
} // namespace fn_0029c830

// ===== 0x29C9D0 StreambufUnderflow (was 0029c9d0_StreambufUnderflow.cpp) =====
// 0x29C9D0 StreambufUnderflow(buffer) (C++ library): __underflow(): the next character without taking it, or -1.
// A buffer still putting (flag 0x800) switches to getting first (0x29C708; -1 fails); the get area's next character
// when there is one; a buffer reading its backup area (flag 0x100) goes back to the main area (0x29C698) and tries
// again; then, with markers (+0x30), saves what they need (0x29C830; non-zero fails), or without them frees any
// backup area (+0x24, 0x29C7B8); and last asks the buffer's own underflow (vtable +0x50, slot +0x1C).
#include "ps2x_decomp.h"
namespace fn_0029c9d0 {
PS2X_DECOMP(0x29C9D0, StreambufUnderflow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t buffer = arg(ctx, 0);
    if (g.ld32(buffer) & 0x800u)
    {
        if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x29C708u)) == -1)
            return ret(ctx, 0xFFFFFFFFu);
    }
    uint32_t next = g.ld32(buffer + 4u);
    if (next < g.ld32(buffer + 8u))
        return ret(ctx, g.ld8(next));
    if (g.ld32(buffer) & 0x100u)
    {
        call(rdram, ctx, runtime, 0x29C698u, {buffer});
        next = g.ld32(buffer + 4u);
        if (next < g.ld32(buffer + 8u))
            return ret(ctx, g.ld8(next));
    }
    if (g.ld32(buffer + 0x30u) != 0)
    {
        if (call(rdram, ctx, runtime, 0x29C830u, {buffer}) != 0)
            return ret(ctx, 0xFFFFFFFFu);
    }
    else if (g.ld32(buffer + 0x24u) != 0)
        call(rdram, ctx, runtime, 0x29C7B8u, {buffer});
    call(rdram, ctx, runtime, g.ld32(g.ld32(buffer + 0x50u) + 0x1Cu), {buffer});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029c9d0

// ===== 0x29CAA0 StreambufUflow29CAA0 (was 0029caa0_StreambufUflow29CAA0.cpp) =====
// 0x29CAA0 StreambufUflow29CAA0(sb) (C++ library, libio __uflow): flag 0x800 (currently putting) first switches to
// get mode (0x29C708; -1 = return -1). A byte below the get end (+4 < +8) is taken and returned. Else, in backup mode
// (flag 0x100) 0x29C698 switches back to the main area and a byte there is taken. Else markers (+0x30) are saved
// (0x29C830; non-zero = return -1), or a save area (+0x24) is freed (0x29C7B8), and the stream's own uflow (vtable
// +0x50, slot +0x24) gives the result.
#include "ps2x_decomp.h"
namespace fn_0029caa0 {
PS2X_DECOMP(0x29CAA0, StreambufUflow29CAA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame
    const uint32_t sb = arg(ctx, 0);
    const auto take = [&]() -> bool {
        const uint32_t at = g.ld32(sb + 4u);
        if (!(at < g.ld32(sb + 8u)))
            return false;
        const uint32_t c = g.ld8(at);
        g.st32(sb + 4u, at + 1u);
        setReg(ctx, 3, at + 1u);
        setReg(ctx, 2, c);
        return true;
    };
    if (g.ld32(sb) & 0x800u)
    {
        if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x29C708u, {})) == -1)
            return ret(ctx, 0xFFFFFFFFu);
    }
    if (take())
        return retVoid(ctx);
    if (g.ld32(sb) & 0x100u)
    {
        call(rdram, ctx, runtime, 0x29C698u, {sb});
        if (take())
            return retVoid(ctx);
    }
    if (g.ld32(sb + 0x30u) != 0)
    {
        if (call(rdram, ctx, runtime, 0x29C830u, {sb}) != 0)
            return ret(ctx, 0xFFFFFFFFu);
    }
    else if (g.ld32(sb + 0x24u) != 0)
        call(rdram, ctx, runtime, 0x29C7B8u, {sb});
    const uint32_t vtable = g.ld32(sb + 0x50u);
    setReg(ctx, 3, vtable);
    call(rdram, ctx, runtime, g.ld32(vtable + 0x24u), {sb});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029caa0

// ===== 0x29CB80 IoSetb (was 0029cb80_IoSetb.cpp) =====
// 0x29CB80 IoSetb(fp, base, end, owned) (C++ library, libio _IO_setb): frees the old buffer (+0x1C) with 0x315218
// free unless it is the user's (flags +0 bit 1, _IO_USER_BUF), sets buffer base (+0x1C) and end (+0x20), and sets
// _IO_USER_BUF when owned is 0, clears it otherwise. Returns the new flags.
#include "ps2x_decomp.h"
namespace fn_0029cb80 {
PS2X_DECOMP(0x29CB80, IoSetb, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t fp = arg(ctx, 0), base = arg(ctx, 1), end = arg(ctx, 2);
    const uint64_t owned = reg64(ctx, 7);
    const uint32_t oldBase = g.ld32(fp + 0x1Cu);
    if (oldBase != 0 && (g.ld32(fp) & 1u) == 0)
        call(rdram, ctx, runtime, 0x315218u, {oldBase});
    const uint32_t flags = g.ld32(fp);
    g.st32(fp + 0x1Cu, base);
    g.st32(fp + 0x20u, end);
    const uint32_t newFlags = owned != 0 ? (flags & ~1u) : (flags | 1u);
    g.st32(fp, newFlags);
    return ret(ctx, newFlags);
}
} // namespace fn_0029cb80

// ===== 0x29CC08 StreambufDoAllocBuf (was 0029cc08_StreambufDoAllocBuf.cpp) =====
// 0x29CC08 StreambufDoAllocBuf(sb) (libio _IO_doallocbuf): nothing when the buffer base (+0x1C) is set; else,
// unless the stream is unbuffered (flags +0 bit 2), asks the stream's doallocate (vtable +0x50, slot +0x64) and
// keeps its buffer when it does not return EOF. Otherwise uses the one-character short buffer: IoSetb(sb, sb+0x4B,
// sb+0x4C, 0), a tail jump.
#include "ps2x_decomp.h"
namespace fn_0029cc08 {
PS2X_DECOMP(0x29CC08, StreambufDoAllocBuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x00), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto restore = [&]() {
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
        setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0x00)));
    };
    const uint64_t sb64 = reg64(ctx, 4);
    const uint32_t sb = static_cast<uint32_t>(sb64);
    setReg64(ctx, 16, sb64);
    const uint32_t base = g.ld32(sb + 0x1Cu);
    if (base != 0)
    {
        restore();
        setReg64(ctx, 2, sext(base));
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t flags = g.ld32(sb);
    setReg64(ctx, 2, flags & 2u);
    if ((flags & 2u) == 0)
    {
        const uint32_t vtable = g.ld32(sb + 0x50u);
        setReg64(ctx, 3, sext(vtable));
        const uint32_t doallocate = g.ld32(vtable + 0x64u);
        setReg64(ctx, 2, sext(doallocate));
        const uint32_t result = call(rdram, ctx, runtime, doallocate, {sb});
        setReg64(ctx, 3, ~0ull);
        if (result != 0xFFFFFFFFu)
        {
            restore();
            ctx->pc = reg(ctx, 31);
            return;
        }
    }
    // IoSetb(sb, shortbuf, shortbuf + 1, 0) with the frame already popped
    restore();
    setReg(ctx, 29, frame.oldSp);
    setReg64(ctx, 4, sb64);
    setReg64(ctx, 7, 0);
    setReg64(ctx, 5, sext(sb + 0x4Bu));
    setReg64(ctx, 6, sext(sb + 0x4Cu));
    call(rdram, ctx, runtime, 0x29CB80u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029cc08

// ===== 0x29CC78 StreambufUflow (was 0029cc78_StreambufUflow.cpp) =====
// 0x29CC78 StreambufUflow(sb) (C++ library, streambuf::uflow()): calls underflow (jump table +0x1C); if that gives
// EOF (-1, whole register) returns EOF, otherwise returns the character at gptr (+4, unsigned) and moves gptr on.
#include "ps2x_decomp.h"
namespace fn_0029cc78 {
PS2X_DECOMP(0x29CC78, StreambufUflow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t table = g.ld32(sb + 0x50u);
    const uint32_t underflow = g.ld32(table + 0x1Cu);
    setReg(ctx, 3, table);
    setReg(ctx, 2, underflow);
    call(rdram, ctx, runtime, underflow);
    if (reg64(ctx, 2) == ~0ull)
    {
        setReg(ctx, 3, 0xFFFFFFFFu);
        return ret(ctx, 0xFFFFFFFFu);
    }
    const uint32_t gptr = g.ld32(sb + 4u);
    const uint8_t c = g.ld8(gptr);
    g.st32(sb + 4u, gptr + 1u);
    setReg(ctx, 3, gptr + 1u);
    ret(ctx, c);
}
} // namespace fn_0029cc78

// ===== 0x29CCC8 IoDefaultXsputn29CCC8 (was 0029ccc8_IoDefaultXsputn29CCC8.cpp) =====
// 0x29CCC8 IoDefaultXsputn29CCC8(fp, data, n) (C++ library, libio _IO_default_xsputn): copies data into the put
// area (+0x14 up to +0x18): pieces over 20 bytes with 0x1D7F70 memcpy, shorter ones byte by byte; when the area is
// full the next byte goes through 0x29C808 __overflow (-1 = stop). Returns how many bytes went out.
#include "ps2x_decomp.h"
namespace fn_0029ccc8 {
PS2X_DECOMP(0x29CCC8, IoDefaultXsputn29CCC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t fp = arg(ctx, 0);
    uint32_t data = arg(ctx, 1);
    const uint64_t n = reg64(ctx, 6);
    if (n == 0)
        return ret(ctx, 0);
    uint64_t more = n, piece = 0;
    for (;;)
    {
        const uint32_t ptr = g.ld32(fp + 0x14u);
        const int32_t room = static_cast<int32_t>(g.ld32(fp + 0x18u) - ptr);
        if (room > 0)
        {
            uint32_t count = static_cast<uint32_t>(room);
            if (more < sx(count))
                count = static_cast<uint32_t>(more);
            piece = sx(count);
            if (static_cast<int32_t>(count) > 20)
            {
                call(rdram, ctx, runtime, 0x1D7F70u, {ptr, data, count});
                data += count;
                g.st32(fp + 0x14u, g.ld32(fp + 0x14u) + count);
            }
            else if (static_cast<int32_t>(count) > 0)
            {
                uint32_t to = ptr;
                for (uint32_t i = 0; i < count; ++i)
                    g.st8(to++, g.ld8(data++));
                g.st32(fp + 0x14u, to);
            }
            else
                piece = 0;
            more = sx(static_cast<uint32_t>(more - piece));
        }
        if (more == 0)
            break;
        const uint32_t c = g.ld8(data++);
        if (call(rdram, ctx, runtime, 0x29C808u, {fp, c}) == 0xFFFFFFFFu)
            break;
        more = sx(static_cast<uint32_t>(more) - 1u);
    }
    return ret(ctx, static_cast<uint32_t>(n) - static_cast<uint32_t>(more));
}
} // namespace fn_0029ccc8

// ===== 0x29CE00 JumpTableCall3C (was 0029ce00_JumpTableCall3C.cpp) =====
// 0x29CE00 JumpTableCall3C(obj, ...): calls the function at +0x3C of obj's jump table (the pointer at obj+0x50)
// with the same arguments and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0029ce00 {
PS2X_DECOMP(0x29CE00, JumpTableCall3C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t table = g.ld32(arg(ctx, 0) + 0x50u);
    const uint32_t fn = g.ld32(table + 0x3Cu);
    setReg(ctx, 3, table);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029ce00

// ===== 0x29CE28 IoDefaultXsgetn29CE28 (was 0029ce28_IoDefaultXsgetn29CE28.cpp) =====
// 0x29CE28 IoDefaultXsgetn29CE28(fp, data, n) (C library, _IO_default_xsgetn): copies n bytes out of the get area
// (+4 next, +8 end), up to 20 at a time byte by byte, more with memcpy (0x1D7F70), refilling it (0x29C9D0
// underflow) until n are copied or the refill gives -1. Returns how many were copied.
#include "ps2x_decomp.h"
namespace fn_0029ce28 {
PS2X_DECOMP(0x29CE28, IoDefaultXsgetn29CE28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t fp = arg(ctx, 0), n = arg(ctx, 2);
    uint32_t data = arg(ctx, 1);
    uint64_t left = reg64(ctx, 6); // the game's first test looks at the whole register
    for (;;)
    {
        const uint32_t ptr = g.ld32(fp + 4u);
        const int32_t count = static_cast<int32_t>(g.ld32(fp + 8u) - ptr);
        setReg(ctx, 5, ptr);
        setReg(ctx, 6, static_cast<uint32_t>(count));
        if (count > 0)
        {
            const uint64_t avail = static_cast<uint64_t>(static_cast<int64_t>(count));
            const uint64_t take = left < avail ? static_cast<uint64_t>(static_cast<uint32_t>(left)) : avail;
            setReg64(ctx, 6, take);
            int32_t moved = 0;
            if (static_cast<int64_t>(take) >= 0x15)
            {
                moved = static_cast<int32_t>(take);
                call(rdram, ctx, runtime, 0x1D7F70u, {data, ptr, static_cast<uint32_t>(moved)});
                data += static_cast<uint32_t>(moved);
                g.st32(fp + 4u, g.ld32(fp + 4u) + static_cast<uint32_t>(moved));
            }
            else if (static_cast<int64_t>(take) > 0)
            {
                moved = static_cast<int32_t>(take);
                for (int32_t i = 0; i < moved; ++i)
                    g.st8(data + i, g.ld8(ptr + i));
                data += static_cast<uint32_t>(moved);
                setReg(ctx, 5, ptr + static_cast<uint32_t>(moved));
                g.st32(fp + 4u, ptr + static_cast<uint32_t>(moved));
            }
            left = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(left) - moved)));
        }
        if (left == 0)
            break;
        if (call(rdram, ctx, runtime, 0x29C9D0u, {fp}) == 0xFFFFFFFFu)
            break;
    }
    return ret(ctx, n - static_cast<uint32_t>(left));
}
} // namespace fn_0029ce28

// ===== 0x29CF40 StreambufSetbuf (was 0029cf40_StreambufSetbuf.cpp) =====
// 0x29CF40 StreambufSetbuf(buffer, area, length) (C++ library): streambuf::setbuf() (_IO_default_setbuf): 0 when the
// buffer's sync (vtable +0x50, slot +0x5C) gives -1; else uses the given area (clearing the unbuffered flag 2), or
// with no area or length goes unbuffered on its one-byte short buffer (+0x4B..+0x4C), through 0x29CB80(buffer, start,
// end, 0); empties the get and put areas and returns the buffer.
#include "ps2x_decomp.h"
namespace fn_0029cf40 {
PS2X_DECOMP(0x29CF40, StreambufSetbuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t buffer = arg(ctx, 0), area = arg(ctx, 1), length = arg(ctx, 2);
    if (static_cast<int32_t>(call(rdram, ctx, runtime, g.ld32(g.ld32(buffer + 0x50u) + 0x5Cu))) == -1)
        return ret(ctx, 0);
    const uint32_t flags = g.ld32(buffer);
    if (area == 0 || length == 0)
    {
        g.st32(buffer, flags | 2u);
        call(rdram, ctx, runtime, 0x29CB80u, {buffer, buffer + 0x4Bu, buffer + 0x4Cu, 0});
    }
    else
    {
        g.st32(buffer, flags & ~2u);
        call(rdram, ctx, runtime, 0x29CB80u, {buffer, area, area + length, 0});
    }
    g.st32(buffer + 0x18u, 0);
    g.st32(buffer + 0x14u, 0);
    g.st32(buffer + 0x10u, 0);
    g.st32(buffer + 8u, 0);
    g.st32(buffer + 4u, 0);
    g.st32(buffer + 0xCu, 0);
    return ret(ctx, buffer);
}
} // namespace fn_0029cf40

// ===== 0x29D008 FilebufDoallocate (was 0029d008_FilebufDoallocate.cpp) =====
// 0x29D008 FilebufDoallocate(fb) (C++ library, filebuf::doallocate()): buf = malloc(0x400) (0x3151C8); if that
// failed returns -1 (EOF), else gives fb the buffer [buf, buf+0x400) it owns (0x29CB80 setb(fb, buf, end, 1)) and
// returns 1.
#include "ps2x_decomp.h"
namespace fn_0029d008 {
PS2X_DECOMP(0x29D008, FilebufDoallocate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t fb = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x3151C8u, {0x400});
    const uint64_t buf = reg64(ctx, 2);
    setReg64(ctx, 5, buf);
    if (buf == 0)
        return ret(ctx, 0xFFFFFFFFu);
    setReg64(ctx, 4, fb);
    setReg(ctx, 6, static_cast<uint32_t>(buf) + 0x400u);
    setReg(ctx, 7, 1);
    call(rdram, ctx, runtime, 0x29CB80u);
    ret(ctx, 1);
}
} // namespace fn_0029d008

// ===== 0x29D058 InitFile (was 0029d058_InitFile.cpp) =====
// 0x29D058 InitFile(obj, value): looks like a libio FILE (0xFBAD0000 is libio's magic): flags +0 = 0xFBAD0000 | mode,
// the other fields 0; returns 0xFBAD0000 (as the code leaves it).
#include "ps2x_decomp.h"
namespace fn_0029d058 {
PS2X_DECOMP(0x29D058, InitFile, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st16(obj + 0x48, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj, value | 0xFBAD0000u);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x34, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    g.st32(obj + 0x30, 0);
    ret(ctx, 0xFBAD0000u);
}
} // namespace fn_0029d058

// ===== 0x29D0A0 IoDefaultFinish (was 0029d0a0_IoDefaultFinish.cpp) =====
// 0x29D0A0 IoDefaultFinish(fp) (C++ library, libio _IO_default_finish): frees the buffer (+0x1C, unless flag bit 0
// _IO_USER_BUF is set; 0x315218 free) and clears +0x1C / +0x20, clears every marker's stream pointer (+0x30 list
// {next, sbuf}), frees the save area (+0x24) and clears it, then unlinks the stream (tail call to 0x29C5C0).
#include "ps2x_decomp.h"
namespace fn_0029d0a0 {
PS2X_DECOMP(0x29D0A0, IoDefaultFinish, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    {
        Frame stackFrame(ctx, 0x20); // the game's stack frame, popped before the jump below
        if (const uint32_t buffer = g.ld32(fp + 0x1Cu); buffer != 0 && (g.ld32(fp) & 1u) == 0)
        {
            call(rdram, ctx, runtime, 0x315218u, {buffer});
            g.st32(fp + 0x20u, 0);
            g.st32(fp + 0x1Cu, 0);
        }
        const uint32_t saveArea = g.ld32(fp + 0x24u);
        for (uint32_t marker = g.ld32(fp + 0x30u); marker != 0; marker = g.ld32(marker))
            g.st32(marker + 4u, 0);
        if (saveArea != 0)
        {
            call(rdram, ctx, runtime, 0x315218u, {saveArea});
            g.st32(fp + 0x24u, 0);
        }
    }
    call(rdram, ctx, runtime, 0x29C5C0u, {fp}); // the game jumps there: it returns straight to our caller
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029d0a0

// ===== 0x29D130 StreambufSputbackcImpl (was 0029d130_StreambufSputbackcImpl.cpp) =====
// 0x29D130 StreambufSputbackcImpl(sb, c) (C++ library, streambuf::sputbackc): when there is room before gptr (+4,
// above eback +0xC) and the character there is c (& 0xFF), steps gptr back and takes that character; otherwise
// asks pbackfail (jump table +0x50, entry +0x2C) with (sb, c). Unless the result is EOF (-1, whole register) clears
// the EOF flag (0x10) of sb's flags (+0). Returns the result.
#include "ps2x_decomp.h"
namespace fn_0029d130 {
PS2X_DECOMP(0x29D130, StreambufSputbackcImpl, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 4u), eback = g.ld32(sb + 0xCu);
    const uint32_t c = arg(ctx, 1) & 0xFFu;
    uint64_t result;
    bool fromBuffer = false;
    if (eback < gptr)
    {
        const uint8_t before = g.ld8(gptr - 1u);
        if (before == c)
        {
            g.st32(sb + 4u, gptr - 1u);
            result = before;
            fromBuffer = true;
        }
    }
    if (!fromBuffer)
    {
        const uint32_t table = g.ld32(sb + 0x50u);
        const uint32_t pbackfail = g.ld32(table + 0x2Cu);
        setReg(ctx, 3, table);
        setReg(ctx, 2, pbackfail);
        call(rdram, ctx, runtime, pbackfail, {sb});
        result = reg64(ctx, 2);
    }
    setReg(ctx, 3, 0xFFFFFFEFu);
    if (result != ~0ull)
        g.st32(sb, g.ld32(sb) & ~0x10u);
    setReg64(ctx, 4, result);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029d130

// ===== 0x29D1B0 StreambufSungetc (was 0029d1b0_StreambufSungetc.cpp) =====
// 0x29D1B0 StreambufSungetc(sb) (C++ library, std::streambuf::sungetc()): if gptr (+4) is above eback (+0xC),
// steps gptr back one and returns that character (unsigned); otherwise returns the virtual pbackfail(sb, EOF)
// (jump table at +0x50, slot +0x2C). Unless the result is EOF (-1), clears the EOF flag (0x10) in the flags (+0).
#include "ps2x_decomp.h"
namespace fn_0029d1b0 {
PS2X_DECOMP(0x29D1B0, StreambufSungetc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t sb = arg(ctx, 0);
    const uint32_t gptr = g.ld32(sb + 4u), eback = g.ld32(sb + 0xCu);
    uint64_t result;
    if (eback < gptr)
    {
        g.st32(sb + 4u, gptr - 1u);
        result = g.ld8(gptr - 1u);
    }
    else
    {
        const uint32_t jumpTable = g.ld32(sb + 0x50u);
        setReg(ctx, 4, sb);
        setReg64(ctx, 5, ~0ull);
        call(rdram, ctx, runtime, g.ld32(jumpTable + 0x2Cu));
        result = reg64(ctx, 2);
    }
    setReg64(ctx, 3, static_cast<uint64_t>(-0x11ll));
    if (result != ~0ull)
        g.st32(sb, g.ld32(sb) & ~0x10u);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029d1b0

// ===== 0x29D228 CharsAfterLastNewline (was 0029d228_CharsAfterLastNewline.cpp) =====
// 0x29D228 CharsAfterLastNewline(base, buf, n): looking back from the end of the n bytes at buf, the number of bytes
// after the last '\n'. If there is none (or n is 0): base + n.
#include "ps2x_decomp.h"
namespace fn_0029d228 {
PS2X_DECOMP(0x29D228, CharsAfterLastNewline, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = arg(ctx, 0), buf = arg(ctx, 1), n = arg(ctx, 2);
    const uint32_t end = buf + n;
    if (!(buf < end))
        return ret(ctx, base + n);
    uint32_t count = 0xFFFFFFFFu;
    for (uint32_t p = end - 1;; --p)
    {
        ++count;
        if (g.ld8(p) == '\n')
            return ret(ctx, count);
        if (!(buf < p))
            return ret(ctx, base + n);
    }
}
} // namespace fn_0029d228

// ===== 0x29D270 IoFlushAll (was 0029d270_IoFlushAll.cpp) =====
// 0x29D270 IoFlushAll() (C++ library, libio _IO_flush_all): walks every open stream (list head 0x682C10, next at
// +0x34) and, for each with pending output (write base +0x10 below write pointer +0x14), calls the virtual
// overflow(stream, EOF) (jump table at +0x50, slot +0x14). Returns -1 if any of those returned EOF, else 0.
#include "ps2x_decomp.h"
namespace fn_0029d270 {
PS2X_DECOMP(0x29D270, IoFlushAll, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kAllStreams = 0x682C10u;
    uint64_t result = 0;
    for (uint32_t stream = g.ld32(kAllStreams); stream != 0; stream = g.ld32(stream + 0x34u))
    {
        if (g.ld32(stream + 0x10u) < g.ld32(stream + 0x14u))
        {
            const uint32_t jumpTable = g.ld32(stream + 0x50u);
            setReg(ctx, 4, stream);
            setReg64(ctx, 5, ~0ull);
            call(rdram, ctx, runtime, g.ld32(jumpTable + 0x14u));
            if (reg64(ctx, 2) == ~0ull)
                result = ~0ull;
        }
    }
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029d270

// ===== 0x29D2F0 IoFlushAllLineBuffered (was 0029d2f0_IoFlushAllLineBuffered.cpp) =====
// 0x29D2F0 IoFlushAllLineBuffered() (libio _IO_flush_all_linebuffered): for each file in the list at 0x682C10 (chain
// at +0x34) whose flags (64-bit at +0) have 0x200 (line buffered) without 0x8 (no writes), calls its overflow (vtable
// +0x50, function at +0x14) with (file, -1).
#include "ps2x_decomp.h"
namespace fn_0029d2f0 {
PS2X_DECOMP(0x29D2F0, IoFlushAllLineBuffered, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    uint32_t fp = g.ld32(0x682C10u);
    setReg(ctx, 2, 0x680000u);
    while (fp != 0)
    {
        const uint32_t bits = static_cast<uint32_t>(g.ld64(fp)) & 0x208u;
        setReg(ctx, 2, bits);
        if (bits == 0x200u)
        {
            const uint32_t vtable = g.ld32(fp + 0x50u);
            const uint32_t fn = g.ld32(vtable + 0x14u);
            setReg(ctx, 3, vtable);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn, {fp, 0xFFFFFFFFu});
        }
        fp = g.ld32(fp + 0x34u);
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029d2f0

// ===== 0x29D358 IoFlushAllFiles (was 0029d358_IoFlushAllFiles.cpp) =====
// 0x29D358 IoFlushAllFiles() (libio _IO_flush_all style): for each file in the list at 0x682C10 (chain at +0x34)
// without flag 2, calls its vtable (+0x50) function at +0x54 (file, 0, 0).
#include "ps2x_decomp.h"
namespace fn_0029d358 {
PS2X_DECOMP(0x29D358, IoFlushAllFiles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    uint32_t fp = g.ld32(0x682C10u);
    setReg(ctx, 2, 0x680000u);
    while (fp != 0)
    {
        const uint32_t bit = g.ld32(fp) & 2u;
        setReg(ctx, 2, bit);
        if (bit == 0)
        {
            const uint32_t vtable = g.ld32(fp + 0x50u);
            const uint32_t fn = g.ld32(vtable + 0x54u);
            setReg(ctx, 3, vtable);
            setReg(ctx, 2, fn);
            call(rdram, ctx, runtime, fn, {fp, 0, 0});
        }
        fp = g.ld32(fp + 0x34u);
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029d358

// ===== 0x29D3B8 StreambufFinish (was 0029d3b8_StreambufFinish.cpp) =====
// 0x29D3B8 StreambufFinish(...) (C++ library): runs 0x29D270 and then 0x29D358 (a tail call) with whatever argument
// registers the first leaves, returning what the second returns. ra is kept in the game's frame meanwhile.
#include "ps2x_decomp.h"
namespace fn_0029d3b8 {
PS2X_DECOMP(0x29D3B8, StreambufFinish, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t returnTo = reg64(ctx, 31);
    {
        Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
        g.st64(stackFrame.at(0), returnTo); // sd ra
        call(rdram, ctx, runtime, 0x29D270u);
        setReg64(ctx, 31, g.ld64(stackFrame.at(0)));
    }
    call(rdram, ctx, runtime, 0x29D358u); // j: sp back up, ra the caller's
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0029d3b8

// ===== 0x29D3D8 StreammarkerInit (was 0029d3d8_StreammarkerInit.cpp) =====
// 0x29D3D8 StreammarkerInit(marker, sb) (C++ library, streammarker::streammarker(streambuf*)): marker->sbuf (+4) =
// sb; leaves put mode first when sb is in it (flag 0x800, 0x29C708); marker->pos (+8) = gptr (+4) minus egptr (+8)
// when sb is in its backup area (flag 0x100) or eback (+0xC) otherwise; then links marker in front of sb's markers
// (+0x30). Returns the old first marker.
#include "ps2x_decomp.h"
namespace fn_0029d3d8 {
PS2X_DECOMP(0x29D3D8, StreammarkerInit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t marker = arg(ctx, 0), sb = arg(ctx, 1);
    g.st32(marker + 4u, sb);
    uint32_t flags = g.ld32(sb);
    if ((flags & 0x800u) != 0)
    {
        call(rdram, ctx, runtime, 0x29C708u, {sb});
        flags = g.ld32(sb);
    }
    const uint32_t gptr = g.ld32(sb + 4u);
    const uint32_t base = (flags & 0x100u) != 0 ? g.ld32(sb + 8u) : g.ld32(sb + 0xCu);
    setReg(ctx, 3, base);
    g.st32(marker + 8u, gptr - base);
    const uint32_t first = g.ld32(sb + 0x30u);
    g.st32(marker, first);
    g.st32(sb + 0x30u, marker);
    ret(ctx, first);
}
} // namespace fn_0029d3d8

// ===== 0x29D450 IoUnlinkMarker (was 0029d450_IoUnlinkMarker.cpp) =====
// 0x29D450 IoUnlinkMarker(marker) (libio _IO_remove_marker): takes the marker out of the marker chain of its
// streambuf (marker+4; chain head at +0x30, each marker's next at +0).
#include "ps2x_decomp.h"
namespace fn_0029d450 {
PS2X_DECOMP(0x29D450, IoUnlinkMarker, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t marker = arg(ctx, 0);
    const uint32_t sb = g.ld32(marker + 4u);
    uint32_t link = sb + 0x30u; // the word that points at cur
    uint32_t cur = g.ld32(link);
    setReg(ctx, 2, sb);
    setReg(ctx, 5, link);
    setReg(ctx, 3, cur);
    if (cur == 0)
    {
        ctx->pc = reg(ctx, 31);
        return;
    }
    for (;;)
    {
        if (cur == marker)
        {
            const uint32_t next = g.ld32(cur);
            g.st32(link, next);
            setReg(ctx, 2, next);
            setReg(ctx, 5, link);
            ctx->pc = reg(ctx, 31);
            return;
        }
        link = cur;
        cur = g.ld32(link);
        setReg(ctx, 5, link);
        setReg(ctx, 2, cur);
        setReg(ctx, 3, cur);
        if (cur == 0)
        {
            ctx->pc = reg(ctx, 31);
            return;
        }
    }
}
} // namespace fn_0029d450

// ===== 0x29D488 CompareField8 (was 0029d488_CompareField8.cpp) =====
// 0x29D488 CompareField8(obj, p): a+8 - b+8 (a sort compare by the word at +8).
#include "ps2x_decomp.h"
namespace fn_0029d488 {
PS2X_DECOMP(0x29D488, CompareField8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    ret(ctx, g.ld32(obj + 8) - g.ld32(p + 8));
}
} // namespace fn_0029d488

// ===== 0x29D498 StreamTell (was 0029d498_StreamTell.cpp) =====
// 0x29D498 StreamTell(stream): the position in stream->+4's buffer: stream->+8 - (buf->+4 - (buf->+0 & 0x100 ?
// buf->+8 : buf->+0xC)); -1 if there is no buffer.
#include "ps2x_decomp.h"
namespace fn_0029d498 {
PS2X_DECOMP(0x29D498, StreamTell, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const uint32_t buf = g.ld32(stream + 4);
    if (buf == 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t start = (g.ld32(buf) & 0x100u) ? g.ld32(buf + 8) : g.ld32(buf + 0xC);
    const uint32_t ahead = g.ld32(buf + 4) - start;
    ret(ctx, g.ld32(stream + 8) - ahead);
}
} // namespace fn_0029d498

// ===== 0x29D4D0 SeekFile (was 0029d4d0_SeekFile.cpp) =====
// 0x29D4D0 SeekFile(id, req): when req->+4 is the file id: offset = req->+8; a negative one is taken from the file end
// (+8), with the swap-buffer mode on (0x29C6D0 SwapBuffersOn when bit 8 of the file flags is clear), else from the
// start (+0xC) with it off (0x29C698 SwapBuffersOff when the bit is set); file+4 = base + offset and returns 0. Returns
// -1 for another id.
#include "ps2x_decomp.h"
namespace fn_0029d4d0 {
PS2X_DECOMP(0x29D4D0, SeekFile, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 1), file = g.ld32(req + 4);
    if (sext(file) != reg64(ctx, 4))
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t off = g.ld32(req + 8);
    const uint32_t flags = g.ld32(file);
    uint32_t base;
    if (static_cast<int32_t>(off) < 0)
    {
        if ((flags & 0x100) == 0)
        {
            call(rdram, ctx, runtime, 0x29C6D0u, {file});
            off = g.ld32(req + 8);
        }
        base = g.ld32(file + 8);
    }
    else
    {
        if ((flags & 0x100) != 0)
        {
            call(rdram, ctx, runtime, 0x29C698u, {file});
            off = g.ld32(req + 8);
        }
        base = g.ld32(file + 0xC);
    }
    g.st32(file + 4, base + off);
    ret(ctx, 0);
}
} // namespace fn_0029d4d0
