// Hand-written game functions 0x2896C8 to 0x292DB0 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2896C8 Return64Plus2C
//   0x2896E8 StreamWriteTypedObject
//   0x2897A0 StreamReadTypedObject
//   0x289870 DispatchByType289870
//   0x2898F8 DispatchByType2898F8
//   0x289980 DispatchByType289980
//   0x289A20 DispatchByType289A20
//   0x289AD0 CallWithMemberB0
//   0x289AF0 ReadChannelChunk
//   0x289B68 SumOfTwoSizes
//   0x289BA8 OpenBothParts
//   0x289BF8 UpdateTypedObjectMatrix
//   0x289C98 PoolShapeEntries
//   0x28A320 ColorNodeGroupUpdate
//   0x28A988 DictionaryStreamWrite
//   0x28ACE8 DictionaryStreamSize
//   0x28AF48 ReadShapeEntries
//   0x28B648 FindIndexOf
//   0x28B6A0 GetFieldB4_28B6A0
//   0x28B6D8 ForEachRecord110
//   0x28B770 DestroyRecordList
//   0x28B838 CopyObject110
//   0x28BAE0 CountRecordsInState2
//   0x28BAE0 CountShapeLeaves
//   0x28BB50 CollectObjectResources
//   0x28BCA8 CallWithPair2898F8
//   0x28BCD0 AddSizeFrom289870
//   0x28BD18 Check2897A0Then289980
//   0x28BD70 ShapesBuildGeometry
//   0x28C4A8 StreamReadRecordList
//   0x28C678 ColorNodeLeafUpdate
//   0x28CB50 ObjectStreamWrite
//   0x28CE18 ObjectStreamRead
//   0x28D0D0 ReleaseSoundBank28D0D0
//   0x28D288 IncrementField04
//   0x28D2B0 DestroyObject28D2B0
//   0x28D4B8 ObjectStreamSize
//   0x28D708 ArrayStreamSize
//   0x28D930 ArrayStreamWrite
//   0x28DBA0 CloneRecord28DBA0
//   0x28DC20 ClassifyPointInTriangle
//   0x28DEF8 FindConvexCorner28DEF8
//   0x28E048 FindFarthestVertex
//   0x28E1A0 SplitPolygon
//   0x28E3D8 TriangulateOutline
//   0x28E5B0 CreatePolygonFromPoints
//   0x28E858 TriangulateShape
//   0x28E9A8 ScaleBiasColors4
//   0x28EBF0 StreamWriteLight28EBF0
//   0x28ED88 MaterialFromStreamData
//   0x28EF68 CreateObject78
//   0x28F030 ReleaseTexturedObject
//   0x28F098 SetupColorRamps28F098
//   0x28F1F0 SetupEdgePair
//   0x28F2C0 SetObjectTexture
//   0x28F338 SizeWithChild68
//   0x28F370 StreamReadObject70
//   0x28F428 ShapeFillGradient
//   0x28FBD8 PassTo308990
//   0x28FC48 FindOrLoadNamed28FC48
//   0x28FDB8 CallVirtual138
//   0x28FDE0 TestFlag10Bit1
//   0x28FE18 ShapeStroke
//   0x2906A8 PassTo308BE0
//   0x2906C8 TextObjectSetText
//   0x2907F8 UpdateObjectMatrix
//   0x290A10 TextObjectStreamRead
//   0x290CA8 WriteNamedEntry290CA8
//   0x290E20 Set0C0From28FC48
//   0x290E70 FreeChannelBuffers
//   0x290ED0 TextObjectStreamSize
//   0x290FA8 SphereTouchesTriangle
//   0x2917A8 BoxTriangleOverlap
//   0x292D20 ApplyAreaRatio
//   0x292DB0 AreaRatioCallback

// ===== 0x2896C8 Return64Plus2C (was 002896c8_Return64Plus2C.cpp) =====
// 0x2896C8 Return64Plus2C(p): 0x306568 Return64_306568(p + 0x10) + 0x2C.
#include "ps2x_decomp.h"
namespace fn_002896c8 {
PS2X_DECOMP(0x2896C8, Return64Plus2C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x306568u, {arg(ctx, 0) + 0x10});
    setReg(ctx, 2, reg(ctx, 2) + 0x2C);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002896c8

// ===== 0x2896E8 StreamWriteTypedObject (was 002896e8_StreamWriteTypedObject.cpp) =====
// 0x2896E8 StreamWriteTypedObject(object, stream): writes the object's 0x2C-byte header with 0x24D6A8 (version 1, its
// type +0, its +4 and the 0x20 bytes at +0x90), then its body (+0x10) with 0x306570; returns the object, or 0 when
// either write fails. The game leaves the object's +4 in argument register 3 for the header write.
#include "ps2x_decomp.h"
namespace fn_002896e8 {
PS2X_DECOMP(0x2896E8, StreamWriteTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the header is at its +0
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
    const uint32_t type = g.ld32(object), extra = g.ld32(object + 4u);
    g.st32(header, 1);
    g.st32(header + 4u, type);
    g.st32(header + 8u, extra);
    for (uint32_t i = 0; i < 0x20u; ++i)
        g.st8(header + 0x0Cu + i, g.ld8(object + 0x90u + i));
    setReg(ctx, 7, extra);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 0x2Cu}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x306570u, {object + 0x10u, stream}) == 0)
        return ret(ctx, 0);
    return ret(ctx, object);
}
} // namespace fn_002896e8

// ===== 0x2897A0 StreamReadTypedObject (was 002897a0_StreamReadTypedObject.cpp) =====
// 0x2897A0 StreamReadTypedObject(object, stream): reads the 0x2C-byte header written by StreamWriteTypedObject
// (0x24D518; anything short gives 0), finds chunk 0xD with 0x249C28 (0 when missing), reads the body into +0x10
// (0x306720, result not checked), then takes the type (+0), +4 and the 0x20 bytes for +0x90 from the header and sets
// the flags (+8) to 6; returns the object.
#include "ps2x_decomp.h"
namespace fn_002897a0 {
PS2X_DECOMP(0x2897A0, StreamReadTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the header is read to its +0
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x2Cu}) != 0x2Cu)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0xDu, 0, 0}) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x306720u, {stream, object + 0x10u});
    g.st32(object, g.ld32(header + 4u));
    g.st32(object + 4u, g.ld32(header + 8u));
    for (uint32_t i = 0; i < 0x20u; ++i)
        g.st8(object + 0x90u + i, g.ld8(header + 0x0Cu + i));
    g.st32(object + 8u, 6);
    return ret(ctx, object);
}
} // namespace fn_002897a0

// ===== 0x289870 DispatchByType289870 (was 00289870_DispatchByType289870.cpp) =====
// 0x289870 DispatchByType289870(object): calls the type's handler (second switch): switches on the object's type (+0, jump table 0x6ACDE0 in the game, read from the ELF):
// type 1 -> 0x28ACE8, 2 -> 0x28D4B8, 3 -> 0x289B68, 4 -> 0x290ED0 (each called with the object, its result returned); type 0 or
// 5 and up return 0. The game copies the object into argument register 6 first (left there for the callee).
#include "ps2x_decomp.h"
namespace fn_00289870 {
PS2X_DECOMP(0x289870, DispatchByType289870, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    setReg64(ctx, 6, reg64(ctx, 4));
    const uint32_t type = g.ld32(object);
    uint32_t handler = 0;
    switch (type)
    {
    case 1: handler = 0x28ACE8u; break;
    case 2: handler = 0x28D4B8u; break;
    case 3: handler = 0x289B68u; break;
    case 4: handler = 0x290ED0u; break;
    default: break; // 0 and 5 and up
    }
    if (handler == 0)
        return ret(ctx, 0);
    setReg(ctx, 3, 0x6ACDE0u + type * 4u);
    call(rdram, ctx, runtime, handler, {object});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00289870

// ===== 0x2898F8 DispatchByType2898F8 (was 002898f8_DispatchByType2898F8.cpp) =====
// 0x2898F8 DispatchByType2898F8(object): calls the type's handler (third switch; CallWithPair2898F8 0x28BCA8 uses it): switches on the object's type (+0, jump table 0x6ACE00 in the game, read from the ELF):
// type 1 -> 0x28A988, 2 -> 0x28CB50, 3 -> 0x289BA8, 4 -> 0x290CA8 (each called with the object, its result returned); type 0 or
// 5 and up return 0. The game copies the object into argument register 7 first (left there for the callee).
#include "ps2x_decomp.h"
namespace fn_002898f8 {
PS2X_DECOMP(0x2898F8, DispatchByType2898F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    setReg64(ctx, 7, reg64(ctx, 4));
    const uint32_t type = g.ld32(object);
    uint32_t handler = 0;
    switch (type)
    {
    case 1: handler = 0x28A988u; break;
    case 2: handler = 0x28CB50u; break;
    case 3: handler = 0x289BA8u; break;
    case 4: handler = 0x290CA8u; break;
    default: break; // 0 and 5 and up
    }
    if (handler == 0)
        return ret(ctx, 0);
    setReg(ctx, 3, 0x6ACE00u + type * 4u);
    call(rdram, ctx, runtime, handler, {object});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002898f8

// ===== 0x289980 DispatchByType289980 (was 00289980_DispatchByType289980.cpp) =====
// 0x289980 DispatchByType289980(object): calls the type's handler (an if-chain on the type at +0): type 1 -> 0x28AF48,
// 2 -> 0x28CE18, 3 -> 0x289AF0, 4 -> 0x290A10, each called with the object and the object returned; other types
// return 0 without a call.
#include "ps2x_decomp.h"
namespace fn_00289980 {
PS2X_DECOMP(0x289980, DispatchByType289980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    uint32_t handler = 0;
    switch (static_cast<int32_t>(g.ld32(object)))
    {
    case 1: handler = 0x28AF48u; break;
    case 2: handler = 0x28CE18u; break;
    case 3: handler = 0x289AF0u; break;
    case 4: handler = 0x290A10u; break;
    default: return ret(ctx, 0);
    }
    call(rdram, ctx, runtime, handler, {object});
    return ret(ctx, object);
}
} // namespace fn_00289980

// ===== 0x289A20 DispatchByType289A20 (was 00289a20_DispatchByType289A20.cpp) =====
// 0x289A20 DispatchByType289A20(object): calls the type's handler (+0, jump table 0x6ACE20 in the game, read from the
// ELF): type 1 -> 0x28A320, 2 -> 0x28C678, 3 -> 0x289BF8, 4 -> 0x2907F8, each called with the object; types 0..4
// return the object (type 0 without a call), 5 and up return 0.
#include "ps2x_decomp.h"
namespace fn_00289a20 {
PS2X_DECOMP(0x289A20, DispatchByType289A20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t type = g.ld32(object);
    if (type >= 5u)
        return ret(ctx, 0);
    setReg(ctx, 2, 0x6B0000u);
    setReg(ctx, 3, 0x6ACE20u + type * 4u);
    uint32_t handler = 0;
    switch (type)
    {
    case 1: handler = 0x28A320u; break;
    case 2: handler = 0x28C678u; break;
    case 3: handler = 0x289BF8u; break;
    case 4: handler = 0x2907F8u; break;
    default: break; // type 0
    }
    if (handler != 0)
    {
        call(rdram, ctx, runtime, handler, {object});
    }
    return ret(ctx, object);
}
} // namespace fn_00289a20

// ===== 0x289AD0 CallWithMemberB0 (was 00289ad0_CallWithMemberB0.cpp) =====
// 0x289AD0 CallWithMemberB0(obj, ...): 0x288A98(obj->field_B0, ...) and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_00289ad0 {
PS2X_DECOMP(0x289AD0, CallWithMemberB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x288A98u, {g.ld32(arg(ctx, 0) + 0xB0u)});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00289ad0

// ===== 0x289AF0 ReadChannelChunk (was 00289af0_ReadChannelChunk.cpp) =====
// 0x289AF0 ReadChannelChunk(channel, stream): channel->record (+0xB0) = 0x288A28 NewChannelRecord(), clears flag
// bit 0 of channel->flags (+8), then finds chunk 0x1A1 in the stream (0x249C28 RwStreamFindChunk(stream, 0x1A1,
// &length, &version), two stack words) and reads it into the record (0x289130 ReadChunkVersion1). Returns channel
// when both worked, else NULL.
#include "ps2x_decomp.h"
namespace fn_00289af0 {
PS2X_DECOMP(0x289AF0, ReadChannelChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t channel = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t c = static_cast<uint32_t>(channel);
    const uint32_t record = call(rdram, ctx, runtime, 0x288A28u);
    const uint32_t flags = g.ld32(c + 8u) & ~1u;
    g.st32(c + 0xB0u, record);
    g.st32(c + 8u, flags);
    setReg(ctx, 3, flags);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 0x1A1);
    setReg(ctx, 6, stackFrame.at(0));
    setReg(ctx, 7, stackFrame.at(0) | 4u);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 5, stream);
    call(rdram, ctx, runtime, 0x289130u, {g.ld32(c + 0xB0u)});
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : channel);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00289af0

// ===== 0x289B68 SumOfTwoSizes (was 00289b68_SumOfTwoSizes.cpp) =====
// 0x289B68 SumOfTwoSizes(obj): 0x2896C8(obj) + 0x288CA8(obj->field_B0).
#include "ps2x_decomp.h"
namespace fn_00289b68 {
PS2X_DECOMP(0x289B68, SumOfTwoSizes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t first = call(rdram, ctx, runtime, 0x2896C8u);
    const uint32_t second = call(rdram, ctx, runtime, 0x288CA8u, {g.ld32(obj + 0xB0u)});
    ret(ctx, first + second);
}
} // namespace fn_00289b68

// ===== 0x289BA8 OpenBothParts (was 00289ba8_OpenBothParts.cpp) =====
// 0x289BA8 OpenBothParts(obj, arg): if 0x2896E8(obj, arg) works and then 0x2883E8(obj->field_B0, arg) works, returns
// obj (the whole register); otherwise 0.
#include "ps2x_decomp.h"
namespace fn_00289ba8 {
PS2X_DECOMP(0x289BA8, OpenBothParts, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4), param = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x2896E8u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(obj) + 0xB0u));
    setReg64(ctx, 5, param);
    call(rdram, ctx, runtime, 0x2883E8u);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00289ba8

// ===== 0x289BF8 UpdateTypedObjectMatrix (was 00289bf8_UpdateTypedObjectMatrix.cpp) =====
// 0x289BF8 UpdateTypedObjectMatrix(object): with flag 4 (+8) set: when flag 2 is also set, pushes the body (+0x10,
// 0x287570), copies the current matrix (0x287920) to +0x50, works out +0xD0 from it (0x24B9F0(+0xD0, +0x50)) and
// clears flag 2; otherwise pushes the matrix at +0x50 (0x287850); then pops (0x287818). Returns the object.
#include "ps2x_decomp.h"
namespace fn_00289bf8 {
PS2X_DECOMP(0x289BF8, UpdateTypedObjectMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t flags = g.ld32(object + 8u);
    if ((flags & 4u) == 0)
        return ret(ctx, object);
    if (flags & 2u)
    {
        call(rdram, ctx, runtime, 0x287570u, {object + 0x10u});
        const uint32_t matrix = call(rdram, ctx, runtime, 0x287920u);
        uint64_t last[2] = {};
        for (uint32_t row = 0; row < 4; ++row) // lq / sq: 16-byte aligned
        {
            const uint32_t from = (matrix + row * 0x10u) & ~0xFu, to = (object + 0x50u + row * 0x10u) & ~0xFu;
            last[0] = g.ld64(from);
            last[1] = g.ld64(from + 8u);
            g.st64(to, last[0]);
            g.st64(to + 8u, last[1]);
        }
        setReg64(ctx, 6, g.ld64((matrix + 0x20u) & ~0xFu)); // the game leaves the third row in a2 (low half)
        call(rdram, ctx, runtime, 0x24B9F0u, {object + 0xD0u, object + 0x50u});
        g.st32(object + 8u, g.ld32(object + 8u) & ~2u);
    }
    else
        call(rdram, ctx, runtime, 0x287850u, {object + 0x50u});
    call(rdram, ctx, runtime, 0x287818u);
    return ret(ctx, object);
}
} // namespace fn_00289bf8

// ===== 0x289C98 PoolShapeEntries (was 00289c98_PoolShapeEntries.cpp) =====
// 0x289C98 PoolShapeEntries (obj): when obj's flag bit 0 (+8) is set, moves its entries (the array behind +0xB0, +0xB4 of them) into a pool
// of 0x110-byte copies (0x24A160(0x110, 0x301A3); each copy from 0x24A270 is filled by 0x289668 and the original released
// by 0x289698), frees the old array (0x24A4C8), clears the flag and builds an index of 8-byte {copy, key} pairs (+0xB8,
// 0x24A160(8, 0x30190) / 0x24A378), key = the copy's +4, sorted by key (lowest first, a plain selection sort; the game's
// loops are unrolled by 4). +0xBC = 0 when there were entries. Returns obj
#include "decomp_d.h"
namespace fn_00289c98 {
PS2X_DECOMP(0x289C98, PoolShapeEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t obj = arg(ctx, 0);
    if (!(g.ld32(obj + 8) & 1))
    {
        ret(ctx, obj);
        return;
    }
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };
    jal(rdram, ctx, runtime, 0x24A160u, {0x110, 0x301A3});
    const uint32_t pool = result();
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
    const uint32_t entries = result();
    const uint32_t entriesEnd = entries + g.ld32(obj + 0xB4) * 4;
    for (uint32_t p = entries; p != entriesEnd; p += 4)
    {
        jal(rdram, ctx, runtime, 0x24A270u, {pool, 0x301A3});
        const uint32_t copy = result();
        const uint32_t original = g.ld32(p);
        setReg(ctx, 5, original); // a1 keeps it (0) when there is nothing to copy
        if (original != 0)
        {
            jal(rdram, ctx, runtime, 0x289668u, {copy, original});
            jal(rdram, ctx, runtime, 0x289698u, {g.ld32(p)});
        }
    }
    jal(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(obj + 0xB0)});
    const uint32_t flags = g.ld32(obj + 8);
    g.st32(obj + 0xB0, pool);
    g.st32(obj + 8, flags & ~1u);
    jal(rdram, ctx, runtime, 0x24A160u, {8, 0x30190});
    const uint32_t count = g.ld32(obj + 0xB4);
    g.st32(obj + 0xB8, result());
    if (count == 0)
    {
        ret(ctx, obj);
        return;
    }
    jal(rdram, ctx, runtime, 0x24A378u, {result(), count, 0x30190});
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB8)});
    const uint32_t pairs = result();
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
    uint32_t copy = result();
    const uint32_t pairsEnd = pairs + g.ld32(obj + 0xB4) * 8;
    for (uint32_t p = pairs; p != pairsEnd; p += 8, copy += 0x110)
        g.st32(p, copy);
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB8)});
    const uint32_t first = result();
    const uint32_t end = first + g.ld32(obj + 0xB4) * 8;
    if (first != end)
    {
        for (uint32_t p = first; p != end; p += 8)
            g.st32(p + 4, g.ld32(g.ld32(p) + 4));
        const uint32_t last = end - 8, tmp = frame.at(0);
        for (uint32_t i = first; i < last; i += 8)
            for (uint32_t j = i + 8; j < end; j += 8)
                if (static_cast<int32_t>(g.ld32(j + 4)) < static_cast<int32_t>(g.ld32(i + 4)))
                {
                    g.stu64(tmp, g.ldu64(i));
                    g.stu64(i, g.ldu64(j));
                    g.stu64(j, g.ldu64(tmp));
                }
    }
    g.st32(obj + 0xBC, 0);
    ret(ctx, obj);
}
} // namespace fn_00289c98

// ===== 0x28A320 ColorNodeGroupUpdate (was 0028a320_ColorNodeGroupUpdate.cpp) =====
// 0x28A320 ColorNodeGroupUpdate(group, scale, offset) (type 1 of DispatchByType289A20): when the group is active
// (flag 4 of +8) its level matrix is updated: with flag 2 the matrix +0x10 is pushed (0x287570), the current level
// entry's 64 bytes (0x287920) are copied to +0x50 and flag 2 is cleared; else +0x50 is pushed (0x287850). The
// colour transform is combined with the caller's: scale' = +0x90 * scale, offset' = +0xA0 * (scale * gp[-0x7F98]) +
// offset (four floats each, on the stack at +0 / +0x10). The children ({node, key} pairs, +0xB4 of them, from
// 0x24A4A8(+0xB8)) are, when +0xBC asks for it, given their keys again (each node's +4) and sorted by key
// (exchange sort, signed; then +0xBC = 0). Each child, after flag 2 is set on it when this group's matrix changed,
// is updated by DispatchByType289A20(child, scale', offset'). Last 0x287818. Returns the group.
// PS2RECOMP-QUIRK: mul.s / add.s as in the game (f0 as the game leaves it).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0028a320 {
PS2X_DECOMP(0x28A320, ColorNodeGroupUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: scale' at +0, offset' at +0x10, a swap at +0x20
    const uint32_t group = arg(ctx, 0), scale = arg(ctx, 1), offset = arg(ctx, 2);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    const uint32_t flags = g.ld32(group + 8u);
    if ((flags & 4u) == 0)
        return ret(ctx, group);

    // the level matrix
    const bool matrixChanged = (flags & 2u) != 0;
    if (matrixChanged)
    {
        call(rdram, ctx, runtime, 0x287570u, {group + 0x10u});
        const uint32_t level = call(rdram, ctx, runtime, 0x287920u);
        auto copy16 = [&](uint32_t to, uint32_t from) { // lq / sq (the low 4 address bits are ignored)
            const uint64_t lo = g.ld64(from & ~15u), hi = g.ld64((from & ~15u) + 8u);
            g.st64(to & ~15u, lo);
            g.st64((to & ~15u) + 8u, hi);
        };
        copy16(group + 0x50u, level);
        const uint32_t cleared = g.ld32(group + 8u) & ~2u;
        copy16(group + 0x60u, level + 0x10u);
        copy16(group + 0x70u, level + 0x20u);
        const uint64_t lo = g.ld64((level + 0x30u) & ~15u), hi = g.ld64(((level + 0x30u) & ~15u) + 8u);
        g.st32(group + 8u, cleared);
        g.st64((group + 0x80u) & ~15u, lo);
        g.st64(((group + 0x80u) & ~15u) + 8u, hi);
    }
    else
        call(rdram, ctx, runtime, 0x287850u, {group + 0x50u});

    // the combined colour transform
    const uint32_t scaleOut = stackFrame.at(0), offsetOut = stackFrame.at(0x10);
    float c[4];
    for (uint32_t i = 0; i < 4; ++i)
        c[i] = ldf(scale + 4u * i);
    for (uint32_t i = 0; i < 4; ++i)
        stf(scaleOut + 4u * i, mul_s(ldf(group + 0x90u + 4u * i), c[i]));
    const float k = ldf(reg(ctx, 28) - 0x7F98u);
    for (uint32_t i = 0; i < 4; ++i)
        stf(offsetOut + 4u * i, add_s(mul_s(ldf(group + 0xA0u + 4u * i), mul_s(c[i], k)), ldf(offset + 4u * i)));
    ctx->f[0] = ldf(offset + 8u); // the game's last load into f0

    // the children, sorted by key when asked
    const uint32_t children = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(group + 0xB8u)});
    const uint32_t childrenEnd = children + (g.ld32(group + 0xB4u) << 3);
    if (g.ld32(group + 0xBCu) != 0)
    {
        const uint32_t first = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(group + 0xB8u)});
        const uint32_t end = first + (g.ld32(group + 0xB4u) << 3);
        if (first != end)
        {
            for (uint32_t e = first; e != end; e += 8u)
                g.st32(e + 4u, g.ld32(g.ld32(e) + 4u));
            const uint32_t swapAt = stackFrame.at(0x20);
            for (uint32_t i = first; i < end - 8u; i += 8u)
                for (uint32_t j = i + 8u; j < end; j += 8u)
                    if (static_cast<int32_t>(g.ld32(j + 4u)) < static_cast<int32_t>(g.ld32(i + 4u)))
                    {
                        // ldl / ldr and sdl / sdr pairs: 8 bytes at any alignment
                        auto move8 = [&](uint32_t to, uint32_t from) {
                            const uint32_t lo = g.ld32(from), hi = g.ld32(from + 4u);
                            g.st32(to, lo);
                            g.st32(to + 4u, hi);
                        };
                        move8(swapAt, i);
                        move8(i, j);
                        move8(j, swapAt);
                    }
        }
        g.st32(group + 0xBCu, 0);
    }
    for (uint32_t e = children; e != childrenEnd; e += 8u)
    {
        if (matrixChanged)
        {
            const uint32_t child = g.ld32(e);
            g.st32(child + 8u, g.ld32(child + 8u) | 2u);
        }
        call(rdram, ctx, runtime, 0x289A20u, {g.ld32(e), scaleOut, offsetOut});
    }
    call(rdram, ctx, runtime, 0x287818u);
    return ret(ctx, group);
}
} // namespace fn_0028a320

// ===== 0x28A988 DictionaryStreamWrite (was 0028a988_DictionaryStreamWrite.cpp) =====
// 0x28A988 DictionaryStreamWrite(object, stream, dictionary): writes the object's base part (0x2896E8, a0-a2 as
// given), its entry count +0xB4 (4 bytes, 0x24D6A8), then the callback 0x28BCA8(entry, object, &{stream, arg}) for
// each 0x110-byte entry of +0xB0. With a dictionary, arg is the dictionary. Without one the object's arrays are
// gathered first as in 0x28ACE8 (0x28B6D8 with 0x28BAE0 counts, a count * 4 list from *(0x7310D0), 0x28B6D8 with
// 0x28BB50 fills it; on an allocation failure the error {0x190, 0x24A120(0x80000013, count * 4)} goes to 0x24A068
// and 0 is returned), the list count is written (0x249E08) and each array (0x28D930); arg is then &list, and
// afterwards each array is released (0x28D0D0) and the list freed (*(0x730FC8 + 0x10C)) when it has any.
// Returns the object, or 0 when a write fails (the list is not freed then, as in the game).
// (The game unrolls the array loop by four; the count is compared unsigned.)
#include "ps2x_decomp.h"
namespace fn_0028a988 {
PS2X_DECOMP(0x28A988, DictionaryStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // {stream, arg} at +0, the list at +0x10, the error at +0x20, counts +0x30/34/38
    constexpr uint32_t kRw = 0x730FC8u, kFlags = 0x30190u, kEntryCallback = 0x28BCA8u;
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1), dictionary = arg(ctx, 2);
    const uint32_t context = stackFrame.at(0), list = stackFrame.at(0x10), error = stackFrame.at(0x20);
    const uint32_t entryCount = stackFrame.at(0x30), arrayCount = stackFrame.at(0x34);
    const uint32_t listCount = stackFrame.at(0x38);

    // the callback over every 0x110-byte entry of +0xB0
    auto writeEntries = [&](uint32_t callbackArg) {
        g.st32(context + 4u, callbackArg);
        const uint32_t data = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u)});
        const uint32_t span = g.ld32(object + 0xB4u) * 0x110u;
        setReg(ctx, 5, span); // the game's mult leaves it in a1
        for (uint32_t entry = data; entry != data + span; entry += 0x110u)
            call(rdram, ctx, runtime, kEntryCallback, {entry, object, context});
    };

    if (call(rdram, ctx, runtime, 0x2896E8u) == 0)
        return ret(ctx, 0);
    g.st32(entryCount, g.ld32(object + 0xB4u));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, entryCount, 4}) == 0)
        return ret(ctx, 0);
    g.st32(context, stream);
    if (dictionary != 0)
    {
        writeEntries(dictionary);
        return ret(ctx, object);
    }

    g.st32(arrayCount, 0);
    call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BAE0u, arrayCount});
    if (const uint32_t count = g.ld32(arrayCount); count != 0)
    {
        const uint32_t arrays = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count << 2, kFlags});
        g.st32(list, arrays);
        if (arrays == 0)
        {
            g.st32(error, 0x190u);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(arrayCount) << 2}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    else
        g.st32(list, 0);
    g.st32(list + 4u, 0);
    call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BB50u, list});

    const uint32_t arrays = g.ld32(list + 4u);
    g.st32(listCount, arrays);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, listCount, 4}) == 0)
        return ret(ctx, 0);
    for (uint32_t i = 0; i < arrays; ++i)
    {
        if (call(rdram, ctx, runtime, 0x28D930u, {g.ld32(g.ld32(list) + i * 4u), stream}) == 0)
            return ret(ctx, 0);
    }

    writeEntries(list);
    if (g.ld32(list + 4u) != 0)
    {
        for (uint32_t i = 0; i < g.ld32(list + 4u); ++i)
            call(rdram, ctx, runtime, 0x28D0D0u, {g.ld32(g.ld32(list) + i * 4u)});
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {g.ld32(list)});
    }
    return ret(ctx, object);
}
} // namespace fn_0028a988

// ===== 0x28ACE8 DictionaryStreamSize (was 0028ace8_DictionaryStreamSize.cpp) =====
// 0x28ACE8 DictionaryStreamSize(object, dictionary): the stream size of the object: 0x2896C8(object) + 0x10, plus
// what the callback 0x28BCD0(entry, object, &sum) adds for each 0x110-byte entry of +0xB0 (count +0xB4).
// Without a dictionary it first gathers the object's arrays: 0x28B6D8(object, 0x28BAE0, &count) counts them, a
// count * 4 list is allocated (*(0x7310D0), flags 0x30190; on failure the error {0x190, 0x24A120(0x80000013,
// count * 4)} goes to 0x24A068 and 0 is returned), 0x28B6D8(object, 0x28BB50, &list) fills it, and the size adds
// 0xC + 4 + each array's 0x28D708; the callbacks then get &list, and afterwards each array is released (0x28D0D0)
// and the list freed (*(0x730FC8 + 0x10C)) when it has any.
#include "ps2x_decomp.h"
namespace fn_0028ace8 {
PS2X_DECOMP(0x28ACE8, DictionaryStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // {sum, arg} at +0, the list {data, count} at +0x10, the error at +0x20, count +0x30
    constexpr uint32_t kRw = 0x730FC8u, kFlags = 0x30190u, kEntryCallback = 0x28BCD0u;
    const uint32_t object = arg(ctx, 0), dictionary = arg(ctx, 1);
    const uint32_t sum = stackFrame.at(0), list = stackFrame.at(0x10), error = stackFrame.at(0x20);
    const uint32_t countAt = stackFrame.at(0x30);

    // the callback over every 0x110-byte entry of +0xB0, adding to the sum at sp + 0
    auto sumEntries = [&](uint32_t callbackArg) {
        g.st32(sum + 4u, callbackArg);
        g.st32(sum, 0);
        const uint32_t data = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u)});
        const uint32_t span = g.ld32(object + 0xB4u) * 0x110u;
        setReg(ctx, 5, span); // the game's mult leaves it in a1
        for (uint32_t entry = data; entry != data + span; entry += 0x110u)
            call(rdram, ctx, runtime, kEntryCallback, {entry, object, sum});
        return g.ld32(sum);
    };

    uint32_t size = call(rdram, ctx, runtime, 0x2896C8u, {object}) + 0x10u;
    if (dictionary != 0)
    {
        size += sumEntries(dictionary);
        return ret(ctx, size);
    }

    g.st32(countAt, 0);
    call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BAE0u, countAt});
    if (const uint32_t count = g.ld32(countAt); count != 0)
    {
        const uint32_t arrays = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count << 2, kFlags});
        g.st32(list, arrays);
        if (arrays == 0)
        {
            g.st32(error, 0x190u);
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(countAt) << 2}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
    }
    else
        g.st32(list, 0);
    g.st32(list + 4u, 0);
    call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BB50u, list});

    const uint32_t header = size + 0xCu;
    uint32_t arraysSize = 4;
    for (uint32_t i = 0; i < g.ld32(list + 4u); ++i)
        arraysSize += call(rdram, ctx, runtime, 0x28D708u, {g.ld32(g.ld32(list) + i * 4u)});
    size = header + arraysSize;
    size += sumEntries(list);
    if (g.ld32(list + 4u) != 0)
    {
        for (uint32_t i = 0; i < g.ld32(list + 4u); ++i)
            call(rdram, ctx, runtime, 0x28D0D0u, {g.ld32(g.ld32(list) + i * 4u)});
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {g.ld32(list)});
    }
    return ret(ctx, size);
}
} // namespace fn_0028ace8

// ===== 0x28AF48 ReadShapeEntries (was 0028af48_ReadShapeEntries.cpp) =====
// 0x28AF48 ReadShapeEntries (obj, stream, context): reads obj's entries from stream: a u32 count (0x24D518; not 4 bytes read -> 0) sizes a
// zeroed pointer array (+0xB0/+0xB4: 0x24A160(4, 0x30190), 0x24A378, 0x3124F4), which 0x289C98 turns into the 0x110-byte
// pool; each pooled entry is then read by the callback 0x28BD18(entry, obj, {stream, context}). Without a context the
// stream first holds a table of sub-shapes (0x249EF8 count, an array from the alloc hook 0x7310D0 or an error report via
// 0x24A120 / 0x24A068 and 0; each read by 0x28C4A8, 0 on failure) that the callback gets instead and that is released
// afterwards (0x28D0D0 each, the free hook 0x7310D4). Finally the {entry, key} index (+0xB8) is rebuilt and sorted by
// key like 0x289C98 does, and flag bit 0 (+8) cleared. Returns obj
#include "decomp_d.h"
namespace fn_0028af48 {
PS2X_DECOMP(0x28AF48, ReadShapeEntries, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1), context = arg(ctx, 2);
    const uint32_t sp = frame.at(0);
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t countWord = sp + 0x50;
    g.st32(countWord, 0);
    jal(rdram, ctx, runtime, 0x24D518u, {stream, countWord, 4});
    if (reg64(ctx, 2) != 4)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t count = g.ld32(countWord);
    g.st32(obj + 0xB4, count);
    jal(rdram, ctx, runtime, 0x24A160u, {4, 0x30190});
    g.st32(obj + 0xB0, result());
    if (count != 0)
    {
        jal(rdram, ctx, runtime, 0x24A378u, {result(), count, 0x30190});
        jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
        jal(rdram, ctx, runtime, 0x3124F4u, {result(), 0, count * 4});
    }
    const uint32_t flags = g.ld32(obj + 8);
    g.st32(obj + 0xB8, 0);
    g.st32(obj + 0xBC, 0);
    g.st32(obj + 8, flags | 1);
    jal(rdram, ctx, runtime, 0x289C98u, {obj});
    const uint32_t readEntry = 0x28BD18u;
    const auto readAll = [&](uint32_t args) {
        jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
        const uint32_t first = result();
        const uint32_t end = first + g.ld32(obj + 0xB4) * 0x110;
        for (uint32_t e = first; e != end; e += 0x110)
            jal(rdram, ctx, runtime, readEntry, {e, obj, args});
    };
    if (context != 0)
    {
        g.st32(sp, stream);
        g.st32(sp + 4, context);
        readAll(sp);
    }
    else
    {
        // the sub-shape table: {array, count} at sp+0x10, handed over as {stream, &table} at sp+0x20
        const uint32_t table = sp + 0x10, args = sp + 0x20, subCount = sp + 0x54, report = sp + 0x30;
        jal(rdram, ctx, runtime, 0x249EF8u, {stream, subCount, 4});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t n = g.ld32(subCount);
        g.st32(table + 4, n);
        if (n == 0)
            g.st32(table, 0);
        else
        {
            jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {n * 4, 0x30190});
            g.st32(table, result());
            if (result() == 0)
            {
                g.st32(report, 0x190);
                jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(subCount) * 4});
                g.st32(report + 4, result());
                jal(rdram, ctx, runtime, 0x24A068u, {report});
                ret(ctx, 0);
                return;
            }
            for (uint32_t i = 0; i < g.ld32(subCount); ++i)
            {
                jal(rdram, ctx, runtime, 0x28C4A8u, {stream});
                const uint32_t sub = result();
                g.st32(g.ld32(table) + i * 4, sub);
                if (sub == 0)
                {
                    ret(ctx, 0);
                    return;
                }
            }
        }
        g.st32(args + 4, table);
        g.st32(args, stream);
        readAll(args);
        if (g.ld32(table + 4) != 0)
        {
            for (uint32_t i = 0; i < g.ld32(table + 4); ++i)
                jal(rdram, ctx, runtime, 0x28D0D0u, {g.ld32(g.ld32(table) + i * 4)});
            jal(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10C), {g.ld32(table)});
        }
    }
    // the {entry, key} index, sorted by key
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB8)});
    const uint32_t pairs = result();
    const uint32_t pairsEnd = pairs + g.ld32(obj + 0xB4) * 8;
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB0)});
    uint32_t entry = result();
    for (uint32_t p = pairs; p != pairsEnd; p += 8, entry += 0x110)
        g.st32(p, entry);
    jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(obj + 0xB8)});
    const uint32_t first = result();
    const uint32_t end = first + g.ld32(obj + 0xB4) * 8;
    if (first != end)
    {
        for (uint32_t p = first; p != end; p += 8)
            g.st32(p + 4, g.ld32(g.ld32(p) + 4));
        const uint32_t last = end - 8, tmp = sp + 0x40;
        for (uint32_t i = first; i < last; i += 8)
            for (uint32_t j = i + 8; j < end; j += 8)
                if (static_cast<int32_t>(g.ld32(j + 4)) < static_cast<int32_t>(g.ld32(i + 4)))
                {
                    g.stu64(tmp, g.ldu64(i));
                    g.stu64(i, g.ldu64(j));
                    g.stu64(j, g.ldu64(tmp));
                }
    }
    g.st32(obj + 8, g.ld32(obj + 8) & ~1u);
    ret(ctx, obj);
}
} // namespace fn_0028af48

// ===== 0x28B648 FindIndexOf (was 0028b648_FindIndexOf.cpp) =====
// 0x28B648 FindIndexOf(array {entries, count}, value, outIndex): 1 and *outIndex (if given) = the first index whose
// entry is value; 0 when there is none.
#include "ps2x_decomp.h"
namespace fn_0028b648 {
PS2X_DECOMP(0x28B648, FindIndexOf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), value = arg(ctx, 1), outIndex = arg(ctx, 2);
    uint32_t count = g.ld32(array + 4u);
    uint32_t index = 0;
    setReg(ctx, 3, 0);
    if (count == 0)
        return ret(ctx, 0);
    uint32_t at = g.ld32(array);
    for (;;)
    {
        setReg(ctx, 7, at);
        if (g.ld32(at) == value)
        {
            if (reg64(ctx, 6) != 0)
                g.st32(outIndex, index);
            return ret(ctx, 1);
        }
        count = g.ld32(array + 4u);
        index++;
        setReg(ctx, 3, index);
        at += 4u;
        setReg(ctx, 7, at);
        if (!(index < count))
            return ret(ctx, 0);
    }
}
} // namespace fn_0028b648

// ===== 0x28B6A0 GetFieldB4_28B6A0 (was 0028b6a0_GetFieldB4_28B6A0.cpp) =====
// 0x28B6A0 GetFieldB4(object): the word at object + 0xB4.
#include "ps2x_decomp.h"
namespace fn_0028b6a0 {
PS2X_DECOMP(0x28B6A0, GetFieldB4_28B6A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0xB4u));
}
} // namespace fn_0028b6a0

// ===== 0x28B6D8 ForEachRecord110 (was 0028b6d8_ForEachRecord110.cpp) =====
// 0x28B6D8 ForEachRecord110(object, callback, data): calls callback(record, object, data) for each of the object's
// records (0x110 bytes each; the array is 0x24A4A8(+0xB0), the count +0xB4); returns the object.
#include "ps2x_decomp.h"
namespace fn_0028b6d8 {
PS2X_DECOMP(0x28B6D8, ForEachRecord110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), callback = arg(ctx, 1), data = arg(ctx, 2);
    const uint32_t first = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u)});
    const uint32_t end = first + g.ld32(object + 0xB4u) * 0x110u;
    for (uint32_t record = first; record != end; record += 0x110u)
        call(rdram, ctx, runtime, callback, {record, object, data});
    return ret(ctx, object);
}
} // namespace fn_0028b6d8

// ===== 0x28B770 DestroyRecordList (was 0028b770_DestroyRecordList.cpp) =====
// 0x28B770 DestroyRecordList(object): the type-1 destroy handler: releases the extra list (+0xB8, 0x24A4C8) when
// there is one, then destroys each record (0x110 bytes; array 0x24A4A8(+0xB0), count +0xB4) with 0x2895E0 for as long
// as everything succeeds, and last releases the record list itself (0x24A4C8(+0xB0)); returns 1 when every step
// succeeded, else 0.
#include "ps2x_decomp.h"
namespace fn_0028b770 {
PS2X_DECOMP(0x28B770, DestroyRecordList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    bool ok = true;
    const uint32_t extra = g.ld32(object + 0xB8u);
    if (extra != 0)
        ok = call(rdram, ctx, runtime, 0x24A4C8u, {extra}) != 0;
    const uint32_t base = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u)});
    const uint32_t end = base + g.ld32(object + 0xB4u) * 0x110u;
    const uint32_t first = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object + 0xB0u), 0x110u});
    for (uint32_t record = first; record != end; record += 0x110u)
        ok = ok && call(rdram, ctx, runtime, 0x2895E0u, {record}) != 0;
    if (!ok)
        return ret(ctx, 0);
    return ret(ctx, call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(object + 0xB0u)}) != 0 ? 1u : 0u);
}
} // namespace fn_0028b770

// ===== 0x28B838 CopyObject110 (was 0028b838_CopyObject110.cpp) =====
// 0x28B838 CopyObject110(dst, src): copies the first 0x110 bytes of src into dst (quad loads / stores), then, for the
// count from 0x28B6A0(src), makes two new arrays in dst (0x24A160: +0xB0 of 0x110-byte entries, +0xB8 of 8-byte ones,
// flags 0x30190), sizes both to the count (0x24A378) and copies src's +0xB8 data into the second (0x1D7F70, count * 8
// bytes); then copies each entry of +0xB0 (0x289298(dst entry, src entry), entries from 0x24A5B8). Returns dst, or 0
// when an entry copy fails. (The count is compared unsigned, as in the game; the game unrolls the loop by four.)
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0028b838 {
PS2X_DECOMP(0x28B838, CopyObject110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFlags = 0x30190u;
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x30, 19}, {0x20, 20}, {0x60, 16}, {0x50, 17},
                                                             {0x40, 18}, {0x10, 21}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x0, 31, false);
        return ret(ctx, value);
    };

    // lq / sq ignore the low four address bits; the last two quads loaded stay in a1 / a2
    uint64_t quad[2] = {}, previous[2] = {};
    for (uint32_t offset = 0; offset < 0x110u; offset += 0x10u)
    {
        std::memcpy(previous, quad, sizeof quad);
        const uint32_t from = (src + offset) & ~0xFu, to = (dst + offset) & ~0xFu;
        quad[0] = g.ld64(from);
        quad[1] = g.ld64(from + 8u);
        g.st64(to, quad[0]);
        g.st64(to + 8u, quad[1]);
    }
    std::memcpy(&ctx->r[5], quad, 16);
    std::memcpy(&ctx->r[6], previous, 16);

    const uint32_t count = call(rdram, ctx, runtime, 0x28B6A0u, {src});
    g.st32(dst + 0xB0u, call(rdram, ctx, runtime, 0x24A160u, {0x110u, kFlags}));
    g.st32(dst + 0xB8u, call(rdram, ctx, runtime, 0x24A160u, {8u, kFlags}));
    if (count == 0)
        return finish(dst);
    call(rdram, ctx, runtime, 0x24A378u, {g.ld32(dst + 0xB0u), count, kFlags});
    const uint32_t pairs = call(rdram, ctx, runtime, 0x24A378u, {g.ld32(dst + 0xB8u), count, kFlags});
    const uint32_t from = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(src + 0xB8u)});
    call(rdram, ctx, runtime, 0x1D7F70u, {pairs, from, count << 3});
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t to = call(rdram, ctx, runtime, 0x24A5B8u, {g.ld32(dst + 0xB0u), i});
        const uint32_t entry = call(rdram, ctx, runtime, 0x24A5B8u, {g.ld32(src + 0xB0u), i});
        if (call(rdram, ctx, runtime, 0x289298u, {to, entry}) == 0)
            return finish(0);
    }
    return finish(dst);
}
} // namespace fn_0028b838

// ===== 0x28BAE0 CountRecordsInState2 (was 0028bae0_CountRecordsInState2.cpp) =====
// 0x28BAE0 CountRecordsInState2(record, unused, count) (reached through a pointer, and its own callback; its funcs2
// entry 0x28BAD8 starts with a dead epilogue): a record whose first word is 1 (0x289410) is a group: its records
// are walked with ForEachRecord110 (0x28B6D8(record, this function, count)); otherwise a record in state 2
// (0x289420) adds one to *count. Returns record.
#include "ps2x_decomp.h"
namespace fn_0028bae0 {
PS2X_DECOMP(0x28BAE0, CountRecordsInState2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t record = arg(ctx, 0), count = arg(ctx, 2);
    const bool group = call(rdram, ctx, runtime, 0x289410u, {record}) != 0;
    setReg(ctx, 5, 0x290000u); // the game's lui of the callback's high half, in the branch's delay slot
    if (group)
    {
        call(rdram, ctx, runtime, 0x28B6D8u, {record, 0x28BAE0u, count});
        return ret(ctx, record);
    }
    if (call(rdram, ctx, runtime, 0x289420u, {record}) != 0)
        g.st32(count, g.ld32(count) + 1u);
    return ret(ctx, record);
}
} // namespace fn_0028bae0

// ===== 0x28BAE0 CountShapeLeaves (was 0028bae0_CountShapeLeaves.cpp) =====
// Placeholder with no code (decomp cleanup thread, 2026-11-19): this address was written twice, by batch 0560 here and
// earlier in 0028bae0_CountRecordsInState2.cpp, which stays. Both registered the same address. The removed copy is in
// decomp/removed/0028bae0_CountShapeLeaves.cpp. The file stays only because BATCHES.txt is append only and a 0560 line names it.
namespace fn_0028bae0 {
} // namespace fn_0028bae0

// ===== 0x28BB50 CollectObjectResources (was 0028bb50_CollectObjectResources.cpp) =====
// 0x28BB50 CollectObjectResources(object, unused, list): list is {array, count}. When 0x289410 says the object holds
// others, runs itself on each of them (0x28B6D8(object, 0x28BB50, list)). Else, when 0x289420 says it has one, its
// resource (+0xB0) is added to the list unless already there (searched over count entries, count taken unsigned);
// an added one gets a reference (0x28D288). Returns the object.
#include "ps2x_decomp.h"
namespace fn_0028bb50 {
PS2X_DECOMP(0x28BB50, CollectObjectResources, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), list = arg(ctx, 2);
    if (call(rdram, ctx, runtime, 0x289410u, {object}) != 0)
    {
        call(rdram, ctx, runtime, 0x28B6D8u, {object, 0x28BB50u, list});
        return ret(ctx, object);
    }
    if (call(rdram, ctx, runtime, 0x289420u, {object}) == 0)
        return ret(ctx, object);
    const uint32_t resource = g.ld32(object + 0xB0u);
    const uint32_t count = g.ld32(list + 4u), array = g.ld32(list);
    if (count != 0)
    {
        uint32_t i = 0;
        do // the game checks the first entry before the count, so a "negative" count still looks at it
            if (g.ld32(array + i * 4u) == resource)
                return ret(ctx, object);
        while (++i < count);
    }
    call(rdram, ctx, runtime, 0x28D288u, {resource});
    const uint32_t n = g.ld32(list + 4u);
    g.st32(g.ld32(list) + n * 4u, resource);
    g.st32(list + 4u, n + 1u);
    return ret(ctx, object);
}
} // namespace fn_0028bb50

// ===== 0x28BCA8 CallWithPair2898F8 (was 0028bca8_CallWithPair2898F8.cpp) =====
// 0x28BCA8 CallWithPair2898F8(a, unused, pair): calls 0x2898F8(a, pair[0], pair[1]) and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0028bca8 {
PS2X_DECOMP(0x28BCA8, CallWithPair2898F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t pair = arg(ctx, 2);
    setReg(ctx, 2, pair);
    setReg(ctx, 6, g.ld32(pair + 4u));
    setReg(ctx, 5, g.ld32(pair));
    call(rdram, ctx, runtime, 0x2898F8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0028bca8

// ===== 0x28BCD0 AddSizeFrom289870 (was 0028bcd0_AddSizeFrom289870.cpp) =====
// 0x28BCD0 AddSizeFrom289870(x, unused, total {sum, item}): total->sum += 0x289870(x, total->item); returns x.
#include "ps2x_decomp.h"
namespace fn_0028bcd0 {
PS2X_DECOMP(0x28BCD0, AddSizeFrom289870, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0), total = arg(ctx, 2);
    setReg(ctx, 5, g.ld32(total + 4u));
    call(rdram, ctx, runtime, 0x289870u);
    const uint32_t sum = g.ld32(total) + reg(ctx, 2);
    g.st32(total, sum);
    setReg(ctx, 3, sum);
    return ret(ctx, x);
}
} // namespace fn_0028bcd0

// ===== 0x28BD18 Check2897A0Then289980 (was 0028bd18_Check2897A0Then289980.cpp) =====
// 0x28BD18 Check2897A0Then289980(x, unused, pair {a, b}): 0 when 0x2897A0(x, a) gives 0; else 0x289980(x, a, b).
#include "ps2x_decomp.h"
namespace fn_0028bd18 {
PS2X_DECOMP(0x28BD18, Check2897A0Then289980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0), pair = arg(ctx, 2);
    setReg(ctx, 5, g.ld32(pair));
    call(rdram, ctx, runtime, 0x2897A0u);
    const bool ok = reg64(ctx, 2) != 0;
    setReg(ctx, 4, x);
    if (!ok)
        return ret(ctx, 0);
    setReg(ctx, 6, g.ld32(pair + 4u));
    setReg(ctx, 5, g.ld32(pair));
    call(rdram, ctx, runtime, 0x289980u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0028bd18

// ===== 0x28BD70 ShapesBuildGeometry (was 0028bd70_ShapesBuildGeometry.cpp) =====
// 0x28BD70 ShapesBuildGeometry(object): builds one geometry (stored at object +8) from the object's shapes (object
// +0: an array {items, count}, 12-byte entries {flags +0, point sets +4, paint +8}).
//   0x25B3B0 is asked for two words (into the frame, not used). A 0x18-byte record per shape comes from
//   RwEngineInstance +0x108 (hint 0x30190): {ring tail +0, triangles +4, vertices +8, indices +0xC, flags +0x10,
//   paint +0x14}. Each of the shape's point sets {points +0, count +4, closed +8, owned +0xC, offset +0x10, next
//   +0x14} becomes a path (0x288A28): an owned set hands its points over (the path's own array goes through
//   0x24A4C8), else it is flattened into the path (0x288120). The path takes the set's offset and joins the
//   record's ring after the tail. A filled shape (flags bit 0) skips open sets (+8 == 0) and counts n vertices and
//   n - 3 triangles (3 indices each); a stroked one 2n vertices and 2n - 2 triangles.
//   Unless the records are missing, the geometry is made (0x256948 with the totals and format 0x6F), each shape
//   with a ring is filled (0x28F428) or stroked (0x28FE18) into it from the ring's first path, its bounding sphere
//   (0x2560E0) copied to morph target 0's +4 and the geometry unlocked (0x256670). Then each ring is broken and
//   freed (0x288A98; paths that took a set's points first forget them) and the records go back (+0x10C).
// Returns the geometry. f0 ends as the last offset copied (or a callee's); a0-a3 are kept as the game leaves them at the calls (fake callees in the kit hash them).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0028bd70 {
PS2X_DECOMP(0x28BD70, ShapesBuildGeometry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xF0); // the game's stack frame: the totals +0 .. +0x10, the counts the builders add to +0x38 / +0x3C
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t object = arg(ctx, 0);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    g.st32(at(0x40), object);
    call(rdram, ctx, runtime, 0x25B3B0u, {at(0x30), at(0x34)});
    const uint32_t count = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(object)});
    g.st32(at(0x44), count);
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object)});
    const uint32_t end = entries + count * 12u;
    g.st32(at(0x48), end);
    setReg(ctx, 6, end);
    const uint32_t records = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {count * 0x18u, 0x30190u});
    g.st32(at(0), records);
    g.st32(at(4), count);
    g.st32(at(0xC), 0);
    g.st32(at(0x10), 0);
    g.st32(at(8), 0);

    // the shapes' rings of paths and their counts
    uint32_t index = 0;
    for (uint32_t entry = entries; entry != end; entry += 12u, ++index)
    {
        const uint32_t record = records + index * 0x18u;
        uint32_t set = g.ld32(entry + 4u);
        g.st32(record + 8u, 0);
        g.st32(record + 4u, 0);
        g.st32(record + 0xCu, 0);
        g.st32(record + 0x14u, g.ld32(entry + 8u));
        const uint32_t flags = g.ld32(entry);
        g.st32(record + 0x10u, flags);
        g.st32(record, 0);
        setReg(ctx, 4, g.ld32(entry));
        const bool fill = (g.ld32(entry) & 1u) != 0;
        for (; set != 0; set = g.ld32(set + 0x14u))
        {
            if (fill && g.ld32(set + 8u) == 0)
                continue;
            const uint32_t path = call(rdram, ctx, runtime, 0x288A28u, {});
            uint32_t n;
            if (g.ld32(set + 0xCu) == 0)
            {
                call(rdram, ctx, runtime, 0x288120u, {path, set});
                n = g.ld32(path + 4u);
                setReg(ctx, 7, n);
                if (n == 0xFFFFFFFFu)
                    n = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(path)});
            }
            else
            {
                call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(path)});
                g.st32(path + 4u, g.ld32(set + 4u));
                g.st32(path, g.ld32(set));
                g.st32(path + 0xCu, 0);
                g.st32(path + 8u, g.ld32(set + 8u));
                n = g.ld32(set + 4u);
                setReg(ctx, 7, n);
                if (n == 0xFFFFFFFFu)
                    n = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(set)});
            }
            const uint32_t vertices = fill ? n : n * 2u, triangles = vertices - (fill ? 3u : 2u);
            const uint32_t indices = triangles * 3u;
            const uint32_t offset = g.ld32(set + 0x10u); // through f0 (lwc1 / swc1), which keeps it
            std::memcpy(&ctx->f[0], &offset, 4);
            g.st32(path + 0x10u, offset);
            const uint32_t newVertices = g.ld32(record + 8u) + vertices;
            const uint32_t newIndices = g.ld32(record + 0xCu) + indices;
            const uint32_t newTriangles = g.ld32(record + 4u) - (fill ? 3u : 2u) + vertices;
            const uint32_t tail = g.ld32(record);
            g.st32(record + 8u, newVertices);
            g.st32(record + 4u, newTriangles);
            g.st32(record + 0xCu, newIndices);
            if (tail == 0)
                g.st32(path + 0x14u, path);
            else
            {
                g.st32(path + 0x14u, g.ld32(tail + 0x14u));
                g.st32(g.ld32(record) + 0x14u, path);
            }
            g.st32(record, path);
            setReg(ctx, 4, indices);
            setReg(ctx, 5, newVertices);
            setReg(ctx, 6, fill ? record : newIndices);
            setReg(ctx, 7, vertices);
        }
        // the totals
        const uint32_t vertices = g.ld32(at(0xC)) + g.ld32(record + 8u);
        g.st32(at(0xC), vertices);
        const uint32_t triangles = g.ld32(at(8)) + g.ld32(record + 4u);
        g.st32(at(8), triangles);
        const uint32_t indices = g.ld32(at(0x10)) + g.ld32(record + 0xCu);
        g.st32(at(0x10), indices);
        setReg(ctx, 4, triangles);
        setReg(ctx, 5, indices);
        setReg(ctx, 6, record);
    }

    // the geometry
    uint32_t geometry = 0;
    if (g.ld32(at(0)) != 0)
    {
        geometry = call(rdram, ctx, runtime, 0x256948u, {g.ld32(at(0xC)), g.ld32(at(8)), 0x6Fu});
        g.st32(at(0x38), 0);
        g.st32(at(0x3C), 0);
        const uint32_t shapes = g.ld32(at(0x44));
        for (uint32_t i = 0; i < shapes; ++i)
        {
            const uint32_t record = records + i * 0x18u;
            const uint32_t tail = g.ld32(record);
            if (tail != 0)
            {
                const uint32_t builder = (g.ld32(record + 0x10u) & 1u) ? 0x28F428u : 0x28FE18u;
                call(rdram, ctx, runtime, builder,
                     {g.ld32(tail + 0x14u), g.ld32(record + 0x14u), geometry, at(0x38), at(0x3C)});
            }
            // the game's loop is unrolled by four: the last of the first count % 4 shapes leaves a2 = the count
            if (i + 1u == (shapes & 3u))
                setReg(ctx, 6, shapes);
        }
        if (geometry != 0)
        {
            const uint32_t morphTarget = g.ld32(geometry + 0x5Cu);
            call(rdram, ctx, runtime, 0x2560E0u, {morphTarget, at(0x20)});
            const uint64_t low = g.ld64(at(0x20)), high = g.ld64(at(0x28));
            setReg64(ctx, 5, low);
            setReg64(ctx, 6, high);
            for (uint32_t i = 0; i < 8u; ++i)
                g.st8(morphTarget + 4u + i, static_cast<uint8_t>(low >> (8u * i)));
            for (uint32_t i = 0; i < 8u; ++i)
                g.st8(morphTarget + 0xCu + i, static_cast<uint8_t>(high >> (8u * i)));
            call(rdram, ctx, runtime, 0x256670u, {geometry});
        }
        else
            setReg(ctx, 5, at(0x20));
    }

    // break and free the rings, then the records
    if (g.ld32(at(0)) != 0)
    {
        for (uint32_t i = 0; i < g.ld32(at(4)); ++i)
        {
            const uint32_t record = records + i * 0x18u;
            const uint32_t head = g.ld32(g.ld32(record) + 0x14u);
            uint32_t path = head;
            do
            {
                if (g.ld32(path + 0xCu) == 0)
                    g.st32(path, 0);
                path = g.ld32(path + 0x14u);
            } while (path != g.ld32(g.ld32(record) + 0x14u));
            g.st32(g.ld32(record) + 0x14u, 0);
            call(rdram, ctx, runtime, 0x288A98u, {path});
        }
        setReg(ctx, 5, 0x730000u);
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {g.ld32(at(0))});
    }
    g.st32(g.ld32(at(0x40)) + 8u, geometry);
    return ret(ctx, geometry);
}
} // namespace fn_0028bd70

// ===== 0x28C4A8 StreamReadRecordList (was 0028c4a8_StreamReadRecordList.cpp) =====
// 0x28C4A8 StreamReadRecordList(stream): reads an 8-byte header (0x24D518; anything short gives 0) whose second
// word is the count, makes a 0xC-byte list {array, 1, 0} (RwEngineInstance malloc, hint 0x30190; not checked) with
// an array of 0xC-byte records (0x24A160(0xC, 0x301A4), grown to count by 0x24A378 when count is set; data from
// 0x24A4A8). Each record gets a 4-byte flags word (a short read gives 0); with flag 4 its +0 is read (0x249EF8, 4
// bytes), then chunk 0x1A1 (0x249C28; missing gives 0) holds an object made by 0x288A28 / 0x288C40 and read by
// 0x289130 (+4), and chunk 0x1A2 one made by 0x28EF68 and read by 0x28F370 (+8); without it +4 and +8 are cleared.
// Last the list's +8 is set from 0x28BD70(list). Returns the list.
#include "ps2x_decomp.h"
namespace fn_0028c4a8 {
PS2X_DECOMP(0x28C4A8, StreamReadRecordList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: header at +0, flags at +0x10, chunk info at +0x14 / +0x18
    constexpr uint32_t kMalloc = 0x7310D0u; // RwEngineInstance +0x108
    const uint32_t stream = arg(ctx, 0);
    const uint32_t header = stackFrame.at(0), flagsAt = stackFrame.at(0x10);
    const uint32_t chunkLength = stackFrame.at(0x14), chunkVersion = stackFrame.at(0x18);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 8}) != 8)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(header + 4u);
    setReg(ctx, 3, 0x730000u);
    const uint32_t list = call(rdram, ctx, runtime, g.ld32(kMalloc), {0xCu, 0x30190u});
    g.st32(list + 4u, 1);
    const uint32_t array = call(rdram, ctx, runtime, 0x24A160u, {0xCu, 0x301A4u});
    g.st32(list + 8u, 0);
    g.st32(list, array);
    if (count != 0)
        call(rdram, ctx, runtime, 0x24A378u, {array, count, 0x301A4u});
    uint32_t record = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(list)});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(header + 4u)); ++i, record += 0xCu)
    {
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, flagsAt, 4}) != 4)
            return ret(ctx, 0);
        if ((g.ld32(flagsAt) & 4u) == 0)
        {
            g.st32(record + 4u, 0);
            g.st32(record + 8u, 0);
            continue;
        }
        call(rdram, ctx, runtime, 0x249EF8u, {stream, record, 4});
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x1A1u, chunkLength, chunkVersion}) == 0)
            return ret(ctx, 0);
        const uint32_t first = call(rdram, ctx, runtime, 0x288A28u);
        g.st32(record + 4u, first);
        call(rdram, ctx, runtime, 0x288C40u, {first});
        call(rdram, ctx, runtime, 0x289130u, {g.ld32(record + 4u), stream});
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x1A2u, chunkLength, chunkVersion}) == 0)
            return ret(ctx, 0);
        const uint32_t second = call(rdram, ctx, runtime, 0x28EF68u);
        g.st32(record + 8u, second);
        call(rdram, ctx, runtime, 0x28F370u, {second, stream});
    }
    g.st32(list + 8u, call(rdram, ctx, runtime, 0x28BD70u, {list}));
    return ret(ctx, list);
}
} // namespace fn_0028c4a8

// ===== 0x28C678 ColorNodeLeafUpdate (was 0028c678_ColorNodeLeafUpdate.cpp) =====
// 0x28C678 ColorNodeLeafUpdate(node, scale, offset) (type 2 of DispatchByType289A20): when the node is active
// (flag 4 of +8) the colour transform is combined with the caller's: scale' = +0x90 * scale, offset' = +0xA0 *
// scale + offset * 255 (four floats each, on the stack at +0 / +0x10). Then either
// - a node with a target (+0xB8): every colour of its source (+0xB0, its +8: count +0x24, destinations +0x20) is
//   the byte colour at +0xB4 (RGBA) * scale' + offset', converted (cvt.w.s) and clamped to 0..255, stored at the
//   destination's +4; flag 8 is cleared, the level matrix updated (as below), the target's frame (+4) transformed
//   by the view matrix (0x2267A0(frame, 0x287680(), 0)) and the target's callback (+0x48) called with it; or
// - else the level matrix is updated (flag 2: push +0x10 with 0x287570, copy the current level entry (0x287920) to
//   +0x50, clear flag 2; else push +0x50 with 0x287850), and each entry of the list at +0xB0 (12 bytes: flags,
//   data, material; 0x24A4A8 / 0x24A530 of its +0) has its material's four colours (+0x30, +0x48, +0x18, +0x00;
//   16 bytes each) copied to the stack, scaled and biased there (0x28E9A8), handed with the data to 0x28FBD8 (flag
//   1) or 0x2906A8, and copied back.
// Last 0x287818. Returns the node.
// PS2RECOMP-QUIRK: mul.s / add.s / cvt.s.w / cvt.w.s as in the game (f0 as the game leaves it).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0028c678 {
PS2X_DECOMP(0x28C678, ColorNodeLeafUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xD0); // the game's stack frame: scale' +0, offset' +0x10, colours +0x20..+0x5F, bytes +0x60
    const uint32_t node = arg(ctx, 0), scale = arg(ctx, 1), offset = arg(ctx, 2);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    if ((g.ld32(node + 8u) & 4u) == 0)
        return ret(ctx, node);

    // the combined colour transform
    const uint32_t scaleOut = stackFrame.at(0), offsetOut = stackFrame.at(0x10);
    for (uint32_t i = 0; i < 4; ++i)
        stf(scaleOut + 4u * i, mul_s(ldf(node + 0x90u + 4u * i), ldf(scale + 4u * i)));
    float last = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        last = add_s(mul_s(ldf(node + 0xA0u + 4u * i), ldf(scale + 4u * i)), mul_s(ldf(offset + 4u * i), 255.0f));
        stf(offsetOut + 4u * i, last);
    }
    ctx->f[0] = last;

    auto updateLevelMatrix = [&]() {
        if ((g.ld32(node + 8u) & 2u) == 0)
        {
            call(rdram, ctx, runtime, 0x287850u, {node + 0x50u});
            return;
        }
        call(rdram, ctx, runtime, 0x287570u, {node + 0x10u});
        const uint32_t level = call(rdram, ctx, runtime, 0x287920u);
        auto load16 = [&](uint32_t at, uint64_t &lo, uint64_t &hi) { // lq / sq ignore the low 4 address bits
            lo = g.ld64(at & ~15u);
            hi = g.ld64((at & ~15u) + 8u);
        };
        auto store16 = [&](uint32_t at, uint64_t lo, uint64_t hi) {
            g.st64(at & ~15u, lo);
            g.st64((at & ~15u) + 8u, hi);
        };
        uint64_t lo, hi;
        load16(level, lo, hi);
        const uint32_t cleared = g.ld32(node + 8u) & ~2u;
        store16(node + 0x50u, lo, hi);
        load16(level + 0x10u, lo, hi);
        store16(node + 0x60u, lo, hi);
        load16(level + 0x20u, lo, hi);
        store16(node + 0x70u, lo, hi);
        const uint64_t quad[2] = {lo, hi}; // left in a0 (and the flags in a1) for the callees after this
        load16(level + 0x30u, lo, hi);
        g.st32(node + 8u, cleared);
        store16(node + 0x80u, lo, hi);
        std::memcpy(&ctx->r[4], quad, 16);
        setReg(ctx, 5, cleared);
    };

    if (g.ld32(node + 0xB8u) != 0)
    {
        // per-vertex colours for the target
        const uint32_t source = g.ld32(g.ld32(node + 0xB0u) + 8u);
        const uint32_t count = g.ld32(source + 0x24u);
        const uint32_t bytesAt = stackFrame.at(0x60);
        for (uint32_t k = 0; k < count; ++k)
        {
            const uint32_t colour = g.ld32(node + 0xB4u) + 4u * k;
            uint8_t out[4];
            int32_t whole4[4];
            for (uint32_t i = 0; i < 4; ++i)
            {
                const float value = add_s(mul_s(cvtsw(g.ld8(colour + i)), ldf(scaleOut + 4u * i)),
                                          ldf(offsetOut + 4u * i));
                const int32_t whole = cvtws(value);
                whole4[i] = whole;
                int32_t clamped = whole < 0x100 ? whole : 0xFF;
                if (!(-1 < clamped))
                    clamped = 0;
                out[i] = static_cast<uint8_t>(clamped);
                if (i == 3)
                    ctx->f[0] = std::bit_cast<float>(whole); // the game's last cvt.w.s lands in f0
            }
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(bytesAt + i, out[i]);
            const uint32_t to = g.ld32(g.ld32(source + 0x20u) + 4u * k);
            for (uint32_t i = 0; i < 4; ++i) // lwl / lwr, swl / swr: 4 bytes at any alignment
                g.st8(to + 4u + i, g.ld8(bytesAt + i));
            // what the game's loop leaves in a0-a3 (the callees below pass them on to fake ones)
            const int32_t alpha = whole4[3] < 0x100 ? whole4[3] : 0xFF;
            setReg(ctx, 4, g.ld32(bytesAt));
            setReg(ctx, 5, -1 < alpha ? 1u : 0u);
            setReg(ctx, 6, static_cast<uint32_t>(whole4[1]));
            setReg(ctx, 7, static_cast<uint32_t>(whole4[2]));
        }
        g.st32(node + 8u, g.ld32(node + 8u) & ~8u);
        updateLevelMatrix();
        const uint32_t target = g.ld32(node + 0xB8u);
        const uint32_t view = call(rdram, ctx, runtime, 0x287680u);
        call(rdram, ctx, runtime, 0x2267A0u, {g.ld32(target + 4u), view, 0});
        const uint32_t again = g.ld32(node + 0xB8u);
        call(rdram, ctx, runtime, g.ld32(again + 0x48u), {again});
        call(rdram, ctx, runtime, 0x287818u);
        return ret(ctx, node);
    }

    // each material of the list, through the stack
    updateLevelMatrix();
    const uint32_t list = g.ld32(g.ld32(node + 0xB0u));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {list});
    const uint32_t count = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(g.ld32(node + 0xB0u))});
    const uint32_t end = entries + count * 12u;
    constexpr uint32_t kParts[4][2] = {{0x30u, 0x20u}, {0x48u, 0x30u}, {0x18u, 0x40u}, {0x00u, 0x50u}};
    auto move16 = [&](uint32_t to, uint32_t from) { // two ldl / ldr and sdl / sdr pairs
        uint32_t w[4];
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ld32(from + 4u * i);
        for (uint32_t i = 0; i < 4; ++i)
            g.st32(to + 4u * i, w[i]);
    };
    for (uint32_t e = entries; e != end; e += 12u)
    {
        const uint32_t material = g.ld32(e + 8u);
        for (const auto &p : kParts)
            move16(stackFrame.at(p[1]), material + p[0]);
        call(rdram, ctx, runtime, 0x28E9A8u,
             {material, stackFrame.at(0x20), stackFrame.at(0x30), stackFrame.at(0x40), stackFrame.at(0x50), scaleOut,
              offsetOut});
        const uint32_t data = g.ld32(e + 4u);
        call(rdram, ctx, runtime, (g.ld32(e) & 1u) != 0 ? 0x28FBD8u : 0x2906A8u, {data, material});
        for (const auto &p : kParts)
            move16(material + p[0], stackFrame.at(p[1]));
    }
    call(rdram, ctx, runtime, 0x287818u);
    return ret(ctx, node);
}
} // namespace fn_0028c678

// ===== 0x28CB50 ObjectStreamWrite (was 0028cb50_ObjectStreamWrite.cpp) =====
// 0x28CB50 ObjectStreamWrite(object, stream, dictionary): writes the object's base part (0x2896E8(object, stream,
// dictionary)), then either, with a dictionary, the index of its shared data in it (0x28B648(dictionary, shared,
// &index), 4 bytes with 0x249E08), or the shared data's array in full (+0xB0; as 0x28D930: the header {1, count},
// then per 12-byte entry a flag word and, when it has a first part, its +0, the first part (0x2883E8) and the
// second (0x28EBF0)). Returns the object, or 0 when anything fails.
// (The game unrolls the loop by two and reads the entry's +4 again after each call; so does this.)
#include "ps2x_decomp.h"
namespace fn_0028cb50 {
PS2X_DECOMP(0x28CB50, ObjectStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the header at +0, the index at +0x10, the flag at +0x14, the object kept at +0x18
    const uint32_t stream = arg(ctx, 1), dictionary = arg(ctx, 2);
    const uint32_t header = stackFrame.at(0), indexAt = stackFrame.at(0x10), flag = stackFrame.at(0x14);
    const uint32_t objectAt = stackFrame.at(0x18);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xB0, 16}, {0x90, 18}, {0xA0, 17}, {0x80, 19}, {0x70, 20},
                                                             {0x60, 21}, {0x50, 22}, {0x40, 23}, {0x30, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x20, 31, false);
    g.st32(objectAt, arg(ctx, 0));
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x20, 31, false);
        return ret(ctx, value);
    };

    if (call(rdram, ctx, runtime, 0x2896E8u) == 0) // a0-a2 are still object, stream, dictionary
        return finish(0);
    if (dictionary != 0)
    {
        if (call(rdram, ctx, runtime, 0x28B648u, {dictionary, g.ld32(g.ld32(objectAt) + 0xB0u), indexAt}) == 0)
            return finish(0);
        if (call(rdram, ctx, runtime, 0x249E08u, {stream, indexAt, 4}) == 0)
            return finish(0);
        const uint32_t object = g.ld32(objectAt);
        return finish(object);
    }

    const uint32_t shared = g.ld32(g.ld32(objectAt) + 0xB0u);
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(shared)}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(shared)});
    g.st32(header, 1);
    g.st32(header + 4u, static_cast<uint32_t>(count));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 8}) == 0)
        return finish(0);
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = entries + static_cast<uint32_t>(i) * 12u;
        g.st32(flag, 0);
        if (g.ld32(entry + 4u) != 0)
            g.st32(flag, 4);
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, flag, 4}) == 0)
            return finish(0);
        if (g.ld32(entry + 4u) == 0)
            continue;
        call(rdram, ctx, runtime, 0x249E08u, {stream, entry, 4});
        setReg(ctx, 4, g.ld32(entry + 4u));
        setReg(ctx, 5, stream);
        if (call(rdram, ctx, runtime, 0x2883E8u) == 0)
            return finish(0);
        if (const uint32_t second = g.ld32(entry + 8u); second != 0)
        {
            setReg(ctx, 4, second);
            setReg(ctx, 5, stream);
            if (call(rdram, ctx, runtime, 0x28EBF0u) == 0)
                return finish(0);
        }
    }
    const uint32_t object = shared != 0 ? g.ld32(objectAt) : 0u;
    return finish(object);
}
} // namespace fn_0028cb50

// ===== 0x28CE18 ObjectStreamRead (was 0028ce18_ObjectStreamRead.cpp) =====
// 0x28CE18 ObjectStreamRead(object, stream, dictionary): reads the object's shared data: with a dictionary its index
// (0x24D518, 4 bytes; any other result returns 0) picks it from the dictionary's table, without one 0x28C4A8(stream)
// reads it. Clears bit 0 of +8, then copies the word at +4 of each of the shared part's entries (part = shared[8],
// count +0x24, pointers +0x20) into a new count * 4 list (*(0x7310D0), flags 0x30190; +0xB4, 0 without entries).
// The shared data goes to +0xB0 with its reference count (+4) raised; when there is none a new one is made
// {array 0x24A160(0xC, 0x301A4), 1, 0} (+0xB4 = 0). Then bit 0 of +8 is set and +0xB8 gets a new object (0x2552E0)
// with a fresh frame (0x226248, 0x287680, 0x2267A0(frame, that, 0), 0x255FC0) and the shared part (0x255408(object,
// part, 0)). Returns the object.
#include "ps2x_decomp.h"
namespace fn_0028ce18 {
PS2X_DECOMP(0x28CE18, ObjectStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the index at +0
    constexpr uint32_t kAlloc = 0x7310D0u, kFlags = 0x30190u;
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1), dictionary = arg(ctx, 2);
    const uint32_t indexAt = stackFrame.at(0);

    uint32_t shared;
    if (dictionary != 0)
    {
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, indexAt, 4}) != 4)
            return ret(ctx, 0);
        shared = g.ld32(g.ld32(dictionary) + (g.ld32(indexAt) << 2));
    }
    else
        shared = call(rdram, ctx, runtime, 0x28C4A8u, {stream});

    g.st32(object + 8u, g.ld32(object + 8u) & ~1u);
    const uint32_t part = g.ld32(shared + 8u);
    const uint32_t count = g.ld32(part + 0x24u);
    uint32_t list = 0;
    if (count != 0)
    {
        list = call(rdram, ctx, runtime, g.ld32(kAlloc), {count << 2, kFlags});
        for (uint32_t i = 0; i < count; ++i)
        {
            // an unaligned word copy (lwl / lwr, swl / swr)
            const uint32_t from = g.ld32(g.ld32(part + 0x20u) + i * 4u) + 4u;
            for (uint32_t b = 0; b < 4; ++b)
                g.st8(list + i * 4u + b, g.ld8(from + b));
        }
        // the copy loop's counters are left in a0-a3
        setReg(ctx, 4, list + (count << 2));
        setReg(ctx, 5, count << 2);
        setReg(ctx, 6, count);
        setReg(ctx, 7, 0);
    }
    g.st32(object + 0xB4u, list);
    if (shared != 0)
    {
        g.st32(object + 0xB0u, shared);
        g.st32(shared + 4u, g.ld32(shared + 4u) + 1u);
    }
    else
    {
        const uint32_t made = call(rdram, ctx, runtime, g.ld32(kAlloc), {0xC, kFlags});
        g.st32(made + 4u, 1);
        g.st32(made, call(rdram, ctx, runtime, 0x24A160u, {0xC, 0x301A4u}));
        g.st32(made + 8u, 0);
        g.st32(object + 0xB0u, made);
        g.st32(object + 0xB4u, 0);
    }
    g.st32(object + 8u, g.ld32(object + 8u) | 1u);
    const uint32_t frame = call(rdram, ctx, runtime, 0x226248u);
    const uint32_t root = call(rdram, ctx, runtime, 0x287680u);
    call(rdram, ctx, runtime, 0x2267A0u, {frame, root, 0});
    const uint32_t made = call(rdram, ctx, runtime, 0x2552E0u);
    call(rdram, ctx, runtime, 0x255FC0u, {made, frame});
    call(rdram, ctx, runtime, 0x255408u, {made, g.ld32(shared + 8u), 0});
    g.st32(object + 0xB8u, made);
    return ret(ctx, object);
}
} // namespace fn_0028ce18

// ===== 0x28D0D0 ReleaseSoundBank28D0D0 (was 0028d0d0_ReleaseSoundBank28D0D0.cpp) =====
// 0x28D0D0 ReleaseSoundBank28D0D0(bank): drops one reference (+4). At zero it walks the 12-byte entries of the
// bank's list (+0; 0x24A530 count, 0x24A4A8 the array): each entry with a +4 object gets 0x288A98(object) and
// 0x28F030(+8); then 0x24A4C8(list), 0x256C20(+8) when set (and +8 cleared) and RwFree(bank). Returns 1 when the
// bank went, 0 while references remain. (The game unrolls the entry walk four times; it is one loop here.)
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0028d0d0 {
PS2X_DECOMP(0x28D0D0, ReleaseSoundBank28D0D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0);
    Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t refs = g.ld32(bank + 4u) - 1u;
    g.st32(bank + 4u, refs);
    if (refs != 0)
        return ret(ctx, 0);
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(bank)}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(bank)});
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = entries + 12u * static_cast<uint32_t>(i);
        const uint32_t object = g.ld32(entry + 4u);
        if (object == 0)
            continue;
        call(rdram, ctx, runtime, 0x288A98u, {object});
        call(rdram, ctx, runtime, 0x28F030u, {g.ld32(entry + 8u)});
    }
    call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(bank)});
    if (g.ld32(bank + 8u) != 0)
    {
        call(rdram, ctx, runtime, 0x256C20u, {g.ld32(bank + 8u)});
        g.st32(bank + 8u, 0);
    }
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {bank});
    return ret(ctx, 1);
}
} // namespace fn_0028d0d0

// ===== 0x28D288 IncrementField04 (was 0028d288_IncrementField04.cpp) =====
// 0x28D288 IncrementField04(object): ++object->+0x04; returns the new count.
#include "ps2x_decomp.h"
namespace fn_0028d288 {
PS2X_DECOMP(0x28D288, IncrementField04, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(arg(ctx, 0) + 4u) + 1u;
    g.st32(arg(ctx, 0) + 4u, count);
    return ret(ctx, count);
}
} // namespace fn_0028d288

// ===== 0x28D2B0 DestroyObject28D2B0 (was 0028d2b0_DestroyObject28D2B0.cpp) =====
// 0x28D2B0 DestroyObject28D2B0(object): drops a reference to the object's shared data (+0xB0: {array holder, count
// +4, extra +8}). The last one destroys each 12-byte entry of the array that has a first part (0x288A98(entry[+4]),
// then 0x28F030(entry[+8])), the array (0x24A4C8), the extra (0x256C20, then cleared) and the shared data itself
// (*0x7310D4 via 0x730FC8 + 0x10C). Then the object's +0xB8 (its +4 detached with 0x255FC0(x, 0) and destroyed with
// 0x226348 first, then 0x2554D0) and +0xB4 (*0x7310D4, then cleared) go. Returns 1.
// (The game unrolls the entry loop by four; the calls come in the same order.)
#include "ps2x_decomp.h"
namespace fn_0028d2b0 {
PS2X_DECOMP(0x28D2B0, DestroyObject28D2B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint32_t shared = g.ld32(object + 0xB0u);
    const uint32_t references = g.ld32(shared + 4u) - 1u;
    g.st32(shared + 4u, references);
    if (references == 0)
    {
        const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(shared)}));
        const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(shared)});
        for (int32_t i = 0; i < count; ++i)
        {
            const uint32_t entry = entries + static_cast<uint32_t>(i) * 12u;
            if (const uint32_t first = g.ld32(entry + 4u); first != 0)
            {
                call(rdram, ctx, runtime, 0x288A98u, {first});
                call(rdram, ctx, runtime, 0x28F030u, {g.ld32(entry + 8u)});
            }
        }
        call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(shared)});
        if (const uint32_t extra = g.ld32(shared + 8u); extra != 0)
        {
            call(rdram, ctx, runtime, 0x256C20u, {extra});
            g.st32(shared + 8u, 0);
        }
        call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu), {shared});
    }
    if (const uint32_t attached = g.ld32(object + 0xB8u); attached != 0)
    {
        if (const uint32_t inner = g.ld32(attached + 4u); inner != 0)
        {
            call(rdram, ctx, runtime, 0x255FC0u, {attached, 0});
            call(rdram, ctx, runtime, 0x226348u, {inner});
        }
        call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(object + 0xB8u)});
    }
    if (const uint32_t data = g.ld32(object + 0xB4u); data != 0)
    {
        call(rdram, ctx, runtime, g.ld32(0x7310D4u), {data});
        g.st32(object + 0xB4u, 0);
    }
    return ret(ctx, 1);
}
} // namespace fn_0028d2b0

// ===== 0x28D4B8 ObjectStreamSize (was 0028d4b8_ObjectStreamSize.cpp) =====
// 0x28D4B8 ObjectStreamSize(object, short): the stream size of an object: 0x2896C8(object) plus 0x10 for the short
// form; else plus 0xC and, for each 12-byte entry of the array at *object[+0xB0] ({data, count}, 0x24A530 / 0x24A4A8),
// 8 bytes plus 0x288CA8(entry[+4]) and 0x28F338(entry[+8]) for the parts it has (as 0x28D708).
// (The game unrolls the loop by four; the calls come in the same order.)
#include "ps2x_decomp.h"
namespace fn_0028d4b8 {
PS2X_DECOMP(0x28D4B8, ObjectStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), shortForm = arg(ctx, 1);
    const uint32_t base = call(rdram, ctx, runtime, 0x2896C8u, {object});
    if (shortForm != 0)
        return ret(ctx, base + 0x10u);
    const uint32_t holder = g.ld32(object + 0xB0u);
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(holder)}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(holder)});
    uint32_t total = 0;
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = entries + static_cast<uint32_t>(i) * 12u;
        uint32_t size = 8;
        if (const uint32_t first = g.ld32(entry + 4u); first != 0)
            size = call(rdram, ctx, runtime, 0x288CA8u, {first}) + 8u;
        if (const uint32_t second = g.ld32(entry + 8u); second != 0)
            size += call(rdram, ctx, runtime, 0x28F338u, {second});
        total += size;
    }
    return ret(ctx, base + total + 0xCu);
}
} // namespace fn_0028d4b8

// ===== 0x28D708 ArrayStreamSize (was 0028d708_ArrayStreamSize.cpp) =====
// 0x28D708 ArrayStreamSize(holder): the stream size of the array at *holder ({data, count}, 0x24A530 / 0x24A4A8) of
// 12-byte entries: each takes 8 bytes plus 0x288CA8(entry[+4]) and 0x28F338(entry[+8]) for the parts it has.
// (The game unrolls the loop by four; the calls come in the same order.)
#include "ps2x_decomp.h"
namespace fn_0028d708 {
PS2X_DECOMP(0x28D708, ArrayStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t holder = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(holder)}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(holder)});
    uint32_t total = 0;
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = entries + static_cast<uint32_t>(i) * 12u;
        uint32_t size = 8;
        if (const uint32_t first = g.ld32(entry + 4u); first != 0)
            size = call(rdram, ctx, runtime, 0x288CA8u, {first}) + 8u;
        if (const uint32_t second = g.ld32(entry + 8u); second != 0)
            size += call(rdram, ctx, runtime, 0x28F338u, {second});
        total += size;
    }
    return ret(ctx, total);
}
} // namespace fn_0028d708

// ===== 0x28D930 ArrayStreamWrite (was 0028d930_ArrayStreamWrite.cpp) =====
// 0x28D930 ArrayStreamWrite(holder, stream): writes the array at *holder ({data, count}, 0x24A530 / 0x24A4A8) of
// 12-byte entries (see 0x28D708): the header {1, count} (8 bytes, 0x24D6A8), then per entry a flag word (4 when it
// has a first part, else 0) and, when it has one, its +0 (0x249E08, 4 bytes), the first part (0x2883E8(part,
// stream)) and the second part if any (0x28EBF0(part, stream)). Returns the holder, or 0 when a write fails.
// (The game unrolls the loop by two and reads the entry's +4 again after each call; so does this.)
#include "ps2x_decomp.h"
namespace fn_0028d930 {
PS2X_DECOMP(0x28D930, ArrayStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the header at +0, the flag at +0x10, the holder kept at +0x14
    const uint32_t stream = arg(ctx, 1);
    const uint32_t holderAt = stackFrame.at(0x14), header = stackFrame.at(0), flag = stackFrame.at(0x10);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xB0, 16}, {0x80, 19}, {0x30, 30}, {0xA0, 17}, {0x90, 18},
                                                             {0x70, 20}, {0x60, 21}, {0x50, 22}, {0x40, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    g.st32(holderAt, arg(ctx, 0));
    saveRegister(0x20, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x20, 31, false);
        return ret(ctx, value);
    };
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(arg(ctx, 0))}));
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(g.ld32(holderAt))});
    g.st32(header, 1);
    g.st32(header + 4u, static_cast<uint32_t>(count));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 8}) == 0)
        return finish(0);
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t entry = entries + static_cast<uint32_t>(i) * 12u;
        g.st32(flag, 0);
        if (g.ld32(entry + 4u) != 0)
            g.st32(flag, 4);
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, flag, 4}) == 0)
            return finish(0);
        if (g.ld32(entry + 4u) == 0)
            continue;
        call(rdram, ctx, runtime, 0x249E08u, {stream, entry, 4});
        setReg(ctx, 4, g.ld32(entry + 4u));
        setReg(ctx, 5, stream);
        if (call(rdram, ctx, runtime, 0x2883E8u) == 0)
            return finish(0);
        if (const uint32_t second = g.ld32(entry + 8u); second != 0)
        {
            setReg(ctx, 4, second);
            setReg(ctx, 5, stream);
            if (call(rdram, ctx, runtime, 0x28EBF0u) == 0)
                return finish(0);
        }
    }
    const uint32_t holder = g.ld32(holderAt);
    return finish(holder);
}
} // namespace fn_0028d930

// ===== 0x28DBA0 CloneRecord28DBA0 (was 0028dba0_CloneRecord28DBA0.cpp) =====
// 0x28DBA0 CloneRecord28DBA0(dst, src): copies the 0x110-byte record (17 quadwords; lq / sq use the 16-byte aligned
// addresses), counts one more user of the shared data at src +0xB0 (its +4), clones the object at +0xB8 with 0x255558
// when there is one, and clears +0xB4; returns dst.
#include "ps2x_decomp.h"
namespace fn_0028dba0 {
PS2X_DECOMP(0x28DBA0, CloneRecord28DBA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    // the game's loop: two quadwords read, then both written, 0x20 bytes a turn; then one last quadword
    auto copyQuads = [&](uint32_t offset, uint32_t count)
    {
        uint64_t q[4];
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t from = (src + offset + i * 16u) & ~15u;
            q[i * 2] = g.ld64(from);
            q[i * 2 + 1] = g.ld64(from + 8u);
        }
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t to = (dst + offset + i * 16u) & ~15u;
            g.st64(to, q[i * 2]);
            g.st64(to + 8u, q[i * 2 + 1]);
        }
    };
    for (uint32_t offset = 0; offset < 0x100u; offset += 0x20u)
        copyQuads(offset, 2);
    copyQuads(0x100u, 1);
    const uint32_t shared = g.ld32(src + 0xB0u);
    g.st32(shared + 4u, g.ld32(shared + 4u) + 1u);
    const uint32_t object = g.ld32(src + 0xB8u);
    if (object != 0)
        g.st32(dst + 0xB8u, call(rdram, ctx, runtime, 0x255558u, {object}));
    g.st32(dst + 0xB4u, 0);
    return ret(ctx, dst);
}
} // namespace fn_0028dba0

// ===== 0x28DC20 ClassifyPointInTriangle (was 0028dc20_ClassifyPointInTriangle.cpp) =====
// 0x28DC20 ClassifyPointInTriangle(polygon, point, a, b, c): the nodes are ring nodes {next, vertex index} into the
// polygon's 2D points (+0x10). For each edge a -> b, b -> c, c -> a the side of the point is found with the edge's
// normalised normal (to.y - from.y, from.x - to.x) (0x24EAF0): 1 = in front (> 0), 2 = behind (< 0), 4 = on it.
// Returns 8 when the point is in front of all three edges, else 4 when it is on any edge, else 0x10.
// PS2RECOMP-QUIRK: float results round to the nearest float here, and c.lt.s follows IEEE rules (upper_fpu.h); the
// EE FPU chops (rounds toward zero) and has no NaN / Inf / denormals.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0028dc20 {
PS2X_DECOMP(0x28DC20, ClassifyPointInTriangle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xD0); // the game's stack frame: each edge's offset and normal at +0x00 / +0x10, +0x20 / ...
    const uint32_t polygon = arg(ctx, 0), point = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3), c = arg(ctx, 4);
    auto position = [&](uint32_t node) { return g.ld32(polygon + 0x10u) + g.ld32(node + 4u) * 8u; };

    // the side of `point` for the edge from -> to; the first edge leaves f0 / f1 the other way round (as the game)
    auto side = [&](uint32_t from, uint32_t to, uint32_t at, bool firstEdge) {
        const uint32_t normal = stackFrame.at(at + 0x10u), offset = stackFrame.at(at);
        const uint32_t pf = position(from), pt = position(to);
        const float nx = sub_s(g.ldf(pt + 4u), g.ldf(pf + 4u));
        g.stf(normal, nx);
        const float ny = sub_s(g.ldf(pf), g.ldf(pt));
        g.stf(normal + 4u, ny);
        ctx->f[0] = firstEdge ? ny : g.ldf(pt);
        ctx->f[1] = firstEdge ? g.ldf(pt) : ny;
        setReg(ctx, 4, normal);
        setReg(ctx, 5, normal);
        setReg(ctx, 6, g.ld32(polygon + 0x10u));
        call(rdram, ctx, runtime, 0x24EAF0u);

        const uint32_t pf2 = position(from), pp = position(point);
        const float unitX = g.ldf(normal), unitY = g.ldf(normal + 4u);
        const float dx = sub_s(g.ldf(pf2), g.ldf(pp));
        g.stf(offset, dx);
        const float dy = sub_s(g.ldf(pf2 + 4u), g.ldf(pp + 4u));
        const float along = mul_s(dy, unitY);
        const float distance = add_s(mul_s(dx, unitX), along);
        g.stf(offset + 4u, dy);
        ctx->f[0] = dy;
        ctx->f[1] = g.ldf(pp + 4u);
        ctx->f[2] = distance;
        ctx->f[3] = along;
        ctx->f[4] = 0.0f;
        if (lt_s(0.0f, distance))
            return 1u;
        return lt_s(distance, 0.0f) ? 2u : 4u;
    };

    const uint32_t sideAB = side(a, b, 0x00, true);
    const uint32_t sideBC = side(b, c, 0x20, false);
    const uint32_t sideCA = side(c, a, 0x40, false);
    uint32_t result;
    if ((sideAB & sideBC & sideCA) == 1)
        result = 8;
    else
        result = ((sideAB | sideBC | sideCA) & 4) ? 4 : 0x10;
    return ret(ctx, result);
}
} // namespace fn_0028dc20

// ===== 0x28DEF8 FindConvexCorner28DEF8 (was 0028def8_FindConvexCorner28DEF8.cpp) =====
// 0x28DEF8 FindConvexCorner28DEF8(polygon): walks the polygon's ring of corners (start +4, next +0, point index +4
// into the 2D points at +0x10) from the start, and for each edge a->b takes the unit normal (b.y - a.y, a.x - b.x;
// 0x24EAF0) and the next corner c: the first with (a - c) . normal > 0 becomes the polygon's start (a) and is
// handed back as b. NULL when no corner qualifies before the walk comes round again.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0028def8 {
PS2X_DECOMP(0x28DEF8, FindConvexCorner28DEF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xA0);
    const float savedF20 = ctx->f[20];
    // the game's own frame holds what its prologue saved (the normalize gets a pointer into it)
    const int kSaved[][2] = {{19, 0x50}, {20, 0x40}, {21, 0x30}, {17, 0x70}, {18, 0x60}, {16, 0x80}};
    for (const auto& save : kSaved)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(save[1]))), &ctx->r[save[0]], 16);
    g.stf(frame.at(0x90), savedF20);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t polygon = arg(ctx, 0);
    const uint32_t normal = frame.at(0x10), diff = frame.at(0);
    ctx->f[20] = 0.0f;
    uint32_t a = g.ld32(polygon + 4u), b = g.ld32(a), c = g.ld32(b), found = 0;
    for (;;)
    {
        uint32_t points = g.ld32(polygon + 0x10u);
        uint32_t pa = (g.ld32(a + 4u) << 3) + points, pb = (g.ld32(b + 4u) << 3) + points;
        const float ny = sub_s(g.ldf(pb + 4u), g.ldf(pa + 4u));
        g.stf(normal, ny);
        const float nx = sub_s(g.ldf(pa), g.ldf(pb));
        g.stf(normal + 4u, nx);
        ctx->f[0] = g.ldf(pb);
        ctx->f[1] = nx;
        setReg(ctx, 6, points);
        call(rdram, ctx, runtime, 0x24EAF0u, {normal, normal});
        points = g.ld32(polygon + 0x10u);
        pa = (g.ld32(a + 4u) << 3) + points;
        const uint32_t pc = (g.ld32(c + 4u) << 3) + points;
        const float n0 = g.ldf(normal), n1 = g.ldf(normal + 4u);
        const float dx = sub_s(g.ldf(pa), g.ldf(pc));
        g.stf(diff, dx);
        const float cy = g.ldf(pc + 4u);
        const float dy = sub_s(g.ldf(pa + 4u), cy);
        const float dot = add_s(mul_s(dx, n0), mul_s(dy, n1));
        g.stf(diff + 4u, dy);
        ctx->f[0] = cy;
        ctx->f[1] = dy;
        ctx->f[2] = dot;
        ctx->f[3] = mul_s(dy, n1);
        ctx->f[4] = n0;
        if (lt_s(0.0f, dot))
        {
            g.st32(polygon + 4u, a);
            found = b;
            break;
        }
        a = b;
        b = c;
        c = g.ld32(c);
        if (a == g.ld32(polygon + 4u))
            break;
    }
    ctx->f[20] = savedF20;
    return ret(ctx, found);
}
} // namespace fn_0028def8

// ===== 0x28E048 FindFarthestVertex (was 0028e048_FindFarthestVertex.cpp) =====
// 0x28E048 FindFarthestVertex(polygon): for the polygon's ring of nodes {next, vertex index} (+4 = a node, the 2D
// points {x, y} at +0x10), takes the edge from the node at +4 (a) to the node two after it (c) and returns the node
// (from the third after a, up to a) that 0x28DC20(polygon, node, a, b, c) classes as 8 (inside) and is farthest
// from the edge along its normalised normal (a.y - c.y, c.x - a.x) (0x24EAF0); only distances above 0 count.
// Returns 0 when there is no such node.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0028e048 {
PS2X_DECOMP(0x28E048, FindFarthestVertex, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the normal at +0x10, the last offset at +0
    const uint32_t polygon = arg(ctx, 0);
    const float savedF20 = ctx->f[20];
    const uint32_t a = g.ld32(polygon + 4u);
    const uint32_t b = g.ld32(a);
    const uint32_t c = g.ld32(b);
    auto point = [&](uint32_t node) { return g.ld32(polygon + 0x10u) + g.ld32(node + 4u) * 8u; };

    float farthest = 0.0f;
    ctx->f[20] = farthest;
    uint32_t best = 0;
    for (uint32_t node = g.ld32(c); node != a; node = g.ld32(node))
    {
        setReg(ctx, 4, polygon);
        setReg(ctx, 5, node);
        setReg(ctx, 6, a);
        setReg(ctx, 7, b);
        setReg(ctx, 8, c);
        if (call(rdram, ctx, runtime, 0x28DC20u) != 8)
            continue;
        // the edge's normal, normalised in place
        const uint32_t normal = stackFrame.at(0x10);
        const uint32_t pa = point(a), pc = point(c);
        const float nx = sub_s(g.ldf(pa + 4u), g.ldf(pc + 4u));
        g.stf(normal, nx);
        const float ny = sub_s(g.ldf(pc), g.ldf(pa));
        g.stf(normal + 4u, ny);
        ctx->f[0] = g.ldf(pa); // what the game leaves in f0 / f1
        ctx->f[1] = ny;
        setReg(ctx, 4, normal);
        setReg(ctx, 5, normal);
        setReg(ctx, 6, g.ld32(polygon + 0x10u));
        call(rdram, ctx, runtime, 0x24EAF0u);
        // distance of this node from the edge: (c - node) . normal
        const uint32_t pc2 = point(c), pn = point(node);
        const float unitX = g.ldf(normal), unitY = g.ldf(normal + 4u);
        ctx->f[0] = g.ldf(pn);
        const float dx = sub_s(g.ldf(pc2), ctx->f[0]);
        g.stf(stackFrame.at(0), dx);
        ctx->f[0] = g.ldf(pn + 4u);
        const float dy = sub_s(g.ldf(pc2 + 4u), ctx->f[0]);
        const float along = mul_s(dy, unitY);
        const float distance = add_s(mul_s(dx, unitX), along);
        ctx->f[1] = dy;
        ctx->f[2] = distance;
        ctx->f[3] = along;
        ctx->f[4] = unitX;
        const bool farther = lt_s(farthest, distance);
        g.stf(stackFrame.at(4), dy);
        if (farther)
        {
            farthest = distance;
            ctx->f[20] = farthest;
            best = node;
        }
    }
    ctx->f[20] = savedF20;
    return ret(ctx, best);
}
} // namespace fn_0028e048

// ===== 0x28E1A0 SplitPolygon (was 0028e1a0_SplitPolygon.cpp) =====
// 0x28E1A0 SplitPolygon(polygon, from, to): cuts a polygon (a ring of vertex nodes {next, vertex}: +4 = a node of
// the ring, +8 / +0x10 copied, +0xC = vertex count) along the diagonal from -> to (both nodes of its ring).
// A new polygon (pool *(0x7063B0 + 0x538)) and two new nodes (pool *(0x7063B0 + 0x534), the free-list allocator at
// *(0x730FC8 + 0x118), flags 0x30190) are taken: the nodes from .. before to, plus a copy of to, stay in the old
// polygon; to .. before from, plus a copy of from, go into the new one. Each ring is rebuilt by appending after its
// last node (a lone node points at itself). Returns the new polygon, or 0 when it can't be allocated.
// The game does not check the node allocations: a failed one still gets its vertex written at address 4.
#include "ps2x_decomp.h"
namespace fn_0028e1a0 {
PS2X_DECOMP(0x28E1A0, SplitPolygon, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game keeps the polygon at its +0
    const uint32_t polygon = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2);
    constexpr uint32_t kPools = 0x7063B0u, kAllocator = 0x730FC8u + 0x118u, kFlags = 0x30190u;
    g.st32(stackFrame.at(0), polygon);

    // the allocator is called with what the game has in a0-a3 at that point
    auto allocate = [&](uint32_t pool, uint32_t a2, uint32_t a3) {
        setReg(ctx, 4, g.ld32(pool));
        setReg(ctx, 5, kFlags);
        setReg(ctx, 6, a2);
        setReg(ctx, 7, a3);
        return call(rdram, ctx, runtime, g.ld32(kAllocator));
    };
    // append a node after the ring's last node (0 = empty ring); the node becomes the last
    auto append = [&](uint32_t &last, uint32_t node) {
        if (last == 0)
            g.st32(node, node);
        else
        {
            g.st32(node, g.ld32(last));
            g.st32(last, node);
        }
        last = node;
    };

    const uint32_t newPolygon = allocate(kPools + 0x538u, to, kPools);
    if (newPolygon == 0)
        return ret(ctx, 0);
    g.st32(newPolygon + 0x0u, 0);
    g.st32(newPolygon + 0x4u, 0);
    g.st32(newPolygon + 0x10u, 0);
    g.st32(newPolygon + 0xCu, 0);

    // find `from` in the ring
    uint32_t node = g.ld32(g.ld32(stackFrame.at(0)) + 4u);
    if (node != from)
    {
        do
            node = g.ld32(node);
        while (node != from);
    }

    // from .. before to: kept in the old polygon's new ring
    uint32_t oldLast = 0, oldCount = 0;
    while (node != to)
    {
        const uint32_t next = g.ld32(node);
        append(oldLast, node);
        node = next;
        ++oldCount;
    }
    const uint32_t toCopy = allocate(kPools + 0x534u, kPools, reg(ctx, 7));
    if (toCopy != 0)
    {
        g.st32(toCopy + 0u, 0);
        g.st32(toCopy + 4u, 0xFFFFFFFFu);
    }
    g.st32(toCopy + 4u, g.ld32(to + 4u));
    append(oldLast, toCopy);
    ++oldCount;

    // to .. before from: the new polygon's ring
    uint32_t newLast = 0, newCount = 0;
    while (node != from)
    {
        const uint32_t next = g.ld32(node);
        append(newLast, node);
        node = next;
        ++newCount;
    }
    const uint32_t fromCopy = allocate(kPools + 0x534u, kPools, reg(ctx, 7));
    if (fromCopy != 0)
    {
        g.st32(fromCopy + 0u, 0);
        g.st32(fromCopy + 4u, 0xFFFFFFFFu);
    }
    g.st32(fromCopy + 4u, g.ld32(from + 4u));
    append(newLast, fromCopy);
    ++newCount;

    const uint32_t oldPolygon = g.ld32(stackFrame.at(0));
    const uint32_t keep8 = g.ld32(oldPolygon + 8u), keep10 = g.ld32(oldPolygon + 0x10u);
    g.st32(oldPolygon + 4u, toCopy);
    g.st32(oldPolygon + 0xCu, oldCount);
    g.st32(newPolygon + 4u, fromCopy);
    g.st32(newPolygon + 0xCu, newCount);
    g.st32(newPolygon + 0x10u, keep10);
    g.st32(newPolygon + 8u, keep8);
    return ret(ctx, newPolygon);
}
} // namespace fn_0028e1a0

// ===== 0x28E3D8 TriangulateOutline (was 0028e3d8_TriangulateOutline.cpp) =====
// 0x28E3D8 TriangulateOutline (outline): ear-clips a polygon outline (ring of points at +4, point count +0xC, output +8: {count, ids}):
// a triangle writes its three point ids (+4 of each point) to the output; otherwise an ear (0x28DEF8; none -> stop) is
// cut off along a diagonal (0x28E048, or the ring's third point) by 0x28E1A0 into a second outline, both halves are
// triangulated again, and the second one's points and itself go back to their pools (free hook 0x7310E4; its +0x10 is
// cleared first, so the buffer free never runs). Returns outline
#include "decomp_d.h"
namespace fn_0028e3d8 {
PS2X_DECOMP(0x28E3D8, TriangulateOutline, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t outline = arg(ctx, 0);
    if (g.ld32(outline + 0xC) == 3)
    {
        const uint32_t out = g.ld32(outline + 8), p0 = g.ld32(outline + 4);
        const uint32_t ids = g.ld32(out + 4);
        const uint32_t id0 = g.ld32(p0 + 4), p1 = g.ld32(p0);
        g.st32(ids + g.ld32(out) * 4, id0);
        const uint32_t p2 = g.ld32(p1);
        uint32_t n = g.ld32(out) + 1;
        g.st32(out, n);
        g.st32(ids + n * 4, g.ld32(p1 + 4));
        n = g.ld32(out) + 1;
        g.st32(out, n);
        const uint32_t id2 = g.ld32(p2 + 4);
        g.st32(ids + n * 4, id2);
        g.st32(out, g.ld32(out) + 1);
        // the registers the game leaves (seen by a caller that recurses straight on)
        setReg(ctx, 4, id2);
        setReg(ctx, 5, out);
        setReg(ctx, 6, ids);
        setReg(ctx, 7, p1);
        setReg(ctx, 8, p2);
        ret(ctx, outline);
        return;
    }
    jal(rdram, ctx, runtime, 0x28DEF8u, {outline});
    const uint32_t ear = static_cast<uint32_t>(reg64(ctx, 2));
    if (ear == 0)
    {
        ret(ctx, outline);
        return;
    }
    jal(rdram, ctx, runtime, 0x28E048u, {outline});
    const uint32_t diagonal = static_cast<uint32_t>(reg64(ctx, 2));
    if (diagonal != 0)
        jal(rdram, ctx, runtime, 0x28E1A0u, {outline, ear, diagonal});
    else
    {
        const uint32_t ring = g.ld32(outline + 4);
        jal(rdram, ctx, runtime, 0x28E1A0u, {outline, ring, g.ld32(g.ld32(ring))});
    }
    const uint32_t half = static_cast<uint32_t>(reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x28E3D8u, {half});
    jal(rdram, ctx, runtime, 0x28E3D8u, {outline});
    g.st32(half + 0x10, 0); // stored even when there is no second half
    if (half == 0)
    {
        ret(ctx, outline);
        return;
    }
    const uint32_t poolHook = 0x7310E4u;
    const uint32_t ring = g.ld32(half + 4);
    g.st32(half, 0);
    if (ring != 0)
    {
        uint32_t point = ring;
        do
        {
            const uint32_t next = g.ld32(point);
            if (point != 0)
            {
                const uint32_t pool = g.ld32(0x7068E4u);
                g.st32(point, 0);
                g.st32(point + 4, 0xFFFFFFFFu);
                jal(rdram, ctx, runtime, g.ld32(poolHook), {pool, point});
            }
            point = next;
        } while (point != ring);
    }
    const uint32_t buffer = g.ld32(half + 0x10);
    if (buffer != 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {buffer});
    const uint32_t pool = g.ld32(0x7068E8u);
    g.st32(half + 4, 0);
    g.st32(half + 0x10, 0);
    g.st32(half + 0xC, 0);
    setReg(ctx, 6, 0x7063B0);
    jal(rdram, ctx, runtime, g.ld32(poolHook), {pool, half});
    ret(ctx, outline);
}
} // namespace fn_0028e3d8

// ===== 0x28E5B0 CreatePolygonFromPoints (was 0028e5b0_CreatePolygonFromPoints.cpp) =====
// 0x28E5B0 CreatePolygonFromPoints(source): source = {points, count} or {array, -1} (then 0x24A4A8 / 0x24A530 give
// them); the points are 0x18 bytes with {x, y} at +4, and the last one repeats the first, so count - 1 are used.
// Makes a polygon (pool *(0x7063B0 + 0x538), the free-list allocator at *(0x730FC8 + 0x118), flags 0x30190) with
// a 2D point array of (count - 1) * 8 bytes (*(0x730FC8 + 0x108)) and a ring of nodes {next, index} (pool
// *(0x7063B0 + 0x534)), one per point in order: +4 = the last node, +0xC = the count, +0x10 = the points.
// Returns the polygon (0 when it can't be allocated; without points when their array can't be).
// The node allocations are not checked (a failed one is written at address 0), as in the game.
// The game unrolls the loop by two; the values it leaves in a2 / a3 for the allocator are kept.
#include "ps2x_decomp.h"
#include <optional>
namespace fn_0028e5b0 {
PS2X_DECOMP(0x28E5B0, CreatePolygonFromPoints, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kRw = 0x730FC8u, kPools = 0x7063B0u, kFlags = 0x30190u;
    const uint32_t source = arg(ctx, 0);

    const uint32_t data = g.ld32(source + 4u) != 0xFFFFFFFFu ? g.ld32(source)
                                                            : call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(source)});
    int32_t used;
    if (g.ld32(source + 4u) != 0xFFFFFFFFu)
        used = static_cast<int32_t>(g.ld32(source + 4u)) - 1;
    else
        used = static_cast<int32_t>(call(rdram, ctx, runtime, 0x24A530u, {g.ld32(source)})) - 1;

    setReg(ctx, 4, g.ld32(kPools + 0x538u));
    setReg(ctx, 5, kFlags);
    const uint32_t polygon = call(rdram, ctx, runtime, g.ld32(kRw + 0x118u));
    if (polygon == 0)
        return ret(ctx, 0);
    g.st32(polygon + 0x0u, 0);
    g.st32(polygon + 0x4u, 0);
    g.st32(polygon + 0x10u, 0);
    g.st32(polygon + 0xCu, 0);
    setReg(ctx, 4, static_cast<uint32_t>(used) * 8u);
    setReg(ctx, 5, kFlags);
    const uint32_t pointArray = call(rdram, ctx, runtime, g.ld32(kRw + 0x108u));
    g.st32(polygon + 0x10u, pointArray);
    if (pointArray == 0)
        return ret(ctx, polygon);

    // one node: allocated with the game's a2 / a3, set up, its point copied, appended after `last`
    uint32_t last = 0;
    auto addNode = [&](int32_t index, uint32_t from, std::optional<uint32_t> a2, std::optional<uint32_t> a3,
                       bool firstNode) {
        setReg(ctx, 4, g.ld32(kPools + 0x534u));
        setReg(ctx, 5, kFlags);
        if (a2)
            setReg(ctx, 6, *a2);
        if (a3)
            setReg(ctx, 7, *a3);
        const uint32_t node = call(rdram, ctx, runtime, g.ld32(kRw + 0x118u));
        if (node != 0)
        {
            g.st32(node + 0u, 0);
            g.st32(node + 4u, 0xFFFFFFFFu);
        }
        const uint32_t to = g.ld32(polygon + 0x10u) + static_cast<uint32_t>(index) * 8u;
        g.st32(node + 4u, static_cast<uint32_t>(index));
        uint64_t point = 0; // an unaligned 8-byte copy (ldl / ldr, sdl / sdr), left in a3 by the game
        for (uint32_t b = 0; b < 8; ++b)
            point |= static_cast<uint64_t>(g.ld8(from + b)) << (8 * b);
        for (uint32_t b = 0; b < 8; ++b)
            g.st8(to + b, static_cast<uint8_t>(point >> (8 * b)));
        if (firstNode)
            g.st32(node, node);
        else if (last == 0)
            g.st32(node, node);
        else
        {
            g.st32(node, g.ld32(last));
            g.st32(last, node);
        }
        last = node;
        return point;
    };

    int32_t index = 0;
    if (used > 0)
    {
        if (used & 1) // the odd first point, on its own
        {
            setReg64(ctx, 7, addNode(0, data + 4u, kPools, std::nullopt, true));
            index = 1;
        }
        for (; index < used; index += 2)
        {
            addNode(index, data + 4u + static_cast<uint32_t>(index) * 0x18u, std::nullopt, kRw, false);
            setReg64(ctx, 7, addNode(index + 1, data + 4u + static_cast<uint32_t>(index + 1) * 0x18u, kPools,
                                     std::nullopt, false));
        }
    }
    g.st32(polygon + 4u, last);
    g.st32(polygon + 0xCu, static_cast<uint32_t>(used));
    return ret(ctx, polygon);
}
} // namespace fn_0028e5b0

// ===== 0x28E858 TriangulateShape (was 0028e858_TriangulateShape.cpp) =====
// 0x28E858 TriangulateShape (x, count, arg): gets the shape's outline (0x28E5B0; none -> nothing), resets the vertex counter at 0x7068EC and
// hangs it (+8) with arg on the outline, triangulates it (0x28E3D8) and sets *count = vertices / 3. Then the ring of
// outline points (+4) goes back to its pool (0x7068E4) and the outline itself to 0x7068E8 (free hook at 0x7310E4), its
// buffer (+0x10) through 0x7310D4. Returns x
#include "decomp_d.h"
namespace fn_0028e858 {
PS2X_DECOMP(0x28E858, TriangulateShape, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t x = arg(ctx, 0), count = arg(ctx, 1), userArg = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x28E5B0u);
    const uint32_t outline = static_cast<uint32_t>(reg64(ctx, 2));
    if (outline == 0)
    {
        ret(ctx, x);
        return;
    }
    const uint32_t counter = 0x7068ECu, poolHook = 0x7310E4u;
    g.st32(counter, 0);
    g.st32(outline + 8, counter);
    g.st32(counter + 4, userArg);
    jal(rdram, ctx, runtime, 0x28E3D8u, {outline});
    const int32_t vertices = static_cast<int32_t>(g.ld32(counter));
    const uint32_t ring = g.ld32(outline + 4);
    g.st32(outline, 0);
    g.st32(count, static_cast<uint32_t>(vertices / 3));
    if (ring != 0)
    {
        uint32_t point = ring;
        do
        {
            const uint32_t next = g.ld32(point);
            if (point != 0)
            {
                const uint32_t pool = g.ld32(0x7068E4u);
                g.st32(point, 0);
                g.st32(point + 4, 0xFFFFFFFFu);
                jal(rdram, ctx, runtime, g.ld32(poolHook), {pool, point});
            }
            point = next;
        } while (point != ring);
    }
    const uint32_t buffer = g.ld32(outline + 0x10);
    if (buffer != 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {buffer});
    const uint32_t pool = g.ld32(0x7068E8u);
    g.st32(outline + 4, 0);
    g.st32(outline + 0x10, 0);
    g.st32(outline + 0xC, 0);
    setReg(ctx, 6, 0x7063B0);
    jal(rdram, ctx, runtime, g.ld32(poolHook), {pool, outline});
    ret(ctx, x);
}
} // namespace fn_0028e858

// ===== 0x28E9A8 ScaleBiasColors4 (was 0028e9a8_ScaleBiasColors4.cpp) =====
// 0x28E9A8 ScaleBiasColors4(out, c1, c2, c3, c0, scale, bias): four RGBA float colours, each channel * scale +
// bias clamped to 0..255, to out+0 (c0), +0x18 (c3), +0x30 (c1) and +0x48 (c2); then the c0 result as 4 bytes at
// out+0x60 (truncated). Returns out; f0 = the alpha byte's integer bits, as the original leaves it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0028e9a8 {
PS2X_DECOMP(0x28E9A8, ScaleBiasColors4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), scale = arg(ctx, 5), bias = arg(ctx, 6);
    const uint32_t src[4] = {arg(ctx, 4), arg(ctx, 3), arg(ctx, 1), arg(ctx, 2)};
    float c0[4] = {};
    for (uint32_t k = 0; k < 4; ++k)
        for (uint32_t i = 0; i < 4; ++i)
        {
            const float v = max_s(min_s(add_s(mul_s(g.ldf(src[k] + i * 4), g.ldf(scale + i * 4)), g.ldf(bias + i * 4)),
                                    fbits(0x437F0000u)), 0.0f); // 255
            g.stf(out + k * 0x18 + i * 4, v);
            if (k == 0)
                c0[i] = v;
        }
    int32_t b = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        b = cvtws(c0[i]);
        g.st8(out + 0x60 + i, static_cast<uint8_t>(b));
    }
    ctx->f[0] = std::bit_cast<float>(b);
    ret(ctx, out);
}
} // namespace fn_0028e9a8

// ===== 0x28EBF0 StreamWriteLight28EBF0 (was 0028ebf0_StreamWriteLight28EBF0.cpp) =====
// 0x28EBF0 StreamWriteLight28EBF0(object, stream): writes chunk 0x1A2 (length 0x70 + 12, plus 0x223278(extra) when
// the object has an extra block at +0x68; version 0x37002, build 0x65) with a 0x70-byte body {1, the object's first
// 0x60 bytes, +0x64, the float at +0x70, whether +0x68 is set}, then the extra block through 0x2232D8(extra,
// stream). Only a NULL object with a NULL stream gives up at once (NULL); a failed write gives NULL, else the object.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0028ebf0 {
PS2X_DECOMP(0x28EBF0, StreamWriteLight28EBF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    Frame frame(ctx, 0xA0);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    if (object == 0 && stream == 0)
        return ret(ctx, 0);
    uint32_t length = 0x70u;
    if (g.ld32(object + 0x68u) != 0)
        length = call(rdram, ctx, runtime, 0x223278u, {g.ld32(object + 0x68u)}) + 0x70u;
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 0x1A2u, length + 0xCu, 0x37002u, 0x65u}) == 0)
        return ret(ctx, 0);
    const uint32_t body = frame.at(0);
    const uint32_t hasExtra = g.ld32(object + 0x68u) != 0;
    g.st32(body, 1);
    uint64_t words[12];
    for (uint32_t i = 0; i < 12; ++i)
        words[i] = g.ldu64(object + 8u * i);
    for (uint32_t i = 0; i < 12; ++i)
        g.stu64(body + 4u + 8u * i, words[i]);
    g.st32(body + 0x64u, g.ld32(object + 0x64u));
    ctx->f[0] = g.ldf(object + 0x70u);
    g.stf(body + 0x68u, ctx->f[0]);
    g.st32(body + 0x6Cu, hasExtra);
    // the registers the copy goes through, as the write still sees them
    setReg64(ctx, 7, words[11]);
    setReg64(ctx, 8, words[10]);
    setReg64(ctx, 9, words[6]);
    setReg64(ctx, 10, words[7]);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, body, 0x70u}) == 0)
        return ret(ctx, 0);
    const uint32_t extra = g.ld32(object + 0x68u);
    if (extra == 0)
        return ret(ctx, object);
    if (call(rdram, ctx, runtime, 0x2232D8u, {extra, stream}) == 0)
        return ret(ctx, 0);
    return ret(ctx, object);
}
} // namespace fn_0028ebf0

// ===== 0x28ED88 MaterialFromStreamData (was 0028ed88_MaterialFromStreamData.cpp) =====
// 0x28ED88 MaterialFromStreamData(material, data, stream): copies the 0x60 bytes at data + 4 into the material, sets
// its colour bytes +0x60..+0x63 from the first four floats (truncated), copies +0x64 (flags) and the float at
// data + 0x68 to +0x70. When data + 0x6C says there is a texture, finds chunk 6 (0x249C28; 0 returned when missing)
// and reads it (0x2233D0); a texture whose raster is not a power of two in both sizes gets clamp addressing
// (+0x50 bits 8-15 = 0x33). The texture (or 0) goes to +0x68 and flag bit 1 is set. Returns the material.
// PS2RECOMP-QUIRK: cvt.w.s through f1-f3 (left as in the game) and the float through f0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0028ed88 {
PS2X_DECOMP(0x28ED88, MaterialFromStreamData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t material = arg(ctx, 0), data = arg(ctx, 1), stream = arg(ctx, 2);
    auto asFloat = [](int32_t v) { return std::bit_cast<float>(v); };

    for (uint32_t b = 0; b < 0x60u; ++b) // unaligned 8-byte copies (ldl / ldr, sdl / sdr)
        g.st8(material + b, g.ld8(data + 4u + b));
    const int32_t red = cvtws(fbits(g.ld32(material + 0u)));
    const int32_t green = cvtws(fbits(g.ld32(material + 4u)));
    const int32_t blue = cvtws(fbits(g.ld32(material + 8u)));
    const int32_t alpha = cvtws(fbits(g.ld32(material + 0xCu)));
    ctx->f[3] = asFloat(green);
    ctx->f[2] = asFloat(blue);
    ctx->f[1] = asFloat(alpha);
    g.st8(material + 0x60u, static_cast<uint8_t>(red));
    g.st8(material + 0x61u, static_cast<uint8_t>(green));
    g.st8(material + 0x62u, static_cast<uint8_t>(blue));
    g.st8(material + 0x63u, static_cast<uint8_t>(alpha));
    g.st32(material + 0x64u, g.ld32(data + 0x64u));
    ctx->f[0] = fbits(g.ld32(data + 0x68u));
    g.st32(material + 0x70u, g.ld32(data + 0x68u));
    if (g.ld32(data + 0x6Cu) == 0)
        return ret(ctx, material);

    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 6, 0, 0}) == 0)
        return ret(ctx, 0);
    const uint32_t texture = call(rdram, ctx, runtime, 0x2233D0u, {stream});
    if (texture != 0)
    {
        if (const uint32_t raster = g.ld32(texture); raster != 0)
        {
            const uint32_t width = g.ld32(raster + 0x10u), height = g.ld32(raster + 0xCu);
            const bool powersOfTwo = (width & (width - 1u)) == 0 && (height & (height - 1u)) == 0;
            if (!powersOfTwo)
                g.st32(texture + 0x50u, (g.ld32(texture + 0x50u) & 0xFFFF00FFu) | 0x3300u);
        }
    }
    g.st32(material + 0x68u, texture);
    g.st32(material + 0x64u, g.ld32(material + 0x64u) | 2u);
    return ret(ctx, material);
}
} // namespace fn_0028ed88

// ===== 0x28EF68 CreateObject78 (was 0028ef68_CreateObject78.cpp) =====
// 0x28EF68 CreateObject78(): takes a 0x78-byte object from the free list at *0x7068B0 (RwEngineInstance free-list
// alloc 0x7310E0, hint 0x301A2), clears it (0x3124F4 memset), sets its four colours to opaque white (0x28F098 with
// one {FF,FF,FF,FF} for all four) and its four texture coordinates to (0, 0) (0x28F1F0), resets it with
// 0x28F2C0(object, 0), and sets +0x74 = 1 and +0x70 = 0.5; returns it (0.5 in f0), or 0 when the list is empty.
#include "ps2x_decomp.h"
namespace fn_0028ef68 {
PS2X_DECOMP(0x28EF68, CreateObject78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the colour is at its +0, the coordinates at +0x10
    setReg(ctx, 6, 0x700000u); // the game's leftover a2 (the high half of 0x7068B0)
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(0x7068B0u), 0x301A2u});
    if (object == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {object, 0, 0x78u});
    const uint32_t colour = stackFrame.at(0), coords = stackFrame.at(0x10);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(colour + i, 0xFF);
    call(rdram, ctx, runtime, 0x28F098u, {object, colour, colour, colour, colour});
    g.st32(coords, 0);
    g.st32(coords + 4u, 0);
    call(rdram, ctx, runtime, 0x28F1F0u, {object, coords, coords, coords, coords});
    call(rdram, ctx, runtime, 0x28F2C0u, {object, 0});
    g.st32(object + 0x74u, 1);
    g.stf(object + 0x70u, 0.5f);
    ctx->f[0] = 0.5f;
    return ret(ctx, object);
}
} // namespace fn_0028ef68

// ===== 0x28F030 ReleaseTexturedObject (was 0028f030_ReleaseTexturedObject.cpp) =====
// 0x28F030 ReleaseTexturedObject(obj): drops one reference (+0x74). While references are left returns 0; on the
// last one destroys its texture (+0x68, 0x22ADD0 RwTextureDestroy) when set, gives obj back to the free list at
// 0x7068B0 with RwFreeListFree and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0028f030 {
PS2X_DECOMP(0x28F030, ReleaseTexturedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const int32_t refs = static_cast<int32_t>(g.ld32(obj + 0x74u) - 1u);
    g.st32(obj + 0x74u, static_cast<uint32_t>(refs));
    if (refs > 0)
        return ret(ctx, 0);
    const uint32_t texture = g.ld32(obj + 0x68u);
    setReg(ctx, 4, texture);
    if (texture != 0)
        call(rdram, ctx, runtime, 0x22ADD0u);
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, freeListFree);
    setReg(ctx, 6, 0x700000u);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(0x7068B0u), obj});
    ret(ctx, 1);
}
} // namespace fn_0028f030

// ===== 0x28F098 SetupColorRamps28F098 (was 0028f098_SetupColorRamps28F098.cpp) =====
// 0x28F098 SetupColorRamps28F098(out, startB, endB, endA, startA): two colour ramps as floats (0..255 per channel):
// ramp A at +0 (start, startA's RGBA bytes) and +0x18 (end - start, endA), ramp B at +0x30 / +0x48 (startB, endB);
// the start colour A's four bytes are also kept as they are at +0x60. Gives out.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0028f098 {
namespace
{
// one ramp: base colour at out+0, end - base at out+0x18 (the game stores the end's R, G, B raw first, then the
// differences); leaves f0-f7 as the game does
void ramp(const ps2x_decomp::Guest& g, R5900Context* ctx, uint32_t out, uint32_t base, uint32_t end)
{
    using namespace ps2x_decomp_fpu;
    float b[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        b[i] = cvtsw(g.ld8(base + i));
        g.stf(out + 4u * i, b[i]);
    }
    float e[4];
    for (uint32_t i = 0; i < 3; ++i)
    {
        e[i] = cvtsw(g.ld8(end + i));
        g.stf(out + 0x18u + 4u * i, e[i]);
    }
    e[3] = cvtsw(g.ld8(end + 3u));
    float d[4];
    for (uint32_t i = 0; i < 4; ++i)
        d[i] = sub_s(e[i], b[i]);
    for (uint32_t i = 0; i < 4; ++i)
        g.stf(out + 0x18u + 4u * i, d[i]);
    ctx->f[7] = b[0];
    ctx->f[6] = b[1];
    ctx->f[5] = b[2];
    ctx->f[4] = b[3];
    ctx->f[2] = d[0];
    ctx->f[3] = d[1];
    ctx->f[0] = d[2];
    ctx->f[1] = d[3];
}
} // namespace

PS2X_DECOMP(0x28F098, SetupColorRamps28F098, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), startB = arg(ctx, 1), endB = arg(ctx, 2), endA = arg(ctx, 3), startA = arg(ctx, 4);
    ramp(g, ctx, out, startA, endA);
    ramp(g, ctx, out + 0x30u, startB, endB);
    for (uint32_t i = 0; i < 4; ++i) // lwl / lwr, swl / swr: four bytes, no alignment needed
        g.st8(out + 0x60u + i, g.ld8(startA + i));
    return ret(ctx, out);
}
} // namespace fn_0028f098

// ===== 0x28F1F0 SetupEdgePair (was 0028f1f0_SetupEdgePair.cpp) =====
// 0x28F1F0 SetupEdgePair(obj, p, q, r, s): copies s (two floats, unaligned 8-byte copy) to +0x10 and r - s to +0x28,
// p to +0x40 and q - p to +0x58; bit 1 of the word at +0x64 is set when any of the four differences is not 0, else
// cleared. Returns obj; f0 = the +0x28 float (the +0x2C one when +0x28 is 0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0028f1f0 {
PS2X_DECOMP(0x28F1F0, SetupEdgePair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2), r = arg(ctx, 3), s = arg(ctx, 4);
    g.stu64(obj + 0x10, g.ldu64(s));
    g.stf(obj + 0x28, sub_s(g.ldf(r), g.ldf(s)));
    g.stf(obj + 0x2C, sub_s(g.ldf(r + 4), g.ldf(s + 4)));
    g.stu64(obj + 0x40, g.ldu64(p));
    const float dx = sub_s(g.ldf(q), g.ldf(p));
    g.stf(obj + 0x58, dx);
    const float dy = sub_s(g.ldf(q + 4), g.ldf(p + 4));
    g.stf(obj + 0x5C, dy);
    float f0 = g.ldf(obj + 0x28);
    bool allZero = eq_s(f0, 0.0f);
    if (allZero)
    {
        f0 = g.ldf(obj + 0x2C);
        allZero = eq_s(f0, 0.0f) && eq_s(dx, 0.0f) && eq_s(dy, 0.0f);
    }
    const uint32_t flags = g.ld32(obj + 0x64);
    g.st32(obj + 0x64, allZero ? flags & ~2u : flags | 2u);
    ctx->f[0] = f0;
    ret(ctx, obj);
}
} // namespace fn_0028f1f0

// ===== 0x28F2C0 SetObjectTexture (was 0028f2c0_SetObjectTexture.cpp) =====
// 0x28F2C0 SetObjectTexture(obj, texture): sets or clears flag 2 of obj->flags (+0x64) for whether there is a
// texture, takes a reference on the new one (refCount +0x54), destroys the old one (+0x68, 0x22ADD0
// RwTextureDestroy) when set and stores the new one. Returns obj (the whole register).
#include "ps2x_decomp.h"
namespace fn_0028f2c0 {
PS2X_DECOMP(0x28F2C0, SetObjectTexture, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), texture = arg(ctx, 1);
    if (reg64(ctx, 5) != 0)
    {
        g.st32(o + 0x64u, g.ld32(o + 0x64u) | 2u);
        const uint32_t refs = g.ld32(texture + 0x54u) + 1u;
        setReg(ctx, 3, refs);
        g.st32(texture + 0x54u, refs);
    }
    else
    {
        setReg(ctx, 3, 0xFFFFFFFDu);
        g.st32(o + 0x64u, g.ld32(o + 0x64u) & ~2u);
    }
    setReg(ctx, 2, g.ld32(o + 0x64u));
    const uint32_t old = g.ld32(o + 0x68u);
    setReg(ctx, 4, old);
    if (old != 0)
        call(rdram, ctx, runtime, 0x22ADD0u);
    g.st32(o + 0x68u, texture);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0028f2c0

// ===== 0x28F338 SizeWithChild68 (was 0028f338_SizeWithChild68.cpp) =====
// 0x28F338 SizeWithChild68(obj): 0x70 + 0xC, plus 0x223278(the child at +0x68) when there is one.
#include "ps2x_decomp.h"
namespace fn_0028f338 {
PS2X_DECOMP(0x28F338, SizeWithChild68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t child = g.ld32(arg(ctx, 0) + 0x68u);
    setReg(ctx, 4, child);
    uint32_t size = 0x70u;
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x223278u);
        size = reg(ctx, 2) + 0x70u;
    }
    return ret(ctx, size + 0xCu);
}
} // namespace fn_0028f338

// ===== 0x28F370 StreamReadObject70 (was 0028f370_StreamReadObject70.cpp) =====
// 0x28F370 StreamReadObject70(object, stream): reads a 0x70-byte header (0x24D518; anything short gives 0), stores
// the object's four floats +0..+C, converted to whole numbers, as the bytes +0x60..+0x63, then reads the rest with
// 0x28ED88(object, header, stream) when the header's version (+0) is 1 (its result returned), else returns 0. f0 is
// left holding the last conversion, as in the game.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0028f370 {
PS2X_DECOMP(0x28F370, StreamReadObject70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: the header is read to its +0
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x70u}) != 0x70u)
        return ret(ctx, 0);
    int32_t last = 0;
    for (uint32_t i = 0; i < 4; ++i)
    {
        last = cvtws(g.ldf(object + i * 4u));
        g.st8(object + 0x60u + i, static_cast<uint8_t>(last));
    }
    ctx->f[0] = asFloat(static_cast<uint32_t>(last));
    if (g.ld32(header) != 1)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x28ED88u, {object, header, stream});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0028f370

// ===== 0x28F428 ShapeFillGradient (was 0028f428_ShapeFillGradient.cpp) =====
// 0x28F428 ShapeFillGradient(shape, paint, geometry, vertexCount, t0 triangleCount): fills a 2D shape into the
// geometry as triangles, coloured by the paint's gradient (and textured when it has a texture).
//   The paint's material (+0x6C) is made when missing (0x257C60, its texture +0x68 set through 0x257DA8, colour
//   the word at 0x6B3990 for a gradient paint (+0x64 bit 0), else the paint's colour +0x60), else its reference
//   count (+0x18) goes up.
//   The shape's contours are a ring from shape +0x14 {points +0, count +4 (-1: +0 is a growable array, 0x24A4A8 /
//   0x24A530), offset width +0x10, next +0x14}; points are 0x18 bytes (x +4, y +8, normal +0xC / +0x10). The
//   counts give the vertices (sum n), triangles (sum n - 3) and the largest n - 3 (the game compares the old value
//   against n, not n - 3), which sizes the shared triangle buffer (0x7070CC, capacity in words at 0x7070D0; made
//   anew through RwEngineInstance +0x10C / +0x108 when too small, a failure gives 0) and clears it (0x3124F4).
//   Per contour: the vertices (from the geometry's vertex / prelit / texture coordinate arrays at *vertexCount) are
//   the points pushed in along their normals by the width, z = *0x706AA8; u / v are their place in the contour's box
//   (0x288DA8); a gradient paint blends its colours (+0 / +0x30, per-u steps +0x18 / +0x48) by u then v into the
//   prelit colour (cvt.w.s per byte), else it is 0xFFFFFFFF; a texture blends the coordinates (+0x10 / +0x40, steps
//   +0x28 / +0x58) the same way. 0x28E858 triangulates into the buffer, and each triangle's three indices (+0, +4,
//   +8, plus the contour's first vertex, 16 bits) and the material go to the geometry (0x2564C0 / 0x2564D8).
//   Last the material is released (0x257D20) and the counts added to *vertexCount / *triangleCount. Returns shape.
// a1-a3 are kept as the game leaves them at the calls (fake callees in the kit hash them); f0 as the game leaves it.
// PS2RECOMP-QUIRK: float subtracts / multiplies / adds / div.s and cvt.w.s through the upper_fpu helpers.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0028f428 {
PS2X_DECOMP(0x28F428, ShapeFillGradient, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x1B0); // the game's stack frame: the contour box +0 .. +0x14, the counts +0xB0 .. +0xE8
    constexpr uint32_t kEngine = 0x730FC8u, kBuffer = 0x7070CCu, kCapacity = 0x7070D0u, kDepth = 0x706AA8u;
    const uint32_t shape = arg(ctx, 0), paint = arg(ctx, 1), geometry = arg(ctx, 2);
    const uint32_t vertexCountAt = arg(ctx, 3), triangleCountAt = reg(ctx, 8);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto ldf = [&](uint32_t a) { return fbits(g.ld32(a)); };
    auto stf = [&](uint32_t a, float v) { g.st32(a, std::bit_cast<uint32_t>(v)); };
    g.st32(at(0xB4), shape);
    g.st32(at(0xB8), geometry);
    g.st32(at(0xBC), vertexCountAt);
    g.st32(at(0xC0), triangleCountAt);

    // the paint's material
    uint32_t material = g.ld32(paint + 0x6Cu);
    if (material == 0)
    {
        material = call(rdram, ctx, runtime, 0x257C60u, {});
        g.st32(at(0xC4), material);
        const uint32_t texture = g.ld32(paint + 0x68u);
        setReg(ctx, 5, texture);
        if (texture != 0)
            call(rdram, ctx, runtime, 0x257DA8u, {material, texture});
        if (g.ld32(paint + 0x64u) & 1u)
        {
            const uint32_t colour = g.ld32(0x6B3990u);
            setReg(ctx, 6, 0x6B3990u);
            g.st32(at(0xA0), colour);
            g.st32(material + 4u, colour);
        }
        else
        {
            const uint32_t colour = g.ld32(paint + 0x60u);
            setReg(ctx, 5, material);
            setReg(ctx, 6, colour);
            g.st32(material + 4u, colour);
        }
        g.st32(paint + 0x6Cu, material);
    }
    else
    {
        g.st32(at(0xC4), material);
        g.st16(material + 0x18u, static_cast<uint16_t>(g.ld16(material + 0x18u) + 1u));
        setReg(ctx, 4, material);
    }

    // count the contours' vertices and triangles
    auto countOf = [&](uint32_t contour) {
        const uint32_t n = g.ld32(contour + 4u);
        return n == 0xFFFFFFFFu ? call(rdram, ctx, runtime, 0x24A530u, {g.ld32(contour)}) : n;
    };
    const uint32_t first = g.ld32(shape + 0x14u);
    uint32_t largest = 0, vertices = 0, triangles = 0;
    g.st32(at(0xB0), 0);
    g.st32(at(0xC8), 0);
    g.st32(at(0xCC), 0);
    g.st32(at(0xDC), 0);
    setReg(ctx, 5, shape);
    uint32_t contour = first;
    do
    {
        const uint32_t n = countOf(contour);
        setReg(ctx, 6, triangles);
        triangles = triangles - 3u + n;
        vertices += n;
        g.st32(at(0xCC), triangles);
        g.st32(at(0xC8), vertices);
        if (largest < n)
        {
            largest = n - 3u;
            g.st32(at(0xB0), largest);
        }
        contour = g.ld32(contour + 0x14u);
    } while (contour != g.ld32(shape + 0x14u));

    // the shared triangle buffer
    if (largest != 0)
    {
        if (g.ld32(kCapacity) < largest * 3u)
        {
            if (g.ld32(kBuffer) != 0)
                call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {g.ld32(kBuffer)});
            g.st32(kCapacity, 0);
            const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {largest * 12u, 0x30190u});
            g.st32(kBuffer, buffer);
            if (buffer == 0)
                return ret(ctx, 0);
            g.st32(kCapacity, largest * 3u);
        }
        g.st32(at(0xDC), g.ld32(kBuffer));
        call(rdram, ctx, runtime, 0x3124F4u, {g.ld32(kBuffer), 0, largest * 12u});
    }
    const float depth = ldf(kDepth);

    if (triangles != 0 && vertices != 0)
    {
        g.st32(at(0xE8), at(0xB0));
        uint32_t base = g.ld32(vertexCountAt);
        const uint32_t morphTarget = g.ld32(geometry + 0x5Cu);
        uint32_t vertexAt = g.ld32(morphTarget + 0x14u) + base * 12u;
        uint32_t triangleAt = g.ld32(geometry + 0x2Cu) + g.ld32(triangleCountAt) * 8u;
        uint32_t prelitAt = g.ld32(geometry + 0x30u) + base * 4u;
        uint32_t uvAt = g.ld32(geometry + 0x34u) + base * 8u;
        g.st32(at(0xD0), vertexAt);
        g.st32(at(0xD4), prelitAt);
        g.st32(at(0xD8), uvAt);
        setReg(ctx, 4, base);
        setReg(ctx, 5, uvAt);
        setReg(ctx, 6, shape);
        setReg(ctx, 7, g.ld32(geometry + 0x2Cu));
        contour = first;
        do
        {
            const float width = ldf(contour + 0x10u);
            const uint32_t points = g.ld32(contour + 4u) == 0xFFFFFFFFu
                                        ? call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(contour)})
                                        : g.ld32(contour);
            const uint32_t n = countOf(contour);
            const uint32_t count = n - 3u;
            g.st32(at(0xE0), count);
            g.st32(at(0xB0), count);
            // the contour's box, from its first point
            ctx->f[0] = ldf(points + 4u);
            stf(at(0), ctx->f[0]);
            stf(at(8), ctx->f[0]);
            ctx->f[0] = ldf(points + 8u);
            stf(at(4), ctx->f[0]);
            stf(at(0xC), ctx->f[0]);
            call(rdram, ctx, runtime, 0x288DA8u, {contour, at(0)});
            const float minX = ldf(at(0)), minY = ldf(at(4));
            const float invWidth = div_s(1.0f, sub_s(ldf(at(8)), minX));
            const float invHeight = div_s(1.0f, sub_s(ldf(at(0xC)), minY));
            stf(at(0x10), invWidth);
            stf(at(0x14), invHeight);

            uint32_t point = points;
            for (uint32_t i = 0; i < n; ++i, point += 0x18u)
            {
                const float pushX = mul_s(ldf(point + 0xCu), width), pushY = mul_s(ldf(point + 0x10u), width);
                const float x = sub_s(ldf(point + 4u), pushX);
                stf(vertexAt, x);
                const float y = sub_s(ldf(point + 8u), pushY);
                stf(vertexAt + 4u, y);
                stf(vertexAt + 8u, depth);
                const float u = mul_s(sub_s(x, ldf(at(0))), ldf(at(0x10)));
                const float dy = sub_s(ldf(vertexAt + 4u), ldf(at(4)));
                const float v = mul_s(dy, ldf(at(0x14)));
                ctx->f[0] = dy;
                if (g.ld32(paint + 0x64u) & 1u)
                {
                    float colour[4];
                    for (uint32_t k = 0; k < 4u; ++k)
                    {
                        const float top = add_s(ldf(paint + 0x30u + 4u * k), mul_s(ldf(paint + 0x48u + 4u * k), u));
                        const float bottom = add_s(ldf(paint + 4u * k), mul_s(ldf(paint + 0x18u + 4u * k), u));
                        colour[k] = add_s(top, mul_s(sub_s(bottom, top), v));
                    }
                    for (uint32_t k = 0; k < 4u; ++k)
                        g.st8(prelitAt + k, static_cast<uint8_t>(cvtws(colour[k])));
                    ctx->f[0] = colour[3];
                }
                else
                    for (uint32_t k = 0; k < 4u; ++k)
                        g.st8(prelitAt + k, 0xFFu);
                prelitAt += 4u;
                if (g.ld32(paint + 0x68u) != 0)
                {
                    float uv[2];
                    for (uint32_t k = 0; k < 2u; ++k)
                    {
                        const float top = add_s(ldf(paint + 0x40u + 4u * k), mul_s(ldf(paint + 0x58u + 4u * k), u));
                        const float bottom = add_s(ldf(paint + 0x10u + 4u * k), mul_s(ldf(paint + 0x28u + 4u * k), u));
                        uv[k] = add_s(top, mul_s(sub_s(bottom, top), v));
                    }
                    stf(uvAt, uv[0]);
                    stf(uvAt + 4u, uv[1]);
                    uvAt += 8u;
                    ctx->f[0] = uv[1];
                }
                vertexAt += 12u;
                setReg(ctx, 7, 0xFFu);
            }
            g.st32(at(0xD0), vertexAt);
            g.st32(at(0xD4), prelitAt);
            g.st32(at(0xD8), uvAt);
            if (n != 0)
            {
                setReg(ctx, 4, points + 8u + 0x18u * n);
                setReg(ctx, 5, vertexAt);
                setReg(ctx, 6, uvAt);
            }
            const uint32_t next = base + n;
            g.st32(at(0xE4), next);
            call(rdram, ctx, runtime, 0x28E858u, {contour, g.ld32(at(0xE8)), g.ld32(at(0xDC))});

            // the triangles, offset by the contour's first vertex
            const uint32_t buffer = g.ld32(at(0xDC));
            for (uint32_t t = 0; t < count; ++t)
            {
                const uint32_t entry = buffer + 12u * t;
                const uint32_t i0 = (g.ld16(entry) + base) & 0xFFFFu, i1 = (g.ld16(entry + 4u) + base) & 0xFFFFu;
                const uint32_t i2 = (g.ld16(entry + 8u) + base) & 0xFFFFu;
                call(rdram, ctx, runtime, 0x2564C0u, {geometry, triangleAt, i0, i1, i2});
                call(rdram, ctx, runtime, 0x2564D8u, {geometry, triangleAt, material});
                triangleAt += 8u;
            }
            if (count == 1u)
                setReg(ctx, 5, count);
            else if (count != 0)
                setReg(ctx, 6, count);
            base = next;
            contour = g.ld32(contour + 0x14u);
        } while (contour != g.ld32(shape + 0x14u));
    }

    call(rdram, ctx, runtime, 0x257D20u, {g.ld32(at(0xC4))});
    g.st32(vertexCountAt, g.ld32(vertexCountAt) + vertices);
    g.st32(triangleCountAt, g.ld32(triangleCountAt) + triangles);
    return ret(ctx, shape);
}
} // namespace fn_0028f428

// ===== 0x28FBD8 PassTo308990 (was 0028fbd8_PassTo308990.cpp) =====
// 0x28FBD8 PassTo308990(x): calls 0x308990 with the same arguments. Returns x.
#include "ps2x_decomp.h"
namespace fn_0028fbd8 {
PS2X_DECOMP(0x28FBD8, PassTo308990, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x308990u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0028fbd8

// ===== 0x28FC48 FindOrLoadNamed28FC48 (was 0028fc48_FindOrLoadNamed28FC48.cpp) =====
// 0x28FC48 FindOrLoadNamed28FC48(name): looks name up in the list at 0x7068C8 (entries {name, data, next +8}; the
// engine's strcmp hook, engine globals + 0xE8) and returns the entry. Not there: with the current path saved on the
// stack (0x227490, copied with the strcpy hook +0xCC), the loader at 0x706FC8 loads it (NULL = not added); a new
// entry from the free list at 0x7068C4 (RwFreeListAlloc, hint 0x30190) gets the data and a copy of name (strlen hook
// +0xF4, RwMalloc +0x108, strcpy) and goes at the front of the list. The path is restored (0x2273A0). Returns the
// entry or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0028fc48 {
PS2X_DECOMP(0x28FC48, FindOrLoadNamed28FC48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xF0);
    const uint32_t name = arg(ctx, 0), gl = rw_engine::kGlobals, base = 0x7063B0u;
    for (uint32_t e = g.ld32(base + 0x518u); e != 0; e = g.ld32(e + 8u))
    {
        if (call(rdram, ctx, runtime, g.ld32(gl + 0xE8u), {name, g.ld32(e)}) == 0)
            return ret(ctx, e);
    }
    const uint32_t path = frame.at(0);
    const uint32_t current = call(rdram, ctx, runtime, 0x227490u, {});
    call(rdram, ctx, runtime, g.ld32(gl + 0xCCu), {path, current});
    const uint32_t data = call(rdram, ctx, runtime, g.ld32(base + 0xC18u), {name});
    uint32_t entry = 0;
    setReg(ctx, 5, 0x30000u); // the branch's delay slot (lui a1, 3) runs either way
    if (data != 0)
    {
        entry = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(base + 0x514u), 0x30190u});
        g.st32(entry + 4u, data);
        const uint32_t length = call(rdram, ctx, runtime, g.ld32(gl + 0xF4u), {name});
        const uint32_t copy = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {length + 1u, 0x30190u});
        g.st32(entry, copy);
        const uint32_t strcpyHook = g.ld32(gl + 0xCCu);
        call(rdram, ctx, runtime, strcpyHook, {copy, name, strcpyHook}); // a2 holds the hook (the game's jalr a2)
        g.st32(entry + 8u, g.ld32(base + 0x518u));
        g.st32(base + 0x518u, entry);
    }
    call(rdram, ctx, runtime, 0x2273A0u, {path});
    return ret(ctx, entry);
}
} // namespace fn_0028fc48

// ===== 0x28FDB8 CallVirtual138 (was 0028fdb8_CallVirtual138.cpp) =====
// 0x28FDB8 CallVirtual138(object, ...): calls the function pointer at object + 0x138 with the same arguments and
// returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0028fdb8 {
PS2X_DECOMP(0x28FDB8, CallVirtual138, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t fn = g.ld32(arg(ctx, 0) + 0x138u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0028fdb8

// ===== 0x28FDE0 TestFlag10Bit1 (was 0028fde0_TestFlag10Bit1.cpp) =====
// 0x28FDE0 TestFlag10Bit1(object): bit 1 of the flags word at object + 0x10 (0 or 1).
#include "ps2x_decomp.h"
namespace fn_0028fde0 {
PS2X_DECOMP(0x28FDE0, TestFlag10Bit1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, (g.ld32(arg(ctx, 0) + 0x10u) >> 1) & 1u);
}
} // namespace fn_0028fde0

// ===== 0x28FE18 ShapeStroke (was 0028fe18_ShapeStroke.cpp) =====
// 0x28FE18 ShapeStroke(shape, paint, geometry, vertexCount, t0 triangleCount): strokes a 2D shape's contours into
// the geometry as strips of quads, coloured along their length by the paint's gradient. The sibling of 0x28F428
// ShapeFillGradient.
//   The paint's material (+0x6C) is made when missing (0x257C60, its texture +0x68 set through 0x257DA8, colour
//   the word at 0x6B3A10 for a gradient paint (+0x64 bit 0), else the paint's colour +0x60), else its reference
//   count (+0x18) goes up.
//   The shape's contours are a ring from shape +0x14 {points +0, count +4 (-1: +0 is a growable array, 0x24A4A8 /
//   0x24A530), offset +0x10, next +0x14}; points are 0x18 bytes (x +4, y +8, normal +0xC / +0x10, distance along
//   the contour +0x14). A contour of n points gives 2n vertices and 2n - 2 triangles.
//   Per point two vertices from the geometry's arrays at *vertexCount: the point pushed in by half width (paint
//   +0x70) + offset and pushed out by half width - offset along its normal, z = *0x706AA8. t = distance / the last
//   point's distance; a gradient paint gives the first colour +0 + t * step +0x18 and the second +0x30 + t * +0x48
//   (cvt.w.s per byte), else 0xFFFFFFFF; paint +0x64 bit 1 gives texture coordinates +0x10 + t * +0x28 and
//   +0x40 + t * +0x58. Quad q (first vertex A = base + 2q) is the triangles (A, A+1, A+2) and (A+1, A+3, A+2), each
//   set with the material (0x2564C0 / 0x2564D8).
//   Last the material is released (0x257D20) and the counts added to *vertexCount / *triangleCount. Returns shape.
// a0-a3 are kept as the game leaves them at the calls; f0 as the game leaves it.
// PS2RECOMP-QUIRK: float multiplies / adds / subtracts / div.s and cvt.w.s through the upper_fpu helpers.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0028fe18 {
PS2X_DECOMP(0x28FE18, ShapeStroke, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x150); // the game's stack frame: the counts and pointers +0x40 .. +0x80
    const uint32_t shape = arg(ctx, 0), paint = arg(ctx, 1), geometry = arg(ctx, 2);
    const uint32_t vertexCountAt = arg(ctx, 3), triangleCountAt = reg(ctx, 8);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    auto ldf = [&](uint32_t a) { return fbits(g.ld32(a)); };
    auto stf = [&](uint32_t a, float v) { g.st32(a, std::bit_cast<uint32_t>(v)); };
    g.st32(at(0x40), shape);
    g.st32(at(0x44), geometry);
    g.st32(at(0x48), vertexCountAt);
    g.st32(at(0x4C), triangleCountAt);

    // the paint's material
    uint32_t material = g.ld32(paint + 0x6Cu);
    if (material == 0)
    {
        material = call(rdram, ctx, runtime, 0x257C60u, {});
        g.st32(at(0x58), material);
        const uint32_t texture = g.ld32(paint + 0x68u);
        setReg(ctx, 5, texture);
        if (texture != 0)
            call(rdram, ctx, runtime, 0x257DA8u, {material, texture});
        if (g.ld32(paint + 0x64u) & 1u)
        {
            const uint32_t colour = g.ld32(0x6B3A10u);
            setReg(ctx, 6, 0x6B3A10u);
            g.st32(at(0x30), colour);
            g.st32(material + 4u, colour);
        }
        else
        {
            const uint32_t colour = g.ld32(paint + 0x60u);
            setReg(ctx, 5, material);
            setReg(ctx, 6, colour);
            g.st32(material + 4u, colour);
        }
        g.st32(paint + 0x6Cu, material);
    }
    else
    {
        g.st32(at(0x58), material);
        g.st16(material + 0x18u, static_cast<uint16_t>(g.ld16(material + 0x18u) + 1u));
        setReg(ctx, 4, material);
    }

    // count the contours' vertices (2n) and triangles (2n - 2)
    const uint32_t first = g.ld32(shape + 0x14u);
    uint32_t vertices = 0, triangles = 0;
    g.st32(at(0x60), 0);
    g.st32(at(0x64), 0);
    setReg(ctx, 5, first);
    uint32_t contour = first;
    do
    {
        g.st32(at(0x50), contour);
        setReg(ctx, 6, contour);
        uint32_t n = g.ld32(contour + 4u);
        if (n == 0xFFFFFFFFu)
            n = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(contour)});
        triangles = triangles - 2u + n * 2u;
        vertices += n * 2u;
        g.st32(at(0x64), triangles);
        g.st32(at(0x60), vertices);
        contour = g.ld32(contour + 0x14u);
        setReg(ctx, 4, contour);
        setReg(ctx, 5, shape);
        setReg(ctx, 6, g.ld32(shape + 0x14u));
    } while (contour != g.ld32(shape + 0x14u));
    const float halfWidth = ldf(paint + 0x70u), depth = ldf(0x706AA8u);

    if (triangles != 0 && vertices != 0)
    {
        uint32_t base = g.ld32(vertexCountAt);
        uint32_t vertexAt = g.ld32(g.ld32(geometry + 0x5Cu) + 0x14u) + base * 12u;
        uint32_t triangleAt = g.ld32(geometry + 0x2Cu) + g.ld32(triangleCountAt) * 8u;
        uint32_t prelitAt = g.ld32(geometry + 0x30u) + base * 4u;
        uint32_t uvAt = g.ld32(geometry + 0x34u) + base * 8u;
        g.st32(at(0x68), vertexAt);
        g.st32(at(0x54), triangleAt);
        g.st32(at(0x6C), prelitAt);
        g.st32(at(0x70), uvAt);
        setReg(ctx, 4, base);
        setReg(ctx, 5, uvAt);
        setReg(ctx, 6, prelitAt);
        setReg(ctx, 7, base * 8u);
        contour = first;
        do
        {
            g.st32(at(0x50), contour);
            setReg(ctx, 6, contour);
            const float offset = ldf(contour + 0x10u);
            const uint32_t points = g.ld32(contour + 4u) == 0xFFFFFFFFu
                                        ? call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(contour)})
                                        : g.ld32(contour);
            uint32_t n = g.ld32(contour + 4u);
            if (n == 0xFFFFFFFFu)
            {
                setReg(ctx, 5, contour);
                n = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(contour)});
            }
            else
                setReg(ctx, 4, 0xFFFFFFFFu);
            const uint32_t quads = n - 1u;
            g.st32(at(0x5C), 0);
            g.st32(at(0x74), quads);
            ctx->f[0] = ldf(points + n * 0x18u - 4u); // the last point's distance
            const float invLength = div_s(1.0f, ctx->f[0]);
            setReg(ctx, 4, quads);

            // one side of a point: pushed by `push` (subtracted from the point for the first side, added for
            // the second), the colours / texture coordinates from the paint's fields at `colour` / `uv`
            auto side = [&](uint32_t point, float push, bool inward, uint32_t colour, uint32_t colourStep, uint32_t uv,
                            uint32_t uvStep) {
                const float pushX = mul_s(ldf(point + 0xCu), push), pushY = mul_s(ldf(point + 0x10u), push);
                const float x = inward ? sub_s(ldf(point + 4u), pushX) : add_s(ldf(point + 4u), pushX);
                stf(vertexAt, x);
                const float y = inward ? sub_s(ldf(point + 8u), pushY) : add_s(ldf(point + 8u), pushY);
                stf(vertexAt + 4u, y);
                stf(vertexAt + 8u, depth);
                ctx->f[0] = pushY;
                if (g.ld32(paint + 0x64u) & 1u)
                {
                    float c[4];
                    for (uint32_t k = 0; k < 4u; ++k)
                        c[k] = mul_s(ldf(paint + colourStep + 4u * k), mul_s(ldf(point + 0x14u), invLength));
                    for (uint32_t k = 0; k < 4u; ++k)
                        c[k] = add_s(ldf(paint + colour + 4u * k), c[k]);
                    for (uint32_t k = 0; k < 4u; ++k)
                        g.st8(prelitAt + k, static_cast<uint8_t>(cvtws(c[k])));
                    ctx->f[0] = c[3];
                }
                else
                    for (uint32_t k = 0; k < 4u; ++k)
                        g.st8(prelitAt + k, 0xFFu);
                prelitAt += 4u;
                g.st32(at(0x6C), prelitAt);
                if (g.ld32(paint + 0x64u) & 2u)
                {
                    const float s = mul_s(ldf(paint + uvStep), mul_s(ldf(point + 0x14u), invLength));
                    const float t = mul_s(ldf(paint + uvStep + 4u), mul_s(ldf(point + 0x14u), invLength));
                    ctx->f[0] = add_s(ldf(paint + uv + 4u), t);
                    stf(uvAt, add_s(ldf(paint + uv), s));
                    stf(uvAt + 4u, ctx->f[0]);
                    uvAt += 8u;
                    g.st32(at(0x70), uvAt);
                }
                vertexAt += 12u;
                g.st32(at(0x68), vertexAt);
            };
            uint32_t point = points;
            for (uint32_t i = 0; i < n; ++i, point += 0x18u)
            {
                side(point, add_s(halfWidth, offset), true, 0x00u, 0x18u, 0x10u, 0x28u);
                side(point, sub_s(halfWidth, offset), false, 0x30u, 0x48u, 0x40u, 0x58u);
                g.st32(at(0x5C), i + 1u);
            }
            if (n != 0)
            {
                setReg(ctx, 4, point + 0x14u);
                setReg(ctx, 5, prelitAt);
                setReg(ctx, 6, vertexAt);
                setReg(ctx, 7, uvAt);
            }
            const uint32_t next = base + n * 2u;
            g.st32(at(0x78), next);
            g.st32(at(0x5C), 0);

            // the quads: (A, A+1, A+2) and (A+1, A+3, A+2), A = base + 2q
            for (uint32_t q = 0; q < quads; ++q)
            {
                const uint32_t a = base + 2u * q;
                call(rdram, ctx, runtime, 0x2564C0u,
                     {geometry, triangleAt, a & 0xFFFFu, (a + 1u) & 0xFFFFu, (a + 2u) & 0xFFFFu});
                call(rdram, ctx, runtime, 0x2564D8u, {geometry, triangleAt, material});
                call(rdram, ctx, runtime, 0x2564C0u,
                     {geometry, triangleAt + 8u, (a + 1u) & 0xFFFFu, (a + 3u) & 0xFFFFu, (a + 2u) & 0xFFFFu});
                call(rdram, ctx, runtime, 0x2564D8u, {geometry, triangleAt + 8u, material});
                triangleAt += 0x10u;
                g.st32(at(0x54), triangleAt);
                g.st32(at(0x5C), q + 1u);
            }
            if (quads > 1u)
            {
                setReg(ctx, 4, base + 2u * quads + 1u);
                setReg(ctx, 5, quads);
            }
            base = next;
            contour = g.ld32(contour + 0x14u);
        } while (contour != g.ld32(shape + 0x14u));
    }

    call(rdram, ctx, runtime, 0x257D20u, {g.ld32(at(0x58))});
    g.st32(vertexCountAt, g.ld32(vertexCountAt) + vertices);
    g.st32(triangleCountAt, g.ld32(triangleCountAt) + triangles);
    return ret(ctx, shape);
}
} // namespace fn_0028fe18

// ===== 0x2906A8 PassTo308BE0 (was 002906a8_PassTo308BE0.cpp) =====
// 0x2906A8 PassTo308BE0(...): calls 0x308BE0 with the same arguments and returns what it returns (its own stack frame
// only, so not a plain jump).
#include "ps2x_decomp.h"
namespace fn_002906a8 {
PS2X_DECOMP(0x2906A8, PassTo308BE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x308BE0u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002906a8

// ===== 0x2906C8 TextObjectSetText (was 002906c8_TextObjectSetText.cpp) =====
// 0x2906C8 (object, text): gives the text object its own copy of text (pointer at +0, length at +8). When the font
// info (object +0x10, its +4) says (0x28FDE0) the text is two bytes a character, the length is 2 for each pair
// before the first 00 00 pair and length + 2 bytes are copied (0x1D7F70 memcpy); else the length is strlen and
// length + 1 bytes are copied (RwEngineInstance strcpy +0xCC). The buffer comes from RwEngineInstance malloc
// (+0x108, hint 0x301A7) and is stored even when 0; then 0 is returned and the length is left alone. Returns the object.
#include "ps2x_decomp.h"
namespace fn_002906c8 {
PS2X_DECOMP(0x2906C8, TextObjectSetText, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t object = arg(ctx, 0), text = arg(ctx, 1);
    const bool wide = call(rdram, ctx, runtime, 0x28FDE0u, {g.ld32(g.ld32(object + 0x10u) + 4u)}) != 0;
    if (wide)
    {
        uint32_t length = 0;
        while (g.ld8(text + length) != 0 || g.ld8(text + length + 1u) != 0)
            length += 2;
        setReg(ctx, 3, kEngine);
        const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {length + 2u, 0x301A7u});
        g.st32(object, buffer);
        if (buffer == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x1D7F70u, {buffer, text, length + 2u});
        g.st32(object + 8u, length);
        return ret(ctx, object);
    }
    const uint32_t length = call(rdram, ctx, runtime, g.ld32(kEngine + 0xF4u), {text});
    const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {length + 1u, 0x301A7u});
    g.st32(object, buffer);
    if (buffer == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, g.ld32(kEngine + 0xCCu), {buffer, text});
    g.st32(object + 8u, length);
    return ret(ctx, object);
}
} // namespace fn_002906c8

// ===== 0x2907F8 UpdateObjectMatrix (was 002907f8_UpdateObjectMatrix.cpp) =====
// 0x2907F8 UpdateObjectMatrix(object): when the object's flags +8 have bit 2 and not bit 24: clears 8 bytes at
// sp + 0x60; with bit 1 set it builds the matrix from +0x10 (0x287570), copies the 64-byte result of 0x287920 to
// +0x50 and clears bit 1, otherwise it loads +0x50 (0x287850). Then for the part at +0xB4 it copies its four 16-byte
// rows (+0x30, +0x48, +0x18, +0) to the stack, calls 0x28E9A8(part, &rows..., the 32 bytes at +0x90 / +0xA0),
// 0x28FDB8(object[0xC0][4], object[0xB0], sp + 0x60, part, f12 = the float at +0xBC) and 0x287818(), and copies
// the rows back. Returns the object.
// PS2RECOMP-QUIRK: the float at +0xBC is passed in f12.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002907f8 {
PS2X_DECOMP(0x2907F8, UpdateObjectMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // +0 / +0x10 the +0x90 / +0xA0 quads, +0x20-0x5F the rows, +0x60 8 cleared bytes
    const uint32_t object = arg(ctx, 0);
    const uint32_t cleared = stackFrame.at(0x60);
    // lq / sq ignore the low four address bits; ldl / ldr and sdl / sdr move unaligned bytes
    auto copyQuad = [&](uint32_t to, uint32_t from) {
        const uint64_t low = g.ld64(from & ~0xFu), high = g.ld64((from & ~0xFu) + 8u);
        g.st64(to & ~0xFu, low);
        g.st64((to & ~0xFu) + 8u, high);
    };
    auto load64 = [&](uint32_t from) {
        uint64_t value = 0;
        for (uint32_t b = 0; b < 8; ++b)
            value |= static_cast<uint64_t>(g.ld8(from + b)) << (8 * b);
        return value;
    };
    auto copy16 = [&](uint32_t to, uint32_t from) {
        for (uint32_t b = 0; b < 16; ++b)
            g.st8(to + b, g.ld8(from + b));
    };

    if ((g.ld32(object + 8u) & 0x01000004u) != 4)
        return ret(ctx, object);
    call(rdram, ctx, runtime, 0x3124F4u, {cleared, 0, 8});
    if (g.ld32(object + 8u) & 2u)
    {
        call(rdram, ctx, runtime, 0x287570u, {object + 0x10u});
        const uint32_t matrix = call(rdram, ctx, runtime, 0x287920u);
        const uint32_t flags = g.ld32(object + 8u);
        for (uint32_t q = 0; q < 0x40u; q += 0x10u)
            copyQuad(object + 0x50u + q, matrix + q);
        g.st32(object + 8u, flags & ~2u);
    }
    else
        call(rdram, ctx, runtime, 0x287850u, {object + 0x50u});

    copyQuad(stackFrame.at(0), object + 0x90u);
    copyQuad(stackFrame.at(0x10), object + 0xA0u);
    const uint32_t part = g.ld32(object + 0xB4u);
    constexpr uint32_t kRows[4] = {0x30u, 0x48u, 0x18u, 0x0u};
    for (uint32_t i = 0; i < 4; ++i)
        copy16(stackFrame.at(0x20u + i * 0x10u), part + kRows[i]);
    setReg64(ctx, 11, load64(part + 0x50u)); // left in t3 by the row copy
    setReg(ctx, 8, stackFrame.at(0x50));
    setReg(ctx, 9, stackFrame.at(0));
    setReg(ctx, 10, stackFrame.at(0x10));
    call(rdram, ctx, runtime, 0x28E9A8u,
         {part, stackFrame.at(0x20), stackFrame.at(0x30), stackFrame.at(0x40)});
    ctx->f[12] = fbits(g.ld32(object + 0xBCu));
    call(rdram, ctx, runtime, 0x28FDB8u,
         {g.ld32(g.ld32(object + 0xC0u) + 4u), g.ld32(object + 0xB0u), cleared, part});
    call(rdram, ctx, runtime, 0x287818u);
    for (uint32_t i = 0; i < 4; ++i)
        copy16(part + kRows[i], stackFrame.at(0x20u + i * 0x10u));
    return ret(ctx, object);
}
} // namespace fn_002907f8

// ===== 0x290A10 TextObjectStreamRead (was 00290a10_TextObjectStreamRead.cpp) =====
// 0x290A10 TextObjectStreamRead(object, stream): reads a text object's strings and settings (RwStreamRead 0x24D518):
// the text's length and a float (each 4 bytes; a short read gives 0), the text (length + 1 bytes into a buffer of
// length + 3 from RwMalloc, RwEngineInstance +0x108, hint 0x101A7; the two bytes after it set to 0), the font name's
// length and, when it is not 0, the name (length + 1 bytes, its own buffer). Then flag 1 of +8 is cleared, +0xBC =
// 1.0, +0xB4 = a new object (0x28EF68), the font is set from the name (0x290E20; failing reports error 0x190 with
// plugin 0, 0x24A120 / 0x24A068, and sets flag 0x1000000) and the text given (0x2906C8; failing releases +0xB4 with
// 0x28F030 and gives 0). Last the chunk 0x1A2 is found (0x249C28) and +0xB4 read from it (0x28F370), and +0xBC =
// the float. Both buffers are freed (RwEngineInstance +0x10C) on every way out after they were made. Returns the
// object, or 0.
// PS2RECOMP-QUIRK: none of its own (f0 = 1.0 / the float where the game loads them).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00290a10 {
PS2X_DECOMP(0x290A10, TextObjectStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xC0); // the game's stack frame: the error record at +0, the read words at +0x10..+0x20
    constexpr uint32_t kMalloc = 0x7310D0u, kFree = 0x7310D4u; // RwEngineInstance (0x730FC8) +0x108 / +0x10C
    constexpr uint32_t kHint = 0x101A7u;
    const uint32_t object = arg(ctx, 0), stream = arg(ctx, 1);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int r, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int r, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[r], q, 16);
    };
    constexpr struct { uint32_t offset; int r; } kSaved[] = {{0xA0, 17}, {0x80, 19}, {0xB0, 16}, {0x60, 21},
                                                             {0x90, 18}, {0x70, 20}, {0x50, 22}, {0x40, 23}};
    for (const auto &s : kSaved)
        saveRegister(s.offset, s.r, true);
    saveRegister(0x30, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &s : kSaved)
            loadRegister(s.offset, s.r, true);
        loadRegister(0x30, 31, false);
        return ret(ctx, value);
    };
    const uint32_t lengthAt = stackFrame.at(0x10), realAt = stackFrame.at(0x14), fontLengthAt = stackFrame.at(0x18);
    auto read = [&](uint32_t to, uint32_t size) { return call(rdram, ctx, runtime, 0x24D518u, {stream, to, size}); };
    auto release = [&](uint32_t buffer) { call(rdram, ctx, runtime, g.ld32(kFree), {buffer}); };

    const uint32_t got = read(lengthAt, 4);
    if (got != 4)
        return finish(0);
    if (read(realAt, 4) != got)
        return finish(0);
    const uint32_t text = call(rdram, ctx, runtime, g.ld32(kMalloc), {g.ld32(lengthAt) + 3u, kHint});
    setReg(ctx, 6, g.ld32(lengthAt));
    if (text == 0)
    {
        release(text);
        return finish(0);
    }
    if (read(text, g.ld32(lengthAt) + 1u) != g.ld32(lengthAt) + 1u || read(fontLengthAt, 4) != got)
    {
        release(text);
        return finish(0);
    }
    g.st8(g.ld32(lengthAt) + text + 1u, 0);
    g.st8(g.ld32(lengthAt) + text + 2u, 0);

    // the font name (none when its length is 0)
    uint32_t font = 0;
    bool fontRead = true;
    setReg(ctx, 4, g.ld32(fontLengthAt));
    if (g.ld32(fontLengthAt) != 0)
    {
        font = call(rdram, ctx, runtime, g.ld32(kMalloc), {g.ld32(fontLengthAt) + 1u, kHint});
        setReg(ctx, 6, g.ld32(fontLengthAt));
        fontRead = font != 0 && read(font, g.ld32(fontLengthAt) + 1u) == g.ld32(fontLengthAt) + 1u;
    }
    auto releaseBoth = [&]() {
        release(font);
        release(text);
    };
    if (!fontRead)
    {
        releaseBoth();
        return finish(0);
    }

    g.st32(object + 8u, g.ld32(object + 8u) & ~1u);
    ctx->f[0] = 1.0f;
    g.st32(object + 0xBCu, std::bit_cast<uint32_t>(ctx->f[0]));
    const uint32_t made = call(rdram, ctx, runtime, 0x28EF68u);
    g.st32(object + 0xB4u, made);
    uint32_t result = 0;
    if (made != 0)
    {
        if (call(rdram, ctx, runtime, 0x290E20u, {object, font}) == 0)
        {
            g.st32(stackFrame.at(0), 0x190u);
            const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {0});
            g.st32(stackFrame.at(4), code);
            call(rdram, ctx, runtime, 0x24A068u, {stackFrame.at(0)});
            g.st32(object + 8u, g.ld32(object + 8u) | 0x1000000u);
        }
        setReg(ctx, 4, object + 0xB0u);
        if (text == 0) // (not reached: the text was made above)
        {
            g.st32(object + 0xB0u, 0);
            g.st32(object + 0xB8u, 0);
            result = object;
        }
        else if (call(rdram, ctx, runtime, 0x2906C8u, {object + 0xB0u, text}) != 0)
            result = object;
        else
            call(rdram, ctx, runtime, 0x28F030u, {g.ld32(object + 0xB4u)});
    }
    setReg(ctx, 4, stream);
    if (result == 0)
    {
        releaseBoth();
        return finish(0);
    }
    if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x1A2u, stackFrame.at(0x1C), stackFrame.at(0x20)}) == 0)
    {
        releaseBoth();
        return finish(0);
    }
    const uint32_t ok = call(rdram, ctx, runtime, 0x28F370u, {g.ld32(object + 0xB4u), stream});
    ctx->f[0] = std::bit_cast<float>(g.ld32(realAt));
    if (ok == 0)
    {
        releaseBoth();
        return finish(0);
    }
    g.st32(object + 0xBCu, std::bit_cast<uint32_t>(ctx->f[0]));
    releaseBoth();
    return finish(object);
}
} // namespace fn_00290a10

// ===== 0x290CA8 WriteNamedEntry290CA8 (was 00290ca8_WriteNamedEntry290CA8.cpp) =====
// 0x290CA8 WriteNamedEntry290CA8(obj, stream) (RenderWare stream write): after 0x2896E8(obj, stream) succeeds, writes
// the name length (+0xB0; counted in 2-byte units up to a 0 pair when 0x28FDE0(the +0xC0 record's +4) says it is
// wide, else the strlen hook), the float +0xBC, the name with its 0, then the length of the +0xC0 record's name (0
// without a record) and that name with its 0 (0x249E08 / 0x24D6A8), and lets 0x28EBF0(+0xB4, stream) finish.
// Returns obj, or NULL when a step fails.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00290ca8 {
PS2X_DECOMP(0x290CA8, WriteNamedEntry290CA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16); // s0 (sq)
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16); // s1 (sq)
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1), length = frame.at(0), strlenHook = rw_engine::kGlobals + 0xF4u;
    if (call(rdram, ctx, runtime, 0x2896E8u, {obj, stream}) == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x28FDE0u, {g.ld32(g.ld32(obj + 0xC0u) + 4u)}) != 0)
    {
        uint32_t bytes = 0, p = g.ld32(obj + 0xB0u);
        while (g.ld8(p) != 0 || g.ld8(p + 1u) != 0)
        {
            bytes += 2;
            p += 2;
        }
        setReg(ctx, 3, p + 2u);
        setReg(ctx, 2, 0);
        setReg(ctx, 4, bytes);
        g.st32(length, bytes);
    }
    else
        g.st32(length, call(rdram, ctx, runtime, g.ld32(strlenHook), {g.ld32(obj + 0xB0u)}));
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, length, 4}) == 0)
        return ret(ctx, 0);
    const float scale = g.ldf(obj + 0xBCu);
    ctx->f[0] = scale;
    g.stf(length + 4u, scale);
    const uint32_t okScale = call(rdram, ctx, runtime, 0x24D6A8u, {stream, length + 4u, 4});
    setReg(ctx, 6, g.ld32(length)); // the branch's delay slot
    if (okScale == 0)
        return ret(ctx, 0);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(obj + 0xB0u), g.ld32(length) + 1u}) == 0)
        return ret(ctx, 0);
    const uint32_t record = g.ld32(obj + 0xC0u);
    g.st32(length, record != 0 ? call(rdram, ctx, runtime, g.ld32(strlenHook), {g.ld32(record)}) : 0u);
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, length, 4}) == 0)
        return ret(ctx, 0);
    const uint32_t record2 = g.ld32(obj + 0xC0u);
    setReg(ctx, 5, record2);
    setReg(ctx, 6, g.ld32(length)); // the branch's delay slot
    if (record2 != 0 && call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(record2), g.ld32(length) + 1u}) == 0)
        return ret(ctx, 0);
    const uint32_t ok = call(rdram, ctx, runtime, 0x28EBF0u, {g.ld32(obj + 0xB4u), stream});
    return ret(ctx, ok != 0 ? obj : 0u);
}
} // namespace fn_00290ca8

// ===== 0x290E20 Set0C0From28FC48 (was 00290e20_Set0C0From28FC48.cpp) =====
// 0x290E20 Set0C0From28FC48(obj, x): obj+0xC0 = 0x28FC48(x); returns obj when that is non-zero, else NULL.
#include "ps2x_decomp.h"
namespace fn_00290e20 {
PS2X_DECOMP(0x290E20, Set0C0From28FC48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x28FC48u);
    const uint64_t got = reg64(ctx, 2);
    setReg64(ctx, 3, got);
    g.st32(obj + 0xC0u, static_cast<uint32_t>(got));
    return ret(ctx, got != 0 ? obj : 0u);
}
} // namespace fn_00290e20

// ===== 0x290E70 FreeChannelBuffers (was 00290e70_FreeChannelBuffers.cpp) =====
// 0x290E70 FreeChannelBuffers(channel): frees channel->buffer (+0xB0) with RwFree when set; then, when channel->part
// (+0xB4) is set, returns 0x28F030(part), else 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00290e70 {
PS2X_DECOMP(0x290E70, FreeChannelBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t channel = arg(ctx, 0);
    const uint32_t buffer = g.ld32(channel + 0xB0u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree);
    }
    const uint32_t part = g.ld32(channel + 0xB4u);
    if (part == 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, 0x28F030u, {part});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_00290e70

// ===== 0x290ED0 TextObjectStreamSize (was 00290ed0_TextObjectStreamSize.cpp) =====
// 0x290ED0 TextObjectStreamSize(object): the stream size of a type-4 (text) object: the base size (0x2896C8) + 8,
// plus its text (+0xB0) when it has one: with a font (+0xC0) whose +4 says (0x28FDE0) the text is two bytes a
// character, 2 for each pair whose first byte is set (a pair 00 xx is skipped without counting, 00 00 ends it), else
// strlen (RwEngineInstance +0xF4); plus 5, plus strlen of the font's name (font +0) when there is one; plus 1.
#include "ps2x_decomp.h"
namespace fn_00290ed0 {
PS2X_DECOMP(0x290ED0, TextObjectStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kStrlen = 0x7310BCu; // RwEngineInstance +0xF4
    const uint32_t object = arg(ctx, 0);
    uint32_t size = call(rdram, ctx, runtime, 0x2896C8u, {object}) + 8u;
    const uint32_t text = g.ld32(object + 0xB0u);
    if (text != 0)
    {
        const uint32_t fontInfo = g.ld32(g.ld32(object + 0xC0u) + 4u);
        bool wide = false;
        if (fontInfo != 0)
        {
            setReg(ctx, 3, 0x730000u);
            wide = call(rdram, ctx, runtime, 0x28FDE0u, {fontInfo}) != 0;
        }
        if (wide)
        {
            uint32_t bytes = 0, p = text;
            for (;; p += 2)
            {
                if (g.ld8(p) != 0)
                    bytes += 2;
                else if (g.ld8(p + 1u) == 0)
                    break;
            }
            setReg(ctx, 4, bytes);
            size += bytes;
        }
        else
            size += call(rdram, ctx, runtime, g.ld32(kStrlen), {text});
    }
    size += 5;
    const uint32_t font = g.ld32(object + 0xC0u);
    if (font != 0 && g.ld32(font) != 0)
    {
        setReg(ctx, 3, 0x730000u);
        size += call(rdram, ctx, runtime, g.ld32(kStrlen), {g.ld32(font)});
    }
    return ret(ctx, size + 1u);
}
} // namespace fn_00290ed0

// ===== 0x290FA8 SphereTouchesTriangle (was 00290fa8_SphereTouchesTriangle.cpp) =====
// 0x290FA8 SphereTouchesTriangle(sphere, v0, v1, v2, normal, distance): 1 if the sphere {centre +0, radius +0xC}
// touches the triangle v0 v1 v2, else 0. With A, B, C the corners less the centre (on the stack at +0 / +0x10 /
// +0x20): 0 at once when on some axis all three lie beyond the radius on one side (sign bits of the floats, then the
// signs of A - r ... or A + r ...). Otherwise the triangle's unit normal ((v1 - v0) x (v2 - v0)) goes to normal (0 for
// a degenerate triangle), and it is 0 when the plane is more than the radius away (n . A outside [-r, r]); -(n . A)
// goes to *distance. Then 1 when a corner lies inside the sphere; 0 when the nearest corner P has P . Q above |P|^2
// for both other corners Q; and for each edge (A-B, B-C, C-A; X the closest point of its line to the centre) 0 when
// |X|^2 is above r^2 and the third corner lies beyond X's plane. Else 1.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s, sub.s / add.s / mul.s / div.s / sqrt.s / neg.s as in the game (f0 at each exit).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00290fa8 {
PS2X_DECOMP(0x290FA8, SphereTouchesTriangle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70);
    const uint32_t sphere = arg(ctx, 0), p0 = arg(ctx, 1), p1 = arg(ctx, 2), p2 = arg(ctx, 3);
    const uint32_t normal = arg(ctx, 4), distance = arg(ctx, 5);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto bits = [](float v) { return static_cast<int32_t>(std::bit_cast<uint32_t>(v)); };
    float &f0 = ctx->f[0];
    struct Vec { float x, y, z; };
    auto load = [&](uint32_t at) { return Vec{ldf(at), ldf(at + 4u), ldf(at + 8u)}; };
    auto store = [&](uint32_t at, const Vec &v) {
        stf(at, v.x);
        stf(at + 4u, v.y);
        stf(at + 8u, v.z);
    };
    auto dot = [](const Vec &p, const Vec &q) { return add_s(add_s(mul_s(p.x, q.x), mul_s(p.y, q.y)), mul_s(p.z, q.z)); };

    // the corners less the centre: A (+0), B (+0x10), C (+0x20)
    const Vec centre = load(sphere);
    auto relative = [&](uint32_t p) {
        return Vec{sub_s(ldf(p), centre.x), sub_s(ldf(p + 4u), centre.y), sub_s(ldf(p + 8u), centre.z)};
    };
    const uint32_t aAt = stackFrame.at(0), bAt = stackFrame.at(0x10), cAt = stackFrame.at(0x20);
    const Vec a = relative(p0), b = relative(p1), c = relative(p2);
    store(aAt, a);
    store(bAt, b);
    store(cAt, c);
    f0 = c.z;

    // per axis: are all three corners beyond the radius on one side?
    for (uint32_t k = 0; k < 3u; ++k)
    {
        const float va = ldf(aAt + 4u * k), vb = ldf(bAt + 4u * k), vc = ldf(cAt + 4u * k);
        const int32_t signs = (bits(va) >> 31) + (bits(vb) >> 31) + (bits(vc) >> 31);
        if (signs == 0) // all at or above 0: all still so less the radius?
        {
            f0 = ldf(sphere + 0xCu);
            if ((bits(sub_s(va, f0)) | bits(sub_s(vb, f0)) | bits(sub_s(vc, f0))) >= 0)
                return ret(ctx, 0);
        }
        else if (signs == -3) // all below 0: all still so plus the radius?
        {
            f0 = ldf(sphere + 0xCu);
            if ((bits(add_s(va, f0)) & bits(add_s(vb, f0)) & bits(add_s(vc, f0))) < 0)
                return ret(ctx, 0);
        }
    }

    // the unit normal
    const Vec v0 = load(p0), v1 = load(p1), v2 = load(p2);
    const Vec edge1{sub_s(v1.x, v0.x), sub_s(v1.y, v0.y), sub_s(v1.z, v0.z)};
    const Vec edge2{sub_s(v2.x, v0.x), sub_s(v2.y, v0.y), sub_s(v2.z, v0.z)};
    store(stackFrame.at(0x50), edge1);
    store(stackFrame.at(0x60), edge2);
    Vec n{sub_s(mul_s(edge1.y, edge2.z), mul_s(edge1.z, edge2.y)),
          sub_s(mul_s(edge1.z, edge2.x), mul_s(edge1.x, edge2.z)),
          sub_s(mul_s(edge1.x, edge2.y), mul_s(edge1.y, edge2.x))};
    store(normal, n);
    f0 = add_s(add_s(mul_s(n.x, n.x), mul_s(n.y, n.y)), mul_s(n.z, n.z));
    if (le_s(f0, 0.0f))
        return ret(ctx, 0);
    const float length = sqrt_s(f0);
    const float scale = lt_s(0.0f, length) ? div_s(1.0f, length) : length;
    n = Vec{mul_s(ldf(normal), scale), mul_s(ldf(normal + 4u), scale), mul_s(ldf(normal + 8u), scale)};
    store(normal, n);
    f0 = n.x;

    // the plane's distance from the centre
    const float radius = ldf(sphere + 0xCu);
    f0 = dot(a, n);
    if (lt_s(f0, neg_s(radius)) || lt_s(radius, f0))
        return ret(ctx, 0);
    stf(distance, neg_s(f0));

    // a corner inside the sphere?
    auto squares = [](const Vec &v) { return add_s(mul_s(v.x, v.x), mul_s(v.y, v.y)); };
    f0 = ldf(sphere + 0xCu);
    const float radius2 = mul_s(f0, f0);
    const float a2 = add_s(squares(a), mul_s(a.z, a.z));
    stf(stackFrame.at(0x40), a2);
    if (le_s(a2, radius2))
        return ret(ctx, 1);
    f0 = squares(b);
    const float b2 = add_s(f0, mul_s(b.z, b.z));
    stf(stackFrame.at(0x44), b2);
    if (le_s(b2, radius2))
        return ret(ctx, 1);
    f0 = squares(c);
    const float c2 = add_s(f0, mul_s(c.z, c.z));
    stf(stackFrame.at(0x48), c2);
    if (le_s(c2, radius2))
        return ret(ctx, 1);

    // the nearest corner P: is all of the triangle beyond the plane through it?
    auto beyond = [&](const Vec &p, float p2, const Vec &q, const Vec &r) {
        f0 = dot(p, q);
        if (!lt_s(p2, f0))
            return false;
        f0 = dot(p, r);
        return lt_s(p2, f0);
    };
    bool away;
    if (lt_s(a2, b2))
        away = lt_s(c2, a2) ? beyond(c, c2, a, b) : beyond(a, a2, b, c);
    else
        away = lt_s(c2, b2) ? beyond(c, c2, a, b) : beyond(b, b2, a, c);
    if (away)
        return ret(ctx, 0);

    // each edge's line: its closest point X to the centre; is the third corner beyond X's plane?
    auto edgeAway = [&](const Vec &p, const Vec &q, const Vec &r) {
        const Vec e{sub_s(q.x, p.x), sub_s(q.y, p.y), sub_s(q.z, p.z)};
        store(stackFrame.at(0x30), e);
        const float t = div_s(add_s(add_s(mul_s(e.x, p.x), mul_s(e.y, p.y)), mul_s(e.z, p.z)),
                              add_s(add_s(mul_s(e.x, e.x), mul_s(e.y, e.y)), mul_s(e.z, e.z)));
        const Vec x{sub_s(p.x, mul_s(e.x, t)), sub_s(p.y, mul_s(e.y, t)), sub_s(p.z, mul_s(e.z, t))};
        store(stackFrame.at(0x40), x);
        f0 = squares(x);
        const float x2 = add_s(f0, mul_s(x.z, x.z));
        if (!lt_s(radius2, x2))
            return false;
        f0 = dot(x, r);
        return lt_s(x2, f0);
    };
    if (edgeAway(a, b, c) || edgeAway(b, c, a) || edgeAway(c, a, b))
        return ret(ctx, 0);
    return ret(ctx, 1);
}
} // namespace fn_00290fa8

// ===== 0x2917A8 BoxTriangleOverlap (was 002917a8_BoxTriangleOverlap.cpp) =====
// 0x2917A8 BoxTriangleOverlap(box, p0, p1, p2): 1 if the triangle p0 p1 p2 touches the box, else 0.
// box = { float max[3]; float min[3]; }. A leaf with a 0x100 byte stack frame (its scratch values only).
//   1. Outcodes: each corner gets bits for x > max.x (1), x < min.x (2), y (4, 8), z (0x10, 0x20).
//      A corner inside the box -> 1; all three outside one face -> 0.
//   2. Each edge whose two corners share no outside face is tested against the box faces it crosses (the
//      bits that differ). The test is the cross-multiplied form of "the point where the edge meets the face
//      plane lies inside that face" (no divide), with strict compares -> 1 on a hit.
//   3. Otherwise the box is tested against the triangle's plane (normal n = e1 x e2 from p0), then the box
//      diagonal that crosses that plane is tested against the triangle (both edges' sides) -> 1 or 0.
// f0 is left as the original leaves it (the last value it put there on the way out).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a product can differ and move a compare that is right on the edge.
#include "upper_fpu.h"
namespace fn_002917a8 {
namespace
{
    using namespace ps2x_decomp_fpu;

    struct Vec3
    {
        float x, y, z;
        float operator[](int i) const { return i == 0 ? x : i == 1 ? y : z; }
    };

    Vec3 loadVec(const ps2x_decomp::Guest &g, uint32_t a) { return {g.ldf(a), g.ldf(a + 4), g.ldf(a + 8)}; }
    Vec3 subVec(const Vec3 &a, const Vec3 &b) { return {sub_s(a.x, b.x), sub_s(a.y, b.y), sub_s(a.z, b.z)}; }

    enum : uint32_t { kAboveX = 1, kBelowX = 2, kAboveY = 4, kBelowY = 8, kAboveZ = 0x10, kBelowZ = 0x20 };

    // Outcode of p. As the original reads the box, f0 ends as the min of the last axis where p <= max
    // (it is unchanged on an axis where p is above the max).
    uint32_t outcode(const Vec3 &max, const Vec3 &min, const Vec3 &p, float &f0)
    {
        uint32_t code = 0;
        if (!le_s(p.x, max.x))
            code |= kAboveX;
        else if (f0 = min.x, lt_s(p.x, min.x))
            code |= kBelowX;
        if (!le_s(p.y, max.y))
            code |= kAboveY;
        else if (f0 = min.y, lt_s(p.y, min.y))
            code |= kBelowY;
        if (!le_s(p.z, max.z))
            code |= kAboveZ;
        else if (f0 = min.z, lt_s(p.z, min.z))
            code |= kBelowZ;
        return code;
    }

    // Does the edge from a (direction d) cross face plane A (q = a[A] - plane value) inside the face?
    // B and C are the other two axes; toMax / toMin = a - box max / min. Each compare is the
    // "where the edge meets the plane" coordinate against that face's edges, multiplied through by d[A].
    // On a hit f0 is the last product, toMin[C] * d[A].
    bool crossesFace(int A, float q, const Vec3 &d, const Vec3 &toMax, const Vec3 &toMin, float &f0)
    {
        const int B = (A + 1) % 3, C = (A + 2) % 3;
        const float dA = d[A];
        float s = mul_s(q, d[B]);
        float t = mul_s(toMax[B], dA);
        if (lt_s(dA, 0.0f))
        {
            if (!lt_s(s, t) || (t = mul_s(toMin[B], dA), !lt_s(t, s)))
                return false;
            s = mul_s(q, d[C]);
            if (t = mul_s(toMax[C], dA), !lt_s(s, t))
                return false;
            f0 = t = mul_s(toMin[C], dA);
            return lt_s(t, s);
        }
        if (!lt_s(t, s) || (t = mul_s(toMin[B], dA), !lt_s(s, t)))
            return false;
        s = mul_s(q, d[C]);
        if (t = mul_s(toMax[C], dA), !lt_s(t, s))
            return false;
        f0 = t = mul_s(toMin[C], dA);
        return lt_s(s, t);
    }

    // Tests the edge a -> b against every face whose outside bit is set in faces (x max, x min, y max, ...).
    bool edgeHitsBox(const Vec3 &max, const Vec3 &min, const Vec3 &a, const Vec3 &b, uint32_t faces, float &f0)
    {
        const Vec3 d = subVec(b, a), toMin = subVec(a, min), toMax = subVec(a, max);
        for (int axis = 0; axis < 3; ++axis)
        {
            if ((faces & (1u << (axis * 2))) && crossesFace(axis, toMax[axis], d, toMax, toMin, f0))
                return true;
            if ((faces & (2u << (axis * 2))) && crossesFace(axis, toMin[axis], d, toMax, toMin, f0))
                return true;
        }
        return false;
    }

    bool sameSign(float a, float b) { return static_cast<int32_t>(std::bit_cast<uint32_t>(a) ^ std::bit_cast<uint32_t>(b)) >= 0; }
}

PS2X_DECOMP(0x2917A8, BoxTriangleOverlap, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0);
    const Vec3 max = loadVec(g, box), min = loadVec(g, box + 0xC);
    const Vec3 p0 = loadVec(g, arg(ctx, 1)), p1 = loadVec(g, arg(ctx, 2)), p2 = loadVec(g, arg(ctx, 3));
    auto done = [&](float f0, uint32_t result) { ctx->f[0] = f0; ret(ctx, result); };

    // 1. corners
    float f0 = max.z;
    const uint32_t code0 = outcode(max, min, p0, f0);
    f0 = le_s(p0.z, max.z) ? min.z : max.z; // p0's test reloads max.z for the z axis
    if (code0 == 0)
        return done(f0, 1);
    f0 = max.x;
    const uint32_t code1 = outcode(max, min, p1, f0);
    if (code1 == 0)
        return done(f0, 1);
    const uint32_t code2 = outcode(max, min, p2, f0);
    if (code2 == 0)
        return done(f0, 1);
    if (code0 & code1 & code2)
        return done(f0, 0);

    // 2. edges
    if (!(code0 & code1) && edgeHitsBox(max, min, p0, p1, code0 ^ code1, f0))
        return done(f0, 1);
    if (!(code0 & code2) && edgeHitsBox(max, min, p0, p2, code0 ^ code2, f0))
        return done(f0, 1);
    if (!(code1 & code2) && edgeHitsBox(max, min, p1, p2, code1 ^ code2, f0))
        return done(f0, 1);

    // 3. the triangle's plane: the box corner c on the negative side of n (per axis), and the diagonal ext
    // from it to the opposite corner (x always starts at min.x; y / z start at min when n's sign matches n.x)
    const Vec3 e1 = subVec(p1, p0), e2 = subVec(p2, p0);
    const Vec3 n = {sub_s(mul_s(e1.y, e2.z), mul_s(e1.z, e2.y)), sub_s(mul_s(e1.z, e2.x), mul_s(e1.x, e2.z)),
                    sub_s(mul_s(e1.x, e2.y), mul_s(e1.y, e2.x))};
    const bool yFromMin = sameSign(n.x, n.y), zFromMin = sameSign(n.x, n.z);
    const float cy = yFromMin ? min.y : max.y, oy = yFromMin ? max.y : min.y;
    const float cz = zFromMin ? min.z : max.z, oz = zFromMin ? max.z : min.z;
    const Vec3 c = {sub_s(min.x, p0.x), sub_s(cy, p0.y), sub_s(cz, p0.z)}; // corner, from p0
    const Vec3 ext = {sub_s(max.x, min.x), sub_s(oy, cy), sub_s(oz, cz)};
    const float extN = add_s(add_s(mul_s(ext.x, n.x), mul_s(ext.y, n.y)), mul_s(ext.z, n.z));
    const float cornerN = add_s(add_s(mul_s(c.x, n.x), mul_s(c.y, n.y)), mul_s(c.z, n.z));
    const float lim = neg_s(extN);
    // the plane must lie between the corner and the opposite corner: strictly, on the side extN points
    const bool down = lt_s(lim, 0.0f);
    auto inside = [&](float v) { return down ? lt_s(v, 0.0f) && lt_s(lim, v) : lt_s(0.0f, v) && lt_s(v, lim); };
    if (!inside(cornerN))
        return done(extN, 0);
    // w = c x ext; the diagonal meets the plane inside the triangle when both edge terms and their sum are
    // inside (0, lim) the same way (barycentric coordinates times extN)
    const Vec3 w = {sub_s(mul_s(c.y, ext.z), mul_s(c.z, ext.y)), sub_s(mul_s(c.z, ext.x), mul_s(c.x, ext.z)),
                    sub_s(mul_s(c.x, ext.y), mul_s(c.y, ext.x))};
    const float e2z_wz = mul_s(e2.z, w.z);
    const float u = add_s(add_s(mul_s(e2.x, w.x), mul_s(e2.y, w.y)), e2z_wz);
    if (down ? !lt_s(u, 0.0f) : !lt_s(0.0f, u))
        return done(e2z_wz, 0);
    if (down ? !lt_s(lim, u) : !lt_s(u, lim))
        return done(e1.x, 0); // the original has already loaded e1.x (its branch delay slot)
    const float v = neg_s(add_s(add_s(mul_s(e1.x, w.x), mul_s(e1.y, w.y)), mul_s(e1.z, w.z)));
    if (down ? !lt_s(v, 0.0f) : !lt_s(0.0f, v))
        return done(v, 0);
    const float uv = add_s(u, v);
    return done(uv, (down ? lt_s(lim, uv) : lt_s(uv, lim)) ? 1 : 0);
}
} // namespace fn_002917a8

// ===== 0x292D20 ApplyAreaRatio (was 00292d20_ApplyAreaRatio.cpp) =====
// 0x292D20 ApplyAreaRatio(a, object): gets the current size (0x225908 into a {width, height} pair, from 0x225950),
// works out the ratio (width * height) / ((2 * +0x68) * (2 * +0x6C)) and hands it, with a, to every entry of the list
// from 0x22B070 through 0x22AC58(list, AreaRatioCallback 0x292DB0, data). Returns the last call's result (0 when
// there is no list), the ratio left in f0.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00292d20 {
PS2X_DECOMP(0x292D20, ApplyAreaRatio, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: the callback data is at its +0, the size at +0x20
    const uint32_t a = arg(ctx, 0), object = arg(ctx, 1);
    const uint32_t data = stackFrame.at(0), size = stackFrame.at(0x20);
    const uint32_t source = call(rdram, ctx, runtime, 0x225950u);
    call(rdram, ctx, runtime, 0x225908u, {size, source});
    const int32_t area = static_cast<int32_t>(g.ld32(size) * g.ld32(size + 4u));
    const float h2 = add_s(g.ldf(object + 0x6Cu), g.ldf(object + 0x6Cu));
    const float w2 = add_s(g.ldf(object + 0x68u), g.ldf(object + 0x68u));
    const float ratio = div_s(cvtsw(area), mul_s(w2, h2));
    g.st32(data, a);
    g.st32(data + 4u, 0);
    g.stf(data + 0x14u, ratio);
    ctx->f[0] = ratio;
    ctx->f[1] = mul_s(w2, h2);
    ctx->f[2] = h2;
    const uint32_t list = call(rdram, ctx, runtime, 0x22B070u);
    if (list == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x22AC58u, {list, 0x292DB0u, data});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00292d20

// ===== 0x292DB0 AreaRatioCallback (was 00292db0_AreaRatioCallback.cpp) =====
// 0x292DB0 AreaRatioCallback(entry, data): ApplyAreaRatio's callback: records the entry in data (+8, with +0xC and
// +0x10 cleared), lets 0x255168(data->0, 0x292E58, data) add up +0xC (a total) and +0x10 (a count), and when the count
// is above 0 passes -log2(total / count) (0x308E78 is the natural log: ln(x) / ln(2)) to 0x231600(entry). Returns the
// entry.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00292db0 {
PS2X_DECOMP(0x292DB0, AreaRatioCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t entry = arg(ctx, 0), data = arg(ctx, 1);
    const float savedF20 = ctx->f[20];
    g.st32(data + 8u, entry);
    g.st32(data + 0xCu, 0);
    g.st32(data + 0x10u, 0);
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(data), 0x292E58u, data});
    const int32_t count = static_cast<int32_t>(g.ld32(data + 0x10u));
    if (count <= 0)
        return ret(ctx, entry);
    const float countF = cvtsw(count);
    ctx->f[0] = countF;
    ctx->f[12] = div_s(g.ldf(data + 0xCu), countF);
    call(rdram, ctx, runtime, 0x308E78u);
    ctx->f[20] = ctx->f[0];
    ctx->f[12] = 2.0f;
    call(rdram, ctx, runtime, 0x308E78u);
    const float exponent = div_s(ctx->f[20], ctx->f[0]);
    ctx->f[20] = exponent;
    ctx->f[12] = neg_s(exponent);
    call(rdram, ctx, runtime, 0x231600u, {entry});
    ctx->f[20] = savedF20;
    return ret(ctx, entry);
}
} // namespace fn_00292db0
