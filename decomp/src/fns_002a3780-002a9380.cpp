// Hand-written game functions 0x2A3780 to 0x2A9380 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2A3780 StreamWriteBuffered
//   0x2A3958 ConstructWithShape
//   0x2A39E8 InitStream6AE1E8
//   0x2A3A40 StreamRead
//   0x2A3AD8 ReadAndAdvance
//   0x2A3B38 ForwardField58To313628
//   0x2A3B58 ReleaseField58
//   0x2A3B88 FlushStream
//   0x2A3BE8 GetValueOrDefault
//   0x2A3C38 ReadOrFallback
//   0x2A3C90 SetPausedFlag
//   0x2A3CF8 ForwardMember8_2A3CF8
//   0x2A3D18 IsBit1Clear2A3D18
//   0x2A3D30 GetMember8_2A3D30
//   0x2A3D38 ConstructStreamUser2A3D38
//   0x2A3ED0 GetSingleton735EE0
//   0x2A3F28 DestroyStreamUser2A3F28
//   0x2A4010 ForwardMember8_2A4010
//   0x2A4030 IsBit1Clear2A4030
//   0x2A4048 GetMember8_2A4048
//   0x2A4050 ConstructStreamUser2A4050
//   0x2A41E8 GetSingleton735EF0
//   0x2A4240 DestroyStreamUser2A4240
//   0x2A4328 IsBit1Clear2A4328
//   0x2A4340 GetField58
//   0x2A4348 GetSingleton735F00
//   0x2A4398 CompareVectorArrays
//   0x2A4648 BestPickSearch_2A4648
//   0x2A4AF0 PackItemsIntoPages
//   0x2A4DB8 RunRowPrograms_2A4DB8
//   0x2A53C0 SolveRowsByPicking_2A53C0
//   0x2A59A8 PackAndPlace_2A59A8
//   0x2A5EE8 ScaleRotateMatrixBlock
//   0x2A61C0 AddRowsTimesVector6
//   0x2A6338 GatherAndCorrect_2A6338
//   0x2A69F0 RoundedBoxInertia
//   0x2A6D60 BoxBounds
//   0x2A6EC0 BoxContactPoints_2A6EC0
//   0x2A7428 SweepBox_2A7428
//   0x2A81F0 ReturnTrue2A81F0
//   0x2A81F8 ConstructWithVtable6AE300
//   0x2A8240 GetPosition40
//   0x2A8260 SetVector40
//   0x2A8280 GetBoundingSphere
//   0x2A82F0 GetSupportPoint
//   0x2A8350 BuildBoxPlanes
//   0x2A8418 GetProjectedExtent
//   0x2A8468 GetLongestAxisDiameter
//   0x2A84D0 SweepCapsule_2A84D0
//   0x2A8AD0 ReturnTrue2A8AD0
//   0x2A8AD8 CreateWithTwoFloats
//   0x2A8B38 Init6AE3B8WithXY
//   0x2A8B98 GetFloat40_2A8B98
//   0x2A8BA0 SetFloatField40
//   0x2A8BA8 ZeroVectorWithW
//   0x2A8BD0 ComputeSwingTerms
//   0x2A8C60 GetBoxBounds
//   0x2A8D28 GetSignedExtentZ
//   0x2A8D68 SetupCapsulePlane
//   0x2A8E78 CopyBounds20
//   0x2A8E98 GetExtentZ
//   0x2A8EC0 ReturnZeroFloat2A8EC0
//   0x2A8ED0 SweepSphereHit
//   0x2A9030 ReturnTrue2A9030
//   0x2A9038 InitWithRadius
//   0x2A9078 ZeroVectorWithW4C
//   0x2A9098 GetSphereInertia
//   0x2A90F0 GetSphereBounds
//   0x2A9188 ZeroVector
//   0x2A91A0 InitShapeRecord
//   0x2A91E8 ReturnTrue2A91E8
//   0x2A91F0 ZeroTwoFloats
//   0x2A9208 ReturnZeroFloat2A9208
//   0x2A9218 GetTransformedPoint
//   0x2A9380 MeasureShape

// ===== 0x2A3780 StreamWriteBuffered (was 002a3780_StreamWriteBuffered.cpp) =====
// 0x2A3780 StreamWriteBuffered (fp, buf, n): writes n bytes into the stream's buffer (+0x14 put pointer, +0x18 end, +0x1C base, +0x20 limit).
// For a line-buffered stream (flags 0xA00 both set) whose room (to +0x20) holds them, only up to the last newline goes in
// before a flush. What fits is copied (0x1D7F70 memcpy from 21 bytes, else byte by byte); anything left (or a newline)
// flushes (0x29C808 (fp, -1)), writes whole buffer-size blocks straight out (0x2A2E98; when the buffer is 128 bytes or more)
// and buffers the rest (0x29CCC8). Returns the bytes taken (less when a flush or write fails)
#include "decomp_d.h"
namespace fn_002a3780 {
PS2X_DECOMP(0x2A3780, StreamWriteBuffered, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0), buf = arg(ctx, 1), n = arg(ctx, 2);
    if (n == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t from = buf, left = n;
    bool newline = false;
    uint32_t put = g.ld32(fp + 0x14);
    uint32_t room = g.ld32(fp + 0x18) - put;
    if ((g.ldu64(fp) & 0xA00) == 0xA00) // line buffered: room up to the limit, stopping after the last newline
    {
        room = g.ld32(fp + 0x20) - put;
        if (room >= n)
            for (uint32_t at = buf + n; buf < at;)
                if (g.ld8(--at) == '\n')
                {
                    room = at - buf + 1;
                    newline = true;
                    break;
                }
    }
    uint64_t a2 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(put)));
    if (room != 0)
    {
        const uint32_t take = n < room ? n : room;
        if (take >= 0x15)
        {
            jal(rdram, ctx, runtime, 0x1D7F70u, {put, buf, take}); // memcpy
            from = buf + take;
        }
        else
            for (uint32_t i = 0; i < take; ++i)
                g.st8(put + i, g.ld8(from++));
        a2 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(n - take)));
        g.st32(fp + 0x14, g.ld32(fp + 0x14) + take);
        left = n - take;
    }
    if (left == 0 && !newline)
    {
        ret(ctx, n - left);
        return;
    }
    setReg64(ctx, 6, a2);
    jal(rdram, ctx, runtime, 0x29C808u, {fp, 0xFFFFFFFFu}); // fflush
    if (reg64(ctx, 2) == ~0ull)
    {
        ret(ctx, n - left);
        return;
    }
    const uint32_t size = g.ld32(fp + 0x20) - g.ld32(fp + 0x1C);
    const uint32_t rest = size >= 0x80 ? left % size : 0;
    const uint32_t whole = left - rest;
    jal(rdram, ctx, runtime, 0x2A2E98u, {fp, from, whole}); // write the whole blocks straight out
    if (reg64(ctx, 2) == ~0ull)
    {
        ret(ctx, n - left);
        return;
    }
    left = rest;
    if (left != 0)
        left -= jal(rdram, ctx, runtime, 0x29CCC8u, {fp, from + whole, left}); // and buffer the rest
    ret(ctx, n - left);
}
} // namespace fn_002a3780

// ===== 0x2A3958 ConstructWithShape (was 002a3958_ConstructWithShape.cpp) =====
// 0x2A3958 ConstructWithShape (obj, def): 0x29F020(obj, 0x313338(def)) (the base constructor), then obj->+0x58 = def, obj->+0x50 = the
// vtable 0x6AE1E8 and 0x29F378(obj, 0, 0); returns obj (the rest of the code is exception clean-up the normal path never reaches)
#include "decomp_d.h"
namespace fn_002a3958 {
PS2X_DECOMP(0x2A3958, ConstructWithShape, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), def64 = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    setReg64(ctx, 4, def64);
    jal(rdram, ctx, runtime, 0x313338u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg64(ctx, 4, obj64);
    jal(rdram, ctx, runtime, 0x29F020u);
    g.st32(obj + 0x58, static_cast<uint32_t>(def64));
    g.st32(obj + 0x50, 0x6AE1E8u);
    setReg64(ctx, 4, obj64);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x29F378u);
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
} // namespace fn_002a3958

// ===== 0x2A39E8 InitStream6AE1E8 (was 002a39e8_InitStream6AE1E8.cpp) =====
// 0x2A39E8 InitStream6AE1E8 (obj, x): obj->+0x50 = 0x6AE1E8 (its method table), 0x2A2E98(obj, start, end - start) with start / end
// at +0x10 / +0x14, then returns 0x29F158(obj, x)
#include "decomp_d.h"
namespace fn_002a39e8 {
PS2X_DECOMP(0x2A39E8, InitStream6AE1E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x50, 0x6AE1E8u);
    const uint32_t start = g.ld32(obj + 0x10);
    jal(rdram, ctx, runtime, 0x2A2E98u, {obj, start, g.ld32(obj + 0x14) - start});
    jal(rdram, ctx, runtime, 0x29F158u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_002a39e8

// ===== 0x2A3A40 StreamRead (was 002a3a40_StreamRead.cpp) =====
// 0x2A3A40 StreamRead (s, buf, n): n == 1 reads one byte (from the buffer state s->+0x58 when its count +4 has one left, else
// 0x313E20(state) refills; -1 means the end, giving 0, else 1); any other n reads with 0x313510(buf, 1, n, state) and returns
// that as a 32-bit unsigned count
#include "decomp_d.h"
namespace fn_002a3a40 {
PS2X_DECOMP(0x2A3A40, StreamRead, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const uint64_t buf64 = reg64(ctx, 5);
    if (reg64(ctx, 6) != 1)
    {
        const uint32_t state = g.ld32(s + 0x58);
        setReg64(ctx, 4, buf64);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, arg(ctx, 2));
        setReg(ctx, 7, state);
        jal(rdram, ctx, runtime, 0x313510u);
        setReg64(ctx, 2, static_cast<uint32_t>(reg64(ctx, 2)));
        retVoid(ctx);
        return;
    }
    const uint32_t state = g.ld32(s + 0x58);
    const uint32_t left = g.ld32(state + 4) - 1;
    g.st32(state + 4, left);
    uint64_t c;
    if (static_cast<int32_t>(left) >= 0)
    {
        const uint32_t p = g.ld32(state);
        c = g.ld8(p);
        g.st32(state, p + 1);
    }
    else
    {
        jal(rdram, ctx, runtime, 0x313E20u, {state});
        c = reg64(ctx, 2);
    }
    if (c == ~0ull)
    {
        ret(ctx, 0);
        return;
    }
    g.st8(static_cast<uint32_t>(buf64), static_cast<uint8_t>(c));
    ret(ctx, 1);
}
} // namespace fn_002a3a40

// ===== 0x2A3AD8 ReadAndAdvance (was 002a3ad8_ReadAndAdvance.cpp) =====
// 0x2A3AD8 ReadAndAdvance (obj, buf, n): r = 0x313AD0(buf, 1, n, obj->+0x58) (fread); the 64-bit position at obj->+0x40 += n
// when it is not negative; returns r zero-extended
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
namespace fn_002a3ad8 {
PS2X_DECOMP(0x2A3AD8, ReadAndAdvance, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 6);
    const uint32_t r = jal(rdram, ctx, runtime, 0x313AD0u, {arg(ctx, 1), 1u, arg(ctx, 2), g.ld32(obj + 0x58)});
    const uint64_t pos = g.ld64(obj + 0x40);
    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) the game's bltz on the 64-bit position; PS2Recomp tests only its low 32 bits. The real EE tests
    // all 64 bits: it adds n whenever the whole position is >= 0 (low half negative, high half positive included).
    if (br64(pos) >= 0)
        g.st64(obj + 0x40, pos + n);
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
} // namespace fn_002a3ad8

// ===== 0x2A3B38 ForwardField58To313628 (was 002a3b38_ForwardField58To313628.cpp) =====
// 0x2A3B38 ForwardField58To313628 (obj, ...): returns 0x313628(obj->+0x58, the other arguments unchanged)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002a3b38 {
PS2X_DECOMP(0x2A3B38, ForwardField58To313628, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x313628u, {g.ld32(arg(ctx, 0) + 0x58)})), retVoid(ctx));
}
} // namespace fn_002a3b38

// ===== 0x2A3B58 ReleaseField58 (was 002a3b58_ReleaseField58.cpp) =====
// 0x2A3B58 ReleaseField58 (obj): returns 0x313170(obj->+0x58) and clears obj->+0x58 after the call
#include "decomp_d.h"
namespace fn_002a3b58 {
PS2X_DECOMP(0x2A3B58, ReleaseField58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t r = jal(rdram, ctx, runtime, 0x313170u, {g.ld32(obj + 0x58)});
    g.st32(obj + 0x58, 0);
    ret(ctx, r);
}
} // namespace fn_002a3b58

// ===== 0x2A3B88 FlushStream (was 002a3b88_FlushStream.cpp) =====
// 0x2A3B88 FlushStream (obj): -1 when 0x2A2E98(obj, start, end - start) fails (start / end at +0x10 / +0x14); 0 when bit 3 of
// obj->+0 is set; else -1 when 0x313228(obj->+0x58) (fflush) fails, 0 when it works
#include "decomp_d.h"
namespace fn_002a3b88 {
PS2X_DECOMP(0x2A3B88, FlushStream, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t start = g.ld32(obj + 0x10);
    jal(rdram, ctx, runtime, 0x2A2E98u, {obj, start, g.ld32(obj + 0x14) - start});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(obj) & 8u)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x313228u, {g.ld32(obj + 0x58)});
    ret(ctx, reg64(ctx, 2) != 0 ? 0xFFFFFFFFu : 0u);
}
} // namespace fn_002a3b88

// ===== 0x2A3BE8 GetValueOrDefault (was 002a3be8_GetValueOrDefault.cpp) =====
// 0x2A3BE8 GetValueOrDefault (obj, value): -1 when 0x29F3B8(obj, value) returns -1; else value, or 0x313228(obj->+0x58) when value
// is -1
#include "decomp_d.h"
namespace fn_002a3be8 {
PS2X_DECOMP(0x2A3BE8, GetValueOrDefault, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5);
    jal(rdram, ctx, runtime, 0x29F3B8u);
    if (reg64(ctx, 2) == ~0ull)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (value != ~0ull)
    {
        setReg64(ctx, 2, value);
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x313228u, {g.ld32(obj + 0x58)});
    retVoid(ctx);
}
} // namespace fn_002a3be8

// ===== 0x2A3C38 ReadOrFallback (was 002a3c38_ReadOrFallback.cpp) =====
// 0x2A3C38 ReadOrFallback (obj, x, n): when bit 1 of obj->+0 is clear, returns 0x29B520(obj, x, n); else 0x313AD0(x, 1, n,
// obj->+0x58) with the result zero-extended
#include "decomp_d.h"
namespace fn_002a3c38 {
PS2X_DECOMP(0x2A3C38, ReadOrFallback, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (((g.ld32(obj) >> 1) & 1u) == 0)
    {
        jal(rdram, ctx, runtime, 0x29B520u);
        retVoid(ctx);
        return;
    }
    const uint32_t r = jal(rdram, ctx, runtime, 0x313AD0u, {arg(ctx, 1), 1u, arg(ctx, 2), g.ld32(obj + 0x58)});
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
} // namespace fn_002a3c38

// ===== 0x2A3C90 SetPausedFlag (was 002a3c90_SetPausedFlag.cpp) =====
// 0x2A3C90 SetPausedFlag (obj, pause): pause != 0: clears bit 1 of obj->+0 and returns the new word, or -3 when it was clear;
// pause == 0: 2 when bit 1 is set, else calls the method at obj->+0x50 (+0x54, this adjusted by the halfword +0x50)
// with (this, 0, 0), a3 = obj
#include "decomp_d.h"
namespace fn_002a3c90 {
PS2X_DECOMP(0x2A3C90, SetPausedFlag, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t word = g.ld32(obj);
    if (reg64(ctx, 5) != 0)
    {
        if ((word & 2u) == 0)
        {
            ret(ctx, 0xFFFFFFFDu);
            return;
        }
        g.st32(obj, word & ~2u);
        ret(ctx, word & ~2u);
        return;
    }
    if (word & 2u)
    {
        ret(ctx, 2);
        return;
    }
    const uint32_t table = g.ld32(obj + 0x50);
    const uint32_t self = obj + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(table + 0x50))));
    setReg(ctx, 7, obj);
    jal(rdram, ctx, runtime, g.ld32(table + 0x54), {self, 0u, 0u});
    retVoid(ctx);
}
} // namespace fn_002a3c90

// ===== 0x2A3CF8 ForwardMember8_2A3CF8 (was 002a3cf8_ForwardMember8_2A3CF8.cpp) =====
// 0x2A3CF8 ForwardMember8_2A3CF8 (obj, ...): returns 0x2A3C90(&obj->+8, the other arguments unchanged)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002a3cf8 {
PS2X_DECOMP(0x2A3CF8, ForwardMember8_2A3CF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2A3C90u, {arg(ctx, 0) + 8})), retVoid(ctx));
}
} // namespace fn_002a3cf8

// ===== 0x2A3D18 IsBit1Clear2A3D18 (was 002a3d18_IsBit1Clear2A3D18.cpp) =====
// 0x2A3D18 IsBit1Clear2A3D18 (obj): 1 if bit 1 of obj->+0x8 is clear, else 0
#include "decomp_d.h"
namespace fn_002a3d18 {
PS2X_DECOMP(0x2A3D18, IsBit1Clear2A3D18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, ((static_cast<int32_t>(g.ld32(arg(ctx, 0) + 0x8)) >> 1) ^ 1) & 1);
}
} // namespace fn_002a3d18

// ===== 0x2A3D30 GetMember8_2A3D30 (was 002a3d30_GetMember8_2A3D30.cpp) =====
// 0x2A3D30 GetMember8_2A3D30 (obj): returns &obj->+8 (an embedded member)
#include "decomp_d.h"
namespace fn_002a3d30 {
PS2X_DECOMP(0x2A3D30, GetMember8_2A3D30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 0) + 8);
}
} // namespace fn_002a3d30

// ===== 0x2A3D38 ConstructStreamUser2A3D38 (was 002a3d38_ConstructStreamUser2A3D38.cpp) =====
// 0x2A3D38 ConstructStreamUser2A3D38 (self, complete, arg): constructor: when complete, the virtual base at self+0x68 is built first (self+0 points at
// it; its vtable 0x6ADA40, kind 4, 0x11/0x20/6 header, fields cleared); the slot goes to 0x6AD878 (stack this-adjust record)
// then to 0x6AE1C8 (a stack record when not complete); the member at +8 is built by 0x2A3958(self+8, arg) and
// the base's header is reset with +0 = self+8 (kind 0, or 4 if that is null). Returns self (the compiler's exception
// cleanup after the member, 0x1F8FC8, is not reached normally and is left out)
#include "decomp_d.h"
namespace fn_002a3d38 {
PS2X_DECOMP(0x2A3D38, ConstructStreamUser2A3D38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t self = arg(ctx, 0);
    const uint64_t complete = reg64(ctx, 5), argument = reg64(ctx, 6);
    const uint32_t sp = frame.at(0);
    const uint32_t tblA = 0x6AE1C8u, tblB = 0x6AD878u;
    if (complete != 0)
    {
        const uint32_t vb = self + 0x68;
        g.st32(self, vb);
        g.st8(vb + 0x1A, 4);
        g.st8(vb + 0x1B, 0);
        g.st32(vb + 0x28, 0x6ADA40u);
        g.st16(vb + 0x18, 0x20);
        g.st64(vb + 0x10, 0x11);
        g.st32(vb + 0x1C, 6);
        g.st32(vb + 0x20, 0);
        g.st32(self + 0x68, 0);
        g.st32(vb + 4, 0);
        g.st32(vb + 8, 0);
    }
    const uint32_t base = g.ld32(self);
    g.st32(base + 0x28, tblB);
    const uint32_t adjB = g.ld16(tblB + 8) + (self - (base - 8));
    const uint64_t b1 = g.ld64(tblB + 8), b0 = g.ld64(tblB);
    g.st64(sp + 8, b1);
    g.st64(sp, b0);
    g.st16(sp + 8, adjB);

    g.st32(base + 0x28, tblA);
    uint64_t a2 = b0;
    if (complete == 0)
    {
        const uint64_t r0 = g.ld64(tblA), r1 = g.ld64(tblA + 8);
        const uint32_t adj = g.ld16(tblA + 8) + (self - (base - 0x68));
        g.st64(sp + 0x10, r0);
        g.st64(sp + 0x18, r1);
        g.st32(base + 0x28, sp + 0x10);
        g.st16(sp + 0x18, adj);
        a2 = r0;
    }
    const uint32_t member = self + 8;
    setReg64(ctx, 6, a2);
    setReg(ctx, 7, base);
    setReg64(ctx, 8, complete);
    setReg64(ctx, 9, argument);
    setReg64(ctx, 5, argument);
    jal(rdram, ctx, runtime, 0x2A3958u, {member});
    const uint32_t vb = g.ld32(self);
    g.st8(vb + 0x1A, member == 0 ? 4 : 0);
    g.st32(vb, member);
    g.st16(vb + 0x18, 0x20);
    g.st64(vb + 0x10, 0x11);
    g.st32(vb + 0x1C, 6);
    g.st32(vb + 0x20, 0);
    g.st8(vb + 0x1B, 0);
    g.st32(vb + 4, 0);
    g.st32(vb + 8, 0);
    ret(ctx, self);
}
} // namespace fn_002a3d38

// ===== 0x2A3ED0 GetSingleton735EE0 (was 002a3ed0_GetSingleton735EE0.cpp) =====
// 0x2A3ED0 GetSingleton735EE0 (): the object at 0x735EE0, set up on first use: 0x29ABF8(), then 0x1FABF0(it, 0x6AE278, 0x6AE288, 1);
// returns it
#include "decomp_d.h"
namespace fn_002a3ed0 {
PS2X_DECOMP(0x2A3ED0, GetSingleton735EE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = 0x735EE0u;
    if (g.ld32(obj) == 0)
    {
        jal(rdram, ctx, runtime, 0x29ABF8u);
        jal(rdram, ctx, runtime, 0x1FABF0u, {obj, 0x6AE278u, 0x6AE288u, 1u});
    }
    ret(ctx, obj);
}
} // namespace fn_002a3ed0

// ===== 0x2A3F28 DestroyStreamUser2A3F28 (was 002a3f28_DestroyStreamUser2A3F28.cpp) =====
// 0x2A3F28 DestroyStreamUser2A3F28 (self, flags): destructor: the vtable slot goes to 0x6AE1C8 (and a stack this-adjust record unless flags is 0..),
// the member at +8 is destroyed (0x2A39E8(self+8, 2)), then the slot goes to 0x6AD878 (stack record); with flags bit 1
// the virtual base is torn down too (slot 0x6ADA40, 0x202350(its +0x20) when set); with bit 0 self is freed (0x2022E0).
// Returns 0 or the free call's result
#include "decomp_d.h"
namespace fn_002a3f28 {
PS2X_DECOMP(0x2A3F28, DestroyStreamUser2A3F28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t self = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const uint32_t sp = frame.at(0);
    const uint32_t tblA = 0x6AE1C8u, tblB = 0x6AD878u;
    {
        const uint32_t base = g.ld32(self);
        g.st32(base + 0x28, tblA);
        if (flags == 0)
        {
            const uint64_t r0 = g.ld64(tblA), r1 = g.ld64(tblA + 8);
            const uint32_t adj = g.ld16(tblA + 8) + (self - (base - 0x68));
            g.st64(sp + 0x10, r0);
            g.st64(sp + 0x18, r1);
            g.st32(base + 0x28, sp + 0x10);
            g.st16(sp + 0x18, adj);
            setReg64(ctx, 6, r0);
        }
        setReg(ctx, 7, base);
        jal(rdram, ctx, runtime, 0x2A39E8u, {self + 8, 2});
    }
    const uint32_t base = g.ld32(self);
    g.st32(base + 0x28, tblB);
    const uint32_t adj = g.ld16(tblB + 8) + (self - (base - 8));
    const uint64_t r1 = g.ld64(tblB + 8), r0 = g.ld64(tblB);
    g.st64(sp + 8, r1);
    g.st64(sp, r0);
    g.st16(sp + 8, adj);
    g.st32(base + 0x28, sp);
    setReg64(ctx, 5, r0);
    setReg64(ctx, 6, r1);
    setReg(ctx, 7, 0x6B0000);
    setReg(ctx, 8, flags & 2);
    setReg(ctx, 9, base);
    if (flags & 2)
    {
        const uint32_t member = g.ld32(base + 0x20);
        g.st32(base + 0x28, 0x6ADA40u);
        if (member != 0)
        {
            setReg(ctx, 2, 0x6ADA40);
            jal(rdram, ctx, runtime, 0x202350u, {member});
        }
    }
    if (flags & 1)
    {
        jal(rdram, ctx, runtime, 0x2022E0u, {self});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_002a3f28

// ===== 0x2A4010 ForwardMember8_2A4010 (was 002a4010_ForwardMember8_2A4010.cpp) =====
// 0x2A4010 ForwardMember8_2A4010 (obj, ...): returns 0x2A3C90(&obj->+8, the other arguments unchanged)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002a4010 {
PS2X_DECOMP(0x2A4010, ForwardMember8_2A4010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2A3C90u, {arg(ctx, 0) + 8})), retVoid(ctx));
}
} // namespace fn_002a4010

// ===== 0x2A4030 IsBit1Clear2A4030 (was 002a4030_IsBit1Clear2A4030.cpp) =====
// 0x2A4030 IsBit1Clear2A4030 (obj): 1 if bit 1 of obj->+0x8 is clear, else 0
#include "decomp_d.h"
namespace fn_002a4030 {
PS2X_DECOMP(0x2A4030, IsBit1Clear2A4030, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, ((static_cast<int32_t>(g.ld32(arg(ctx, 0) + 0x8)) >> 1) ^ 1) & 1);
}
} // namespace fn_002a4030

// ===== 0x2A4048 GetMember8_2A4048 (was 002a4048_GetMember8_2A4048.cpp) =====
// 0x2A4048 GetMember8_2A4048 (obj): returns &obj->+8 (an embedded member)
#include "decomp_d.h"
namespace fn_002a4048 {
PS2X_DECOMP(0x2A4048, GetMember8_2A4048, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 0) + 8);
}
} // namespace fn_002a4048

// ===== 0x2A4050 ConstructStreamUser2A4050 (was 002a4050_ConstructStreamUser2A4050.cpp) =====
// 0x2A4050 ConstructStreamUser2A4050 (self, complete, arg): constructor: when complete, the virtual base at self+0x68 is built first (self+0 points at
// it; its vtable 0x6ADA40, kind 4, 0x11/0x20/6 header, fields cleared); the slot goes to 0x6AD868 (stack this-adjust record)
// and +4 is cleared, then to 0x6AE1D8 (a stack record when not complete); the member at +8 is built by 0x2A3958(self+8, arg) and
// the base's header is reset with +0 = self+8 (kind 0, or 4 if that is null). Returns self (the compiler's exception
// cleanup after the member, 0x1F8FC8, is not reached normally and is left out)
#include "decomp_d.h"
namespace fn_002a4050 {
PS2X_DECOMP(0x2A4050, ConstructStreamUser2A4050, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t self = arg(ctx, 0);
    const uint64_t complete = reg64(ctx, 5), argument = reg64(ctx, 6);
    const uint32_t sp = frame.at(0);
    const uint32_t tblA = 0x6AE1D8u, tblB = 0x6AD868u;
    if (complete != 0)
    {
        const uint32_t vb = self + 0x68;
        g.st32(self, vb);
        g.st8(vb + 0x1A, 4);
        g.st8(vb + 0x1B, 0);
        g.st32(vb + 0x28, 0x6ADA40u);
        g.st16(vb + 0x18, 0x20);
        g.st64(vb + 0x10, 0x11);
        g.st32(vb + 0x1C, 6);
        g.st32(vb + 0x20, 0);
        g.st32(self + 0x68, 0);
        g.st32(vb + 4, 0);
        g.st32(vb + 8, 0);
    }
    const uint32_t base = g.ld32(self);
    g.st32(base + 0x28, tblB);
    const uint32_t adjB = g.ld16(tblB + 8) + (self - (base - 8));
    const uint64_t b1 = g.ld64(tblB + 8), b0 = g.ld64(tblB);
    g.st64(sp + 8, b1);
    g.st64(sp, b0);
    g.st16(sp + 8, adjB);
    g.st32(self + 4, 0);
    g.st32(base + 0x28, tblA);
    uint64_t a2 = b0;
    if (complete == 0)
    {
        const uint64_t r0 = g.ld64(tblA), r1 = g.ld64(tblA + 8);
        const uint32_t adj = g.ld16(tblA + 8) + (self - (base - 0x68));
        g.st64(sp + 0x10, r0);
        g.st64(sp + 0x18, r1);
        g.st32(base + 0x28, sp + 0x10);
        g.st16(sp + 0x18, adj);
        a2 = r0;
    }
    const uint32_t member = self + 8;
    setReg64(ctx, 6, a2);
    setReg(ctx, 7, base);
    setReg64(ctx, 8, complete);
    setReg64(ctx, 9, argument);
    setReg64(ctx, 5, argument);
    jal(rdram, ctx, runtime, 0x2A3958u, {member});
    const uint32_t vb = g.ld32(self);
    g.st8(vb + 0x1A, member == 0 ? 4 : 0);
    g.st32(vb, member);
    g.st16(vb + 0x18, 0x20);
    g.st64(vb + 0x10, 0x11);
    g.st32(vb + 0x1C, 6);
    g.st32(vb + 0x20, 0);
    g.st8(vb + 0x1B, 0);
    g.st32(vb + 4, 0);
    g.st32(vb + 8, 0);
    ret(ctx, self);
}
} // namespace fn_002a4050

// ===== 0x2A41E8 GetSingleton735EF0 (was 002a41e8_GetSingleton735EF0.cpp) =====
// 0x2A41E8 GetSingleton735EF0 (): the object at 0x735EF0, set up on first use: 0x29A758(), then 0x1FABF0(it, 0x6AE290, 0x6AE2A0, 1);
// returns it
#include "decomp_d.h"
namespace fn_002a41e8 {
PS2X_DECOMP(0x2A41E8, GetSingleton735EF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = 0x735EF0u;
    if (g.ld32(obj) == 0)
    {
        jal(rdram, ctx, runtime, 0x29A758u);
        jal(rdram, ctx, runtime, 0x1FABF0u, {obj, 0x6AE290u, 0x6AE2A0u, 1u});
    }
    ret(ctx, obj);
}
} // namespace fn_002a41e8

// ===== 0x2A4240 DestroyStreamUser2A4240 (was 002a4240_DestroyStreamUser2A4240.cpp) =====
// 0x2A4240 DestroyStreamUser2A4240 (self, flags): destructor: the vtable slot goes to 0x6AE1D8 (and a stack this-adjust record unless flags is 0..),
// the member at +8 is destroyed (0x2A39E8(self+8, 2)), then the slot goes to 0x6AD868 (stack record); with flags bit 1
// the virtual base is torn down too (slot 0x6ADA40, 0x202350(its +0x20) when set); with bit 0 self is freed (0x2022E0).
// Returns 0 or the free call's result
#include "decomp_d.h"
namespace fn_002a4240 {
PS2X_DECOMP(0x2A4240, DestroyStreamUser2A4240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t self = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const uint32_t sp = frame.at(0);
    const uint32_t tblA = 0x6AE1D8u, tblB = 0x6AD868u;
    {
        const uint32_t base = g.ld32(self);
        g.st32(base + 0x28, tblA);
        if (flags == 0)
        {
            const uint64_t r0 = g.ld64(tblA), r1 = g.ld64(tblA + 8);
            const uint32_t adj = g.ld16(tblA + 8) + (self - (base - 0x68));
            g.st64(sp + 0x10, r0);
            g.st64(sp + 0x18, r1);
            g.st32(base + 0x28, sp + 0x10);
            g.st16(sp + 0x18, adj);
            setReg64(ctx, 6, r0);
        }
        setReg(ctx, 7, base);
        jal(rdram, ctx, runtime, 0x2A39E8u, {self + 8, 2});
    }
    const uint32_t base = g.ld32(self);
    g.st32(base + 0x28, tblB);
    const uint32_t adj = g.ld16(tblB + 8) + (self - (base - 8));
    const uint64_t r1 = g.ld64(tblB + 8), r0 = g.ld64(tblB);
    g.st64(sp + 8, r1);
    g.st64(sp, r0);
    g.st16(sp + 8, adj);
    g.st32(base + 0x28, sp);
    setReg64(ctx, 5, r0);
    setReg64(ctx, 6, r1);
    setReg(ctx, 7, 0x6B0000);
    setReg(ctx, 8, flags & 2);
    setReg(ctx, 9, base);
    if (flags & 2)
    {
        const uint32_t member = g.ld32(base + 0x20);
        g.st32(base + 0x28, 0x6ADA40u);
        if (member != 0)
        {
            setReg(ctx, 2, 0x6ADA40);
            jal(rdram, ctx, runtime, 0x202350u, {member});
        }
    }
    if (flags & 1)
    {
        jal(rdram, ctx, runtime, 0x2022E0u, {self});
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
} // namespace fn_002a4240

// ===== 0x2A4328 IsBit1Clear2A4328 (was 002a4328_IsBit1Clear2A4328.cpp) =====
// 0x2A4328 IsBit1Clear2A4328 (obj): 1 if bit 1 of obj->+0x0 is clear, else 0
#include "decomp_d.h"
namespace fn_002a4328 {
PS2X_DECOMP(0x2A4328, IsBit1Clear2A4328, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, ((static_cast<int32_t>(g.ld32(arg(ctx, 0) + 0x0)) >> 1) ^ 1) & 1);
}
} // namespace fn_002a4328

// ===== 0x2A4340 GetField58 (was 002a4340_GetField58.cpp) =====
// 0x2A4340 GetField58 (obj): returns obj->+0x58
#include "decomp_d.h"
namespace fn_002a4340 {
PS2X_DECOMP(0x2A4340, GetField58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x58));
}
} // namespace fn_002a4340

// ===== 0x2A4348 GetSingleton735F00 (was 002a4348_GetSingleton735F00.cpp) =====
// 0x2A4348 GetSingleton735F00 (): the object at 0x735F00, set up on first use: 0x29BCC8(), then 0x1FAC18(it, 0x6AE2A8, 0x735EC0);
// returns it
#include "decomp_d.h"
namespace fn_002a4348 {
PS2X_DECOMP(0x2A4348, GetSingleton735F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = 0x735F00u;
    if (g.ld32(obj) == 0)
    {
        jal(rdram, ctx, runtime, 0x29BCC8u);
        jal(rdram, ctx, runtime, 0x1FAC18u, {obj, 0x6AE2A8u, 0x735EC0u});
    }
    ret(ctx, obj);
}
} // namespace fn_002a4348

// ===== 0x2A4398 CompareVectorArrays (was 002a4398_CompareVectorArrays.cpp) =====
// 0x2A4398 CompareVectorArrays (ones, minusOnes, a, b, c): five array descriptors (+0 data, +4 count, +8; copied first): for each of a's count
// 4-float vectors, ones[i] lane = a == b ? 0 : 1.0 and minusOnes[i] lane = a == c ? 0 : -1.0 (NaN never equal). v0 is
// left as the last minusOnes vector's address (0 for no vectors), f0 as the last c lane read
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a4398 {
PS2X_DECOMP(0x2A4398, CompareVectorArrays, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t data[5];
    for (int i = 0; i < 5; ++i)
        data[i] = g.ld32(arg(ctx, i));
    const uint32_t ones = data[0], minusOnes = data[1], a = data[2], b = data[3], c = data[4];
    const uint32_t count = g.ld32(arg(ctx, 2) + 4);
    if (count == 0)
    {
        ret(ctx, 0);
        return;
    }
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t bits; std::memcpy(&bits, &v, 4); g.st32(at, bits); };
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t o = i * 16;
        for (uint32_t lane = 0; lane < 16; lane += 4)
        {
            if (eq_s(ld(a + o + lane), ld(b + o + lane)))
                g.st32(ones + o + lane, 0);
            else
                st(ones + o + lane, 1.0f);
        }
        for (uint32_t lane = 0; lane < 16; lane += 4)
        {
            ctx->f[0] = ld(c + o + lane);
            if (eq_s(ld(a + o + lane), ctx->f[0]))
                g.st32(minusOnes + o + lane, 0);
            else
                st(minusOnes + o + lane, -1.0f);
        }
    }
    ret(ctx, minusOnes + (count - 1) * 16);
}
} // namespace fn_002a4398

// ===== 0x2A4648 BestPickSearch_2A4648 (was 002a4648_BestPickSearch_2A4648.cpp) =====
// 0x2A4648 BestPickSearch_2A4648(outIndex, outLane, a, b, c, floor f12): copies the 12-byte vectors a, b and c
// to the stack and runs the VU0 programs that score c +4 (the count) candidates, four lanes at a time in two sets
// (0x520 starts, 0x4E8 gives candidates in vf3 / vf4, 0x4B0 the next ones in vf6 / vf7). Each lane keeps its
// highest score (compared as signed words, above floor) and the number (from 0) of the candidate that first got
// it, -1 for none. Then for each set the best lane (a tie goes to the lower number; lane 0's tie looks one word
// before the numbers, as the game does), and the set with the higher score wins (a tie: the lower number * 4 +
// lane): *outIndex = its candidate number, *outLane = its lane. Returns f0 = vf9.x * (vf8.x + y + z + w) (VU0).
// 
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002a4648 {
PS2X_DECOMP(0x2A4648, BestPickSearch_2A4648, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t outIndex = arg(ctx, 0), outLane = arg(ctx, 1);
    const uint32_t a = arg(ctx, 2), b = arg(ctx, 3), c = arg(ctx, 4);
    const Frame frame(ctx, 0x90);
    auto at = [&](uint32_t o) { return frame.at(o); };
    g.stf(at(0x70), ctx->f[12]);
    g.st64(at(0x00), g.ldu64(a));
    g.st32(at(0x08), g.ld32(a + 8));
    g.st64(at(0x10), g.ldu64(b));
    g.st32(at(0x18), g.ld32(b + 8));
    g.st64(at(0x20), g.ldu64(c));
    g.st32(at(0x28), g.ld32(c + 8));
    auto runVU0 = [&](uint32_t program) {
        ctx->vu0_tpc = program;
        runtime->executeVU0Microprogram(rdram, ctx, program);
    };
    ctx->vi[2] = 0;
    ctx->vi[3] = 0x55;
    ctx->vi[4] = 0xAA;
    runVU0(0x520);

    const uint32_t count = g.ld32(at(0x24));
    const uint32_t floorBits = g.ld32(at(0x70));
    // best[set][lane] (the score as a word) and first[set][lane] (the candidate number + 1, 0 for none)
    int32_t best[2][4], first[2][4];
    for (int set = 0; set < 2; ++set)
        for (int lane = 0; lane < 4; ++lane)
        {
            best[set][lane] = static_cast<int32_t>(floorBits);
            first[set][lane] = 0;
        }
    auto score = [&](int set, int vf, int32_t number) {
        int32_t w[4];
        std::memcpy(w, &ctx->vu0_vf[vf], 16);
        for (int lane = 0; lane < 4; ++lane)
            if (w[lane] > best[set][lane])
            {
                best[set][lane] = w[lane];
                first[set][lane] = number;
            }
    };
    // the candidates go in pairs: (count - 1) rounded down to even of them in the loop, then the last one or two
    // (an odd count uses what vf3 / vf4 already hold); a count of 0 would run for ever, as in the game
    int32_t number = 1;
    const uint32_t paired = (count - 1) & ~1u;
    for (uint32_t done = 0; done != paired; done += 2)
    {
        runVU0(0x4E8);
        score(0, 3, number);
        score(1, 4, number);
        ++number;
        runVU0(0x4B0);
        score(0, 6, number);
        score(1, 7, number);
        ++number;
    }
    // (the game reads the cop0 Count before and after the loop, into registers it doesn't use)
    if ((count & 1) == 0)
    {
        runVU0(0x4E8);
        score(0, 3, number);
        score(1, 4, number);
        ++number;
        score(0, 6, number);
        score(1, 7, number);
        ++number;
    }
    else
    {
        score(0, 3, number);
        score(1, 4, number);
        ++number;
    }

    // f0 = vf9.x times the sum of vf8's lanes, with the VU0 multiply-adds (into ACC.x and vf8.x)
    const __m128 vf9 = ctx->vu0_vf[9], vf8 = ctx->vu0_vf[8];
    auto lane = [](__m128 v, int i) {
        float x[4];
        std::memcpy(x, &v, 16);
        return _mm_set1_ps(x[i]);
    };
    __m128 acc = PS2_VMUL(vf9, lane(vf8, 0));
    acc = PS2_VADD(acc, PS2_VMUL(vf9, lane(vf8, 1)));
    acc = PS2_VADD(acc, PS2_VMUL(vf9, lane(vf8, 2)));
    ctx->vu0_acc = _mm_move_ss(ctx->vu0_acc, acc);
    const __m128 sum = PS2_VADD(acc, PS2_VMUL(vf9, lane(vf8, 3)));
    ctx->vu0_vf[8] = _mm_move_ss(vf8, sum);
    ctx->f[0] = _mm_cvtss_f32(sum);

    // the stack: scores of set 0 at +0x30, set 1 at +0x40, candidate numbers (from 0, -1 none) at +0x50 / +0x60
    for (int set = 0; set < 2; ++set)
        for (int i = 0; i < 4; ++i)
        {
            g.st32(at(0x30 + 0x10 * set + 4 * i), static_cast<uint32_t>(best[set][i]));
            g.st32(at(0x50 + 0x10 * set + 4 * i), static_cast<uint32_t>(first[set][i] - 1));
        }
    auto numberAt = [&](uint32_t numbers, int32_t i) {
        return static_cast<int32_t>(g.ld32(numbers + static_cast<uint32_t>(i * 4)));
    };
    // the best lane of a set: the highest score above the floor; a tie goes to the lower candidate number (with no
    // lane picked yet, the game compares with the word just before the numbers)
    auto bestLane = [&](uint32_t scores, uint32_t numbers, int32_t &top) {
        int32_t pick = -1;
        top = static_cast<int32_t>(g.ld32(at(0x70)));
        for (int32_t i = 0; i < 4; ++i)
        {
            const int32_t v = static_cast<int32_t>(g.ld32(scores + 4 * i));
            if (v > top || (v == top && numberAt(numbers, i) < numberAt(numbers, pick)))
            {
                top = v;
                pick = i;
            }
        }
        return pick;
    };
    int32_t top0, top1;
    const int32_t lane0 = bestLane(at(0x30), at(0x50), top0);
    const int32_t lane1 = bestLane(at(0x40), at(0x60), top1);
    if (top0 < top1)
    {
        g.st32(outIndex, static_cast<uint32_t>(numberAt(at(0x60), lane1)));
        g.st32(outLane, static_cast<uint32_t>(lane1));
    }
    else if (top1 < top0)
    {
        g.st32(outIndex, static_cast<uint32_t>(numberAt(at(0x50), lane0)));
        g.st32(outLane, static_cast<uint32_t>(lane0));
    }
    else
    {
        // a tie: the lower number * 4 + lane
        const int32_t n0 = numberAt(at(0x50), lane0), n1 = numberAt(at(0x60), lane1);
        const bool second = static_cast<int32_t>(static_cast<uint32_t>(n1) * 4 + static_cast<uint32_t>(lane1)) <
                            static_cast<int32_t>(static_cast<uint32_t>(n0) * 4 + static_cast<uint32_t>(lane0));
        g.st32(outIndex, static_cast<uint32_t>(second ? n1 : n0));
        g.st32(outLane, static_cast<uint32_t>(second ? lane1 : lane0));
    }
    retVoid(ctx);
}
} // namespace fn_002a4648

// ===== 0x2A4AF0 PackItemsIntoPages (was 002a4af0_PackItemsIntoPages.cpp) =====
// 0x2A4AF0 PackItemsIntoPages (out, pages, list): list (0x88 bytes, copied to the stack first: +0 items of 0x60 bytes, +4 group sizes, +0x1C item
// ids, +0x7C group count) is packed group by group into up to four 0x1000-byte pages (items at +0, ids at +0xF00), at most
// 40 items a page; a group that does not fit starts the next page. out+0x10 = pages used, out[0..] = each page's first
// item number. Items are moved 16 bytes at a time with lq/sq (addresses rounded down to 16)
#include "decomp_d.h"
namespace fn_002a4af0 {
PS2X_DECOMP(0x2A4AF0, PackItemsIntoPages, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x150);
    const uint32_t out = arg(ctx, 0), pages = arg(ctx, 1), src = arg(ctx, 2);
    const uint32_t list = frame.at(0), counts = frame.at(0x90);
    for (uint32_t o = 0; o < 0x88; o += 8)
        g.stu64(list + o, g.ldu64(src + o));
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(counts + i * 4, 0);
    uint32_t page = 0, group = 0, item = 0;
    if (g.ld32(list + 0x7C) == 0)
    {
        g.st32(out + 0x10, 0);
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(0xA0), counts);
    g.st32(frame.at(0xB0), counts);
    for (;;)
    {
        const uint32_t next = page + 1;
        uint32_t slot = 0;
        g.st32(frame.at(0xB4), next);
        if (group != g.ld32(list + 0x7C))
        {
            const uint32_t total = counts + page * 4;
            if (g.ld32(total) + g.ld32(g.ld32(list + 4) + group * 4) < 41)
            {
                const uint32_t groups = g.ld32(list + 0x7C);
                for (;;)
                {
                    for (uint32_t k = 0; k != g.ld32(g.ld32(list + 4) + group * 4); ++k, ++item, ++slot)
                    {
                        const uint32_t from = g.ld32(list) + item * 0x60, to = pages + (page << 12) + slot * 0x60;
                        for (uint32_t o = 0; o < 0x60; o += 0x20)
                        {
                            const uint32_t a = (from + o) & ~15u, b = (from + o + 0x10) & ~15u;
                            const uint64_t a0 = g.ldu64(a), a1 = g.ldu64(a + 8), b0 = g.ldu64(b), b1 = g.ldu64(b + 8);
                            const uint32_t c = (to + o) & ~15u, d = (to + o + 0x10) & ~15u;
                            g.stu64(c, a0);
                            g.stu64(c + 8, a1);
                            g.stu64(d, b0);
                            g.stu64(d + 8, b1);
                        }
                        g.st32(pages + 0xF00 + (page << 12) + slot * 4, g.ld32(g.ld32(list + 0x1C) + item * 4));
                    }
                    const uint32_t sizes = g.ld32(list + 4);
                    const uint32_t sum = g.ld32(total) + g.ld32(sizes + group * 4);
                    ++group;
                    g.st32(total, sum);
                    if (group == groups || !(sum + g.ld32(sizes + group * 4) < 41))
                        break;
                }
            }
        }
        page = next;
        if (group == g.ld32(list + 0x7C) || page == 4)
            break;
    }
    g.st32(out + 0x10, page);
    uint32_t first = 0, last = 0;
    for (uint32_t i = 0;;)
    {
        g.st32(out + i * 4, first);
        last = g.ld32(counts + i * 4);
        ++i;
        first += last;
        if (i == g.ld32(out + 0x10))
            break;
    }
    ret(ctx, last);
}
} // namespace fn_002a4af0

// ===== 0x2A4DB8 RunRowPrograms_2A4DB8 (was 002a4db8_RunRowPrograms_2A4DB8.cpp) =====
// 0x2A4DB8 FeedRowsToVu0Programs(a, keys2, counts, blocks, indices, keys, slot t2, lane t3, scale f12): feeds
// rows from the scratchpad to the VU0 programs, for the two entries of slot t2. Each 12-byte argument (blocks: 20
// bytes, four block starts then the block count) is copied to the stack first. For entry i (0, 1): idx =
// indices->+0[slot * 2 + i] (-1: skipped), key = keys->+0[slot * 2 + i]; the block is the last one whose start is
// <= key (searched down from the count); the six floats at lane t3 of row key - start (rows 0x60 apart in the
// block, blocks 0x1000 apart from 0x70000000) times the scale go to vf2 / vf3 (x y z, w left from the stack). Then
// keys2->+0[idx] picks the block and row again: n = counts->+0[idx] rows from there, each with its word from the
// list at block +0xF00 + row * 4 (put in vi1-vi4 in turn), go through the programs in a pipeline: 0x0 and 0x10
// start it, 0x48 / 0x80 / 0xB8 / 0xF0 take one row each (the row loads after the call, in vf4 / vf11 / vf18 / vf25
// on), then a tail by n (1: 0x128 + 0x138, 2: 0x198 + 0x1D0, 3 or more: the last row and the next two or three
// programs by n & 3).
// 
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE, and the vnop waits for it (see
// RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2x_work_12409.h" // port 12409
#include "ps2_runtime_macros.h"
namespace fn_002a4db8 {
PS2X_DECOMP(0x2A4DB8, FeedRowsToVu0Programs, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), keys2 = arg(ctx, 1), counts = arg(ctx, 2), blocks = arg(ctx, 3);
    const uint32_t indices = arg(ctx, 4), keys = arg(ctx, 5), slot = arg(ctx, 6), lane = arg(ctx, 7);
    const float scale = ctx->f[12];
    const Frame frame(ctx, 0x1B0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // the copies: a +0x00, keys2 +0x10, counts +0x20, blocks +0x30 (20 bytes), indices +0x50, keys +0x60
    auto copy12 = [&](uint32_t to, uint32_t from) {
        g.st64(at(to), g.ldu64(from));
        g.st32(at(to + 8), g.ld32(from + 8));
    };
    copy12(0x00, a);
    copy12(0x10, keys2);
    copy12(0x20, counts);
    g.st64(at(0x30), g.ldu64(blocks));
    g.st64(at(0x38), g.ldu64(blocks + 8));
    g.st32(at(0x40), g.ld32(blocks + 0x10));
    copy12(0x50, indices);
    copy12(0x60, keys);
    const uint32_t SCRATCH = ps2x_work_12409::collisionWorkBlock(); // port 12409: where PackAndPlace packed (was the scratchpad 0x70000000)
    auto start = [&](uint32_t block) { return g.ld32(at(0x30) + 4 * block); }; // block -1 reads the word before
    // the last block whose start is <= *key (the key read again at each step), or -1
    auto findBlock = [&](auto key) {
        uint32_t block = g.ld32(at(0x40)) - 1;
        while (block != 0xFFFFFFFFu && static_cast<int32_t>(key()) < static_cast<int32_t>(start(block)))
            --block;
        return block;
    };
    auto quad = [&](uint32_t p) {
        p &= ~0xFu;
        return _mm_castsi128_ps(_mm_setr_epi32(static_cast<int>(g.ld32(p)), static_cast<int>(g.ld32(p + 4)),
                                               static_cast<int>(g.ld32(p + 8)), static_cast<int>(g.ld32(p + 12))));
    };
    auto runVU0 = [&](uint32_t program) {
        ctx->vu0_tpc = program;
        runtime->executeVU0Microprogram(rdram, ctx, program);
    };
    auto loadRow = [&](uint32_t row, int vf) {
        for (int k = 0; k < 6; ++k)
            ctx->vu0_vf[vf + k] = quad(row + 0x10 * k);
    };
    for (uint32_t i = 0; i != 2; ++i)
    {
        const uint32_t idx = g.ld32(g.ld32(at(0x50)) + slot * 8 + i * 4);
        if (idx == 0xFFFFFFFFu)
            continue;
        const uint32_t key = g.ld32(g.ld32(at(0x60)) + slot * 8 + i * 4);
        const uint32_t block = findBlock([&] { return key; });
        const uint32_t row = SCRATCH + (block << 12) + (key - start(block)) * 0x60 + lane * 4;
        static const uint32_t kOut[6] = {0x80, 0x84, 0x88, 0x90, 0x94, 0x98};
        for (int k = 0; k < 6; ++k)
        {
            ctx->f[k & 1 ? 0 : 1] = FPU_MUL_S(g.ldf(row + 0x10 * k), scale); // (denormal products come out 0)
            g.stf(at(kOut[k]), ctx->f[k & 1 ? 0 : 1]);
        }
        const uint32_t keyAt = g.ld32(at(0x10)) + idx * 4;
        const uint32_t block2 = findBlock([&] { return g.ld32(keyAt); });
        const uint32_t row2 = g.ld32(keyAt) - start(block2);
        const uint32_t n = g.ld32(g.ld32(at(0x20)) + idx * 4);
        const uint32_t base = SCRATCH + (block2 << 12);
        g.st32(at(0xA4), n);
        g.st32(at(0xA8), n);
        g.st32(at(0x74), n);
        g.st32(at(0xA0), base + row2 * 4 + 0xF00); // the row words
        g.st32(at(0x70), base + row2 * 0x60);      // the rows
        // (the game copies these again before it uses them)
        g.st64(at(0xB0), g.ld64(at(0x00)));
        g.st32(at(0xB8), g.ld32(at(0x08)));
        for (uint32_t o = 0; o < 0x20; o += 8)
            g.st64(at(0xC0 + o), g.ld64(at(0x80 + o)));
        g.st64(at(0xE0), g.ld64(at(0xA0)));
        g.st32(at(0xE8), g.ld32(at(0xA8)));
        g.st64(at(0x120), g.ld64(at(0x70)));
        uint32_t word = g.ld32(at(0xE0)), rows = g.ld32(at(0x120));
        const uint32_t end = word + n * 4;
        ctx->vu0_vf[2] = quad(at(0xC0));
        ctx->vu0_vf[3] = quad(at(0xD0));
        // one pipeline step: start a program, then load the next row and its word for the one after
        auto step = [&](uint32_t program, int vf, int vi) {
            runVU0(program);
            const uint32_t w = g.ld32(word);
            word += 4;
            loadRow(rows, vf);
            ctx->vi[vi] = static_cast<uint16_t>(w);
            rows += 0x60;
        };
        if (word != end)
        {
            ctx->vi[1] = static_cast<uint16_t>(g.ld32(word));
            word += 4;
            if (word != end)
            {
                step(0x0, 4, 2);
                if (word != end)
                    step(0x10, 11, 3);
            }
        }
        static const struct { uint32_t program; int vf, vi; } kCycle[4] = {{0x48, 18, 4}, {0x80, 25, 1}, {0xB8, 4, 2}, {0xF0, 11, 3}};
        for (int c = 0; word != end; c = (c + 1) & 3)
            step(kCycle[c].program, kCycle[c].vf, kCycle[c].vi);
        // the tail: the last row and the programs still to run
        auto tail = [&](uint32_t first, int vf, std::initializer_list<uint32_t> then) {
            runVU0(first);
            loadRow(rows, vf);
            for (const uint32_t p : then)
                runVU0(p);
        };
        const int32_t count = static_cast<int32_t>(n);
        if (count == 1)
            tail(0x128, 4, {0x138});
        else if (count == 2)
            tail(0x198, 11, {0x1D0});
        else if (count >= 3)
            switch (count & 3)
            {
            case 0: tail(0x80, 25, {0xB8, 0xF0}); break;
            case 1: tail(0xB8, 4, {0xF0, 0x48}); break;
            case 2: tail(0xF0, 11, {0x48, 0x80}); break;
            default: tail(0x48, 18, {0x80, 0xB8}); break;
            }
    }
    retVoid(ctx);
}
} // namespace fn_002a4db8

// ===== 0x2A53C0 SolveRowsByPicking_2A53C0 (was 002a53c0_SolveRowsByPicking_2A53C0.cpp) =====
// 0x2A53C0 SolveRowsByPicking_2A53C0(values, residuals, atLow, atHigh, doneOut, lows, highs, weights; stack +0
// .. +0x20 five more, +0x28 row, +0x30 lane, +0x38 limit, +0x40 adaptive; f12 floor, f14 / f15 the stiffness): the
// 12-byte array heads are copied to the stack (the third stack one 20 bytes). Up to limit times, while the picked
// row / lane (+0x28 / +0x30, 16 bytes a row) isn't -1: the value there becomes residual's target clamped to [low,
// high] (atLow / atHigh 0 when at that end, else 1 / -1), the change goes to 0x2A4DB8 (VU0, with the heads),
// residual += change * (f14 + f15 * weight), and BestPickSearch (0x2A4648) picks the next one. With adaptive on,
// the picks' scores keep a running average, top and bottom, and every count + 1 picks the average is checked
// against the last one (gp-0x7050): no better stops the run; else the next check comes after SoftFloatToUInt
// (0x1F8088) of count * (top - bottom) / average more picks if (top - bottom) * 100 / average + 1 is under the
// current gap. *doneOut = the picks done. f0 as the game leaves it.
// \nPS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).\nPS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002a53c0 {
PS2X_DECOMP(0x2A53C0, SolveRowsByPicking_2A53C0, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x200);
    auto at = [&](uint32_t o) { return frame.at(o); };
    const uint32_t gp = reg(ctx, 28);
    auto copy12 = [&](uint32_t to, uint32_t from) {
        g.st64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    // the array heads (+0 the array, 16 bytes a row; residuals +4 the count) and pointers to some of them
    const uint32_t values = at(0x00), residuals = at(0x10), atLow = at(0x20), atHigh = at(0x30);
    copy12(values, arg(ctx, 0));
    copy12(residuals, arg(ctx, 1));
    g.st32(at(0xD0), arg(ctx, 4));
    copy12(atLow, arg(ctx, 2));
    g.stf(at(0xF4), ctx->f[12]);
    copy12(atHigh, arg(ctx, 3));
    g.stf(at(0xF8), ctx->f[14]);
    copy12(at(0x40), arg(ctx, 5));
    g.stf(at(0xFC), ctx->f[15]);
    copy12(at(0x50), arg(ctx, 6));
    copy12(at(0x60), arg(ctx, 7));
    g.st32(at(0xD4), at(0x40));
    g.st32(at(0xD8), at(0x50));
    copy12(at(0x70), g.ld32(at(0x200)));
    g.st32(at(0xDC), at(0x60));
    g.st32(at(0xE0), at(0x70));
    copy12(at(0x80), g.ld32(at(0x208)));
    g.st32(at(0xE4), at(0x80));
    g.st32(at(0xE8), at(0x90));
    const uint32_t third = g.ld32(at(0x210));
    g.st64(at(0x90), g.ldu64(third));
    g.st64(at(0x98), g.ldu64(third + 8));
    g.st32(at(0xA0), g.ld32(third + 0x10));
    g.st32(at(0xEC), at(0xB0));
    copy12(at(0xB0), g.ld32(at(0x218)));
    g.st32(at(0xF0), at(0xC0));
    copy12(at(0xC0), g.ld32(at(0x220)));

    const uint32_t row = at(0x228), lane = at(0x230);
    // the place of the picked row / lane in an array (16 bytes a row, as words)
    auto cell = [&](uint32_t array) { return array + (g.ld32(row) << 4) + (g.ld32(lane) << 2); };
    // a u32 to float as the game converts it (cvt.s.w, halved and doubled for one with the top bit)
    auto toFloat = [](uint32_t u) {
        if (static_cast<int32_t>(u) >= 0)
            return FPU_CVT_S_W(u);
        const float h = FPU_CVT_S_W((u >> 1) | (u & 1));
        return FPU_ADD_S(h, h);
    };
    float current = g.ldf(cell(g.ld32(residuals)));
    float target = g.ldf(cell(g.ld32(values)));
    float low = g.ldf(cell(g.ld32(at(0x40))));
    float high = g.ldf(cell(g.ld32(at(0x50))));
    float weight = g.ldf(cell(g.ld32(at(0x60))));
    const uint32_t count = g.ld32(residuals + 4);
    uint32_t checkEvery = count + 1, sinceCheck = 0;
    const int32_t limit = static_cast<int32_t>(g.ld32(at(0x238)));
    float average = 0.0f, top = 0.0f, bottom = g.ldf(gp - 0x7050);
    const float countF = toFloat(count);
    int32_t done = 0;
    if (limit > 0 && g.ld32(row) != 0xFFFFFFFFu)
    {
        float value = FPU_SUB_S(target, current);
        for (;;)
        {
            if (setCC(ctx, FPU_C_LT_S(value, low)))
                value = low;
            if (setCC(ctx, FPU_C_LT_S(high, value)))
                value = high;
            const bool isLow = setCC(ctx, FPU_C_EQ_S(value, low));
            g.stf(cell(g.ld32(values)), value);
            if (isLow)
                g.st32(cell(g.ld32(atLow)), 0);
            else
                g.stf(cell(g.ld32(atLow)), 1.0f);
            if (setCC(ctx, FPU_C_EQ_S(value, high)))
                g.st32(cell(g.ld32(atHigh)), 0);
            else
                g.stf(cell(g.ld32(atHigh)), -1.0f);
            float change = FPU_SUB_S(value, target);
            ctx->f[12] = change;
            call(rdram, ctx, runtime, 0x2A4DB8u, {residuals, g.ld32(at(0xE0)), g.ld32(at(0xE4)), g.ld32(at(0xE8)),
                                                  g.ld32(at(0xEC)), g.ld32(at(0xF0)), g.ld32(row), g.ld32(lane)});
            const float stiffness = FPU_ADD_S(g.ldf(at(0xF8)), FPU_MUL_S(g.ldf(at(0xFC)), weight));
            const uint32_t residualAt = cell(g.ld32(residuals));
            ctx->f[12] = g.ldf(at(0xF4));
            change = FPU_MUL_S(change, stiffness);
            g.stf(residualAt, FPU_ADD_S(g.ldf(residualAt), change));
            call(rdram, ctx, runtime, 0x2A4648u, {row, lane, atLow, atHigh, residuals});
            const float score = ctx->f[0];
            current = g.ldf(cell(g.ld32(residuals)));
            target = g.ldf(cell(g.ld32(values)));
            low = g.ldf(cell(g.ld32(g.ld32(at(0xD4)))));
            high = g.ldf(cell(g.ld32(g.ld32(at(0xD8)))));
            weight = g.ldf(cell(g.ld32(g.ld32(at(0xDC)))));
            if (g.ld32(at(0x240)) != 0)
            {
                // adaptive: every checkEvery picks, is the average better than at the last check?
                ++sinceCheck;
                if (checkEvery < sinceCheck)
                    sinceCheck = 0;
                if (sinceCheck == 0)
                {
                    if (setCC(ctx, FPU_C_LE_S(g.ldf(gp - 0x7050), average)))
                        g.st32(row, 0xFFFFFFFFu); // no better: stop
                    else
                    {
                        const float spread = FPU_SUB_S(top, bottom);
                        g.stf(gp - 0x7050, average);
                        average = FPU_MUL_S(FPU_ADD_S(average, average), 0.5f);
                        const float gap = FPU_ADD_S(FPU_DIV_S(FPU_MUL_S(spread, 100.0f), average), 1.0f);
                        top = score;
                        if (setCC(ctx, FPU_C_LT_S(gap, toFloat(checkEvery))))
                        {
                            ctx->f[12] = FPU_DIV_S(FPU_MUL_S(countF, spread), average);
                            checkEvery = call(rdram, ctx, runtime, 0x1F8088u, {}) + 1;
                        }
                        bottom = score;
                    }
                }
                const float step = FPU_SUB_S(score, average);
                const bool higher = setCC(ctx, FPU_C_LT_S(top, score));
                ctx->f[0] = FPU_MUL_S(step, 0.5f);
                average = FPU_ADD_S(average, ctx->f[0]);
                if (higher)
                    top = score;
                if (setCC(ctx, FPU_C_LT_S(score, bottom)))
                    bottom = score;
            }
            ++done;
            if (!(done < limit) || g.ld32(row) == 0xFFFFFFFFu)
                break;
            value = FPU_SUB_S(target, current);
        }
    }
    g.st32(g.ld32(at(0xD0)), static_cast<uint32_t>(done));
    retVoid(ctx);
}
} // namespace fn_002a53c0

// ===== 0x2A59A8 PackAndPlace_2A59A8 (was 002a59a8_PackAndPlace_2A59A8.cpp) =====
// 0x2A59A8 PackCollisionItemsAndPlace(obj, ends, setup): copies the 0x10C-byte setup block to the stack (P). With no
// items (P +0xB0) it only clears obj +0x18. Otherwise: copies of ends +0 / +0xC, obj +0xC and P +0x88 / +0x94 (12
// bytes each); the table GetTable680388 (0x297330) gets QueryFlagOrCall (0x297708) twice around bit 0x40 set and
// StreamAttachFile (0x297618) with 0x335D80; each item's 16 bytes go from P +0xAC to obj +0xC and obj +0 is
// cleared the same length; then CompareVectorArrays (0x2A4398), BestPickSearch (0x2A4648; its f0 to gp-0x7050),
// PackItemsIntoPages (0x2A4AF0: a local block, 0x70000000, P) and the placing at 0x2A53C0 with all of it.
#include "ps2x_decomp.h"
#include "ps2x_work_12409.h" // port 12409
namespace fn_002a59a8 {
PS2X_DECOMP(0x2A59A8, PackCollisionItemsAndPlace, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ends = arg(ctx, 1), setup = arg(ctx, 2), gp = reg(ctx, 28);
    const Frame frame(ctx, 0x2A0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // the setup block, P (0x10C bytes: the game copies 32 at a time, with ld when setup is 8-aligned, ldl / ldr if not)
    const uint32_t P = at(0x50);
    for (uint32_t o = 0; o < 0x108; o += 8)
        g.st64(P + o, g.ldu64(setup + o));
    g.st32(P + 0x108, g.ld32(setup + 0x108));
    auto copy12 = [&](uint32_t to, uint32_t from) {
        g.st64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    const uint32_t items = g.ld32(P + 0xB0);
    if (items == 0)
    {
        g.st32(obj + 0x18, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t endA = at(0x190), endB = at(0x1A0), place = at(0x160), lowA = at(0x170), lowB = at(0x180);
    const uint32_t pick = at(0x1D0), packed = at(0x1B0);
    copy12(lowA, P + 0x88);
    copy12(lowB, P + 0x94);
    g.st32(at(0x1E8), obj + 0x18);
    copy12(place, obj + 0xC);
    g.st32(at(0x1E4), P + 0xA0);
    copy12(endA, ends);
    g.st32(at(0x1E0), P + 0x10);
    copy12(endB, ends + 0xC);
    g.st32(at(0x1D8), P + 0x40);
    uint32_t table = call(rdram, ctx, runtime, 0x297330u, {0});
    g.st32(at(0x1EC), P + 0x64);
    g.st32(at(0x1F0), P + 0x70);
    setReg(ctx, 9, P + 0x64); // t1: the game builds the +0x1EC word there
    call(rdram, ctx, runtime, 0x297708u, {table, 0, 0});
    table = call(rdram, ctx, runtime, 0x297330u, {0});
    const uint32_t flags = g.ld32(table) | 0x40;
    g.st32(table, flags);
    table = call(rdram, ctx, runtime, 0x297330u, {0});
    call(rdram, ctx, runtime, 0x297618u, {table, 0x335D80u});
    table = call(rdram, ctx, runtime, 0x297330u, {0});
    call(rdram, ctx, runtime, 0x297708u, {table, 0, 0});
    g.st32(at(0x1DC), pick + 4);

    // each item: 16 bytes from P +0xAC to obj +0xC (the copy at the stack's +0x160), and obj +0 cleared to match
    const uint32_t to = g.ld32(place), cleared = g.ld32(obj), from = g.ld32(P + 0xAC);
    uint32_t done = 0;
    do
    {
        const uint32_t o = 0x10 * done;
        for (uint32_t k = 0; k < 0x10; k += 4)
            g.st32(to + o + k, g.ld32(from + o + k));
        for (uint32_t k = 0; k < 0x10; k += 4)
            g.st32(cleared + o + k, 0);
        ++done;
    } while (done != items);

    // t1-t3 as the game's copy loop leaves them (four at a time, so with fewer than 4 items they are what they were)
    if (items >= 4)
    {
        setReg(ctx, 9, from + 0x10 * items);
        setReg(ctx, 10, from + 0x10 * items);
        setReg(ctx, 11, to + 0x10 * items);
    }
    else
        setReg(ctx, 9, cleared);
    call(rdram, ctx, runtime, 0x2A4398u, {endA, endB, obj, lowA, lowB});
    ctx->f[12] = g.ldf(P + 0xFC);
    call(rdram, ctx, runtime, 0x2A4648u, {pick, g.ld32(at(0x1DC)), endA, endB, place});
    g.stf(gp - 0x7050, ctx->f[0]);
    const uint32_t pages12409 = ps2x_work_12409::setUpCollisionWorkBlock(rdram, ctx, runtime); // port 12409 (was the scratchpad 0x70000000)
    call(rdram, ctx, runtime, 0x2A4AF0u, {packed, pages12409, P});
    g.st32(at(0x00), g.ld32(at(0x1E0)));
    g.st32(at(0x08), g.ld32(at(0x1D8)));
    g.st32(at(0x18), g.ld32(at(0x1EC)));
    g.st32(at(0x10), packed);
    g.st32(at(0x20), g.ld32(at(0x1F0)));
    g.st32(at(0x28), g.ld32(at(0x1D0)));
    g.st32(at(0x30), g.ld32(at(0x1D4)));
    g.st32(at(0x38), g.ld32(P + 0x104));
    g.st32(at(0x40), g.ld32(P + 0x108));
    ctx->f[15] = g.ldf(P + 0xF8);
    ctx->f[12] = g.ldf(P + 0xFC);
    ctx->f[13] = g.ldf(P + 0x100);
    ctx->f[14] = g.ldf(P + 0xF4);
    call(rdram, ctx, runtime, 0x2A53C0u, {obj, place, endA, endB, g.ld32(at(0x1E8)), lowA, lowB, g.ld32(at(0x1E4))});
    retVoid(ctx);
}
} // namespace fn_002a59a8

// ===== 0x2A5EE8 ScaleRotateMatrixBlock (was 002a5ee8_ScaleRotateMatrixBlock.cpp) =====
// 0x2A5EE8 ScaleRotateMatrixBlock (m, x): scales m's first twelve floats by x+0xC (re-read after each store, with the game's load order), then
// replaces m's three 4-float rows at +0x30/+0x40/+0x50 by x's 3x3 (rows of 0x10) transposed times them: row r =
// x[0][r]*row0 + x[1][r]*row1 + x[2][r]*row2. f0 is left as the last element (+0x5C); v0 is untouched
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a5ee8 {
PS2X_DECOMP(0x2A5EE8, ScaleRotateMatrixBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0), x = arg(ctx, 1);
    // the scale: m+0..+0x10 are loaded before the first store, m+0x14..+0x24 before the second, m+0x28/+0x2C before the third
    float v[12];
    for (int i = 0; i <= 4; ++i)
        v[i] = g.ldf(m + i * 4);
    g.stf(m, mul_s(v[0], g.ldf(x + 0xC)));
    for (int i = 5; i <= 9; ++i)
        v[i] = g.ldf(m + i * 4);
    const float s1 = g.ldf(x + 0xC);
    g.stf(m + 4, mul_s(v[1], s1));
    v[10] = g.ldf(m + 0x28);
    v[11] = g.ldf(m + 0x2C);
    for (int i = 2; i < 12; ++i)
        g.stf(m + i * 4, mul_s(v[i], g.ldf(x + 0xC)));
    // the rotation
    float row[3][4], rot[3][3];
    for (int k = 0; k < 3; ++k)
        for (int c = 0; c < 4; ++c)
            row[k][c] = g.ldf(m + 0x30 + k * 0x10 + c * 4);
    for (int r = 0; r < 3; ++r)
        for (int k = 0; k < 3; ++k)
            rot[r][k] = g.ldf(x + k * 0x10 + r * 4); // x's column r
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c)
        {
            ctx->f[0] = add_s(add_s(mul_s(row[0][c], rot[r][0]), mul_s(row[1][c], rot[r][1])), mul_s(row[2][c], rot[r][2]));
            g.stf(m + 0x30 + r * 0x10 + c * 4, ctx->f[0]);
        }
    retVoid(ctx);
}
} // namespace fn_002a5ee8

// ===== 0x2A61C0 AddRowsTimesVector6 (was 002a61c0_AddRowsTimesVector6.cpp) =====
// 0x2A61C0 AddRowsTimesVector6 (acc, rows, v): acc (4 floats) += the sum of the six 4-float rows at rows (0x10 apart) each times one of v's six
// floats (v+0, +4, +8, +0x10, +0x14, +0x18), added row by row; the sum is also left on the stack
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a61c0 {
PS2X_DECOMP(0x2A61C0, AddRowsTimesVector6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t acc = arg(ctx, 0), rows = arg(ctx, 1), v = arg(ctx, 2);
    static const uint32_t kV[6] = {0, 4, 8, 0x10, 0x14, 0x18};
    float sum[4];
    for (int c = 0; c < 4; ++c)
    {
        sum[c] = mul_s(g.ldf(rows + c * 4), g.ldf(v));
        for (int r = 1; r < 6; ++r)
            sum[c] = add_s(sum[c], mul_s(g.ldf(rows + r * 0x10 + c * 4), g.ldf(v + kV[r])));
    }
    const uint32_t sp = frame.at(0);
    for (int c = 0; c < 4; ++c)
        g.stf(sp + c * 4, sum[c]);
    float a[4];
    for (int c = 0; c < 4; ++c)
        a[c] = add_s(g.ldf(acc + c * 4), sum[c]);
    for (int c = 0; c < 4; ++c)
        g.stf(acc + c * 4, a[c]);
    ctx->f[0] = a[3];
    retVoid(ctx);
}
} // namespace fn_002a61c0

// ===== 0x2A6338 GatherAndCorrect_2A6338 (was 002a6338_GatherAndCorrect_2A6338.cpp) =====
// 0x2A6338 GatherAndCorrect_2A6338(out, block, a, b, c, d, e; f12 dt): copies the out head (12 bytes: the
// array, 16 bytes a row, and its count) and the 0x88-byte block (B) to the stack, and the five other heads. Clears
// out's rows. For each group i (B +0x7C of them; B +0x40 the rows per group) and each of its rows: the row named
// by the next index (from B +0x28 on) of out gets AddRowsTimesVector6 (0x2A61C0) of the next 0x60-byte entry (from
// B +0) and e's +i * 0x20, then that entry goes through ScaleRotateMatrixBlock (0x2A5EE8) with d's +i * 0x30. Then
// each out word -= (b - a * c / dt) / dt (the same place in a, b and c; 1 / dt taken once).
// \nPS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002a6338 {
PS2X_DECOMP(0x2A6338, GatherAndCorrect_2A6338, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x1D0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    const uint32_t heads = at(0x00), B = at(0x10);
    auto setLoHi = [&](uint64_t v) {
        ctx->lo = sext(static_cast<uint32_t>(v));
        ctx->hi = sext(static_cast<uint32_t>(v >> 32));
    };
    auto mult = [&](uint32_t x, uint32_t y) {
        setLoHi(static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y)));
        return static_cast<uint32_t>(ctx->lo);
    };
    const uint32_t block = arg(ctx, 1);
    setReg(ctx, 12, B); // t4: the game saves the whole register (sq) around the calls below
    uint64_t t4[2];
    std::memcpy(t4, &ctx->r[12], 16);
    g.st32(at(0xF0), heads);
    g.st64(heads, g.ldu64(arg(ctx, 0)));
    g.st32(heads + 8, g.ld32(arg(ctx, 0) + 8));
    // (the game's copy goes 32 bytes at a time, with ld when block is 8-aligned, ldl / ldr if not)
    g.st32(at(0x108), at(0xA0));
    g.st32(at(0x10C), at(0xB0));
    g.st32(at(0xFC), at(0xC0));
    g.st32(at(0x100), at(0xD0));
    g.st32(at(0x104), at(0xE0));
    for (uint32_t o = 0; o < 0x88; o += 8)
        g.st64(B + o, g.ldu64(block + o));
    const int argOf[5] = {2, 3, 4, 5, 6};
    for (uint32_t k = 0; k < 5; ++k)
    {
        const uint32_t from = arg(ctx, argOf[k]);
        g.st64(at(0xA0 + 0x10 * k), g.ldu64(from));
        g.st32(at(0xA8 + 0x10 * k), g.ld32(from + 8));
    }
    ctx->f[0] = 1.0f;
    const float invDt = FPU_DIV_S(1.0f, ctx->f[12]);
    g.st32(at(0xF4), g.ld32(B));
    const uint32_t outCount = g.ld32(g.ld32(at(0xF0)) + 4);
    g.st32(at(0xF8), g.ld32(B + 0x28));
    if (outCount != 0)
    {
        const uint32_t rows = g.ld32(g.ld32(at(0xF0)));
        uint32_t i = 0;
        do
        {
            for (uint32_t k = 0; k < 0x10; k += 4)
                g.st32(rows + 0x10 * i + k, 0);
            ++i;
        } while (i != outCount);
    }

    // the groups: each row of group i adds an entry times e's +i * 0x20 into the row its index names
    const uint32_t groups = g.ld32(B + 0x7C);
    if (groups != 0)
    {
        uint32_t i = 0, entryOffset = 0;
        do
        {
            uint32_t done = 0;
            if (g.ld32(g.ld32(B + 0x40) + 4 * i) != 0)
            {
                const uint32_t dOffset = mult(i, 0x30);
                const uint32_t eRow = g.ld32(g.ld32(at(0x104))) + 32 * i;
                uint32_t index = g.ld32(at(0xF8));
                uint32_t entry = entryOffset + g.ld32(at(0xF4));
                do
                {
                    const uint32_t target = g.ld32(g.ld32(at(0xF0))) + (g.ld32(index) << 4);
                    index += 4;
                    std::memcpy(&ctx->r[12], t4, 16);
                    g.st64(at(0x110), t4[0]);
                    g.st64(at(0x118), t4[1]);
                    call(rdram, ctx, runtime, 0x2A61C0u, {target, entry, eRow});
                    entryOffset += 0x60;
                    ++done;
                    call(rdram, ctx, runtime, 0x2A5EE8u, {entry, g.ld32(g.ld32(at(0x100))) + dOffset});
                    entry += 0x60;
                    uint64_t back[2] = {g.ld64(at(0x110)), g.ld64(at(0x118))};
                    std::memcpy(&ctx->r[12], back, 16);
                } while (done != g.ld32(g.ld32(B + 0x40) + 4 * i));
            }
            g.st32(at(0xF8), g.ld32(at(0xF8)) + (g.ld32(g.ld32(B + 0x40) + 4 * i) << 2));
            ++i;
        } while (i != g.ld32(B + 0x7C));
    }

    // each out word -= (b - a * c / dt) / dt
    const uint32_t heads2 = g.ld32(at(0xF0));
    const uint32_t count = g.ld32(heads2 + 4);
    if (count != 0)
    {
        const uint32_t c = g.ld32(g.ld32(at(0xFC))), a = g.ld32(g.ld32(at(0x108))), b = g.ld32(g.ld32(at(0x10C)));
        const uint32_t out = g.ld32(heads2);
        for (uint32_t k = 0; k != count; ++k)
            for (uint32_t j = 0; j < 0x10; j += 4)
            {
                const uint32_t o = 0x10 * k + j;
                const float ac = FPU_MUL_S(FPU_MUL_S(g.ldf(a + o), g.ldf(c + o)), invDt);
                const float fix = FPU_MUL_S(FPU_SUB_S(g.ldf(b + o), ac), invDt);
                g.stf(out + o, FPU_SUB_S(g.ldf(out + o), fix));
                // f0 as the game leaves it: with one row (done on its own) a * c / dt, else the last fix
                ctx->f[0] = count == 1 ? ac : fix;
            }
    }
    retVoid(ctx);
}
} // namespace fn_002a6338

// ===== 0x2A69F0 RoundedBoxInertia (was 002a69f0_RoundedBoxInertia.cpp) =====
// 0x2A69F0 RoundedBoxInertia (box, inertia, offset): the unit-mass inertia of a box shape (half extents +0x40..+0x48) with rounded edges of
// radius +0x4C: without rounding (radius <= 0) the plain box terms times gp-0x7F5C; otherwise each axis sums the box,
// slab, edge-cylinder and corner-sphere terms (weights gp-0x7F70..-0x7F60) over the rounded volume. inertia+0..+8 = the
// axes, +0xC..+0x14 = 0, +0x18 = 1.0; offset+0..+8 = 0. Returns that volume in f0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a69f0 {
PS2X_DECOMP(0x2A69F0, RoundedBoxInertia, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), out = arg(ctx, 1), offset = arg(ctx, 2);
    const float X = g.ldf(box + 0x40), Y = g.ldf(box + 0x44), Z = g.ldf(box + 0x48), R = g.ldf(box + 0x4C);
    const float xx = mul_s(X, X), yy = mul_s(Y, Y), zz = mul_s(Z, Z);
    const float sYZ = add_s(yy, zz), sZX = add_s(zz, xx), sXY = add_s(xx, yy);
    float volume = mul_s(mul_s(X, mul_s(Y, 8.0f)), Z);
    if (lt_s(0.0f, R))
    {
        const float wBox = g.ldf(0x6BB070u - 0x7F64u), wSlab = g.ldf(0x6BB070u - 0x7F60u);
        const float wEdge = g.ldf(0x6BB070u - 0x7F68u), wCorner = g.ldf(0x6BB070u - 0x7F6Cu), wCorner2 = g.ldf(0x6BB070u - 0x7F70u);
        const float rr = mul_s(R, R), r3 = mul_s(R, mul_s(R, 3.0f)), rEdge = mul_s(R, wEdge);
        const float halfRR = mul_s(rr, 0.5f), sphere = mul_s(add_s(rr, rr), wCorner2);
        // axis a with the other two b, c (cyclic: x -> y, z; y -> z, x; z -> x, y)
        const auto axis = [&](float a, float b, float c, float sBC) {
            const float bc = add_s(b, c), bc3 = mul_s(mul_s(bc, bc), bc);
            const float t1 = mul_s(mul_s(mul_s(mul_s(add_s(R, a), mul_s(b, 8.0f)), c), sBC), wBox);
            const float t2 = mul_s(mul_s(mul_s(add_s(mul_s(R, add_s(mul_s(R, bc), mul_s(b, mul_s(c, 6.0f)))), bc3), mul_s(R, 8.0f)), a), wBox);
            const float t3 = mul_s(mul_s(mul_s(add_s(mul_s(r3, bc), mul_s(bc3, 4.0f)), R), R), wSlab);
            const float t4 = mul_s(mul_s(mul_s(add_s(add_s(halfRR, sBC), add_s(halfRR, sBC)), a), rEdge), R);
            const float t5 = mul_s(mul_s(mul_s(mul_s(add_s(sphere, sBC), rEdge), R), R), wCorner);
            return add_s(add_s(add_s(add_s(t1, t2), t3), t4), t5);
        };
        const float ix = axis(X, Y, Z, sYZ), iy = axis(Y, Z, X, sZX), iz = axis(Z, X, Y, sXY);
        const float faces = mul_s(R, mul_s(add_s(add_s(mul_s(X, Y), mul_s(Y, Z)), mul_s(Z, X)), 8.0f));
        const float span = add_s(add_s(add_s(add_s(X, Y), Z), add_s(add_s(X, Y), Z)), mul_s(R, wCorner));
        volume = add_s(volume, add_s(faces, mul_s(mul_s(R, rEdge), span)));
        g.stf(out + 8, div_s(iz, volume));
        g.stf(out, div_s(ix, volume));
        g.stf(out + 4, div_s(iy, volume));
    }
    else
    {
        const float k = g.ldf(0x6BB070u - 0x7F5Cu);
        g.stf(out + 8, mul_s(sXY, k));
        g.stf(out, mul_s(sYZ, k));
        g.stf(out + 4, mul_s(sZX, k));
    }
    g.st32(out + 0xC, 0);
    g.stf(out + 0x18, 1.0f);
    g.st32(out + 0x10, 0);
    g.st32(out + 0x14, 0);
    const uint32_t zero = g.ld32(out + 0xC);
    g.st32(offset, zero);
    g.st32(offset + 8, zero);
    g.st32(offset + 4, zero);
    ctx->f[0] = volume;
    retVoid(ctx);
}
} // namespace fn_002a69f0

// ===== 0x2A6D60 BoxBounds (was 002a6d60_BoxBounds.cpp) =====
// 0x2A6D60 BoxBounds (box, matrix, -, out): the world bounds of a box shape (half extents +0x40..+0x48, margin +0x4C): with a
// matrix, each axis' reach is the |rotation| column dotted with the extents, plus the margin, around the matrix origin
// (+0x30); out+0 = max corner, out+0x10 = min corner. Without one, +-(extent + margin). Returns out
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a6d60 {
PS2X_DECOMP(0x2A6D60, BoxBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t box = arg(ctx, 0), matrix = arg(ctx, 1), out = arg(ctx, 3);
    const float hz = g.ldf(box + 0x48), margin = g.ldf(box + 0x4C), hx = g.ldf(box + 0x40), hy = g.ldf(box + 0x44);
    const uint32_t sp = frame.at(0);
    g.stf(sp, margin); g.stf(sp + 4, margin); g.stf(sp + 8, margin);
    g.stf(sp + 0x10, hx); g.stf(sp + 0x14, hy); g.stf(sp + 0x18, hz);
    if (matrix != 0)
    {
        const auto reach = [&](int axis) {
            const float a = abs_s(g.ldf(matrix + axis * 4)), b = abs_s(g.ldf(matrix + 0x10 + axis * 4)), c = abs_s(g.ldf(matrix + 0x20 + axis * 4));
            return add_s(add_s(mul_s(hx, a), mul_s(hy, b)), mul_s(hz, c));
        };
        float ex = reach(0);
        g.stf(out, ex);
        float ey = reach(1);
        g.stf(out + 4, ey);
        float ez = reach(2);
        ex = add_s(ex, margin);
        ez = add_s(ez, margin);
        g.stf(out, ex);
        ey = add_s(ey, margin);
        g.stf(out + 8, ez);
        g.stf(out + 4, ey);
        g.stf(out + 0x10, sub_s(g.ldf(matrix + 0x30), ex));
        g.stf(out + 0x14, sub_s(g.ldf(matrix + 0x34), ey));
        g.stf(out + 0x18, sub_s(g.ldf(matrix + 0x38), ez));
        g.stf(out, add_s(g.ldf(matrix + 0x30), ex));
        const float maxY = add_s(g.ldf(matrix + 0x34), ey);
        g.stf(out + 4, maxY);
        g.stf(out + 8, add_s(g.ldf(matrix + 0x38), ez));
        ctx->f[0] = maxY;
    }
    else
    {
        const float z = add_s(hz, margin), x = add_s(hx, margin), y = add_s(hy, margin);
        g.stf(out + 8, z);
        g.stf(out, x);
        g.stf(out + 4, y);
        g.stf(out + 0x10, neg_s(x));
        g.stf(out + 0x14, neg_s(y));
        ctx->f[0] = neg_s(z);
        g.stf(out + 0x18, ctx->f[0]);
    }
    ret(ctx, out);
}
} // namespace fn_002a6d60

// ===== 0x2A6EC0 BoxContactPoints_2A6EC0 (was 002a6ec0_BoxContactPoints_2A6EC0.cpp) =====
// 0x2A6EC0 BoxContactPoints_2A6EC0(box, flip, n, out): the contact points of a box (half sizes box +0x40 /
// +0x44 / +0x48, its axes the unit ones: a local matrix at the stack's +0x40, whose +0x4C word gets bits 0x20003
// on top of what was there) pushed along n. Each axis with (n . axis)^2 > 0.25 steps to the n side (the count of
// steps to the minus side is kept as a parity); the others are flat. No flat axis: one point, out = n, out +0x54 =
// 1. One flat axis k: two points (the ends along k), out = (k x n) x k normalized by NormalizeOrUp (0x2B4830),
// +0x54 = 2. Two or more: four corners across the two other axes, the signs from the pair at 0x6B3A20 flipping in
// turn (which one first from flip xor (n . axis k > 0)), out = axis k * (1 - 2 * parity), +0x54 = 4. The points go
// to out +0x50 (set to out +0x10); out +0xC = point 0 . out. Returns out (f0 that dot).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_002a6ec0 {
PS2X_DECOMP(0x2A6EC0, BoxContactPoints_2A6EC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), n = arg(ctx, 2), out = arg(ctx, 3);
    const uint64_t flip = reg64(ctx, 5);
    const Frame frame(ctx, 0xE0);
    auto at = [&](uint32_t o) { return frame.at(o); };
    // on the stack: dots (n . axis) at +0, steps at +0x10, the centre at +0x20, half sizes at +0x30, the axes (a
    // matrix) at +0x40, a cross product at +0x80, the sign pair at +0x90; an axis number of -1 (three flat axes)
    // reads the word before, as in the game
    auto dotAt = [&](int32_t i) { return at(0x00) + static_cast<uint32_t>(4 * i); };
    auto stepAt = [&](int32_t i) { return at(0x10) + static_cast<uint32_t>(4 * i); };
    auto halfAt = [&](int32_t i) { return at(0x30) + static_cast<uint32_t>(4 * i); };
    auto axisAt = [&](int32_t i) { return at(0x40) + static_cast<uint32_t>(16 * i); };
    const uint32_t centre = at(0x20), cross = at(0x80), signs = at(0x90);
    const float one = 1.0f, zero = 0.0f;
    g.stf(at(0x40), one);
    g.st32(at(0x4C), g.ld32(at(0x4C)) | 0x20003u);
    g.stf(at(0x68), one);
    g.stf(at(0x54), one);
    for (uint32_t o : {0x50u, 0x48u, 0x44u, 0x64u, 0x60u, 0x58u, 0x78u, 0x74u, 0x70u})
        g.stf(at(o), zero);
    g.st32(out + 0x50, out + 0x10);
    const float nx = g.ldf(n), ny = g.ldf(n + 4), nz = g.ldf(n + 8);
    const float hx = g.ldf(box + 0x40), hy = g.ldf(box + 0x44), hz = g.ldf(box + 0x48);
    g.st64(centre, g.ldu64(at(0x70)));
    g.st32(centre + 8, g.ld32(at(0x78)));
    g.stf(halfAt(0), hx);
    g.stf(halfAt(1), hy);
    g.stf(halfAt(2), hz);

    int32_t flat = 0, k = 0;
    uint32_t parity = 0;
    for (int32_t i = 0; i < 3; ++i)
    {
        const uint32_t axis = axisAt(i);
        float d = FPU_ADD_S(FPU_MUL_S(nx, g.ldf(axis)), FPU_MUL_S(ny, g.ldf(axis + 4)));
        d = FPU_ADD_S(d, FPU_MUL_S(nz, g.ldf(axis + 8)));
        g.stf(dotAt(i), d);
        if (setCC(ctx, FPU_C_LT_S(0.25f, FPU_MUL_S(d, d))))
        {
            // a step of half the size, to the side n is on
            if (setCC(ctx, FPU_C_LT_S(zero, d)))
                g.stf(stepAt(i), g.ldf(halfAt(i)));
            else
            {
                parity ^= 1;
                g.stf(stepAt(i), FPU_NEG_S(g.ldf(halfAt(i))));
            }
            for (uint32_t c = 0; c < 12; c += 4)
                g.stf(centre + c, FPU_ADD_S(g.ldf(centre + c), FPU_MUL_S(g.ldf(axis + c), g.ldf(stepAt(i)))));
        }
        else
        {
            // a flat axis: k is the first one; with a second, the axis that isn't flat (3 - both)
            ++flat;
            g.st32(stepAt(i), 0);
            k = flat == 1 ? i : 3 - (i + k);
        }
    }

    const uint32_t points = g.ld32(out + 0x50);
    if (flat == 0)
    {
        // a corner: one point
        g.st64(out, g.ldu64(n));
        g.st32(out + 8, g.ld32(n + 8));
        g.st64(points, g.ldu64(centre));
        g.st32(points + 8, g.ld32(centre + 8));
        g.st16(out + 0x54, 1);
    }
    else if (flat == 1)
    {
        // an edge along axis k: its two ends, and out = (k x n) x k, normalized
        const uint32_t half = halfAt(k), axis = axisAt(k);
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(points + c, FPU_ADD_S(g.ldf(centre + c), FPU_MUL_S(g.ldf(axis + c), FPU_NEG_S(g.ldf(half)))));
        for (uint32_t c = 0; c < 12; c += 4)
            g.stf(points + 0x10 + c, FPU_ADD_S(g.ldf(centre + c), FPU_MUL_S(g.ldf(axis + c), g.ldf(half))));
        const float ax = g.ldf(axis), ay = g.ldf(axis + 4), az = g.ldf(axis + 8);
        const float mx = g.ldf(n), my = g.ldf(n + 4), mz = g.ldf(n + 8); // n again (the points may be on it)
        const float cx = FPU_SUB_S(FPU_MUL_S(ay, mz), FPU_MUL_S(az, my));
        g.stf(cross, cx);
        const float cy = FPU_SUB_S(FPU_MUL_S(az, mx), FPU_MUL_S(ax, mz));
        g.stf(cross + 4, cy);
        const float cz = FPU_SUB_S(FPU_MUL_S(ax, my), FPU_MUL_S(ay, mx));
        g.stf(cross + 8, cz);
        g.stf(out + 4, FPU_SUB_S(FPU_MUL_S(cz, ax), FPU_MUL_S(cx, az)));
        g.stf(out + 8, FPU_SUB_S(FPU_MUL_S(cx, ay), FPU_MUL_S(cy, ax)));
        g.stf(out + 0, FPU_SUB_S(FPU_MUL_S(cy, az), FPU_MUL_S(cz, ay)));
        call(rdram, ctx, runtime, 0x2B4830u, {out, out});
        g.st16(out + 0x54, 2);
    }
    else
    {
        // a face: four corners across the other two axes (u, then w), the signs flipping in turn
        g.st64(signs, g.ldu64(0x6B3A20u));
        const uint32_t u = (1u << (static_cast<uint32_t>(k) & 31)) & 3, w = (1u << u) & 3;
        const bool nSide = setCC(ctx, FPU_C_LT_S(zero, g.ldf(dotAt(k))));
        const float parityF = FPU_CVT_S_W(parity);
        uint32_t which = (flip ^ (nSide ? 1u : 0u)) != 0 ? 1u : 0u;
        const uint32_t axisU = axisAt(static_cast<int32_t>(u)), axisW = axisAt(static_cast<int32_t>(w));
        const uint32_t halfU = halfAt(static_cast<int32_t>(u)), halfW = halfAt(static_cast<int32_t>(w));
        uint32_t p = points;
        for (int corner = 0; corner < 4; ++corner)
        {
            float xyz[3];
            for (uint32_t c = 0; c < 3; ++c)
            {
                const float step = FPU_MUL_S(g.ldf(signs), g.ldf(halfU));
                xyz[c] = FPU_ADD_S(g.ldf(centre + 4 * c), FPU_MUL_S(g.ldf(axisU + 4 * c), step));
                g.stf(p + 4 * c, xyz[c]);
            }
            for (uint32_t c = 0; c < 3; ++c)
            {
                xyz[c] = FPU_ADD_S(xyz[c], FPU_MUL_S(g.ldf(axisW + 4 * c), FPU_MUL_S(g.ldf(signs + 4), g.ldf(halfW))));
                g.stf(p + 4 * c, xyz[c]);
            }
            g.stf(signs + 4 * which, FPU_NEG_S(g.ldf(signs + 4 * which)));
            which ^= 1;
            p += 0x10;
        }
        const float scale = FPU_SUB_S(one, FPU_ADD_S(parityF, parityF));
        const uint32_t axis = axisAt(k);
        g.stf(out + 8, FPU_MUL_S(g.ldf(axis + 8), scale));
        g.stf(out + 0, FPU_MUL_S(g.ldf(axis), scale));
        g.stf(out + 4, FPU_MUL_S(g.ldf(axis + 4), scale));
        g.st16(out + 0x54, 4);
    }
    // out +0xC: point 0 . out
    const uint32_t first = g.ld32(out + 0x50);
    float d = FPU_ADD_S(FPU_MUL_S(g.ldf(first), g.ldf(out)), FPU_MUL_S(g.ldf(first + 4), g.ldf(out + 4)));
    d = FPU_ADD_S(d, FPU_MUL_S(g.ldf(first + 8), g.ldf(out + 8)));
    g.stf(out + 0xC, d);
    ctx->f[0] = d;
    ret(ctx, out);
}
} // namespace fn_002a6ec0

// ===== 0x2A7428 SweepBox_2A7428 (was 002a7428_SweepBox_2A7428.cpp) =====
// 0x2A7428 SweepBox_2A7428(box, from, to, hit): moves a sphere (radius box +0x4C) from `from` toward `to` against
// an axis-aligned box centred on the origin (half extents box +0x40 / +0x44 / +0x48), walking the box's features:
// each axis is classed by where the position is (-1 below, +1 above, 0 inside the slab), and the count of inside
// axes picks the feature:
//   0  a corner: the sphere around it (IntersectRaySphere_2AA9B8), or one of the three faces next to it
//      (IntersectRayPlane_2AA858) the motion goes in through, whichever comes first;
//   1  an edge along the inside axis: the cylinder around it (IntersectRayCylinder_2AA350, axis from the unit
//      table at 0x6AE348), the planes that end the edge or the faces next to it;
//   2  a face: the face plane moved out by the radius, or the side planes that leave it;
//   3  inside the box: the normal is the nearest face's.
// Moving to a plane changes the class and goes on, up to six times. hit = {+0 box, +4 position, +0x10 normal,
// +0x1C t (summed over the steps)}; returns 1 on a hit (position and normal written), else 0. The ray tests'
// answers (+0 / +4) are the numerator and denominator of the step fraction; two are compared by cross products.
// Every vector the game keeps on the stack is kept at the same stack offsets here (the ray tests take pointers to
// them), and the registers it leaves are kept as the game leaves them.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002a7428 {
PS2X_DECOMP(0x2A7428, SweepBox_2A7428, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    enum { V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10, T3 = 11, T4 = 12, T5 = 13, T6 = 14 };
    float *const f = ctx->f;
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const uint32_t box = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    const Frame frame(ctx, 0x1C0);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    const auto ld = [&](uint32_t at) { return g.ldf(at); };
    const auto st = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) { // ldl/ldr + lw, sdl/sdr + sw
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const auto copy8 = [&](uint32_t dst, uint32_t src, int r) { // ldl/ldr, sdl/sdr
        const uint64_t v = g.ldu64(src);
        setReg64(ctx, r, v);
        g.stu64(dst, v);
    };
    // PS2RECOMP-QUIRK: float math (add.s, sub.s, mul.s, div.s, neg.s and the compares) goes through the PS2 float
    // helpers, a div.s by 0 included; bltz / blez on the ray tests' answers test the low word only (the EE tests
    // all 64 bits)
    const auto answer = [&] { return static_cast<int32_t>(reg(ctx, 2)); };
    // the stack: the position, `to`, the motion, the half extents, the motion's sign and the position's class per
    // axis, the normal, the best answer so far, the corner, and the answers being tried
    const uint32_t pos = sp(0u), toCopy = sp(0x10u), delta = sp(0x20u), half = sp(0x30u), sign = sp(0x40u);
    const uint32_t region = sp(0x50u), normal = sp(0x60u), best = sp(0x70u), corner = sp(0x80u);
    const uint32_t tryFace = sp(0x90u), edgeBest = sp(0xA0u), tryEdge = sp(0xB0u), trySide = sp(0xC0u);
    const uint32_t itersAt = sp(0xD4u);

    R(T2, 0u);
    int32_t lastInside = 0; // s6: the one inside axis, or (with two) the one outside axis
    g.st32(sp(0xD0u), hit);
    const float radius = ld(box + 0x4Cu);
    float faceSign = 1.0f; // f23
    R(A3, 0u);
    uint32_t inside = 0;
    f[2] = ld(box + 0x40u);
    f[0] = ld(box + 0x44u);
    f[1] = ld(box + 0x48u);
    copy12(pos, from, V1, T0);
    R(V1, 6u);
    f[6] = ld(0x6B3A28u); // the "nearest face" distance to beat
    g.st32(itersAt, 6u);
    copy12(toCopy, to, A1, T0);
    st(half, f[2]);
    st(half + 4u, f[0]);
    st(half + 8u, f[1]);
    f[0] = ld(toCopy);
    f[4] = ld(pos);
    f[1] = ld(toCopy + 4u);
    f[5] = sub_s(f[0], f[4]);
    f[2] = ld(pos + 4u);
    f[0] = ld(toCopy + 8u);
    f[3] = ld(pos + 8u);
    f[1] = sub_s(f[1], f[2]);
    st(delta, f[5]);
    f[0] = sub_s(f[0], f[3]);
    st(delta + 4u, f[1]);
    st(delta + 8u, f[0]);
    f[7] = 0.0f;
    f[9] = faceSign;
    f[8] = -1.0f;
    R(T6, 1u);
    R(T5, 2u);
    R(T4, 3u);

    // class each axis; remember the face the position is furthest outside of (or least inside)
    const auto classify = [&](uint32_t k, float d, int p) {
        const uint32_t o = 4u * k;
        if (!le_s(f[7], d))
            f[0] = -1.0f;
        else if (!lt_s(f[7], d))
            f[0] = 0.0f;
        else
            f[0] = 1.0f;
        st(sign + o, f[0]);
        f[1] = ld(half + o);
        f[2] = neg_s(f[1]);
        f[0] = sub_s(f[2], f[p]);
        if (lt_s(f[6], f[0]))
        {
            faceSign = -1.0f;
            f[6] = f[0];
            R(T2, k);
        }
        f[0] = sub_s(f[p], f[1]);
        if (lt_s(f[6], f[0]))
        {
            faceSign = 1.0f;
            f[6] = f[0];
            R(T2, k);
        }
        f[0] = ld(pos + o);
        if (lt_s(f[0], f[2]))
            st(region + o, f[8]);
        else if (lt_s(f[1], f[0]))
            st(region + o, f[9]);
        else
        {
            ++inside;
            R(A3, inside);
            if (inside == 1u)
                lastInside = static_cast<int32_t>(k);
            else if (inside == 2u)
                lastInside = 3 - (static_cast<int32_t>(k) + lastInside);
            g.st32(region + o, 0u);
        }
    };
    classify(0u, f[5], 4);
    for (uint32_t k = 1; k < 3u; ++k)
    {
        f[0] = ld(delta + 4u * k);
        f[3] = ld(pos + 4u * k);
        classify(k, f[0], 3);
    }
    R(A1, sp(0xCu));
    R(A2, sp(0xCu));
    R(T0, sp(0x3Cu));
    R(T1, sp(0x4Cu));
    R(T3, sp(0x34u));

    R(A1, hit);
    R(A2, normal);
    g.st32(hit + 0x1Cu, 0u);
    g.st32(hit, box);
    g.st32(sp(0xDCu), sp(4u * static_cast<uint32_t>(reg(ctx, T2)))); // the nearest face's axis
    const float one = 1.0f; // f24
    const float zero = ld(hit + 0x1Cu); // f22: 0
    g.st32(sp(0xD8u), normal);

    enum { Advance, Normalize, Done } next;
    for (;;)
    {
        if ((inside & 2u) == 0u)
        {
            // the corner of the box's features: half extents times the class
            f[3] = ld(half);
            f[1] = ld(region);
            f[2] = ld(region + 4u);
            f[1] = mul_s(f[1], f[3]);
            f[4] = ld(half + 4u);
            f[0] = ld(region + 8u);
            f[3] = ld(half + 8u);
            f[2] = mul_s(f[2], f[4]);
            st(corner, f[1]);
            f[0] = mul_s(f[0], f[3]);
            st(corner + 4u, f[2]);
            st(corner + 8u, f[0]);
            if (inside == 0u)
            {
                // a corner: its sphere
                R(A2, delta);
                R(A0, best);
                R(A1, pos);
                R(A3, corner);
                f[12] = radius;
                call(rdram, ctx, runtime, 0x2AA9B8u, {}); // IntersectRaySphere(best, pos, delta, corner)
                int32_t found = answer();
                R(A2, corner);
                if (found < 0)
                    return ret(ctx, 0u);
                f[1] = 0.0f;
                if (le_s(radius, f[1]))
                    found = 0;
                f[0] = ld(best);
                if (found > 0)
                {
                    const bool touching = eq_s(f[0], f[1]);
                    f[3] = ld(corner);
                    if (touching)
                    {
                        // already touching: the normal is from the corner
                        f[1] = ld(pos);
                        f[2] = ld(pos + 4u);
                        f[1] = sub_s(f[1], f[3]);
                        f[4] = ld(corner + 4u);
                        f[0] = ld(pos + 8u);
                        f[3] = ld(corner + 8u);
                        f[2] = sub_s(f[2], f[4]);
                        st(normal, f[1]);
                        f[0] = sub_s(f[0], f[3]);
                        st(normal + 4u, f[2]);
                        st(normal + 8u, f[0]);
                        f[12] = 1.0f;
                        R(A0, g.ld32(sp(0xD8u)));
                        next = Normalize;
                        goto out;
                    }
                }
                // the faces next to the corner that the motion goes in through
                R(A3, g.ld32(sp(0xE0u)));
                int32_t face = -1;
                const float zeroF = 0.0f; // f20
                for (uint32_t k = 0; k < 3u; ++k)
                {
                    const uint32_t o = 4u * k;
                    if (k == 0u)
                    {
                        f[12] = ld(region);
                        f[0] = ld(sign);
                    }
                    else
                    {
                        if (k == 1u)
                            f[0] = ld(sign + 4u);
                        // (for k == 2, f0 already holds sign[2])
                        f[12] = ld(region + o);
                    }
                    f[0] = mul_s(f[0], f[12]);
                    if (k == 1u)
                        R(A0, tryFace);
                    if (k == 2u)
                        R(A3, 2u);
                    if (lt_s(f[0], zeroF))
                    {
                        f[13] = ld(half + o);
                        R(A0, tryFace);
                        R(A1, pos);
                        R(A2, delta);
                        R(A3, k);
                        call(rdram, ctx, runtime, 0x2AA858u, {}); // IntersectRayPlane(try, pos, delta, k, side, half)
                        const int32_t v = answer();
                        if (v > 0)
                        {
                            f[1] = ld(best);
                            bool take = true;
                            if (found > 0)
                            {
                                f[3] = ld(tryFace + 4u);
                                f[0] = ld(tryFace);
                                f[2] = ld(best + 4u);
                                f[1] = mul_s(f[1], f[3]);
                                f[0] = mul_s(f[0], f[2]);
                                take = le_s(f[0], f[1]);
                            }
                            if (take)
                            {
                                copy8(best, tryFace, k == 1u ? A0 : T0);
                                found = v;
                                face = static_cast<int32_t>(k);
                            }
                        }
                    }
                    if (k == 1u)
                        f[0] = ld(sign + 8u);
                }
                if (found <= 0)
                    return ret(ctx, 0u);
                if (face >= 0)
                {
                    // a face first: the class becomes an edge (inside on that axis)
                    R(A3, 1u);
                    inside = 1u;
                    g.st32(region + 4u * static_cast<uint32_t>(face), 0u);
                    lastInside = face;
                    next = Advance;
                    goto out;
                }
                // the sphere first: move there, normal = (position - corner) / radius
                f[2] = ld(best);
                f[1] = ld(best + 4u);
                R(A0, hit);
                f[6] = div_s(f[2], f[1]);
                f[0] = add_s(ld(hit + 0x1Cu), f[6]);
                st(hit + 0x1Cu, f[0]);
                f[2] = mul_s(ld(delta), f[6]);
                f[5] = mul_s(ld(delta + 4u), f[6]);
                f[0] = mul_s(ld(delta + 8u), f[6]);
                f[4] = add_s(ld(pos), f[2]);
                f[3] = add_s(ld(pos + 4u), f[5]);
                f[1] = add_s(ld(pos + 8u), f[0]);
                st(pos, f[4]);
                st(pos + 4u, f[3]);
                st(pos + 8u, f[1]);
                f[0] = ld(corner);
                f[5] = ld(corner + 4u);
                f[4] = sub_s(f[4], f[0]);
                f[2] = ld(corner + 8u);
                f[3] = sub_s(f[3], f[5]);
                f[1] = sub_s(f[1], f[2]);
                f[0] = div_s(one, radius);
                f[1] = mul_s(f[1], f[0]);
                f[4] = mul_s(f[4], f[0]);
                f[3] = mul_s(f[3], f[0]);
                st(normal + 8u, f[1]);
                st(normal, f[4]);
                st(normal + 4u, f[3]);
                next = Done;
                goto out;
            }

            // an edge along axis lastInside: its cylinder
            const uint32_t edge = static_cast<uint32_t>(lastInside);
            R(A0, best);
            R(A1, pos);
            ctx->lo = 0x6AE348u; // mtlo: the unit axes
            R(A2, delta);
            R(A3, corner);
            uint32_t axisAt;
            { // madd s0, s6, 12
                const int64_t acc = static_cast<int64_t>(((ctx->hi & 0xFFFFFFFFull) << 32) | (ctx->lo & 0xFFFFFFFFull)) +
                                    static_cast<int64_t>(lastInside) * 12;
                ctx->lo = sext(static_cast<uint32_t>(acc));
                ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(acc) >> 32));
                axisAt = static_cast<uint32_t>(acc);
            }
            f[12] = radius;
            R(T1, 0u);
            R(T2, 0u);
            int32_t edgeBestAxis = lastInside; // s2
            R(T0, axisAt);
            call(rdram, ctx, runtime, 0x2AA350u, {}); // IntersectRayCylinder(best, pos, delta, corner, axis, r, 0, 0)
            int32_t found = answer();
            if (found < 0)
                return ret(ctx, 0u);
            f[5] = 0.0f;
            if (le_s(radius, f[5]))
                found = 0;
            f[0] = ld(best);
            if (found > 0)
            {
                const bool touching = eq_s(f[0], f[5]);
                f[3] = ld(corner);
                if (touching)
                {
                    // already touching: the normal is the offset from the edge
                    f[1] = ld(pos);
                    f[2] = ld(pos + 4u);
                    f[1] = sub_s(f[1], f[3]);
                    f[4] = ld(corner + 4u);
                    f[0] = ld(pos + 8u);
                    f[3] = ld(corner + 8u);
                    f[2] = sub_s(f[2], f[4]);
                    st(normal, f[1]);
                    f[0] = sub_s(f[0], f[3]);
                    st(normal + 4u, f[2]);
                    st(normal + 8u, f[0]);
                    R(A0, g.ld32(sp(0xD8u)));
                    st(normal + 4u * edge, f[5]);
                    R(A2, axisAt);
                    f[12] = zero;
                    next = Normalize;
                    goto out;
                }
            }
            // the plane that ends the edge in the motion's direction along it
            const uint32_t eo = 4u * edge;
            f[2] = -1.0f;
            f[0] = ld(delta + eo);
            if (lt_s(zero, f[0]))
                f[2] = 1.0f;
            f[0] = ld(pos + eo);
            int32_t edgeFound = 1; // s4
            R(A0, g.ld32(sp(0xE4u)));
            f[0] = mul_s(f[2], f[0]);
            f[1] = ld(half + eo);
            f[1] = sub_s(f[1], f[0]);
            st(edgeBest, f[1]);
            f[0] = ld(delta + eo);
            f[0] = mul_s(f[2], f[0]);
            const bool reaches = le_s(f[1], f[0]);
            st(edgeBest + 4u, f[0]);
            if (!reaches)
                edgeFound = 0;
            // the faces next to the edge (the other two axes, in turn)
            R(A1, 1u);
            uint32_t k = (1u << edge) & 3u;
            R(A2, sign);
            if (k != edge)
            {
                const float zeroF = 0.0f; // f20
                do
                {
                    const uint32_t o = 4u * k;
                    R(A0, o);
                    f[12] = ld(region + o);
                    f[0] = ld(sign + o);
                    f[0] = mul_s(f[0], f[12]);
                    R(A1, pos);
                    if (lt_s(f[0], zeroF))
                    {
                        R(A3, half);
                        R(A2, delta);
                        f[13] = ld(half + o);
                        R(A0, tryEdge);
                        R(A3, k);
                        call(rdram, ctx, runtime, 0x2AA858u, {}); // IntersectRayPlane(try, pos, delta, k, side, half)
                        const int32_t v = answer();
                        if (v > 0)
                        {
                            f[1] = ld(edgeBest);
                            bool take = true;
                            if (edgeFound > 0)
                            {
                                f[3] = ld(tryEdge + 4u);
                                f[0] = ld(tryEdge);
                                f[2] = ld(edgeBest + 4u);
                                f[1] = mul_s(f[1], f[3]);
                                f[0] = mul_s(f[0], f[2]);
                                take = le_s(f[0], f[1]);
                            }
                            if (take)
                            {
                                copy8(edgeBest, tryEdge, T0);
                                edgeFound = v;
                                edgeBestAxis = static_cast<int32_t>(k);
                            }
                        }
                    }
                    k = (1u << k) & 3u;
                    R(A2, sign);
                } while (k != edge);
            }
            f[3] = ld(best);
            if (found > 0)
            {
                f[2] = ld(best + 4u);
                bool cylinderFirst = true;
                if (edgeFound > 0)
                {
                    f[1] = ld(edgeBest);
                    f[0] = ld(edgeBest + 4u);
                    f[1] = mul_s(f[1], f[2]);
                    f[0] = mul_s(f[3], f[0]);
                    cylinderFirst = le_s(f[0], f[1]);
                }
                if (cylinderFirst)
                {
                    // the cylinder first: move there, normal = offset from the edge / radius
                    f[6] = div_s(f[3], f[2]);
                    R(A0, hit);
                    f[0] = add_s(ld(hit + 0x1Cu), f[6]);
                    st(hit + 0x1Cu, f[0]);
                    f[1] = mul_s(ld(delta), f[6]);
                    f[5] = mul_s(ld(delta + 4u), f[6]);
                    f[0] = mul_s(ld(delta + 8u), f[6]);
                    f[4] = add_s(ld(pos), f[1]);
                    f[2] = add_s(ld(pos + 4u), f[5]);
                    f[3] = add_s(ld(pos + 8u), f[0]);
                    st(pos, f[4]);
                    st(pos + 4u, f[2]);
                    st(pos + 8u, f[3]);
                    f[0] = ld(corner);
                    f[5] = ld(corner + 4u);
                    f[4] = sub_s(f[4], f[0]);
                    f[1] = ld(corner + 8u);
                    f[2] = sub_s(f[2], f[5]);
                    f[3] = sub_s(f[3], f[1]);
                    st(normal, f[4]);
                    st(normal + 4u, f[2]);
                    st(normal + 8u, f[3]);
                    g.st32(normal + eo, 0u);
                    f[0] = div_s(one, radius);
                    f[1] = mul_s(ld(normal), f[0]);
                    f[2] = mul_s(ld(normal + 4u), f[0]);
                    f[3] = mul_s(ld(normal + 8u), f[0]);
                    st(normal, f[1]);
                    st(normal + 4u, f[2]);
                    st(normal + 8u, f[3]);
                    next = Done;
                    goto out;
                }
            }
            if (edgeFound <= 0)
                return ret(ctx, 0u);
            if (edgeBestAxis == lastInside)
            {
                // the edge's end: a corner next
                R(A1, sign);
                R(A3, 0u);
                inside = 0u;
                st(region + eo, ld(sign + eo));
            }
            else
            {
                // a face next to the edge: inside on two axes, lastInside the outside one
                const uint32_t faceAxis = static_cast<uint32_t>(edgeBestAxis);
                R(A2, 3u);
                g.st32(region + 4u * faceAxis, 0u);
                lastInside = 3 - (edgeBestAxis + lastInside);
                R(A3, 2u);
                inside = 2u;
            }
            copy8(best, edgeBest, T0);
            next = Advance;
            goto out;
        }

        R(T0, g.ld32(sp(0xDCu)));
        if (inside != 2u)
        {
            // inside the box: the nearest face's normal
            st(normal, zero);
            st(normal + 8u, zero);
            st(normal + 4u, zero);
            st(g.ld32(sp(0xDCu)) + 0x60u, faceSign);
            next = Done;
            goto out;
        }
        {
            // a face (outside on axis lastInside): its plane moved out by the radius
            const uint32_t axis = static_cast<uint32_t>(lastInside);
            const uint32_t o = 4u * axis;
            R(A1, half);
            R(A0, best);
            f[12] = ld(region + o);
            f[13] = ld(half + o);
            R(A1, pos);
            R(A2, delta);
            R(A3, axis);
            f[13] = add_s(f[13], radius);
            int32_t bestAxis = lastInside; // s2
            call(rdram, ctx, runtime, 0x2AA858u, {}); // IntersectRayPlane(best, pos, delta, axis, side, half + r)
            int32_t found = answer();
            if (found < 0)
                return ret(ctx, 0u);
            f[0] = ld(best);
            if (found > 0 && eq_s(f[0], zero))
            {
                // already touching: the face's normal
                g.st32(normal + 8u, 0u);
                g.st32(normal + 4u, 0u);
                g.st32(normal, 0u);
                f[0] = ld(region + o);
                st(normal + o, f[0]);
                next = Done;
                goto out;
            }
            // the side planes that leave the face (the other two axes, in turn)
            R(A2, 1u);
            uint32_t k = (1u << axis) & 3u;
            R(A3, sign);
            if (k != axis)
            {
                const float zeroF = 0.0f; // f20
                do
                {
                    const uint32_t ko = 4u * k;
                    f[12] = ld(sign + ko);
                    if (!eq_s(f[12], zeroF))
                    {
                        R(T0, half);
                        f[12] = neg_s(f[12]);
                        R(A0, trySide);
                        R(A1, pos);
                        R(A2, delta);
                        f[13] = ld(half + ko);
                        R(A3, k);
                        f[13] = neg_s(f[13]);
                        call(rdram, ctx, runtime, 0x2AA858u, {}); // IntersectRayPlane(try, pos, delta, k, -sign, -half)
                        const int32_t v = answer();
                        f[1] = ld(trySide);
                        if (v > 0)
                        {
                            f[3] = ld(best + 4u);
                            f[0] = ld(best);
                            f[2] = ld(trySide + 4u);
                            f[1] = mul_s(f[1], f[3]);
                            f[0] = mul_s(f[0], f[2]);
                            if (lt_s(f[1], f[0]))
                            {
                                copy8(best, trySide, T1);
                                found = v;
                                bestAxis = static_cast<int32_t>(k);
                            }
                        }
                    }
                    k = (1u << k) & 3u;
                    R(A3, sign);
                } while (k != axis);
            }
            if (found <= 0)
                return ret(ctx, 0u);
            R(A2, sign);
            if (bestAxis == lastInside)
            {
                // the face itself: move there, the face's normal
                st(normal, zero);
                st(normal + 8u, zero);
                st(normal + 4u, zero);
                R(A1, hit);
                f[0] = ld(region + o);
                f[2] = ld(hit + 0x1Cu);
                st(normal + o, f[0]);
                f[1] = ld(best);
                f[0] = ld(best + 4u);
                f[6] = div_s(f[1], f[0]);
                f[2] = add_s(f[2], f[6]);
                st(hit + 0x1Cu, f[2]);
                f[4] = mul_s(ld(delta), f[6]);
                f[5] = mul_s(ld(delta + 4u), f[6]);
                f[3] = mul_s(ld(delta + 8u), f[6]);
                f[2] = add_s(ld(pos), f[4]);
                f[0] = add_s(ld(pos + 4u), f[5]);
                f[1] = add_s(ld(pos + 8u), f[3]);
                st(pos, f[2]);
                st(pos + 4u, f[0]);
                st(pos + 8u, f[1]);
                next = Done;
                goto out;
            }
            // over a side: an edge next (inside on the face axis, now on the side axis's edge)
            const uint32_t side = static_cast<uint32_t>(bestAxis);
            R(A3, 3u);
            R(A0, side + axis);
            lastInside = 3 - (bestAxis + lastInside);
            f[0] = ld(sign + 4u * side);
            R(A3, 1u);
            inside = 1u;
            st(region + 4u * side, f[0]);
            next = Advance;
        }
    out:
        if (next != Advance)
            break;
        // move by the best fraction and go on toward `to`
        f[2] = ld(best);
        f[1] = ld(best + 4u);
        R(T1, hit);
        f[6] = div_s(f[2], f[1]);
        f[0] = add_s(ld(hit + 0x1Cu), f[6]);
        st(hit + 0x1Cu, f[0]);
        f[1] = mul_s(ld(delta), f[6]);
        f[2] = mul_s(ld(delta + 4u), f[6]);
        f[0] = mul_s(ld(delta + 8u), f[6]);
        f[3] = add_s(ld(pos), f[1]);
        f[4] = add_s(ld(pos + 4u), f[2]);
        f[5] = add_s(ld(pos + 8u), f[0]);
        st(pos, f[3]);
        st(pos + 4u, f[4]);
        st(pos + 8u, f[5]);
        f[1] = sub_s(ld(toCopy), f[3]);
        f[2] = sub_s(ld(toCopy + 4u), f[4]);
        f[0] = sub_s(ld(toCopy + 8u), f[5]);
        st(delta, f[1]);
        st(delta + 4u, f[2]);
        st(delta + 8u, f[0]);
        const uint32_t left = g.ld32(itersAt) - 1u;
        R(T3, left);
        g.st32(itersAt, left);
        if (left == 0u)
            return ret(ctx, 0u);
    }
    if (next == Normalize)
    {
        R(A1, static_cast<uint32_t>(reg(ctx, A0)));
        call(rdram, ctx, runtime, 0x2AA760u, {}); // NormalizeOrScale(normal, normal, a2)
    }
    // the hit: position and normal out
    copy12(hit + 4u, pos, V1, A0);
    R(A3, hit);
    copy12(hit + 0x10u, normal, T0, T1);
    ret(ctx, 1u);
}
} // namespace fn_002a7428

// ===== 0x2A81F0 ReturnTrue2A81F0 (was 002a81f0_ReturnTrue2A81F0.cpp) =====
// 0x2A81F0 ReturnTrue2A81F0 (): an empty handler: returns 1
#include "decomp_d.h"
namespace fn_002a81f0 {
PS2X_DECOMP(0x2A81F0, ReturnTrue2A81F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_002a81f0

// ===== 0x2A81F8 ConstructWithVtable6AE300 (was 002a81f8_ConstructWithVtable6AE300.cpp) =====
// 0x2A81F8 ConstructWithVtable6AE300 (obj, value): base constructor 0x2AA1C8(obj, 0x6AE300), then
// 0x2A8260(obj, value); returns obj
#include "decomp_d.h"
namespace fn_002a81f8 {
PS2X_DECOMP(0x2A81F8, ConstructWithVtable6AE300, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AE300u});

    jal(rdram, ctx, runtime, 0x2A8260u, {obj, value});
    ret(ctx, obj);
}
} // namespace fn_002a81f8

// ===== 0x2A8240 GetPosition40 (was 002a8240_GetPosition40.cpp) =====
// 0x2A8240 GetPosition40(obj, p): copies the 3 floats at obj+0x40 to out; returns out (f0 = the second one, as the
// code leaves it).
#include "ps2x_decomp.h"
namespace fn_002a8240 {
PS2X_DECOMP(0x2A8240, GetPosition40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float t1 = g.ldf(obj + 0x40);
    g.stf(p, t1);
    const float t2 = g.ldf(obj + 0x44);
    g.stf(p + 4, t2);
    const float t3 = g.ldf(obj + 0x48);
    g.stf(p + 8, t3);
    ctx->f[0] = t2;
    setReg64(ctx, 2, reg64(ctx, 5)); // returns p (the whole register)
    retVoid(ctx);
}
} // namespace fn_002a8240

// ===== 0x2A8260 SetVector40 (was 002a8260_SetVector40.cpp) =====
// 0x2A8260 SetVector40 (obj, v): obj->+0x40..+0x48 = v (3 floats, each read just before its store); f0 = v.z, v0 untouched
#include "decomp_d.h"
namespace fn_002a8260 {
PS2X_DECOMP(0x2A8260, SetVector40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    g.stf(obj + 0x40, g.ldf(v));
    g.stf(obj + 0x44, g.ldf(v + 4));
    ctx->f[0] = g.ldf(v + 8);
    g.stf(obj + 0x48, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_002a8260

// ===== 0x2A8280 GetBoundingSphere (was 002a8280_GetBoundingSphere.cpp) =====
// 0x2A8280 GetBoundingSphere (obj, out): out.xyz = 0, out.w = 0x24EAA0(the half sizes obj + 0x40 copied to a 0x40-byte stack frame)
// (their length) + obj->+0x4C; returns out, f0 = out.w
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8280 {
PS2X_DECOMP(0x2A8280, GetBoundingSphere, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1), v = frame.at(0);
    const uint32_t x = g.ld32(obj + 0x40), y = g.ld32(obj + 0x44), z = g.ld32(obj + 0x48);
    g.st32(v + 0, x);
    g.st32(v + 8, z);
    g.st32(v + 4, y);
    g.stf(out + 0, 0.0f);
    g.stf(out + 8, 0.0f);
    g.stf(out + 4, 0.0f);
    ctx->f[0] = 0.0f;
    jal(rdram, ctx, runtime, 0x24EAA0u, {v});
    ctx->f[0] = add_s(ctx->f[0], g.ldf(obj + 0x4C));
    g.stf(out + 0xC, ctx->f[0]);
    ret(ctx, out);
}
} // namespace fn_002a8280

// ===== 0x2A82F0 GetSupportPoint (was 002a82f0_GetSupportPoint.cpp) =====
// 0x2A82F0 GetSupportPoint (obj, dir, out): out[i] = obj->size[i] (+0x40..), negated where dir[i] < 0; returns out, f0 = dir.z
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a82f0 {
PS2X_DECOMP(0x2A82F0, GetSupportPoint, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1), out = arg(ctx, 2);
    for (uint32_t i = 0; i < 3; ++i)
    {
        const float d = g.ldf(dir + 4 * i);
        float half = g.ldf(obj + 0x40 + 4 * i);
        if (lt_s(d, 0.0f))
            half = neg_s(half);
        g.stf(out + 4 * i, half);
        ctx->f[0] = d;
    }
    ret(ctx, out);
}
} // namespace fn_002a82f0

// ===== 0x2A8350 BuildBoxPlanes (was 002a8350_BuildBoxPlanes.cpp) =====
// 0x2A8350 BuildBoxPlanes (obj, axes, planes, points): for each of the three axes (12 bytes at axes + 0, + 0x10, + 0x20) and half-sizes
// obj->+0x40 / +0x44 / +0x48: two planes of 0x14 bytes {axis, -h} and {axis, h} - stored as axis, -h, h - and the axis again in
// points; returns 1
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8350 {
PS2X_DECOMP(0x2A8350, BuildBoxPlanes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), axes = arg(ctx, 1), planes = arg(ctx, 2), points = arg(ctx, 3);
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t axis = axes + k * 0x10, plane = planes + k * 0x14, point = points + k * 0xC;
        const uint64_t xy = g.ldu64(axis);
        const uint32_t z = g.ld32(axis + 8);
        g.stu64(plane, xy);
        g.st32(plane + 8, z);
        ctx->f[0] = g.ldf(obj + 0x40 + k * 4);
        g.stf(plane + 0x10, ctx->f[0]);
        g.stf(plane + 0xC, neg_s(ctx->f[0]));
        const uint64_t xy2 = g.ldu64(axis);
        const uint32_t z2 = g.ld32(axis + 8);
        g.stu64(point, xy2);
        g.st32(point + 8, z2);
    }
    ret(ctx, 1);
}
} // namespace fn_002a8350

// ===== 0x2A8418 GetProjectedExtent (was 002a8418_GetProjectedExtent.cpp) =====
// 0x2A8418 GetProjectedExtent (obj, dir, &min, &max): r = obj.size (+0x40..+0x48) dotted with |dir| per axis; max = r, min = -r;
// returns 1, f0 = r
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8418 {
PS2X_DECOMP(0x2A8418, GetProjectedExtent, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 1);
    const float x = abs_s(g.ldf(dir)), y = abs_s(g.ldf(dir + 4)), z = abs_s(g.ldf(dir + 8));
    const float r = add_s(add_s(mul_s(g.ldf(obj + 0x40), x), mul_s(g.ldf(obj + 0x44), y)), mul_s(g.ldf(obj + 0x48), z));
    ctx->f[0] = r;
    g.stf(arg(ctx, 3), r);
    g.stf(arg(ctx, 2), neg_s(r));
    ret(ctx, 1);
}
} // namespace fn_002a8418

// ===== 0x2A8468 GetLongestAxisDiameter (was 002a8468_GetLongestAxisDiameter.cpp) =====
// 0x2A8468 GetLongestAxisDiameter (obj): picks the largest of the half sizes x, y, z at obj + 0x40 (by a small lookup in the constant
// 0x21312300 indexed by the three comparisons); returns its byte offset (0, 4 or 8), f0 = twice that half size
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8468 {
PS2X_DECOMP(0x2A8468, GetLongestAxisDiameter, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0) + 0x40;
    const float x = g.ldf(size), y = g.ldf(size + 4), z = g.ldf(size + 8);
    uint32_t key = lt_s(y, x) ? 0x10u : 0u;
    if (lt_s(z, x))
        key |= 8u;
    if (lt_s(z, y))
        key |= 4u;
    const uint32_t offset = ((0x21312300u >> key) & 3u) << 2;
    const float half = g.ldf(size + offset);
    ctx->f[0] = add_s(half, half);
    ret(ctx, offset);
}
} // namespace fn_002a8468

// ===== 0x2A84D0 SweepCapsule_2A84D0 (was 002a84d0_SweepCapsule_2A84D0.cpp) =====
// 0x2A84D0 SweepCapsule_2A84D0(capsule, from, to, hit): moves a point from `from` toward `to` against a capsule
// standing on the z axis (half height capsule +0x40, radius +0x4C; axis the constant (0, 0, 1) at 0x6AE410, base the
// origin): up to three steps, each against the cylinder side (when the point is within the half height) or the cap
// sphere at (0, 0, +-half height) on its side, or the flat plane z = +-half height between them. hit = {+0 capsule,
// +4 position, +0x10 normal, +0x1C t (summed over the steps)}. Returns 1 when it hits the capsule (the position is
// moved there and the normal set), else 0 (the position ends where the steps left it).
// Ray tests: IntersectRaySphere_2AA9B8(out, pos, delta, centre, f12 radius), IntersectRayCylinder_2AA350(out, pos,
// delta, base, axis, f12 radius, 0, 0); out +0 / +4 are a numerator and denominator of the step fraction.
// Every vector the game keeps on the stack is kept at the same stack offsets here (the ray tests take pointers to
// them).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002a84d0 {
PS2X_DECOMP(0x2A84D0, SweepCapsule_2A84D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t capsule = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    const Frame frame(ctx, 0x130);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    const auto ld = [&](uint32_t at) { return g.ldf(at); };
    const auto st = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) { // ldl/ldr + lw, sdl/sdr + sw
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    // PS2RECOMP-QUIRK: float math (add.s, sub.s, mul.s, div.s, neg.s and the compares) goes through the PS2 float
    // helpers, a div.s by 0 included; blez on the ray tests' answers and on the 0/1 flag tests the low word only
    // (the EE tests all 64 bits)
    const auto positive = [&](int r) { return static_cast<int32_t>(reg(ctx, r)) > 0; };
    const uint32_t pos = hit + 4u, normal = hit + 0x10u;
    const uint32_t delta = sp(0u), start = sp(0x10u), base = sp(0x20u), axis = sp(0x30u);
    const uint32_t planeHit = sp(0x40u), sphereHit = sp(0x50u), centre = sp(0x60u), sideHit = sp(0x70u);

    call(rdram, ctx, runtime, 0x3124F4u, {base, 0u, 12u, hit}); // memset(base, 0, 12)
    g.st32(hit, capsule);
    setReg(ctx, 6, 0x6AE410u);
    copy12(axis, 0x6AE410u, 3, 4); // (0, 0, 1)
    f[1] = ld(to);
    f[3] = ld(from);
    f[2] = ld(to + 4u);
    f[1] = sub_s(f[1], f[3]);
    f[4] = ld(from + 4u);
    f[0] = ld(to + 8u);
    f[3] = ld(from + 8u);
    f[2] = sub_s(f[2], f[4]);
    st(delta, f[1]);
    f[0] = sub_s(f[0], f[3]);
    st(delta + 4u, f[2]);
    st(delta + 8u, f[0]);
    const float zero = 0.0f;
    copy12(start, from, 2, 3);
    const float halfHeight = ld(capsule + 0x40u);
    f[2] = ld(start + 8u);
    f[1] = mul_s(halfHeight, halfHeight);
    f[0] = mul_s(f[2], f[2]);
    const float radius = ld(capsule + 0x4Cu);
    // which side of the slab |z| <= half height the start is on: 0 inside, else -1 / +1
    float side = zero;
    if (lt_s(f[1], f[0]))
        side = lt_s(zero, f[2]) ? 1.0f : -1.0f;
    copy12(pos, from, 6, 2);
    g.st32(hit + 0x1Cu, 0u);
    const float one = 1.0f;
    const float t0 = ld(hit + 0x1Cu); // 0
    float dz = 0.0f;

    // moves the position by the step fraction num / den of delta and adds it to t
    const auto advance = [&](float num, float den) {
        const float step = div_s(num, den);
        f[6] = step;
        f[0] = add_s(ld(hit + 0x1Cu), step);
        st(hit + 0x1Cu, f[0]);
        return step;
    };

    for (int left = 3; left != 0;)
    {
        dz = ld(delta + 8u);
        if (!eq_s(side, t0))
        {
            // the cap sphere on the start's side
            f[0] = mul_s(side, halfHeight);
            g.st32(centre, 0u);
            g.st32(centre + 4u, 0u);
            st(centre + 8u, f[0]);
            f[12] = radius;
            call(rdram, ctx, runtime, 0x2AA9B8u, {sphereHit, pos, delta, centre});
            const bool sphere = positive(2);
            f[0] = ld(sphereHit);
            if (sphere && eq_s(f[0], t0))
            {
                // already touching the sphere: the normal is from its centre
                f[3] = ld(centre);
                f[1] = ld(pos);
                f[4] = ld(centre + 4u);
                f[1] = sub_s(f[1], f[3]);
                f[2] = ld(pos + 4u);
                f[3] = ld(centre + 8u);
                f[0] = ld(pos + 8u);
                f[2] = sub_s(f[2], f[4]);
                st(normal, f[1]);
                f[0] = sub_s(f[0], f[3]);
                st(normal + 4u, f[2]);
                st(normal + 8u, f[0]);
                f[12] = side;
                call(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis}); // NormalizeOrScale
                return ret(ctx, 1u);
            }
            if (sphere)
                f[3] = ld(centre);
            // moving toward the slab: where it crosses the plane z = side * half height (fraction num / den)
            f[0] = mul_s(side, dz);
            setReg(ctx, 3, 1u);
            if (lt_s(f[0], t0))
            {
                f[0] = ld(pos + 8u);
                f[1] = neg_s(side);
                f[2] = neg_s(halfHeight);
                f[0] = sub_s(zero, f[0]);
                f[1] = mul_s(f[1], dz);
                f[0] = mul_s(side, f[0]);
                st(planeHit + 4u, f[1]);
                f[2] = sub_s(f[2], f[0]);
                const bool reaches = le_s(f[2], f[1]);
                st(planeHit, f[2]);
                if (!reaches)
                    setReg(ctx, 3, 0u);
            }
            else
                setReg(ctx, 3, 0u);
            f[3] = ld(sphereHit);
            bool sphereFirst = false;
            if (sphere)
            {
                f[2] = ld(sphereHit + 4u);
                if (!positive(3))
                    sphereFirst = true;
                else
                {
                    f[1] = ld(planeHit + 4u);
                    f[0] = ld(planeHit);
                    f[1] = mul_s(f[3], f[1]);
                    f[0] = mul_s(f[0], f[2]);
                    sphereFirst = lt_s(f[1], f[0]);
                }
            }
            if (sphereFirst)
            {
                // hits the sphere first: move there, normal = (position - centre) / radius
                const float step = advance(f[3], f[2]);
                f[2] = mul_s(ld(delta), step);
                f[5] = mul_s(ld(delta + 4u), step);
                f[0] = mul_s(ld(delta + 8u), step);
                f[4] = add_s(ld(pos), f[2]);
                f[3] = add_s(ld(pos + 4u), f[5]);
                f[1] = add_s(ld(pos + 8u), f[0]);
                st(pos, f[4]);
                st(pos + 4u, f[3]);
                st(pos + 8u, f[1]);
                f[0] = ld(centre);
                f[5] = ld(centre + 4u);
                f[4] = sub_s(f[4], f[0]);
                f[2] = ld(centre + 8u);
                f[3] = sub_s(f[3], f[5]);
                f[1] = sub_s(f[1], f[2]);
                f[0] = div_s(one, radius);
                f[1] = mul_s(f[1], f[0]);
                f[4] = mul_s(f[4], f[0]);
                f[3] = mul_s(f[3], f[0]);
                st(normal + 8u, f[1]);
                st(normal, f[4]);
                st(normal + 4u, f[3]);
                return ret(ctx, 1u);
            }
            f[2] = ld(planeHit);
            if (!positive(3))
                return ret(ctx, 0u); // misses
            side = zero; // into the slab: the cylinder next
            f[1] = ld(planeHit + 4u);
        }
        else
        {
            // the cylinder side
            f[12] = radius;
            call(rdram, ctx, runtime, 0x2AA350u, {sideHit, pos, delta, base, axis, 0u, 0u}); // IntersectRayCylinder
            const bool cylinder = positive(2);
            setReg(ctx, 6, axis);
            if (!cylinder)
                return ret(ctx, 0u);
            f[4] = ld(sideHit);
            f[0] = ld(base);
            if (eq_s(f[4], t0))
            {
                // already touching: the normal is the position's offset from the axis
                f[3] = ld(pos);
                f[5] = ld(pos + 4u);
                f[3] = sub_s(f[3], f[0]);
                f[1] = ld(base + 4u);
                f[6] = ld(pos + 8u);
                f[0] = ld(base + 8u);
                f[5] = sub_s(f[5], f[1]);
                f[6] = sub_s(f[6], f[0]);
                f[2] = ld(axis);
                f[4] = ld(axis + 4u);
                f[0] = mul_s(f[3], f[2]);
                f[8] = ld(axis + 8u);
                f[1] = mul_s(f[5], f[4]);
                f[7] = mul_s(f[6], f[8]);
                f[0] = add_s(f[0], f[1]);
                f[0] = add_s(f[0], f[7]);
                f[0] = neg_s(f[0]);
                f[0] = mul_s(f[2], f[0]);
                f[3] = add_s(f[3], f[0]);
                f[2] = mul_s(f[3], f[2]);
                st(normal, f[3]);
                f[1] = add_s(f[2], f[1]);
                f[1] = add_s(f[1], f[7]);
                f[1] = neg_s(f[1]);
                f[1] = mul_s(f[4], f[1]);
                f[5] = add_s(f[5], f[1]);
                f[4] = mul_s(f[5], f[4]);
                st(normal + 4u, f[5]);
                f[2] = add_s(f[2], f[4]);
                f[2] = add_s(f[2], f[7]);
                f[2] = neg_s(f[2]);
                f[8] = mul_s(f[8], f[2]);
                f[6] = add_s(f[6], f[8]);
                st(normal + 8u, f[6]);
                f[12] = 0.0f;
                call(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis}); // NormalizeOrScale
                return ret(ctx, 1u);
            }
            // leaving the slab: where it crosses the plane z = side * half height, side by the direction
            side = lt_s(dz, t0) ? -1.0f : 1.0f;
            f[12] = ld(pos);
            f[3] = mul_s(side, dz);
            f[11] = ld(pos + 4u);
            setReg(ctx, 2, 1u);
            f[7] = ld(axis);
            f[8] = ld(axis + 4u);
            f[0] = mul_s(f[12], f[7]);
            f[10] = ld(pos + 8u);
            f[2] = mul_s(f[11], f[8]);
            f[9] = ld(axis + 8u);
            st(planeHit + 4u, f[3]);
            f[1] = mul_s(f[10], f[9]);
            f[0] = add_s(f[0], f[2]);
            f[0] = add_s(f[0], f[1]);
            f[0] = sub_s(zero, f[0]);
            f[0] = mul_s(side, f[0]);
            f[1] = add_s(halfHeight, f[0]);
            const bool reaches = le_s(f[1], f[3]);
            st(planeHit, f[1]);
            if (!reaches)
                setReg(ctx, 2, 0u);
            f[2] = ld(sideHit + 4u);
            bool cylinderFirst = true;
            if (positive(2))
            {
                f[1] = mul_s(f[1], f[2]);
                f[0] = mul_s(f[4], f[3]);
                if (!le_s(f[0], f[1]))
                {
                    cylinderFirst = false;
                    f[2] = ld(planeHit);
                }
            }
            if (cylinderFirst)
            {
                // hits the side first: move there, normal = offset from the axis / radius
                const float step = advance(f[4], f[2]);
                f[4] = mul_s(ld(delta), step);
                f[5] = mul_s(ld(delta + 4u), step);
                f[3] = mul_s(ld(delta + 8u), step);
                f[4] = add_s(f[12], f[4]);
                f[5] = add_s(f[11], f[5]);
                f[3] = add_s(f[10], f[3]);
                st(pos, f[4]);
                st(pos + 4u, f[5]);
                st(pos + 8u, f[3]);
                f[0] = ld(base);
                f[2] = ld(base + 4u);
                f[4] = sub_s(f[4], f[0]);
                f[1] = ld(base + 8u);
                f[5] = sub_s(f[5], f[2]);
                f[3] = sub_s(f[3], f[1]);
                f[0] = mul_s(f[4], f[7]);
                f[2] = mul_s(f[5], f[8]);
                f[6] = mul_s(f[3], f[9]);
                f[0] = add_s(f[0], f[2]);
                f[0] = add_s(f[0], f[6]);
                f[0] = neg_s(f[0]);
                f[0] = mul_s(f[7], f[0]);
                f[4] = add_s(f[4], f[0]);
                f[1] = mul_s(f[4], f[7]);
                f[2] = add_s(f[1], f[2]);
                f[2] = add_s(f[2], f[6]);
                f[2] = neg_s(f[2]);
                f[2] = mul_s(f[8], f[2]);
                f[5] = add_s(f[5], f[2]);
                f[0] = mul_s(f[5], f[8]);
                f[1] = add_s(f[1], f[0]);
                f[1] = add_s(f[1], f[6]);
                f[1] = neg_s(f[1]);
                f[1] = mul_s(f[9], f[1]);
                f[3] = add_s(f[3], f[1]);
                f[0] = div_s(one, radius);
                f[3] = mul_s(f[3], f[0]);
                f[4] = mul_s(f[4], f[0]);
                f[5] = mul_s(f[5], f[0]);
                st(normal + 8u, f[3]);
                st(normal, f[4]);
                st(normal + 4u, f[5]);
                return ret(ctx, 1u);
            }
            f[1] = ld(planeHit + 4u);
        }
        // reaches the plane first: move there and go on from it toward `to`
        const float step = advance(f[2], f[1]);
        f[1] = mul_s(ld(delta), step);
        f[2] = mul_s(ld(delta + 4u), step);
        f[0] = mul_s(ld(delta + 8u), step);
        f[3] = add_s(ld(pos), f[1]);
        f[4] = add_s(ld(pos + 4u), f[2]);
        f[5] = add_s(ld(pos + 8u), f[0]);
        st(pos, f[3]);
        st(pos + 4u, f[4]);
        st(pos + 8u, f[5]);
        f[1] = sub_s(ld(to), f[3]);
        f[2] = sub_s(ld(to + 4u), f[4]);
        f[0] = sub_s(ld(to + 8u), f[5]);
        st(delta, f[1]);
        st(delta + 4u, f[2]);
        --left;
        st(delta + 8u, f[0]);
    }
    ret(ctx, 0u);
}
} // namespace fn_002a84d0

// ===== 0x2A8AD0 ReturnTrue2A8AD0 (was 002a8ad0_ReturnTrue2A8AD0.cpp) =====
// 0x2A8AD0 ReturnTrue2A8AD0 (): an empty handler: returns 1
#include "decomp_d.h"
namespace fn_002a8ad0 {
PS2X_DECOMP(0x2A8AD0, ReturnTrue2A8AD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_002a8ad0

// ===== 0x2A8AD8 CreateWithTwoFloats (was 002a8ad8_CreateWithTwoFloats.cpp) =====
// 0x2A8AD8 CreateWithTwoFloats (f12, f13): p = 0x2B4AD0(0x60, 0x10, 0x30900) (new), then 0x2A8B38(p, f12, f13); returns p
#include "decomp_d.h"
namespace fn_002a8ad8 {
PS2X_DECOMP(0x2A8AD8, CreateWithTwoFloats, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const float a = farg(ctx, 0), b = farg(ctx, 1);
    const uint32_t p = jal(rdram, ctx, runtime, 0x2B4AD0u, {0x60u, 0x10u, 0x30900u});
    ctx->f[12] = a;
    ctx->f[13] = b;
    jal(rdram, ctx, runtime, 0x2A8B38u, {p});
    ret(ctx, p);
}
} // namespace fn_002a8ad8

// ===== 0x2A8B38 Init6AE3B8WithXY (was 002a8b38_Init6AE3B8WithXY.cpp) =====
// 0x2A8B38 Init6AE3B8WithXY (obj, x f12, y f13): 0x2AA1C8(obj, 0x6AE3B8), then the two floats into obj
// (f13 at +0x40, f12 at +0x4C; +0x44 and +0x48 = 0.0, f0 = 0.0); returns obj
#include "decomp_d.h"
namespace fn_002a8b38 {
PS2X_DECOMP(0x2A8B38, Init6AE3B8WithXY, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float f12 = ctx->f[12], f13 = ctx->f[13];
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AE3B8u});
    g.stf(obj + 0x40, f13);
    g.stf(obj + 0x4C, f12);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x48, 0);
    ctx->f[0] = 0.0f;
    ret(ctx, obj);
}
} // namespace fn_002a8b38

// ===== 0x2A8B98 GetFloat40_2A8B98 (was 002a8b98_GetFloat40_2A8B98.cpp) =====
// 0x2A8B98 GetFloat40_2A8B98(obj): the float at +0x40 of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_002a8b98 {
PS2X_DECOMP(0x2A8B98, GetFloat40_2A8B98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x40);
    retVoid(ctx);
}
} // namespace fn_002a8b98

// ===== 0x2A8BA0 SetFloatField40 (was 002a8ba0_SetFloatField40.cpp) =====
// 0x2A8BA0 SetFloatField40 (obj, x f12): obj->+0x40 = x; v0 untouched
#include "decomp_d.h"
namespace fn_002a8ba0 {
PS2X_DECOMP(0x2A8BA0, SetFloatField40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.stf(arg(ctx, 0) + 0x40, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_002a8ba0

// ===== 0x2A8BA8 ZeroVectorWithW (was 002a8ba8_ZeroVectorWithW.cpp) =====
// 0x2A8BA8 ZeroVectorWithW (obj, v): v.xyz = 0 (x, z, y order), v.w = obj->+0x4C + obj->+0x40; returns v, f0 = v.w
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8ba8 {
PS2X_DECOMP(0x2A8BA8, ZeroVectorWithW, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    g.stf(v + 0, 0.0f);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    const float a = g.ldf(obj + 0x40);
    ctx->f[0] = add_s(g.ldf(obj + 0x4C), a);
    g.stf(v + 0xC, ctx->f[0]);
    ret(ctx, v);
}
} // namespace fn_002a8ba8

// ===== 0x2A8BD0 ComputeSwingTerms (was 002a8bd0_ComputeSwingTerms.cpp) =====
// 0x2A8BD0 ComputeSwingTerms (obj, a, b): from r = obj->+0x4C, base = obj->+0x40 and the constants K1-K3 at gp-0x7F58 / -0x7F54 /
// -0x7F50: t = 2 * (base + r * K1); a = {r*r/4 + t*K2*t, the same, r*r/2, 0, 0, 0, 1}; b = {0, 0, 0}; returns r * (r * K3) * t
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8bd0 {
PS2X_DECOMP(0x2A8BD0, ComputeSwingTerms, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float r = g.ldf(obj + 0x4C), base = g.ldf(obj + 0x40);
    const float k1 = g.ldf(0x6BB070u - 0x7F58u), k2 = g.ldf(0x6BB070u - 0x7F54u);
    float t = add_s(base, mul_s(r, k1));
    const float quarter = mul_s(r, mul_s(r, 0.25f));
    t = add_s(t, t);
    const float half = mul_s(r, mul_s(r, 0.5f));
    const float x = add_s(quarter, mul_s(t, mul_s(t, k2)));
    g.stf(a + 8, half);
    g.stf(a + 4, x);
    g.stf(a + 0, x);
    g.st32(a + 0xC, 0);
    g.st32(a + 0x10, 0);
    g.stf(a + 0x18, 1.0f);
    g.st32(a + 0x14, 0);
    const float zero = g.ldf(a + 0xC);
    const float k3 = g.ldf(0x6BB070u - 0x7F50u);
    g.stf(b + 0, zero);
    g.stf(b + 8, zero);
    g.stf(b + 4, zero);
    ctx->f[0] = mul_s(mul_s(r, mul_s(r, k3)), t);
    retVoid(ctx);
}
} // namespace fn_002a8bd0

// ===== 0x2A8C60 GetBoxBounds (was 002a8c60_GetBoxBounds.cpp) =====
// 0x2A8C60 GetBoxBounds (obj, m, unused, box): with half-sizes h = obj->+0x40 and r = obj->+0x4C: with a matrix m, each axis' extent is
// |m row 2 entry| * h + r around the position m->+0x30.. (box max at +0, min at +0x10); without one, {r, r, h + r} around 0;
// returns box
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8c60 {
PS2X_DECOMP(0x2A8C60, GetBoxBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), m = arg(ctx, 1), box = arg(ctx, 3);
    if (reg64(ctx, 5) != 0)
    {
        const float h = g.ldf(obj + 0x40);
        const float ex = add_s(mul_s(abs_s(g.ldf(m + 0x20)), h), g.ldf(obj + 0x4C));
        const float r = g.ldf(obj + 0x4C);
        const float ey = add_s(mul_s(abs_s(g.ldf(m + 0x24)), h), r);
        const float ez = add_s(mul_s(abs_s(g.ldf(m + 0x28)), h), r);
        g.stf(box + 0, add_s(g.ldf(m + 0x30), ex));
        g.stf(box + 4, add_s(g.ldf(m + 0x34), ey));
        g.stf(box + 8, add_s(g.ldf(m + 0x38), ez));
        g.stf(box + 0x10, sub_s(g.ldf(m + 0x30), ex));
        g.stf(box + 0x14, sub_s(g.ldf(m + 0x34), ey));
        ctx->f[0] = sub_s(g.ldf(m + 0x38), ez);
        g.stf(box + 0x18, ctx->f[0]);
    }
    else
    {
        const float rx = g.ldf(obj + 0x4C);
        g.stf(box + 0, rx);
        const float ry = g.ldf(obj + 0x4C);
        g.stf(box + 4, ry);
        const float rz = g.ldf(obj + 0x4C);
        const float ez = add_s(g.ldf(obj + 0x40), rz);
        g.stf(box + 8, ez);
        g.stf(box + 0x10, neg_s(rx));
        ctx->f[0] = neg_s(ez);
        g.stf(box + 0x14, neg_s(ry));
        g.stf(box + 0x18, ctx->f[0]);
    }
    setReg64(ctx, 2, reg64(ctx, 7));
    retVoid(ctx);
}
} // namespace fn_002a8c60

// ===== 0x2A8D28 GetSignedExtentZ (was 002a8d28_GetSignedExtentZ.cpp) =====
// 0x2A8D28 GetSignedExtentZ (obj, v, out): out = {0, 0, s * obj->+0x40} with s = -1.0 when v.z < 0, else 1.0 (y stored first); returns out,
// f0 = out.z
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8d28 {
PS2X_DECOMP(0x2A8D28, GetSignedExtentZ, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1), out = arg(ctx, 2);
    const bool negative = lt_s(g.ldf(v + 8), 0.0f);
    g.stf(out + 4, 0.0f);
    const float sign = fbits(negative ? 0xBF800000u : 0x3F800000u);
    g.stf(out + 0, 0.0f);
    ctx->f[0] = mul_s(sign, g.ldf(obj + 0x40));
    g.stf(out + 8, ctx->f[0]);
    ret(ctx, out);
}
} // namespace fn_002a8d28

// ===== 0x2A8D68 SetupCapsulePlane (was 002a8d68_SetupCapsulePlane.cpp) =====
// 0x2A8D68 SetupCapsulePlane (obj, -, dir, out): out+0x50 = out+0x10; with dir.z under 0.5 and over -0.5 (and obj's radius +0x40 over 0):
// kind 2 (+0x54), +0x10 = (0, 0, -r), +0x20 = (0, 0, r), out = dir.xy scaled to unit length with z 0; otherwise kind 1,
// +0x10 = (0, 0, -r) (or (0, 0, r) when dir.z >= 0.5) and out = dir; then out.w = dot(+0x50 vector, out); returns out
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8d68 {
PS2X_DECOMP(0x2A8D68, SetupCapsulePlane, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 2), out = arg(ctx, 3);
    const uint64_t out64 = reg64(ctx, 7);
    const uint32_t v = out + 0x10;
    const float z = g.ldf(dir + 8);
    g.st32(out + 0x50, v);
    const float r = g.ldf(obj + 0x40);
    bool copy = true;
    if (lt_s(z, fbits(0x3F000000u)))
    {
        g.st32(out + 0x10, 0);
        g.st32(v + 4, 0);
        g.stf(v + 8, neg_s(r));
        if (lt_s(fbits(0xBF000000u), z))
        {
            const float zero = g.ldf(v + 4);
            if (lt_s(zero, r))
            {
                g.stf(v + 0x18, r);
                g.st16(out + 0x54, 2);
                g.stf(v + 0x10, zero);
                g.stf(v + 0x14, zero);
                const float inv = rsqrt_s(fbits(0x3F800000u), sub_s(fbits(0x3F800000u), mul_s(z, z)));
                g.stf(out, mul_s(inv, g.ldf(dir)));
                g.stf(out + 8, zero);
                g.stf(out + 4, mul_s(inv, g.ldf(dir + 4)));
                copy = false;
            }
        }
        if (copy)
            g.st16(out + 0x54, 1);
    }
    else
    {
        g.st32(out + 0x10, 0);
        g.stf(v + 8, r);
        g.st16(out + 0x54, 1);
        g.st32(v + 4, 0);
    }
    if (copy)
    {
        g.stu64(out, g.ldu64(dir));
        g.st32(out + 8, g.ld32(dir + 8));
    }
    const uint32_t w = g.ld32(out + 0x50);
    ctx->f[0] = add_s(add_s(mul_s(g.ldf(w), g.ldf(out)), mul_s(g.ldf(w + 4), g.ldf(out + 4))), mul_s(g.ldf(w + 8), g.ldf(out + 8)));
    g.stf(out + 0xC, ctx->f[0]);
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
} // namespace fn_002a8d68

// ===== 0x2A8E78 CopyBounds20 (was 002a8e78_CopyBounds20.cpp) =====
// 0x2A8E78 CopyBounds20 (unused, src, unused, dst): copies 12 bytes from src + 0x20 to dst (8 unaligned, then a word); returns 1
#include "decomp_d.h"
namespace fn_002a8e78 {
PS2X_DECOMP(0x2A8E78, CopyBounds20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = arg(ctx, 1), dst = arg(ctx, 3);
    const uint64_t head = g.ldu64(src + 0x20);
    const uint32_t tail = g.ld32(src + 0x28);
    g.stu64(dst, head);
    g.st32(dst + 8, tail);
    ret(ctx, 1);
}
} // namespace fn_002a8e78

// ===== 0x2A8E98 GetExtentZ (was 002a8e98_GetExtentZ.cpp) =====
// 0x2A8E98 GetExtentZ (obj, v, &lo, &hi): e = |v.z| * obj->+0x40; *hi = e, *lo = -e; returns 1, f0 = e
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8e98 {
PS2X_DECOMP(0x2A8E98, GetExtentZ, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    const float e = mul_s(abs_s(g.ldf(v + 8)), g.ldf(obj + 0x40));
    ctx->f[0] = e;
    g.stf(arg(ctx, 3), e);
    g.stf(arg(ctx, 2), neg_s(e));
    ret(ctx, 1);
}
} // namespace fn_002a8e98

// ===== 0x2A8EC0 ReturnZeroFloat2A8EC0 (was 002a8ec0_ReturnZeroFloat2A8EC0.cpp) =====
// 0x2A8EC0 ReturnZeroFloat2A8EC0 (): an empty float handler: f0 = 0.0, v0 untouched
#include "decomp_d.h"
namespace fn_002a8ec0 {
PS2X_DECOMP(0x2A8EC0, ReturnZeroFloat2A8EC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_002a8ec0

// ===== 0x2A8ED0 SweepSphereHit (was 002a8ed0_SweepSphereHit.cpp) =====
// 0x2A8ED0 SweepSphereHit (shape, from, to, hit): hit->+0 = shape; sweeps the shape's sphere (radius +0x4C) centred at from along
// to - from against the origin with IntersectRaySphere (0x2AA9B8); on a hit: +0x1C = the fraction t, +4 the point, +0x10
// the normal (point / radius when outside, else normalised by 0x2B4830); returns 1, else 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a8ed0 {
PS2X_DECOMP(0x2A8ED0, SweepSphereHit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t shape = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    g.st32(hit, shape);
    const uint32_t d = frame.at(0), res = frame.at(0x10), origin = frame.at(0x20);
    const float tx = g.ldf(to), tz = g.ldf(to + 8), fx = g.ldf(from), ty = g.ldf(to + 4), fy = g.ldf(from + 4);
    const float dx = sub_s(tx, fx);
    const float fz = g.ldf(from + 8);
    const float dy = sub_s(ty, fy), dz = sub_s(tz, fz);
    g.stf(d, dx);
    g.stf(d + 4, dy);
    g.stf(d + 8, dz);
    const float r = g.ldf(shape + 0x4C);
    g.st32(origin + 8, 0);
    g.st32(origin + 4, 0);
    g.st32(origin, 0);
    setReg(ctx, 4, res);
    setReg(ctx, 6, d);
    setReg(ctx, 7, origin);
    ctx->f[12] = r;
    jal(rdram, ctx, runtime, 0x2AA9B8u);
    const float near = g.ldf(res);
    if (static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2))) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    const float t = div_s(near, g.ldf(res + 4));
    g.stf(hit + 0x1C, t);
    const float ex = mul_s(g.ldf(d), t);
    const float px = add_s(g.ldf(from), ex);
    const float ey = mul_s(g.ldf(d + 4), t), ez = mul_s(g.ldf(d + 8), t);
    g.stf(hit + 4, px);
    const float py = add_s(g.ldf(from + 4), ey);
    g.stf(hit + 8, py);
    const float pz = add_s(g.ldf(from + 8), ez);
    g.stf(hit + 0xC, pz);
    const float nx = sub_s(px, g.ldf(origin)), ny = sub_s(py, g.ldf(origin + 4)), nz = sub_s(pz, g.ldf(origin + 8));
    g.stf(hit + 0x10, nx);
    g.stf(hit + 0x14, ny);
    g.stf(hit + 0x18, nz);
    if (lt_s(0.0f, near))
    {
        const float k = div_s(fbits(0x3F800000u), r);
        g.stf(hit + 0x18, mul_s(nz, k));
        g.stf(hit + 0x10, mul_s(nx, k));
        ctx->f[0] = mul_s(ny, k);
        g.stf(hit + 0x14, ctx->f[0]);
    }
    else
    {
        setReg(ctx, 4, hit + 0x10);
        setReg(ctx, 5, hit + 0x10);
        jal(rdram, ctx, runtime, 0x2B4830u);
    }
    ret(ctx, 1);
}
} // namespace fn_002a8ed0

// ===== 0x2A9030 ReturnTrue2A9030 (was 002a9030_ReturnTrue2A9030.cpp) =====
// 0x2A9030 ReturnTrue2A9030 (): an empty handler: returns 1
#include "decomp_d.h"
namespace fn_002a9030 {
PS2X_DECOMP(0x2A9030, ReturnTrue2A9030, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_002a9030

// ===== 0x2A9038 InitWithRadius (was 002a9038_InitWithRadius.cpp) =====
// 0x2A9038 InitWithRadius (obj, r f12): 0x2AA1C8(obj, 0x6AE468) (a table), then obj->+0x4C = r; returns obj
#include "decomp_d.h"
namespace fn_002a9038 {
PS2X_DECOMP(0x2A9038, InitWithRadius, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float radius = farg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AE468u});
    g.stf(obj + 0x4C, radius);
    ret(ctx, obj);
}
} // namespace fn_002a9038

// ===== 0x2A9078 ZeroVectorWithW4C (was 002a9078_ZeroVectorWithW4C.cpp) =====
// 0x2A9078 ZeroVectorWithW4C (obj, v): v.xyz = 0 (x, z, y order) and v.w = obj->+0x4C; returns v, f0 = 0
#include "decomp_d.h"
namespace fn_002a9078 {
PS2X_DECOMP(0x2A9078, ZeroVectorWithW4C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 1);
    ctx->f[0] = 0.0f;
    g.stf(v + 0, 0.0f);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    g.stf(v + 0xC, g.ldf(arg(ctx, 0) + 0x4C));
    ret(ctx, v);
}
} // namespace fn_002a9078

// ===== 0x2A9098 GetSphereInertia (was 002a9098_GetSphereInertia.cpp) =====
// 0x2A9098 GetSphereInertia (obj, m, v): v.xyz = 0; m's off-diagonal words (+0xC, +0x10, +0x14) = 0, m->+0x18 = 1.0; with r =
// obj->+0x4C, the diagonal (+0, +4, +8) = r*r*b, f0 = r*r*a*r (a, b = the floats at gp-0x7F4C, gp-0x7F48); v0 left as is
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a9098 {
PS2X_DECOMP(0x2A9098, GetSphereInertia, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), m = arg(ctx, 1), v = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    g.stf(v + 0, 0.0f);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    g.stf(m + 0xC, 0.0f);
    g.stf(m + 0x14, 0.0f);
    g.stf(m + 0x18, 1.0f);
    g.stf(m + 0x10, 0.0f);
    const float r = g.ldf(obj + 0x4C);
    const float a = g.ldf(gp - 0x7F4C), b = g.ldf(gp - 0x7F48);
    const float diag = mul_s(r, mul_s(r, b));
    ctx->f[0] = mul_s(mul_s(r, mul_s(r, a)), r);
    g.stf(m + 8, diag);
    g.stf(m + 0, diag);
    g.stf(m + 4, diag);
    retVoid(ctx);
}
} // namespace fn_002a9098

// ===== 0x2A90F0 GetSphereBounds (was 002a90f0_GetSphereBounds.cpp) =====
// 0x2A90F0 GetSphereBounds (obj, centre, unused, box): r = obj->+0x4C; box max (+0) = centre->+0x30.. + r and min (+0x10) = centre - r;
// with no centre, max = {r, r, r} and min = {-r, -r, -r}; returns box
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a90f0 {
PS2X_DECOMP(0x2A90F0, GetSphereBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), centre = arg(ctx, 1), box = arg(ctx, 3);
    const float r = g.ldf(obj + 0x4C);
    const uint32_t tmp = reg(ctx, 29) - 0x10; // the game builds {r, r, r} in its stack frame
    g.stf(tmp + 0, r);
    g.stf(tmp + 4, r);
    g.stf(tmp + 8, r);
    if (reg64(ctx, 5) != 0)
    {
        g.stf(box + 0, add_s(g.ldf(centre + 0x30), r));
        g.stf(box + 4, add_s(g.ldf(centre + 0x34), r));
        g.stf(box + 8, add_s(g.ldf(centre + 0x38), r));
        g.stf(box + 0x10, sub_s(g.ldf(centre + 0x30), r));
        ctx->f[0] = sub_s(g.ldf(centre + 0x34), r);
        g.stf(box + 0x14, ctx->f[0]);
        g.stf(box + 0x18, sub_s(g.ldf(centre + 0x38), r));
    }
    else
    {
        const uint64_t xy = g.ldu64(tmp);
        const uint32_t z = g.ld32(tmp + 8);
        g.stu64(box, xy);
        g.st32(box + 8, z);
        ctx->f[0] = neg_s(r);
        g.stf(box + 0x18, ctx->f[0]);
        g.stf(box + 0x10, ctx->f[0]);
        g.stf(box + 0x14, ctx->f[0]);
    }
    setReg64(ctx, 2, reg64(ctx, 7));
    retVoid(ctx);
}
} // namespace fn_002a90f0

// ===== 0x2A9188 ZeroVector (was 002a9188_ZeroVector.cpp) =====
// 0x2A9188 ZeroVector (unused, unused, v): v = {0, 0, 0} (x, z, y order); returns v, f0 = 0
#include "decomp_d.h"
namespace fn_002a9188 {
PS2X_DECOMP(0x2A9188, ZeroVector, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 2);
    ctx->f[0] = 0.0f;
    g.stf(v + 0, 0.0f);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    ret(ctx, v);
}
} // namespace fn_002a9188

// ===== 0x2A91A0 InitShapeRecord (was 002a91a0_InitShapeRecord.cpp) =====
// 0x2A91A0 InitShapeRecord (-, -, centre, rec): rec+0 = the 12 bytes at centre (first 8 possibly unaligned); rec+0xC..+0x18 = 0.0,
// rec+0x50 = rec+0x10, the u16 at rec+0x54 = 1. Returns rec (f0 = 0.0)
#include "decomp_d.h"
namespace fn_002a91a0 {
PS2X_DECOMP(0x2A91A0, InitShapeRecord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t centre = arg(ctx, 2), rec = arg(ctx, 3);
    const uint64_t xy = g.ldu64(centre);
    const uint32_t z = g.ld32(centre + 8);
    g.stu64(rec, xy);
    g.st32(rec + 8, z);
    g.stf(rec + 0x14, 0.0f);
    g.stf(rec + 0x18, 0.0f);
    g.st16(rec + 0x54, 1);
    g.stf(rec + 0xC, 0.0f);
    g.st32(rec + 0x50, rec + 0x10);
    g.stf(rec + 0x10, 0.0f);
    ctx->f[0] = 0.0f;
    ret(ctx, rec);
}
} // namespace fn_002a91a0

// ===== 0x2A91E8 ReturnTrue2A91E8 (was 002a91e8_ReturnTrue2A91E8.cpp) =====
// 0x2A91E8 ReturnTrue2A91E8 (): an empty handler: returns 1
#include "decomp_d.h"
namespace fn_002a91e8 {
PS2X_DECOMP(0x2A91E8, ReturnTrue2A91E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_002a91e8

// ===== 0x2A91F0 ZeroTwoFloats (was 002a91f0_ZeroTwoFloats.cpp) =====
// 0x2A91F0 ZeroTwoFloats (unused, unused, &a, &b): *b = *a = 0.0 (b first); returns 1, f0 = 0
#include "decomp_d.h"
namespace fn_002a91f0 {
PS2X_DECOMP(0x2A91F0, ZeroTwoFloats, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = 0.0f;
    g.stf(arg(ctx, 3), 0.0f);
    g.stf(arg(ctx, 2), 0.0f);
    ret(ctx, 1);
}
} // namespace fn_002a91f0

// ===== 0x2A9208 ReturnZeroFloat2A9208 (was 002a9208_ReturnZeroFloat2A9208.cpp) =====
// 0x2A9208 ReturnZeroFloat2A9208 (): an empty float handler: f0 = 0.0, v0 untouched
#include "decomp_d.h"
namespace fn_002a9208 {
PS2X_DECOMP(0x2A9208, ReturnZeroFloat2A9208, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_002a9208

// ===== 0x2A9218 GetTransformedPoint (was 002a9218_GetTransformedPoint.cpp) =====
// 0x2A9218 GetTransformedPoint (obj, matrix, arg): asks obj's class ([obj+0x5C], method +8) for a point (obj, arg), then moves it by matrix:
// when the class (+0x40 & 2) or obj (+0xC & 0x20000) says so, matrix as given; otherwise matrix combined with obj's own one
// (0x24B670 into a stack matrix), or obj's own (obj starts with its matrix) when matrix is 0. The point (x, y, z floats) is
// transformed in place by the 4x3 part (rows 0x10 apart, translation +0x30). Returns the point (0: none)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a9218 {
PS2X_DECOMP(0x2A9218, GetTransformedPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = frame.at(0);
    const uint32_t obj = arg(ctx, 0), arg2 = arg(ctx, 2);
    uint32_t matrix = arg(ctx, 1);
    if ((g.ld32(g.ld32(obj + 0x5C) + 0x40) & 2) == 0 && (g.ld32(obj + 0xC) & 0x20000) == 0)
    {
        if (matrix != 0)
            matrix = jal(rdram, ctx, runtime, 0x24B670u, {sp, obj, matrix}); // the product, on the stack
        else
        {
            setReg(ctx, 6, 0); // a2: the method sees the 0 matrix
            matrix = obj;
        }
    }
    const uint32_t point = jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 8), {obj, arg2});
    if (point != 0 && matrix != 0)
    {
        const auto m = [&](uint32_t i) { return fbits(g.ld32(matrix + i * 4)); };
        const auto p = [&](uint32_t i) { return fbits(g.ld32(point + i * 4)); };
        float x = add_s(add_s(mul_s(p(0), m(0)), mul_s(p(1), m(4))), mul_s(p(2), m(8)));
        float y = add_s(add_s(mul_s(p(0), m(1)), mul_s(p(1), m(5))), mul_s(p(2), m(9)));
        float z = add_s(add_s(mul_s(p(0), m(2)), mul_s(p(1), m(6))), mul_s(p(2), m(10)));
        uint32_t bits;
        std::memcpy(&bits, &y, 4);
        g.st32(sp + 0x44, bits);
        std::memcpy(&bits, &z, 4);
        g.st32(sp + 0x48, bits);
        const float results[3] = {add_s(x, m(12)), add_s(y, m(13)), add_s(z, m(14))};
        for (uint32_t i = 0; i < 3; ++i)
        {
            std::memcpy(&bits, &results[i], 4);
            g.st32(point + i * 4, bits);
        }
        ctx->f[0] = results[2];
    }
    ret(ctx, point);
}
} // namespace fn_002a9218

// ===== 0x2A9380 MeasureShape (was 002a9380_MeasureShape.cpp) =====
// 0x2A9380 MeasureShape (obj, box, centre): asks obj's class (method +0xC of the table at +0x5C: (obj, box, local centre)) for its box
// and extent (f0). Unless the class flags (+0x40) have bit 2, the box's rotation quaternion (+0xC) is turned by obj's own
// (0x293348 (q, obj) from its matrix) and the local centre is moved by obj's matrix (rows at +0, translation +0x30) into
// centre. Returns the extent
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002a9380 {
PS2X_DECOMP(0x2A9380, MeasureShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t sp = frame.at(0);
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), box = arg(ctx, 1), centre = arg(ctx, 2);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    setReg(ctx, 6, sp + 0x20);
    jal(rdram, ctx, runtime, g.ld32(g.ld32(obj + 0x5C) + 0xC));
    const float extent = ctx->f[0];
    const uint32_t keep = g.ld32(g.ld32(obj + 0x5C) + 0x40) & 2;
    setReg(ctx, 2, keep); // v0 is left as what the game's code last put there
    if (keep == 0)
    {
        setReg(ctx, 4, sp);
        setReg64(ctx, 5, obj64);
        jal(rdram, ctx, runtime, 0x293348u); // obj's rotation as a quaternion at sp
        const float qx = ld(sp), qy = ld(sp + 4), qz = ld(sp + 8), qw = ld(sp + 0xC);
        const float bx = ld(box + 0xC), by = ld(box + 0x10), bz = ld(box + 0x14), bw = ld(box + 0x18);
        // q * b
        const float w = sub_s(mul_s(qw, bw), add_s(add_s(mul_s(qx, bx), mul_s(qy, by)), mul_s(qz, bz)));
        const float x = add_s(add_s(sub_s(mul_s(qy, bz), mul_s(qz, by)), mul_s(bx, qw)), mul_s(qx, bw));
        const float z = add_s(add_s(sub_s(mul_s(qx, by), mul_s(qy, bx)), mul_s(bz, qw)), mul_s(qz, bw));
        const float y = add_s(add_s(sub_s(mul_s(qz, bx), mul_s(qx, bz)), mul_s(by, qw)), mul_s(qy, bw));
        st(box + 0xC, x);
        st(box + 0x10, y);
        st(box + 0x14, z);
        st(box + 0x18, w);
        setReg64(ctx, 2, g.ldu64(box + 0xC)); // (the game copies the new quaternion through v0 / v1)
        const float cx = ld(sp + 0x20), cy = ld(sp + 0x24), cz = ld(sp + 0x28);
        const auto col = [&](uint32_t c) {
            return add_s(add_s(mul_s(cx, ld(obj + c)), mul_s(cy, ld(obj + 0x10 + c))), mul_s(cz, ld(obj + 0x20 + c)));
        };
        const float px = col(0), py = col(4), pz = col(8);
        st(centre, add_s(px, ld(obj + 0x30)));
        st(centre + 4, add_s(py, ld(obj + 0x34)));
        st(centre + 8, add_s(pz, ld(obj + 0x38)));
    }
    ctx->f[0] = extent;
    retVoid(ctx);
}
} // namespace fn_002a9380
