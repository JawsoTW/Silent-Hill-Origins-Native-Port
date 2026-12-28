// Hand-written game functions 0x21AB30 to 0x220178 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x21AB30 ClearPair_RetObj
//   0x21AB40 DeletingDtor_21AB40
//   0x21AB68 FindOrAddPoint_21AB68
//   0x21ACA0 GetField4_21ACA0
//   0x21ACA8 Clear13880
//   0x21ACE8 DeletingDtor_21ACE8
//   0x21AD10 AddScaled16
//   0x21AD20 GetAt13880
//   0x21AD30 CloneRingList
//   0x21AE20 AddRecordToRing
//   0x21AEC8 CopyNth12Bytes
//   0x21AF08 ListNth10
//   0x21AF30 ClearPair_RetObj_21AF30
//   0x21AF40 DtorList21B318
//   0x21AFA8 PushFrontC
//   0x21AFD8 ListRemoveC
//   0x21B060 CopyGroupList_21B060
//   0x21B1B0 CountList0C
//   0x21B1E0 SortListByKey_21A130
//   0x21B2D8 Alloc5_5C02C0
//   0x21B318 CallHook7310E4_5C02C0
//   0x21B348 CallHook7310E0_5C02BC
//   0x21B378 CallHook7310E4_5C02BC
//   0x21B3A8 GetPluginCounter
//   0x21B420 InitCounter34
//   0x21B468 ClearWordAt_21B468
//   0x21B478 CopySlotAndAttach
//   0x21B4B8 ReleaseSlot21B798
//   0x21B500 ReadPointTable_21B500
//   0x21B670 WriteHeaderAndPairs
//   0x21B760 EntrySizeAt
//   0x21B788 Increment
//   0x21B798 ReleaseRef
//   0x21B7F0 RegisterPlugin1101
//   0x21B878 ComputeGeometryBounds_21B878
//   0x21BD90 InitHeapBlock
//   0x21BDA8 HeapAllocFirst
//   0x21BE38 HeapAllocLast
//   0x21BED0 HeapFree
//   0x21BFA8 HeapTotal
//   0x21BFD8 WalkToEnd_21BFD8
//   0x21C008 NewClear80_21C008
//   0x21C038 NewClear114_21C038
//   0x21C068 JpegAbort
//   0x21C0E0 DetachHandler4
//   0x21C120 DecompressOnepass_21C120
//   0x21C450 ConsumeData_21C450
//   0x21C6C8 DecompressData_21C6C8
//   0x21C918 SmoothingOk_21C918
//   0x21CA68 DecompressSmoothData_21CA68
//   0x21D2A0 InitCoefController_21D2A0
//   0x21D450 ResetPlayback1AC
//   0x21D4A0 PickStepper1AC
//   0x21D510 ReturnZero_21D510
//   0x21D518 BuildYccRgbTable_21D518
//   0x21D650 InitColorDeconverter_21D650
//   0x21D8C0 YccRgbConvert_21D8C0
//   0x21DA20 JpegNullConvert
//   0x21DAB8 Call2121D0From70
//   0x21DAE8 JpegGrayRgbConvert
//   0x21DB58 YcckCmykConvert_21DB58
//   0x21DCE0 DoNothing_21DCE0
//   0x21DCE8 StartPassIdct_21DCE8
//   0x21E088 InitState1C0
//   0x21E150 StartPassHuffDecoder_21E150
//   0x21E2F8 MakeDDerivedTbl_21E2F8
//   0x21E6D0 HuffDecode_21E6D0
//   0x21EAC0 DecodeMcu_21EAC0
//   0x21F7F0 CreateState1BC
//   0x21F860 FillBitBuffer_21F860
//   0x21FA08 MakeFunnyPointers_21FA08
//   0x21FB78 SetWraparoundPointers_21FB78
//   0x21FCA8 ProcessDataContextMain_21FCA8
//   0x21FF50 InitMainController_21FF50
//   0x220178 SetCodecMode

// ===== 0x21AB30 ClearPair_RetObj (was 0021ab30_ClearPair_RetObj.cpp) =====
// 0x21AB30 ClearPair_RetObj(obj): obj+0 = 0, obj+4 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_0021ab30 {
PS2X_DECOMP(0x21AB30, ClearPair_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0021ab30

// ===== 0x21AB40 DeletingDtor_21AB40 (was 0021ab40_DeletingDtor_21AB40.cpp) =====
// 0x21AB40 DeletingDtor_21AB40(obj, flags): frees obj (0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_0021ab40 {
PS2X_DECOMP(0x21AB40, DeletingDtor_21AB40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0021ab40

// ===== 0x21AB68 FindOrAddPoint_21AB68 (was 0021ab68_FindOrAddPoint_21AB68.cpp) =====
// 0x21AB68 FindOrAddPoint(list, pos, key f12): a point list {+0 first, +4 count} of nodes {+0 position (3 floats),
// +0xC key, +0x10 next, +0x14 index}. A node whose key is within 0.01 ((key - k)^2 < 1e-4) and whose position is
// within 0.001 (squared distance < 1e-6) is the answer. Otherwise a node comes from the pool at 0x5C02C4 (the
// allocator at 0x7310E0, (pool, 5)), gets the position, key and the next index, and goes at the front. Returns the
// node.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0021ab68 {
PS2X_DECOMP(0x21AB68, FindOrAddPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), pos = arg(ctx, 1);
    const float key = farg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const float kKeyNear = fbits(0x38D1B717u), kPosNear = fbits(0x358637BEu); // 1e-4, 1e-6

    // PS2RECOMP-QUIRK: sub.s / mul.s / add.s and c.lt.s go through the recompiler's FPU helpers.
    for (uint32_t node = g.ld32(list); node != 0; node = g.ld32(node + 0x10u))
    {
        const float dk = sub_s(key, g.ldf(node + 0xCu));
        if (!setCC(ctx, lt_s(mul_s(dk, dk), kKeyNear)))
            continue;
        const float dx = sub_s(g.ldf(pos), g.ldf(node));
        g.stf(frame.at(0), dx);
        const float dy = sub_s(g.ldf(pos + 4u), g.ldf(node + 4u));
        g.stf(frame.at(4), dy);
        const float nz = g.ldf(node + 8u);
        const float dz = sub_s(g.ldf(pos + 8u), nz);
        g.stf(frame.at(8), dz);
        const float d2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
        if (setCC(ctx, lt_s(d2, kPosNear)))
        {
            ctx->f[0] = nz;
            return ret(ctx, node);
        }
    }
    const uint32_t alloc = g.ld32(0x7310E0u);
    setReg(ctx, 2, alloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x5C0000u);
    const uint32_t node = call(rdram, ctx, runtime, alloc, {g.ld32(0x5C02C4u), 5u});
    g.stu64(node, g.ldu64(pos));
    g.st32(node + 8u, g.ld32(pos + 8u));
    g.stf(node + 0xCu, key);
    g.st32(node + 0x10u, g.ld32(list));
    g.st32(node + 0x14u, g.ld32(list + 4u));
    g.st32(list, node);
    g.st32(list + 4u, g.ld32(list + 4u) + 1u);
    ret(ctx, node);
}
} // namespace fn_0021ab68

// ===== 0x21ACA0 GetField4_21ACA0 (was 0021aca0_GetField4_21ACA0.cpp) =====
// 0x21ACA0 GetField4_21ACA0(obj): the word at +4 of the object.
#include "ps2x_decomp.h"
namespace fn_0021aca0 {
PS2X_DECOMP(0x21ACA0, GetField4_21ACA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 4));
}
} // namespace fn_0021aca0

// ===== 0x21ACA8 Clear13880 (was 0021aca8_Clear13880.cpp) =====
// 0x21ACA8 Clear13880(obj): memset(obj, 0, 0x13880), then the word at obj+0x13880 = 0 too; returns obj.
#include "ps2x_decomp.h"
namespace fn_0021aca8 {
PS2X_DECOMP(0x21ACA8, Clear13880, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x3124F4u, {arg(ctx, 0), 0u, 0x13880u});
    g.st32(static_cast<uint32_t>(obj) + 0x13880u, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0021aca8

// ===== 0x21ACE8 DeletingDtor_21ACE8 (was 0021ace8_DeletingDtor_21ACE8.cpp) =====
// 0x21ACE8 DeletingDtor_21ACE8(obj, flags): frees obj (0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_0021ace8 {
PS2X_DECOMP(0x21ACE8, DeletingDtor_21ACE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0021ace8

// ===== 0x21AD10 AddScaled16 (was 0021ad10_AddScaled16.cpp) =====
// 0x21AD10 AddScaled16(value, value2): a + b * 16.
#include "ps2x_decomp.h"
namespace fn_0021ad10 {
PS2X_DECOMP(0x21AD10, AddScaled16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, value + (value2 << 4));
}
} // namespace fn_0021ad10

// ===== 0x21AD20 GetAt13880 (was 0021ad20_GetAt13880.cpp) =====
// 0x21AD20 GetAt13880(value): the word at p + 0x13880.
#include "ps2x_decomp.h"
namespace fn_0021ad20 {
PS2X_DECOMP(0x21AD20, GetAt13880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + 0x13880));
}
} // namespace fn_0021ad20

// ===== 0x21AD30 CloneRingList (was 0021ad30_CloneRingList.cpp) =====
// 0x21AD30 CloneRingList(list): copies a list {+0, +4 first node, +8 count, +0x14} into a new header (0x21B2D8(list))
// with new nodes (0x21B348) holding each node's first 16 bytes (the first 8 copied unaligned, ldl/sdl), linked in a
// ring through +0x10 (the last node points back at the first). Returns the copy, or 0 when an allocation fails (the
// copy made so far stays).
#include "ps2x_decomp.h"
namespace fn_0021ad30 {
PS2X_DECOMP(0x21AD30, CloneRingList, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint32_t copy = call(rdram, ctx, runtime, 0x21B2D8u, {});
    if (copy == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(copy + 0x8u, g.ld32(list + 0x8u));
    g.st32(copy + 0x0u, g.ld32(list + 0x0u));
    g.st32(copy + 0x14u, g.ld32(list + 0x14u));
    uint32_t from = g.ld32(list + 0x4u), last = 0;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(list + 0x8u)); ++i, from = g.ld32(from + 0x10u))
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x21B348u, {});
        if (node == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint64_t head = g.ldu64(from);
        const uint32_t third = g.ld32(from + 0x8u); // both read before the stores, +0xC after them (as the game)
        g.stu64(node, head);
        g.st32(node + 0x8u, third);
        setReg(ctx, 4, third); // the copy goes through a0, where the next allocation still sees it
        g.st32(node + 0xCu, g.ld32(from + 0xCu));
        if (last == 0)
        {
            g.st32(copy + 0x4u, node);
            g.st32(node + 0x10u, node);
        }
        else
        {
            g.st32(node + 0x10u, g.ld32(last + 0x10u));
            g.st32(last + 0x10u, node);
        }
        last = node;
    }
    ret(ctx, copy);
}
} // namespace fn_0021ad30

// ===== 0x21AE20 AddRecordToRing (was 0021ae20_AddRecordToRing.cpp) =====
// 0x21AE20 AddRecordToRing(ring, source, value): a new record from 0x21B348() gets source's first 12 bytes (the
// first 8 copied unaligned) and value at +0xC, and goes into the circular list ring {+4 last, +8 count} (link at
// record+0x10) after the last record, becoming the last. Returns 0, or -1 when no record could be had.
#include "ps2x_decomp.h"
namespace fn_0021ae20 {
PS2X_DECOMP(0x21AE20, AddRecordToRing, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = arg(ctx, 0), source = arg(ctx, 1), value = arg(ctx, 2);
    const uint32_t record = call(rdram, ctx, runtime, 0x21B348u, {});
    if (record == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint64_t head = g.ldu64(source);
    const uint32_t third = g.ld32(source + 0x8u);
    g.stu64(record, head);
    g.st32(record + 0x8u, third);
    g.st32(record + 0xCu, value);
    const uint32_t last = g.ld32(ring + 0x4u);
    if (last == 0)
    {
        g.st32(record + 0x10u, record); // the only record links to itself
        g.st32(ring + 0x8u, 1);
        g.st32(ring + 0x4u, record);
    }
    else
    {
        g.st32(record + 0x10u, g.ld32(last + 0x10u));
        g.st32(g.ld32(ring + 0x4u) + 0x10u, record);
        g.st32(ring + 0x4u, record);
        g.st32(ring + 0x8u, g.ld32(ring + 0x8u) + 1u);
    }
    ret(ctx, 0);
}
} // namespace fn_0021ae20

// ===== 0x21AEC8 CopyNth12Bytes (was 0021aec8_CopyNth12Bytes.cpp) =====
// 0x21AEC8 CopyNth12Bytes(dst, list, n): node = word at list+4, then n times node = word at node+0x10; copies the
// node's first 12 bytes to dst (8 bytes unaligned, then a word). Returns dst (the whole register).
#include "ps2x_decomp.h"
namespace fn_0021aec8 {
PS2X_DECOMP(0x21AEC8, CopyNth12Bytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0);
    uint32_t node = g.ld32(arg(ctx, 1) + 4u);
    if (static_cast<int64_t>(reg64(ctx, 6)) > 0)
    {
        uint32_t n = arg(ctx, 2);
        do
        {
            --n;
            node = g.ld32(node + 0x10u);
        } while (static_cast<int32_t>(n) > 0);
    }
    const uint64_t lo = g.ldu64(node);
    const uint32_t w = g.ld32(node + 8u);
    g.stu64(dst, lo);
    g.st32(dst + 8u, w);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_0021aec8

// ===== 0x21AF08 ListNth10 (was 0021af08_ListNth10.cpp) =====
// 0x21AF08 ListNth10(list, n): from list+4, follows +0x10 n times, then returns that node's +0xC.
#include "ps2x_decomp.h"
namespace fn_0021af08 {
PS2X_DECOMP(0x21AF08, ListNth10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t node = g.ld32(arg(ctx, 0) + 4);
    if (static_cast<int64_t>(reg64(ctx, 5)) > 0) // the EE tests the whole register first, then counts the low 32 bits
    {
        int32_t n = static_cast<int32_t>(arg(ctx, 1));
        do
        {
            --n;
            node = g.ld32(node + 0x10);
        } while (n > 0);
    }
    ret(ctx, g.ld32(node + 0xC));
}
} // namespace fn_0021af08

// ===== 0x21AF30 ClearPair_RetObj_21AF30 (was 0021af30_ClearPair_RetObj_21AF30.cpp) =====
// 0x21AF30 ClearPair_RetObj_21AF30(obj): obj+4 = 0, obj+0 = 0; returns obj.
#include "ps2x_decomp.h"
namespace fn_0021af30 {
PS2X_DECOMP(0x21AF30, ClearPair_RetObj_21AF30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 4, 0);
    g.st32(obj, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0021af30

// ===== 0x21AF40 DtorList21B318 (was 0021af40_DtorList21B318.cpp) =====
// 0x21AF40 DtorList21B318(list, flags): pops every node off the list at list+0 (next at node+0xC) and passes it to
// 0x21B318; then frees list (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"
namespace fn_0021af40 {
PS2X_DECOMP(0x21AF40, DtorList21B318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t list = arg(ctx, 0), flags = arg(ctx, 1);
    while (ld32(rdram, list) != 0)
    {
        const uint32_t node = ld32(rdram, list);
        st32(rdram, list, ld32(rdram, node + 0xCu));
        call(rdram, ctx, runtime, 0x21B318u, {node});
    }
    setReg(ctx, 2, flags & 1u);
    if ((flags & 1u) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
} // namespace fn_0021af40

// ===== 0x21AFA8 PushFrontC (was 0021afa8_PushFrontC.cpp) =====
// 0x21AFA8 PushFrontC(list, node): node+0xC = the old head, head (list+0) = node, count (list+4) + 1; returns 0, or
// -1 when node is 0.
#include "ps2x_decomp.h"
namespace fn_0021afa8 {
PS2X_DECOMP(0x21AFA8, PushFrontC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), node = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
        return ret(ctx, 0xFFFFFFFFu);
    g.st32(node + 0xC, g.ld32(list));
    g.st32(list, node);
    g.st32(list + 4, g.ld32(list + 4) + 1);
    ret(ctx, 0);
}
} // namespace fn_0021afa8

// ===== 0x21AFD8 ListRemoveC (was 0021afd8_ListRemoveC.cpp) =====
// 0x21AFD8 ListRemoveC(list, item): list {+0 head, +4 count}, items linked by +0xC. Unlinks item (its +0xC = 0,
// count - 1) and returns 0; -1 if item is null or not in the list (compared as the whole register).
#include "ps2x_decomp.h"
namespace fn_0021afd8 {
PS2X_DECOMP(0x21AFD8, ListRemoveC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t key = reg64(ctx, 5);
    if (key == 0)
        return ret(ctx, 0xFFFFFFFFu);
    const uint32_t head = g.ld32(list);
    if (head == 0)
        return ret(ctx, 0xFFFFFFFFu);
    if (sext(head) == key)
    {
        const uint32_t next = g.ld32(item + 0xCu);
        g.st32(list, next);
        g.st32(item + 0xCu, 0);
    }
    else
    {
        uint32_t prev = head;
        if (g.ld32(prev + 0xCu) == 0)
            return ret(ctx, 0xFFFFFFFFu);
        uint32_t cur = g.ld32(prev + 0xCu);
        for (;;)
        {
            if (sext(cur) == key)
                break;
            prev = cur;
            if (g.ld32(cur + 0xCu) == 0)
                return ret(ctx, 0xFFFFFFFFu);
            cur = g.ld32(prev + 0xCu);
        }
        g.st32(prev + 0xCu, g.ld32(cur + 0xCu));
        g.st32(cur + 0xCu, 0);
    }
    g.st32(list + 4u, g.ld32(list + 4u) - 1u);
    ret(ctx, 0);
}
} // namespace fn_0021afd8

// ===== 0x21B060 CopyGroupList_21B060 (was 0021b060_CopyGroupList_21B060.cpp) =====
// 0x21B060 CopyGroupList(list): copies a list of groups into a new list header (0x2023C0(8, 2): {+0 first, +4
// count}). Each group {+0, +4 ring of items, +8 item count, +0xC next, +0x14} is copied into a new group
// (Alloc5_5C02C0_21B2D8) whose items (CallHook7310E0_5C02BC_21B348, 0x10 bytes each copied, linked in a ring by
// +0x10) are new copies too; the new group goes at the front of the new list. A group whose allocation fails is
// left out, and so is a group when one of its items can't be made (the game drops it unlinked). Returns the list.
#include "ps2x_decomp.h"
namespace fn_0021b060 {
PS2X_DECOMP(0x21B060, CopyGroupList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{16, 0x60}, {17, 0x50}, {21, 0x10}, {18, 0x40}, {19, 0x30}, {20, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t copy = call(rdram, ctx, runtime, 0x2023C0u, {8u, 2u});
    g.st32(copy + 4u, 0u);
    g.st32(copy, 0u);
    for (uint32_t group = g.ld32(list); group != 0; group = g.ld32(group + 0xCu))
    {
        uint32_t made = call(rdram, ctx, runtime, 0x21B2D8u, {}); // Alloc5_5C02C0_21B2D8
        if (made != 0)
        {
            g.st32(made + 8u, g.ld32(group + 8u));
            g.st32(made, g.ld32(group));
            g.st32(made + 0x14u, g.ld32(group + 0x14u));
            uint32_t item = g.ld32(group + 4u), prev = 0;
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(group + 8u)); ++i, item = g.ld32(item + 0x10u))
            {
                const uint32_t to = call(rdram, ctx, runtime, 0x21B348u, {}); // CallHook7310E0_5C02BC_21B348
                if (to == 0)
                {
                    made = 0;
                    break;
                }
                uint8_t head[8]; // the game's ldl / ldr pair
                for (uint32_t b = 0; b < 8; ++b)
                    head[b] = g.ld8(item + b);
                const uint32_t third = g.ld32(item + 8u);
                for (uint32_t b = 0; b < 8; ++b)
                    g.st8(to + b, head[b]);
                g.st32(to + 8u, third);
                g.st32(to + 0xCu, g.ld32(item + 0xCu));
                if (prev == 0)
                {
                    g.st32(made + 4u, to);
                    g.st32(to + 0x10u, to);
                }
                else
                {
                    g.st32(to + 0x10u, g.ld32(prev + 0x10u));
                    g.st32(prev + 0x10u, to);
                }
                prev = to;
            }
        }
        if (made != 0)
        {
            g.st32(made + 0xCu, g.ld32(copy));
            g.st32(copy, made);
            g.st32(copy + 4u, g.ld32(copy + 4u) + 1u);
        }
    }
    ret(ctx, copy);
}
} // namespace fn_0021b060

// ===== 0x21B1B0 CountList0C (was 0021b1b0_CountList0C.cpp) =====
// 0x21B1B0 CountList0C(list): the number of nodes from *list, linked by +0xC.
#include "ps2x_decomp.h"
namespace fn_0021b1b0 {
PS2X_DECOMP(0x21B1B0, CountList0C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t count = 0;
    for (uint32_t node = g.ld32(arg(ctx, 0)); node != 0; node = g.ld32(node + 0xCu))
        ++count;
    ret(ctx, count);
}
} // namespace fn_0021b1b0

// ===== 0x21B1E0 SortListByKey_21A130 (was 0021b1e0_SortListByKey_21A130.cpp) =====
// 0x21B1E0 SortListByKey_21A130(list): every node (head at list+0, next +0xC) gets key (+0x10) = -0x21A130(node);
// then the nodes are put back one by one: on an empty list as the head, before the head when its key is smaller,
// else right after the head (the game compares the head's key with itself there, so it never goes further).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0021b1e0 {
PS2X_DECOMP(0x21B1E0, SortListByKey_21A130, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kNext = 0xC, kKey = 0x10;
    const uint32_t list = arg(ctx, 0);
    for (uint32_t n = g.ld32(list); n != 0; n = g.ld32(n + kNext))
    {
        setReg(ctx, 4, n);
        call(rdram, ctx, runtime, 0x21A130u);
        const float k = FPU_NEG_S(ctx->f[0]);
        ctx->f[0] = k;
        g.stf(n + kKey, k);
    }
    uint32_t node = g.ld32(list);
    setReg(ctx, 6, node);
    g.st32(list, 0);
    while (node != 0)
    {
        const uint32_t head = g.ld32(list);
        const uint32_t next = g.ld32(node + kNext);
        setReg(ctx, 2, head);
        if (head == 0)
        {
            g.st32(node + kNext, 0);
            g.st32(list, node);
        }
        else
        {
            const float kn = g.ldf(node + kKey), kh = g.ldf(head + kKey);
            ctx->f[0] = kn;
            ctx->f[1] = kh;
            if (FPU_C_OLT_S(kn, kh))
            {
                g.st32(node + kNext, head);
                g.st32(list, node);
            }
            else
            {
                const uint32_t second = g.ld32(head + kNext);
                setReg(ctx, 2, second);
                g.st32(node + kNext, second);
                g.st32(head + kNext, node);
            }
        }
        node = next;
        setReg(ctx, 6, next);
        setReg(ctx, 4, next);
    }
    retVoid(ctx);
}
} // namespace fn_0021b1e0

// ===== 0x21B2D8 Alloc5_5C02C0 (was 0021b2d8_Alloc5_5C02C0.cpp) =====
// 0x21B2D8 Alloc5_5C02C0(): r = the function pointer at 0x7310E0 called with (word at 0x5C02C0, 5);
// r {+4, +8, +0xC, +0x14} = 0; returns r.
#include "ps2x_decomp.h"
namespace fn_0021b2d8 {
PS2X_DECOMP(0x21B2D8, Alloc5_5C02C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310E0u);
    setReg(ctx, 2, fn);
    setReg(ctx, 6, 0x5C0000u);
    call(rdram, ctx, runtime, fn, {g.ld32(0x5C02C0u), 5u});
    const uint32_t r = reg(ctx, 2);
    g.st32(r + 0xCu, 0);
    g.st32(r + 8u, 0);
    g.st32(r + 4u, 0);
    g.st32(r + 0x14u, 0);
    retVoid(ctx);
}
} // namespace fn_0021b2d8

// ===== 0x21B318 CallHook7310E4_5C02C0 (was 0021b318_CallHook7310E4_5C02C0.cpp) =====
// 0x21B318 CallHook7310E4_5C02C0(x): calls the function pointer at 0x7310E4 with (word at 0x5C02C0, x).
#include "ps2x_decomp.h"
namespace fn_0021b318 {
PS2X_DECOMP(0x21B318, CallHook7310E4_5C02C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310E4u);
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 2, fn);
    setReg(ctx, 6, 0x5C0000u);
    setReg(ctx, 4, g.ld32(0x5C02C0u));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_0021b318

// ===== 0x21B348 CallHook7310E0_5C02BC (was 0021b348_CallHook7310E0_5C02BC.cpp) =====
// 0x21B348 CallHook7310E0_5C02BC(): calls the function pointer at 0x7310E0 with (word at 0x5C02BC, 5).
#include "ps2x_decomp.h"
namespace fn_0021b348 {
PS2X_DECOMP(0x21B348, CallHook7310E0_5C02BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310E0u);
    setReg(ctx, 2, fn);
    setReg(ctx, 6, 0x5C0000u);
    call(rdram, ctx, runtime, fn, {g.ld32(0x5C02BCu), 5u});
    retVoid(ctx);
}
} // namespace fn_0021b348

// ===== 0x21B378 CallHook7310E4_5C02BC (was 0021b378_CallHook7310E4_5C02BC.cpp) =====
// 0x21B378 CallHook7310E4_5C02BC(x): calls the function pointer at 0x7310E4 with (word at 0x5C02BC, x).
#include "ps2x_decomp.h"
namespace fn_0021b378 {
PS2X_DECOMP(0x21B378, CallHook7310E4_5C02BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x7310E4u);
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 2, fn);
    setReg(ctx, 6, 0x5C0000u);
    setReg(ctx, 4, g.ld32(0x5C02BCu));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
} // namespace fn_0021b378

// ===== 0x21B3A8 GetPluginCounter (was 0021b3a8_GetPluginCounter.cpp) =====
// 0x21B3A8 GetPluginCounter(obj): the plugin slot at obj + (offset at 0x5C02C8); 0 when the plugin isn't registered
// (offset < 0). An empty slot gets a new counter: 0x2023C0(0x34, 2) (allocate), InitCounter34 (0x21B420), stored in
// the slot, then 0x21B878(counter, obj). Returns the slot's value.
#include "ps2x_decomp.h"
namespace fn_0021b3a8 {
PS2X_DECOMP(0x21B3A8, GetPluginCounter, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t obj = arg(ctx, 0);
    const int32_t offset = static_cast<int32_t>(g.ld32(0x5C02C8u));
    if (offset < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t slot = obj + static_cast<uint32_t>(offset);
    const uint32_t current = g.ld32(slot);
    if (current != 0)
    {
        ret(ctx, current);
        return;
    }
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
    const uint32_t counter = call(rdram, ctx, runtime, 0x21B420u, {memory});
    g.st32(slot, counter);
    call(rdram, ctx, runtime, 0x21B878u, {counter, obj});
    ret(ctx, g.ld32(slot));
}
} // namespace fn_0021b3a8

// ===== 0x21B420 InitCounter34 (was 0021b420_InitCounter34.cpp) =====
// 0x21B420 InitCounter34(obj): obj {+0 1, +4 .. +0x30 all 0}; returns obj.
#include "ps2x_decomp.h"
namespace fn_0021b420 {
PS2X_DECOMP(0x21B420, InitCounter34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj + 4u, 0);
    st32(rdram, obj, 1);
    for (uint32_t off = 8; off <= 0x30u; off += 4)
        st32(rdram, obj + off, 0);
    ret(ctx, obj);
}
} // namespace fn_0021b420

// ===== 0x21B468 ClearWordAt_21B468 (was 0021b468_ClearWordAt_21B468.cpp) =====
// 0x21B468 ClearWordAt_21B468(base, off): the word at base + off = 0; returns base.
#include "ps2x_decomp.h"
namespace fn_0021b468 {
PS2X_DECOMP(0x21B468, ClearWordAt_21B468, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t p = arg(ctx, 0) + arg(ctx, 1);
    setReg(ctx, 5, p);
    g.st32(p, 0u);
    retVoid(ctx);
}
} // namespace fn_0021b468

// ===== 0x21B478 CopySlotAndAttach (was 0021b478_CopySlotAndAttach.cpp) =====
// 0x21B478 CopySlotAndAttach(dst, src, offset): e = word src+offset is copied to dst+offset; when e is not 0,
// 0x21B788(e, src+offset, dst+offset). Returns dst.
#include "ps2x_decomp.h"
namespace fn_0021b478 {
PS2X_DECOMP(0x21B478, CopySlotAndAttach, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t dst = arg(ctx, 0);
    const uint32_t from = arg(ctx, 1) + arg(ctx, 2), to = dst + arg(ctx, 2);
    const uint32_t entry = ld32(rdram, from);
    st32(rdram, to, entry);
    setReg(ctx, 4, entry);
    setReg(ctx, 5, from);
    setReg(ctx, 6, to);
    if (entry != 0)
        call(rdram, ctx, runtime, 0x21B788u);
    ret(ctx, dst);
}
} // namespace fn_0021b478

// ===== 0x21B4B8 ReleaseSlot21B798 (was 0021b4b8_ReleaseSlot21B798.cpp) =====
// 0x21B4B8 ReleaseSlot21B798(obj, offset): when the word at obj+offset is set, 0x21B798(it); the word is cleared.
// Returns obj.
#include "ps2x_decomp.h"
namespace fn_0021b4b8 {
PS2X_DECOMP(0x21B4B8, ReleaseSlot21B798, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slot = obj + arg(ctx, 1);
    const uint32_t entry = ld32(rdram, slot);
    setReg(ctx, 4, entry);
    if (entry != 0)
        call(rdram, ctx, runtime, 0x21B798u);
    st32(rdram, slot, 0);
    ret(ctx, obj);
}
} // namespace fn_0021b4b8

// ===== 0x21B500 ReadPointTable_21B500 (was 0021b500_ReadPointTable_21B500.cpp) =====
// 0x21B500 ReadPointTable(stream, _, base, offset): reads a 0x34-byte record (0x2023C0(0x34, 2): +0 1, the rest
// cleared) from the stream: a word it drops (read onto the stack), three reals at +4, three at +0x10, four at
// +0x1C and a count at +0x2C; a count above 0 gets a cleared table of count 8-byte {int, real} pairs (0x202490(..,
// 2), at +0x30) read one pair at a time. The record goes at base + offset. Returns the stream.
#include "ps2x_decomp.h"
namespace fn_0021b500 {
PS2X_DECOMP(0x21B500, ReadPointTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const uint32_t out = arg(ctx, 2) + arg(ctx, 3);
    const Frame frame(ctx, 0x70);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const uint32_t rec = call(rdram, ctx, runtime, 0x2023C0u, {0x34u, 2u});
    g.st32(rec, 1u);
    g.st32(frame.at(0), 0xFFFFFFFFu);
    for (uint32_t o = 4; o <= 0x30u; o += 4)
        g.st32(rec + o, 0u);
    call(rdram, ctx, runtime, 0x249EF8u, {stream, frame.at(0), 4u}); // RwStreamReadInt32
    call(rdram, ctx, runtime, 0x249EA8u, {stream, rec + 4u, 0xCu});  // RwStreamReadReal
    call(rdram, ctx, runtime, 0x249EA8u, {stream, rec + 0x10u, 0xCu});
    call(rdram, ctx, runtime, 0x249EA8u, {stream, rec + 0x1Cu, 0x10u});
    call(rdram, ctx, runtime, 0x249EF8u, {stream, rec + 0x2Cu, 4u});
    if (static_cast<int32_t>(g.ld32(rec + 0x2Cu)) > 0)
    {
        const uint32_t table = call(rdram, ctx, runtime, 0x202490u, {g.ld32(rec + 0x2Cu) * 8u, 2u});
        g.st32(rec + 0x30u, table);
        call(rdram, ctx, runtime, 0x3124F4u, {table, 0u, g.ld32(rec + 0x2Cu) * 8u}); // memset
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(rec + 0x2Cu)); ++i)
        {
            const uint32_t at = static_cast<uint32_t>(i) * 8u;
            call(rdram, ctx, runtime, 0x249EF8u, {stream, g.ld32(rec + 0x30u) + at, 4u});
            call(rdram, ctx, runtime, 0x249EA8u, {stream, g.ld32(rec + 0x30u) + at + 4u, 4u});
        }
    }
    g.st32(out, rec);
    ret(ctx, stream);
}
} // namespace fn_0021b500

// ===== 0x21B670 WriteHeaderAndPairs (was 0021b670_WriteHeaderAndPairs.cpp) =====
// 0x21B670 WriteHeaderAndPairs(stream, unused, base, offset): writes the record at *(base + offset) to stream: a
// version word 1 (from the stack), three blocks of 12, 12 and 16 bytes (+4, +0x10, +0x1C), the pair count (+0x2C),
// then each pair {word, block of 4} of the array at +0x30 (0x249E08 writes a word, 0x249D70 a block). Returns stream.
#include "ps2x_decomp.h"
namespace fn_0021b670 {
PS2X_DECOMP(0x21B670, WriteHeaderAndPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const uint32_t record = g.ld32(arg(ctx, 2) + arg(ctx, 3));
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (0x249E08 is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t version = frame.at(0x0);
    g.st32(version, 1);
    call(rdram, ctx, runtime, 0x249E08u, {stream, version, 4u});
    call(rdram, ctx, runtime, 0x249D70u, {stream, record + 0x4u, 0xCu});
    call(rdram, ctx, runtime, 0x249D70u, {stream, record + 0x10u, 0xCu});
    call(rdram, ctx, runtime, 0x249D70u, {stream, record + 0x1Cu, 0x10u});
    call(rdram, ctx, runtime, 0x249E08u, {stream, record + 0x2Cu, 4u});
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(record + 0x2Cu)); ++i)
    {
        const uint32_t at = 8u * static_cast<uint32_t>(i);
        call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(record + 0x30u) + at, 4u});
        call(rdram, ctx, runtime, 0x249D70u, {stream, g.ld32(record + 0x30u) + at + 4u, 4u});
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x30)), 16);
    std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x20)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    ret(ctx, stream);
}
} // namespace fn_0021b670

// ===== 0x21B760 EntrySizeAt (was 0021b760_EntrySizeAt.cpp) =====
// 0x21B760 EntrySizeAt(table, offset): with e = word table+offset: -1 when e is 0, else (word e+0x2C) * 8 + 0x30.
#include "ps2x_decomp.h"
namespace fn_0021b760 {
PS2X_DECOMP(0x21B760, EntrySizeAt, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // the entry may be anywhere (scratchpad, registers)
    const uint32_t entry = g.ld32(arg(ctx, 0) + arg(ctx, 1));
    setReg(ctx, 4, entry);
    if (entry == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    ret(ctx, (g.ld32(entry + 0x2Cu) << 3) + 0x30u);
}
} // namespace fn_0021b760

// ===== 0x21B788 Increment (was 0021b788_Increment.cpp) =====
// 0x21B788 Increment(obj): *p += 1; returns the new value.
#include "ps2x_decomp.h"
namespace fn_0021b788 {
PS2X_DECOMP(0x21B788, Increment, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj) + 1;
    g.st32(obj, t1);
    ret(ctx, t1);
}
} // namespace fn_0021b788

// ===== 0x21B798 ReleaseRef (was 0021b798_ReleaseRef.cpp) =====
// 0x21B798 ReleaseRef(obj): the count at obj+0 goes down by 1; when it reaches 0, the buffer at obj+0x30 (if any)
// is released with 0x202350 and cleared, and obj is freed (operator delete, 0x2022E0).
#include "ps2x_decomp.h"
namespace fn_0021b798 {
PS2X_DECOMP(0x21B798, ReleaseRef, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t count = ld32(rdram, obj) - 1u;
    st32(rdram, obj, count);
    if (count != 0 || obj == 0)
    {
        ret(ctx, count);
        return;
    }
    const uint32_t buffer = ld32(rdram, obj + 0x30u);
    if (buffer != 0)
    {
        call(rdram, ctx, runtime, 0x202350u, {buffer});
        st32(rdram, obj + 0x30u, 0);
    }
    call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0021b798

// ===== 0x21B7F0 RegisterPlugin1101 (was 0021b7f0_RegisterPlugin1101.cpp) =====
// 0x21B7F0 RegisterPlugin1101(): 0 when already registered (offset at 0x5C02C8 >= 0). Otherwise offset =
// 0x256C90(4, 0x1101, ctor 0x21B468, dtor 0x21B4B8, copy 0x21B478) is kept at 0x5C02C8; 0 when it is negative,
// else 1 when 0x256CD8(0x1101, 0x21B500, 0x21B670, 0x21B760) (stream functions) is not negative.
#include "ps2x_decomp.h"
namespace fn_0021b7f0 {
PS2X_DECOMP(0x21B7F0, RegisterPlugin1101, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    if (static_cast<int32_t>(g.ld32(0x5C02C8u)) >= 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t offset = call(rdram, ctx, runtime, 0x256C90u, {4u, 0x1101u, 0x21B468u, 0x21B4B8u, 0x21B478u});
    g.st32(0x5C02C8u, offset);
    if (static_cast<int32_t>(offset) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x256CD8u, {0x1101u, 0x21B500u, 0x21B670u, 0x21B760u});
    ret(ctx, static_cast<int32_t>(result) < 0 ? 0u : 1u);
}
} // namespace fn_0021b7f0

// ===== 0x21B878 ComputeGeometryBounds_21B878 (was 0021b878_ComputeGeometryBounds_21B878.cpp) =====
// 0x21B878 ComputeGeometryBounds(info, geometry): bounds of a geometry's vertices (morph target +0x5C, vertices at
// +0x14, count geometry +0x14), worked out with the geometry locked (0x256620, mode 2) and unlocked after
// (0x256670): info +4 min, +0x10 max, +0x1C centre (half way), +0x28 radius (the farthest vertex from the centre,
// Vec3Length). With a skin (0x282E70): for every vertex and each of its 4 weights in turn, up to the first that is
// not above 0, the vertex is put through that weight's bone matrix (index byte j of the vertex's word, matrices
// 0x40 each, 0x24EBA8) and each bone (8-byte slots on the stack: farthest length, use count) keeps its farthest
// length and counts the use. Bones whose matrix fails 0x2B4740 are dropped; info +0x2C gets the number of bones in
// use and +0x30 a block (0x202490, kind 2, cleared) of {bone index, farthest length} for them.
// As in the game a bone index byte of 64 or more lands past the 64 slots, further up the stack frame.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0021b878 {
PS2X_DECOMP(0x21B878, ComputeGeometryBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t geometry = arg(ctx, 1);
    const Frame frame(ctx, 0x320);
    const int saves[9][2] = {{18, 0x2E0}, {19, 0x2D0}, {16, 0x300}, {17, 0x2F0}, {20, 0x2C0},
                             {21, 0x2B0}, {22, 0x2A0}, {23, 0x290}, {30, 0x280}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x270), reg64(ctx, 31));
    g.stf(frame.at(0x310), ctx->f[20]);

    // locals in the frame, as the game keeps them
    const uint32_t minV = frame.at(0), maxV = frame.at(0x10), size = frame.at(0x20), centre = frame.at(0x30);
    const uint32_t tmp = frame.at(0x40), slots = frame.at(0x50);
    const uint32_t infoAt = frame.at(0x250), countAt = frame.at(0x254), bonesAt = frame.at(0x258);
    const uint32_t weightsAt = frame.at(0x25C), indicesAt = frame.at(0x260), vertsAt = frame.at(0x264);
    g.st32(infoAt, arg(ctx, 0));
    g.st32(countAt, g.ld32(geometry + 0x14u));
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };

    const uint32_t morph = g.ld32(geometry + 0x5Cu);
    const uint32_t verts = g.ld32(morph + 0x14u);
    copy12(maxV, verts);
    copy12(minV, maxV);
    setReg(ctx, 4, geometry);
    setReg(ctx, 5, 2u);
    setReg(ctx, 6, g.ld32(maxV + 8u));
    call(rdram, ctx, runtime, 0x256620u, {}); // RpGeometryLock(geometry, 2)

    // PS2RECOMP-QUIRK: float math and compares (sub.s / mul.s / add.s / c.lt.s) round to nearest IEEE here; the EE
    // FPU chops and has no NaN / Inf / denormals
    const int32_t count = static_cast<int32_t>(g.ld32(countAt));
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t v = verts + static_cast<uint32_t>(i) * 12u;
        for (uint32_t k = 0; k < 12u; k += 4u)
            if (lt_s(g.ldf(maxV + k), g.ldf(v + k)))
                g.stf(maxV + k, g.ldf(v + k));
        for (uint32_t k = 0; k < 12u; k += 4u)
            if (lt_s(g.ldf(v + k), g.ldf(minV + k)))
                g.stf(minV + k, g.ldf(v + k));
    }
    const float half = 0.5f;
    for (uint32_t k = 0; k < 12u; k += 4u)
        g.stf(size + k, sub_s(g.ldf(maxV + k), g.ldf(minV + k)));
    for (uint32_t k = 0; k < 12u; k += 4u)
        g.stf(centre + k, add_s(g.ldf(minV + k), mul_s(g.ldf(size + k), half)));

    float radius = 0.0f;
    const int32_t count2 = static_cast<int32_t>(g.ld32(countAt));
    for (int32_t i = 0; i < count2; ++i)
    {
        const uint32_t v = verts + static_cast<uint32_t>(i) * 12u;
        for (uint32_t k = 0; k < 12u; k += 4u)
            g.stf(tmp + k, sub_s(g.ldf(v + k), g.ldf(centre + k)));
        setReg(ctx, 4, tmp);
        call(rdram, ctx, runtime, 0x24EAA0u, {}); // Vec3Length
        if (lt_s(radius, ctx->f[0]))
            radius = ctx->f[0];
    }
    setReg(ctx, 4, geometry);
    call(rdram, ctx, runtime, 0x256670u, {}); // RpGeometryUnlock

    const uint32_t info = g.ld32(infoAt);
    copy12(info + 4u, minV);
    copy12(info + 0x10u, maxV);
    copy12(info + 0x1Cu, centre);
    g.stf(info + 0x28u, radius);
    setReg(ctx, 4, geometry);
    setReg(ctx, 5, info);
    setReg64(ctx, 6, g.ldu64(centre)); // the last copy's words
    setReg(ctx, 7, g.ld32(centre + 8u));
    call(rdram, ctx, runtime, 0x282E70u, {}); // the skin
    const uint32_t skin = static_cast<uint32_t>(reg64(ctx, 2));
    if (skin == 0)
        return ret(ctx, 0u);

    const auto field = [&](uint32_t fn) {
        setReg(ctx, 4, skin);
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    g.st32(bonesAt, field(0x282F10u)); // bone matrices
    const int32_t bones = static_cast<int32_t>(field(0x282EF8u));
    setReg(ctx, 4, slots);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x200u);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(slots, 0, 64 slots)
    g.st32(weightsAt, field(0x282F00u));
    g.st32(indicesAt, field(0x282F08u));
    setReg(ctx, 4, 0u);
    setReg(ctx, 5, g.ld32(countAt));
    g.st32(vertsAt, g.ld32(morph + 0x14u));

    if (static_cast<int32_t>(g.ld32(countAt)) > 0)
    {
        const float zero = 0.0f;
        setReg(ctx, 7, g.ld32(weightsAt));
        int32_t i = 0;
        do
        {
            const uint32_t weights = g.ld32(weightsAt) + static_cast<uint32_t>(i) * 16u;
            const uint32_t index = g.ld32(indicesAt) + static_cast<uint32_t>(i) * 4u;
            setReg(ctx, 6, 0xCu);
            const uint32_t vertexOffset = static_cast<uint32_t>(i) * 12u;
            ctx->lo = sext(vertexOffset); // mult
            ctx->hi = 0;
            for (uint32_t j = 0; j < 4u; ++j)
            {
                if (j != 1u)
                    setReg(ctx, 4, 2u);
                if (j >= 2u)
                    setReg(ctx, 5, 3u);
                const float weight = g.ldf(weights + 4u * j);
                if (!lt_s(zero, weight))
                    break; // the first weight that is not above 0 ends this vertex
                const uint32_t bone = g.ld32(index) >> (j * 8u) & 0xFFu;
                setReg(ctx, 4, tmp);
                setReg(ctx, 5, g.ld32(vertsAt) + vertexOffset);
                setReg(ctx, 6, g.ld32(bonesAt) + (bone << 6));
                setReg(ctx, 7, g.ld32(bonesAt));
                call(rdram, ctx, runtime, 0x24EBA8u, {}); // transform the vertex by the bone's matrix
                setReg(ctx, 4, tmp);
                call(rdram, ctx, runtime, 0x24EAA0u, {}); // Vec3Length
                const float length = ctx->f[0];
                const uint32_t slot = slots + bone * 8u;
                g.st32(slot + 4u, g.ld32(slot + 4u) + 1u);
                if (lt_s(g.ldf(slot), length))
                    g.stf(slot, length);
            }
            ++i;
            setReg(ctx, 4, static_cast<uint32_t>(i));
            setReg(ctx, 7, g.ld32(weightsAt));
        } while (i < static_cast<int32_t>(g.ld32(countAt)));
    }

    // drop bones whose matrix fails the check, count the rest
    uint32_t used = 0;
    setReg(ctx, 6, 0u);
    if (bones > 0)
    {
        uint32_t matrix = g.ld32(bonesAt);
        for (int32_t b = 0; b < bones; ++b, matrix += 0x40u)
        {
            const uint32_t slot = slots + static_cast<uint32_t>(b) * 8u;
            if (static_cast<int32_t>(g.ld32(slot + 4u)) <= 0)
                continue;
            setReg(ctx, 4, matrix);
            call(rdram, ctx, runtime, 0x2B4740u, {});
            if (reg64(ctx, 2) == 0)
                g.st32(slot + 4u, 0u);
        }
        for (int32_t b = 0; b < bones; ++b)
            used += static_cast<int32_t>(g.ld32(slots + static_cast<uint32_t>(b) * 8u + 4u)) > 0 ? 1u : 0u;
    }
    g.st32(g.ld32(infoAt) + 0x2Cu, used);
    setReg(ctx, 4, used * 8u);
    setReg(ctx, 5, 2u);
    setReg(ctx, 6, used);
    setReg(ctx, 7, g.ld32(infoAt));
    call(rdram, ctx, runtime, 0x202490u, {});
    const uint32_t list = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(g.ld32(infoAt) + 0x30u, list);
    setReg(ctx, 4, list);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, used * 8u);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset
    if (bones <= 0)
        return retVoid(ctx);
    uint32_t k = 0;
    for (int32_t b = 0; b < bones; ++b)
    {
        const uint32_t slot = slots + static_cast<uint32_t>(b) * 8u;
        if (static_cast<int32_t>(g.ld32(slot + 4u)) <= 0)
            continue;
        g.st32(g.ld32(g.ld32(infoAt) + 0x30u) + k * 8u, static_cast<uint32_t>(b));
        ctx->f[0] = g.ldf(slot);
        g.stf(g.ld32(g.ld32(infoAt) + 0x30u) + k * 8u + 4u, ctx->f[0]);
        ++k;
    }
    ret(ctx, 0u);
}
} // namespace fn_0021b878

// ===== 0x21BD90 InitHeapBlock (was 0021bd90_InitHeapBlock.cpp) =====
// 0x21BD90 InitHeapBlock(obj, p, value): block+4 = size, block+0 = 0, heap+0xC = block; returns heap.
#include "ps2x_decomp.h"
namespace fn_0021bd90 {
PS2X_DECOMP(0x21BD90, InitHeapBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), value = arg(ctx, 2);
    g.st32(p + 4, value);
    g.st32(p, 0);
    g.st32(obj + 0xC, p);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_0021bd90

// ===== 0x21BDA8 HeapAllocFirst (was 0021bda8_HeapAllocFirst.cpp) =====
// 0x21BDA8 HeapAllocFirst(heap, size): takes size (rounded up to 16) from the start of the first free block that is
// big enough (free list at heap->+0xC: next +0, size +4, signed); the rest of the block stays on the list in its
// place. Returns the address, or 0.
#include "ps2x_decomp.h"
namespace fn_0021bda8 {
PS2X_DECOMP(0x21BDA8, HeapAllocFirst, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), size = (arg(ctx, 1) + 15u) & ~15u;
    uint32_t prev = 0, b = g.ld32(heap + 0xC);
    while (b != 0 && static_cast<int32_t>(g.ld32(b + 4)) < static_cast<int32_t>(size))
    {
        prev = b;
        b = g.ld32(b);
    }
    if (b == 0)
        return ret(ctx, 0);
    const int32_t left = static_cast<int32_t>(g.ld32(b + 4) - size);
    const uint32_t rest = b + size;
    uint32_t link;
    if (left > 0)
    {
        g.st32(rest + 4, static_cast<uint32_t>(left));
        g.st32(rest, g.ld32(b));
        link = rest;
    }
    else
        link = g.ld32(b);
    g.st32(prev != 0 ? prev : heap + 0xC, link);
    ret(ctx, b);
}
} // namespace fn_0021bda8

// ===== 0x21BE38 HeapAllocLast (was 0021be38_HeapAllocLast.cpp) =====
// 0x21BE38 HeapAllocLast(heap, size): takes size (rounded up to 16) from the end of the last free block that is big
// enough (free list at heap->+0xC: next +0, size +4, signed). A block used up entirely leaves the list. Returns the
// address, or 0.
#include "ps2x_decomp.h"
namespace fn_0021be38 {
PS2X_DECOMP(0x21BE38, HeapAllocLast, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), size = (arg(ctx, 1) + 15u) & ~15u;
    uint32_t prev = 0, best = 0, bestPrev = 0;
    for (uint32_t b = g.ld32(heap + 0xC); b != 0; prev = b, b = g.ld32(b))
        if (!(static_cast<int32_t>(g.ld32(b + 4)) < static_cast<int32_t>(size)))
        {
            bestPrev = prev;
            best = b;
        }
    if (best == 0)
        return ret(ctx, 0);
    const uint32_t left = g.ld32(best + 4) - size;
    g.st32(best + 4, left);
    if (left == 0)
    {
        if (bestPrev != 0)
            g.st32(bestPrev, g.ld32(g.ld32(bestPrev)));
        else
            g.st32(heap + 0xC, g.ld32(g.ld32(heap + 0xC)));
    }
    ret(ctx, best + left);
}
} // namespace fn_0021be38

// ===== 0x21BED0 HeapFree (was 0021bed0_HeapFree.cpp) =====
// 0x21BED0 HeapFree(heap, block, size): puts block (size rounded down to 16) back on heap's address-ordered free list
// (heap->+0xC: next +0, size +4), merging it with the free blocks right before and after it. Returns the size of the
// free block it ends up in, or -1 for a size under 16. (Freeing the list's first block again reads address 4 and
// writes address 0, as the original does.)
#include "ps2x_decomp.h"
namespace fn_0021bed0 {
PS2X_DECOMP(0x21BED0, HeapFree, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t heap = arg(ctx, 0), block = arg(ctx, 1);
    const uint32_t size = static_cast<uint32_t>(static_cast<int32_t>(arg(ctx, 2)) / 16) * 16;
    if (static_cast<int32_t>(size) <= 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t total = size, b = block;
    g.st32(block, 0);
    g.st32(block + 4, size);
    const uint32_t head = g.ld32(heap + 0xC);
    if (head == 0 || block < head)
    {
        g.st32(block, head);
        g.st32(heap + 0xC, block);
    }
    else
    {
        uint32_t prev = 0, next = head;
        if (head < block)
        {
            prev = head;
            while ((next = g.ld32(prev)) != 0 && next < block)
                prev = next;
        }
        const uint32_t prevSize = g.ld32(prev + 4);
        if (prev + prevSize == block)
        {
            g.st32(prev + 4, prevSize + size);
            total += prevSize;
            b = prev;
        }
        else
        {
            g.st32(block, next);
            g.st32(prev, block);
        }
    }
    const uint32_t bs = g.ld32(b + 4), after = g.ld32(b);
    if (b + bs == after)
    {
        const uint32_t as = g.ld32(after + 4);
        total += as;
        g.st32(b + 4, bs + as);
        g.st32(b, g.ld32(after));
    }
    ret(ctx, total);
}
} // namespace fn_0021bed0

// ===== 0x21BFA8 HeapTotal (was 0021bfa8_HeapTotal.cpp) =====
// 0x21BFA8 HeapTotal(heap): the sum of the sizes (+4) of the blocks on the list at heap+0xC (chained by +0).
#include "ps2x_decomp.h"
namespace fn_0021bfa8 {
PS2X_DECOMP(0x21BFA8, HeapTotal, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t total = 0;
    for (uint32_t b = g.ld32(arg(ctx, 0) + 0xC); b != 0;)
    {
        const uint32_t size = g.ld32(b + 4);
        b = g.ld32(b);
        total += size;
    }
    ret(ctx, total);
}
} // namespace fn_0021bfa8

// ===== 0x21BFD8 WalkToEnd_21BFD8 (was 0021bfd8_WalkToEnd_21BFD8.cpp) =====
// 0x21BFD8 WalkToEnd_21BFD8(obj): walks the list from obj+0xC (linked by +0) to its end; returns 0 (the walk ends
// on the null link, as in the game).
#include "ps2x_decomp.h"
namespace fn_0021bfd8 {
PS2X_DECOMP(0x21BFD8, WalkToEnd_21BFD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0xCu); node != 0; node = g.ld32(node))
    {
    }
    ret(ctx, 0);
}
} // namespace fn_0021bfd8

// ===== 0x21C008 NewClear80_21C008 (was 0021c008_NewClear80_21C008.cpp) =====
// 0x21C008 NewClear80_21C008(obj): r = obj's allocator method ((obj+4)+0) called with (obj, 0, 0x84); r+0x80 = 0;
// returns r.
#include "ps2x_decomp.h"
namespace fn_0021c008 {
PS2X_DECOMP(0x21C008, NewClear80_21C008, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(g.ld32(arg(ctx, 0) + 4u));
    setReg(ctx, 2, fn);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x84u);
    call(rdram, ctx, runtime, fn);
    g.st32(reg(ctx, 2) + 0x80u, 0);
    retVoid(ctx);
}
} // namespace fn_0021c008

// ===== 0x21C038 NewClear114_21C038 (was 0021c038_NewClear114_21C038.cpp) =====
// 0x21C038 NewClear114_21C038(obj): as 0x21C008 with size 0x118 and r+0x114 = 0.
#include "ps2x_decomp.h"
namespace fn_0021c038 {
PS2X_DECOMP(0x21C038, NewClear114_21C038, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(g.ld32(arg(ctx, 0) + 4u));
    setReg(ctx, 2, fn);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x118u);
    call(rdram, ctx, runtime, fn);
    g.st32(reg(ctx, 2) + 0x114u, 0);
    retVoid(ctx);
}
} // namespace fn_0021c038

// ===== 0x21C068 JpegAbort (was 0021c068_JpegAbort.cpp) =====
// 0x21C068 JpegAbort(cinfo): libjpeg's jpeg_abort: when there is a memory manager (cinfo+4), its free_pool (+0x24)
// frees pool 1 (cinfo, 1); then global_state (cinfo+0x14) = 200 for a decompressor (is_decompressor, cinfo+0x10;
// marker_list cinfo+0x130 is cleared too) or 100. Returns the new state.
#include "ps2x_decomp.h"
namespace fn_0021c068 {
PS2X_DECOMP(0x21C068, JpegAbort, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t cinfo = arg(ctx, 0);
    if (g.ld32(cinfo + 4u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (int32_t pool = 1; pool > 0; --pool)
    {
        const uint32_t mem = g.ld32(cinfo + 4u);
        const uint32_t freePool = g.ld32(mem + 0x24u);
        setReg(ctx, 3, mem);
        setReg(ctx, 2, freePool);
        call(rdram, ctx, runtime, freePool, {cinfo, static_cast<uint32_t>(pool)});
    }
    uint32_t state = 100;
    if (g.ld32(cinfo + 0x10u) != 0)
    {
        g.st32(cinfo + 0x130u, 0);
        state = 200;
    }
    g.st32(cinfo + 0x14u, state);
    ret(ctx, state);
}
} // namespace fn_0021c068

// ===== 0x21C0E0 DetachHandler4 (was 0021c0e0_DetachHandler4.cpp) =====
// 0x21C0E0 DetachHandler4(obj): when obj+4 is set, calls the function at (word obj+4)+0x28 with obj; then obj+0x14
// = 0 and obj+4 = 0.
#include "ps2x_decomp.h"
namespace fn_0021c0e0 {
PS2X_DECOMP(0x21C0E0, DetachHandler4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t handler = ld32(rdram, obj + 4u);
    if (handler != 0)
    {
        const uint32_t fn = ld32(rdram, handler + 0x28u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {obj});
    }
    else
        setReg(ctx, 2, 0);
    st32(rdram, obj + 0x14u, 0);
    st32(rdram, obj + 4u, 0);
    retVoid(ctx);
}
} // namespace fn_0021c0e0

// ===== 0x21C120 DecompressOnepass_21C120 (was 0021c120_DecompressOnepass_21C120.cpp) =====
// 0x21C120 DecompressOnepass(cinfo, output_buf): libjpeg jdcoefct decompress_onepass, with start_iMCU_row inline.
// For each MCU row left in this iMCU row and each MCU left in it: clears the MCU's blocks (jzero_far 0x212270),
// has the entropy decoder (+0x1BC: +4) fill them (returns 0, suspended, when it cannot), then runs each needed
// component's inverse DCT (cinfo +0x1C0: +4 + index * 4) over the blocks that are inside the image. Then moves to
// the next iMCU row (3), or finishes the input pass (+0x1B4: +0xC) after the last (4). Coefficient controller
// (+0x1AC): +0x14 MCU_ctr, +0x18 MCU_vert_offset, +0x1C MCU_rows_per_iMCU_row, +0x20 MCU_buffer.
#include "ps2x_decomp.h"
namespace fn_0021c120 {
PS2X_DECOMP(0x21C120, DecompressOnepass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), outputBuf = arg(ctx, 1);
    const Frame frame(ctx, 0x130);
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x110)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x100)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0xF0)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0xE0)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0xD0)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xC0)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x90), reg64(ctx, 31));
    const auto i32 = [&](uint32_t a) { return static_cast<int32_t>(g.ld32(a)); };
    const auto setLoHi = [&](int64_t p) {
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
    };
    const uint32_t lastMcuCol = g.ld32(cinfo + 0x15Cu) - 1u, lastImcuRow = g.ld32(cinfo + 0x140u) - 1u;
    const uint32_t coef = g.ld32(cinfo + 0x1ACu), buffer = coef + 0x20u;
    g.st32(frame.at(0), outputBuf);
    g.st32(frame.at(4), lastMcuCol);
    g.st32(frame.at(8), lastImcuRow);
    setReg(ctx, 11, coef); // t3 holds the controller throughout (saved around the calls)

    for (int32_t yoffset = i32(coef + 0x18u); yoffset < i32(coef + 0x1Cu); g.st32(coef + 0x14u, 0), ++yoffset)
    {
        for (uint32_t col = g.ld32(coef + 0x14u); !(lastMcuCol < col); ++col)
        {
            g.st32(frame.at(0xC), buffer);
            setReg(ctx, 4, g.ld32(buffer));
            setReg(ctx, 5, g.ld32(cinfo + 0x164u) << 7);
            call(rdram, ctx, runtime, 0x212270u, {}); // jzero_far(MCU_buffer[0], blocks_in_MCU * 128)
            setReg(ctx, 11, coef);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, buffer);
            call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1BCu) + 4u), {}); // decode_mcu
            setReg(ctx, 11, coef);
            if (reg64(ctx, 2) == 0)
            {
                g.st32(coef + 0x14u, col);
                g.st32(coef + 0x18u, static_cast<uint32_t>(yoffset));
                return ret(ctx, 0u); // JPEG_SUSPENDED
            }
            uint32_t blkn = 0;
            setReg(ctx, 10, blkn);
            setReg(ctx, 6, 0);
            const bool notLastCol = col < lastMcuCol;
            for (int32_t ci = 0; ci < i32(cinfo + 0x148u); ++ci)
            {
                const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
                setReg(ctx, 9, static_cast<uint32_t>(ci + 1));
                if (g.ld32(comp + 0x30u) == 0)
                {
                    blkn += g.ld32(comp + 0x3Cu);
                    setReg(ctx, 10, blkn);
                }
                else
                {
                    const uint32_t index = g.ld32(comp + 4u);
                    const uint32_t idct = g.ld32(g.ld32(cinfo + 0x1C0u) + (index << 2) + 4u);
                    const int32_t usefulWidth = i32(comp + (notLastCol ? 0x34u : 0x44u));
                    const int64_t rowOff = static_cast<int64_t>(yoffset) * i32(comp + 0x24u);
                    setLoHi(rowOff);
                    setReg(ctx, 6, 0);
                    const int64_t startCol = static_cast<int64_t>(static_cast<int32_t>(col)) * i32(comp + 0x40u);
                    setLoHi(startCol);
                    uint32_t outputPtr = g.ld32(outputBuf + (index << 2)) + (static_cast<uint32_t>(rowOff) << 2);
                    for (int32_t yindex = 0; yindex < i32(comp + 0x38u); ++yindex)
                    {
                        if (g.ld32(cinfo + 0x94u) < lastImcuRow || yoffset + yindex < i32(comp + 0x48u))
                        {
                            uint32_t outputCol = static_cast<uint32_t>(startCol);
                            uint32_t block = g.ld32(frame.at(0xC)) + (blkn << 2);
                            for (int32_t x = usefulWidth; x > 0; --x, block += 4u)
                            {
                                setReg64(ctx, 4, cinfo64);
                                setReg(ctx, 5, comp);
                                setReg(ctx, 6, g.ld32(block));
                                setReg(ctx, 7, outputPtr);
                                setReg(ctx, 8, outputCol);
                                call(rdram, ctx, runtime, idct, {}); // inverse_DCT
                                setReg(ctx, 9, static_cast<uint32_t>(ci + 1));
                                setReg(ctx, 10, blkn);
                                setReg(ctx, 11, coef);
                                outputCol += g.ld32(comp + 0x24u);
                            }
                        }
                        setReg(ctx, 6, static_cast<uint32_t>(yindex + 1));
                        blkn += g.ld32(comp + 0x34u);
                        setReg(ctx, 10, blkn);
                        outputPtr += g.ld32(comp + 0x24u) << 2;
                    }
                }
                setReg(ctx, 6, static_cast<uint32_t>(ci + 1));
            }
        }
    }

    g.st32(cinfo + 0x9Cu, g.ld32(cinfo + 0x9Cu) + 1u);
    const uint32_t row = g.ld32(cinfo + 0x94u) + 1u, total = g.ld32(cinfo + 0x140u);
    g.st32(cinfo + 0x94u, row);
    if (row < total)
    {
        // start_iMCU_row
        uint32_t rows = 1;
        if (!(i32(cinfo + 0x148u) >= 2))
        {
            const uint32_t comp0 = g.ld32(cinfo + 0x14Cu);
            rows = row < total - 1u ? g.ld32(comp0 + 0xCu) : g.ld32(comp0 + 0x48u);
        }
        g.st32(coef + 0x1Cu, rows);
        g.st32(coef + 0x18u, 0);
        g.st32(coef + 0x14u, 0);
        return ret(ctx, 3u); // JPEG_ROW_COMPLETED
    }
    setReg64(ctx, 4, cinfo64);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B4u) + 0xCu), {}); // finish_input_pass
    ret(ctx, 4u); // JPEG_SCAN_COMPLETED
}
} // namespace fn_0021c120

// ===== 0x21C450 ConsumeData_21C450 (was 0021c450_ConsumeData_21C450.cpp) =====
// 0x21C450 ConsumeData(cinfo): libjpeg jdcoefct consume_data. Takes each scan component's rows of the virtual
// coefficient arrays for the input row (access_virt_barray cinfo +4: +0x20, writable), then for each MCU row of
// the iMCU row (coef +0x1AC: offset +0x18, rows +0x1C) and each MCU from the saved column (+0x14) on, points the
// MCU block list (coef +0x20) at the blocks and decodes it (entropy +0x1BC: +4). A suspended decode saves the
// place and returns 0. After the row, the input row steps on: 3 with the next row set up (start_iMCU_row inline),
// or 4 after finish_input_pass (inputctl +0x1B4: +0xC).
#include "ps2x_decomp.h"
namespace fn_0021c450 {
PS2X_DECOMP(0x21C450, ConsumeData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const int saves[6][2] = {{16, 0x70}, {17, 0x60}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {21, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));

    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };
    const uint32_t coef = g.ld32(cinfo + 0x1ACu);
    const uint32_t buffers = frame.at(0);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        const uint32_t vSamp = g.ld32(comp + 0xCu);
        const uint32_t first = mult(g.ld32(cinfo + 0x94u), vSamp);
        setReg(ctx, 9, comp);
        const uint32_t array = g.ld32(coef + 0x48u + (g.ld32(comp + 4u) << 2));
        g.st32(buffers + static_cast<uint32_t>(ci) * 4u,
               call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 0x20u), {cinfo, array, first, vSamp, 1u})); // access_virt_barray
    }

    const uint32_t mcuBuffer = coef + 0x20u;
    for (int32_t y = static_cast<int32_t>(g.ld32(coef + 0x18u)); y < static_cast<int32_t>(g.ld32(coef + 0x1Cu)); ++y)
    {
        for (uint32_t col = g.ld32(coef + 0x14u); col < g.ld32(cinfo + 0x15Cu); ++col)
        {
            uint32_t blkn = 0;
            setReg(ctx, 11, 0u);
            for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
            {
                const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
                setReg(ctx, 9, comp);
                const uint32_t startCol = mult(col, g.ld32(comp + 0x34u));
                if (static_cast<int32_t>(g.ld32(comp + 0x38u)) <= 0)
                    continue;
                const uint32_t buffer = g.ld32(buffers + static_cast<uint32_t>(ci) * 4u);
                setReg(ctx, 10, startCol << 7);
                setReg(ctx, 8, buffer);
                setReg(ctx, 7, mcuBuffer);
                for (int32_t yi = 0; yi < static_cast<int32_t>(g.ld32(comp + 0x38u)); ++yi)
                {
                    uint32_t block = g.ld32(buffer + static_cast<uint32_t>(yi + y) * 4u) + (startCol << 7);
                    setReg(ctx, 6, static_cast<uint32_t>(yi) + 1u);
                    for (int32_t xi = 0; xi < static_cast<int32_t>(g.ld32(comp + 0x34u)); ++xi, block += 0x80u)
                    {
                        g.st32(mcuBuffer + blkn * 4u, block);
                        ++blkn;
                        setReg(ctx, 11, blkn);
                    }
                }
            }
            if (call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1BCu) + 4u), {cinfo, mcuBuffer}) == 0) // decode_mcu
            {
                g.st32(coef + 0x14u, col);
                g.st32(coef + 0x18u, static_cast<uint32_t>(y));
                ret(ctx, 0u); // JPEG_SUSPENDED
                return;
            }
        }
        g.st32(coef + 0x14u, 0u);
    }

    const uint32_t row = g.ld32(cinfo + 0x94u) + 1u, total = g.ld32(cinfo + 0x140u);
    g.st32(cinfo + 0x94u, row);
    if (row < total)
    {
        // start_iMCU_row
        const uint32_t c = g.ld32(cinfo + 0x1ACu);
        if (static_cast<int32_t>(g.ld32(cinfo + 0x148u)) >= 2)
            g.st32(c + 0x1Cu, 1u);
        else if (row < total - 1u)
            g.st32(c + 0x1Cu, g.ld32(g.ld32(cinfo + 0x14Cu) + 0xCu));
        else
            g.st32(c + 0x1Cu, g.ld32(g.ld32(cinfo + 0x14Cu) + 0x48u));
        g.st32(c + 0x18u, 0u);
        g.st32(c + 0x14u, 0u);
        ret(ctx, 3u); // JPEG_ROW_COMPLETED
        return;
    }
    setReg(ctx, 5, total);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B4u) + 0xCu), {cinfo}); // finish_input_pass
    ret(ctx, 4u); // JPEG_SCAN_COMPLETED
}
} // namespace fn_0021c450

// ===== 0x21C6C8 DecompressData_21C6C8 (was 0021c6c8_DecompressData_21C6C8.cpp) =====
// 0x21C6C8 DecompressData(cinfo, output): libjpeg jdcoefct decompress_data (buffered image). Lets the input side
// run ahead (inputctl +0x1B4: consume_input) until it has passed the output row (input scan +0x90 / row +0x94
// against output scan +0x98 / row +0x9C), returning 0 when it suspends. Then for each needed component (+0xD8,
// 0x54 bytes) it takes the row's coefficient blocks from the virtual array (coef +0x1AC: +0x48 + ci * 4, through
// access_virt_barray cinfo +4: +0x20), works out the block rows (a partial last row: height in blocks mod
// v_samp), and runs the component's inverse DCT (+0x1C0: +4 + ci * 4) on every block into output[ci]. Returns 3
// (row done) or 4 (scan done) after stepping the output row.
#include "ps2x_decomp.h"
namespace fn_0021c6c8 {
PS2X_DECOMP(0x21C6C8, DecompressData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), output = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const int saves[9][2] = {{19, 0xA0}, {16, 0xD0}, {17, 0xC0}, {18, 0xB0}, {20, 0x90}, {21, 0x80}, {22, 0x70}, {23, 0x60}, {30, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));

    const uint32_t coef = g.ld32(cinfo + 0x1ACu);
    const uint32_t lastRow = g.ld32(cinfo + 0x140u) - 1u;
    setReg(ctx, 5, g.ld32(cinfo + 0x98u));
    setReg(ctx, 6, g.ld32(cinfo + 0x90u));
    // wait for the input side
    for (;;)
    {
        const int32_t inScan = static_cast<int32_t>(g.ld32(cinfo + 0x90u)), outScan = static_cast<int32_t>(g.ld32(cinfo + 0x98u));
        if (!(inScan < outScan || (inScan == outScan && !(g.ld32(cinfo + 0x9Cu) < g.ld32(cinfo + 0x94u)))))
            break;
        if (call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1B4u)), {cinfo}) == 0) // consume_input
        {
            ret(ctx, 0u); // JPEG_SUSPENDED
            return;
        }
        setReg(ctx, 5, g.ld32(cinfo + 0x90u));
    }

    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        if (g.ld32(comp + 0x30u) == 0) // not needed
            continue;
        const uint32_t outRow = g.ld32(cinfo + 0x9Cu);
        const uint32_t vSamp = g.ld32(comp + 0xCu);
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(outRow)) * static_cast<int32_t>(vSamp);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        setReg(ctx, 9, comp + 0x54u);
        setReg(ctx, 10, static_cast<uint32_t>(ci) + 1u);
        const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 0x20u),
                                     {cinfo, g.ld32(coef + 0x48u + static_cast<uint32_t>(ci) * 4u), static_cast<uint32_t>(product), vSamp, 0u}); // access_virt_barray
        int32_t blockRows;
        if (g.ld32(cinfo + 0x9Cu) < lastRow)
            blockRows = static_cast<int32_t>(g.ld32(comp + 0xCu));
        else
        {
            const uint32_t v = g.ld32(comp + 0xCu), height = g.ld32(comp + 0x20u);
            uint32_t rem;
            if (v == 0)
            {
                // PS2RECOMP-QUIRK: the break 7 goes to handleBreak and the game keeps going (the PS2 traps); divu by 0
                // then leaves lo all ones and the dividend in HI
                runtime->handleBreak(rdram, ctx);
                ctx->lo = sext(0xFFFFFFFFu);
                rem = height;
            }
            else
            {
                ctx->lo = sext(height / v);
                rem = height % v;
            }
            ctx->hi = sext(rem);
            blockRows = static_cast<int32_t>(rem != 0 ? rem : v);
        }
        const uint32_t idct = g.ld32(g.ld32(cinfo + 0x1C0u) + 4u + static_cast<uint32_t>(ci) * 4u);
        uint32_t out = g.ld32(output + static_cast<uint32_t>(ci) * 4u);
        for (int32_t row = 0; row < blockRows; ++row)
        {
            uint32_t block = g.ld32(buffer + static_cast<uint32_t>(row) * 4u);
            uint32_t col = 0;
            for (uint32_t n = 0; n < g.ld32(comp + 0x1Cu); ++n, block += 0x80u)
            {
                setReg(ctx, 9, comp + 0x54u);
                setReg(ctx, 10, static_cast<uint32_t>(ci) + 1u);
                setReg(ctx, 11, buffer);
                call(rdram, ctx, runtime, idct, {cinfo, comp, block, out, col}); // inverse_DCT
                col += g.ld32(comp + 0x24u);
            }
            out += g.ld32(comp + 0x24u) << 2;
        }
        setReg(ctx, 9, comp + 0x54u); // saved around the calls
        setReg(ctx, 10, static_cast<uint32_t>(ci) + 1u);
        setReg(ctx, 11, buffer);
    }
    const uint32_t next = g.ld32(cinfo + 0x9Cu) + 1u;
    g.st32(cinfo + 0x9Cu, next);
    ret(ctx, next < g.ld32(cinfo + 0x140u) ? 3u : 4u);
}
} // namespace fn_0021c6c8

// ===== 0x21C918 SmoothingOk_21C918 (was 0021c918_SmoothingOk_21C918.cpp) =====
// 0x21C918 SmoothingOk(cinfo): libjpeg jdcoefct smoothing_ok. Only for a progressive image (+0xDC) with coefficient
// bits (+0xA0, 64 ints per component); the coefficient controller (+0x1AC) gets its latch (+0x70, six ints per
// component, made once with alloc_small(cinfo, 1, components * 0x18)). Each component (+0xD8, 0x54 bytes each,
// count +0x24) needs a quant table (+0x4C) whose values 0, 1, 8, 16, 9 and 2 are all set and a known DC bit count
// (bits[0] >= 0), else 0. Bits 1-5 are latched; returns 1 if any of them is set.
#include "ps2x_decomp.h"
namespace fn_0021c918 {
PS2X_DECOMP(0x21C918, SmoothingOk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t coef = g.ld32(cinfo + 0x1ACu);
    if (g.ld32(cinfo + 0xDCu) == 0 || g.ld32(cinfo + 0xA0u) == 0)
    {
        ret(ctx, 0u);
        return;
    }
    if (g.ld32(coef + 0x70u) == 0)
    {
        const int64_t bytes = static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x24u))) * 0x18;
        ctx->lo = sext(static_cast<uint32_t>(bytes));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(bytes) >> 32));
        const uint32_t mem = g.ld32(cinfo + 4u);
        const uint32_t fn = g.ld32(mem);
        setReg(ctx, 3, mem);
        g.st32(coef + 0x70u, call(rdram, ctx, runtime, fn, {cinfo, 1u, static_cast<uint32_t>(bytes)})); // alloc_small
    }

    uint32_t latch = g.ld32(coef + 0x70u);
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    uint32_t useful = 0;
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u, latch += 0x18u)
    {
        const uint32_t q = g.ld32(comp + 0x4Cu);
        if (q == 0 || g.ld16(q) == 0 || g.ld16(q + 2u) == 0 || g.ld16(q + 0x10u) == 0 || g.ld16(q + 0x20u) == 0 ||
            g.ld16(q + 0x12u) == 0 || g.ld16(q + 4u) == 0)
        {
            ret(ctx, 0u);
            return;
        }
        const uint32_t bits = g.ld32(cinfo + 0xA0u) + static_cast<uint32_t>(ci) * 0x100u;
        if (static_cast<int32_t>(g.ld32(bits)) < 0)
        {
            ret(ctx, 0u);
            return;
        }
        for (uint32_t k = 1; k <= 5; ++k)
        {
            g.st32(latch + 4u * k, g.ld32(bits + 4u * k));
            if (g.ld32(bits + 4u * k) != 0)
                useful = 1;
        }
    }
    ret(ctx, useful);
}
} // namespace fn_0021c918

// ===== 0x21CA68 DecompressSmoothData_21CA68 (was 0021ca68_DecompressSmoothData_21CA68.cpp) =====
// 0x21CA68 DecompressSmoothData(cinfo, output_buf): libjpeg jdcoefct.c decompress_smooth_data. First makes the
// input side run ahead (consume_input) until it is past the row being output; then for every needed component
// fetches its blocks from the virtual array (access_virt_barray, the previous and next iMCU rows too) and, block by
// block, copies the block (jcopy_block_row 0x212248), estimates missing low AC coefficients from the nine
// neighbouring DC values (K.8 of the JPEG spec, with muldi3 0x1F9390 / __divdi3 0x328AE0 on 64-bit values, clamped
// to the coefficient's known bits) and runs the inverse DCT. Returns 3 (row completed) or 4 (scan completed), or 0
// when the input suspends. The DC values live in the frame and a0-t3 are mirrored as the game leaves them, since
// the calls see them.
#include "ps2x_decomp.h"
#include "decomp_d.h"
namespace fn_0021ca68 {
PS2X_DECOMP(0x21CA68, DecompressSmoothData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x1E0);
    const int saves[9][2] = {{18, 0x1B0}, {16, 0x1D0}, {17, 0x1C0}, {19, 0x1A0}, {20, 0x190},
                             {21, 0x180}, {22, 0x170}, {23, 0x160}, {30, 0x150}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x140), reg64(ctx, 31));
    const uint32_t ws = frame.at(0); // the workspace block
    const auto F = [&](uint32_t off) { return frame.at(off); };
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
        ret(ctx, v0);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4];
    const auto u = [](uint64_t v) { return static_cast<uint32_t>(v); };
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    const auto mult = [&](uint32_t x, uint32_t y) { // mult: lo / hi = the signed 64-bit product
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return p;
    };
    reload();

    g.st32(F(0x80), arg(ctx, 1));
    a1 = sext(g.ld32(cinfo + 0x90u)); // input_scan_number
    const uint32_t coef = g.ld32(cinfo + 0x1ACu);
    a0 = sext(g.ld32(cinfo + 0x98u)); // output_scan_number
    g.st32(F(0x84), coef);
    g.st32(F(0x88), g.ld32(cinfo + 0x140u) - 1u); // last_iMCU_row
    // make the input run ahead of the output
    if (!(static_cast<int32_t>(u(a0)) < static_cast<int32_t>(u(a1))))
        for (;;)
        {
            const uint32_t inputctl = g.ld32(cinfo + 0x1B4u);
            a2 = sext(inputctl);
            if (g.ld32(inputctl + 0x14u) != 0) // eoi_reached
                break;
            if (u(a1) == u(a0))
            {
                const uint32_t delta = g.ld32(cinfo + 0x190u) == 0 ? 1u : 0u; // Ss == 0: a DC scan
                a0 = sext(g.ld32(cinfo + 0x94u));
                if (g.ld32(cinfo + 0x9Cu) + delta < u(a0))
                    break;
            }
            a0 = sext(cinfo);
            if (callAt(g.ld32(u(a2))) == 0) // consume_input
                return finish(0u);
            a1 = sext(g.ld32(cinfo + 0x90u));
            a0 = sext(g.ld32(cinfo + 0x98u));
            if (static_cast<int32_t>(u(a0)) < static_cast<int32_t>(u(a1)))
                break;
        }

    for (uint32_t ci = 0; static_cast<int32_t>(ci) < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci)
    {
        const uint32_t comp = ci == 0 ? g.ld32(cinfo + 0xD8u) : g.ld32(F(0x130));
        g.st32(F(0x128), ci + 1u);
        a0 = sext(comp + 0x54u);
        g.st32(F(0x130), comp + 0x54u);
        if (g.ld32(comp + 0x30u) == 0) // component_needed
            continue;
        const uint32_t outRow = g.ld32(cinfo + 0x9Cu), vSamp = g.ld32(comp + 0xCu);
        a1 = sext(g.ld32(F(0x88)));
        a2 = sext(outRow);
        if (outRow < u(a1))
        {
            g.st32(F(0xB0), 0u); // last_row = FALSE
            g.st32(F(0x94), vSamp);
            a3 = sext(vSamp * 2u);
            t0 = sext(g.ld32(F(0x94)));
        }
        else
        {
            g.st32(F(0xB0), 1u);
            if (vSamp == 0)
                divZeroBreak(rdram, ctx, runtime);
            t0 = sext(vSamp);
            a0 = sext(g.ld32(comp + 0x20u));
            divuLo(ctx, u(a0), vSamp); // height_in_blocks % v_samp_factor
            const uint32_t rest = static_cast<uint32_t>(ctx->hi);
            const uint32_t rows = rest != 0 ? rest : vSamp;
            g.st32(F(0x94), rows);
            a3 = sext(rows);
        }
        uint32_t buffer;
        if (outRow != 0)
        {
            a2 = sext(outRow - 1u);
            mult(u(a2), u(t0));
            a0 = sext(g.ld32(cinfo + 4u));
            a3 = sext(u(a3) + u(t0)); // the prior iMCU row too
            t0 = 0;
            a1 = sext(g.ld32(coef + 0x48u + ci * 4u));
            a2 = ctx->lo;
            const uint32_t fn = g.ld32(u(a0) + 0x20u);
            a0 = sext(cinfo);
            const uint32_t v0 = u(callAt(fn)); // access_virt_barray
            g.st32(F(0xAC), 0u);
            buffer = v0 + g.ld32(comp + 0xCu) * 4u;
        }
        else
        {
            a2 = sext(outRow - 1u);
            t0 = 0;
            const uint32_t fn = g.ld32(g.ld32(cinfo + 4u) + 0x20u);
            a1 = sext(g.ld32(coef + 0x48u + ci * 4u));
            a0 = sext(cinfo);
            a2 = 0;
            g.st32(F(0xAC), 1u);
            buffer = u(callAt(fn));
        }
        g.st32(F(0x98), buffer);
        const uint32_t qt = g.ld32(comp + 0x4Cu);
        mult(ci, 0x18u);
        g.st64(F(0xC8), g.ld16(qt + 4u));   // Q02
        g.st32(F(0x128), ci + 1u);
        g.st64(F(0xB8), g.ld16(qt));        // Q00
        g.st32(F(0xB4), g.ld32(coef + 0x70u) + ci * 0x18u); // coef_bits
        g.st64(F(0xC0), g.ld16(qt + 2u));   // Q01
        g.st64(F(0xD0), g.ld16(qt + 0x10u)); // Q10
        a1 = 0;
        g.st32(F(0x130), comp + 0x54u);
        g.st64(F(0xE0), g.ld16(qt + 0x20u)); // Q20
        g.st64(F(0xD8), g.ld16(qt + 0x12u)); // Q11
        g.st32(F(0xA8), g.ld32(g.ld32(cinfo + 0x1C0u) + ci * 4u + 4u)); // inverse_DCT[ci]
        a0 = sext(g.ld32(F(0x94)));
        a2 = sext(g.ld32(g.ld32(F(0x80)) + ci * 4u));
        a3 = g.ld16(qt + 0x20u);
        g.st32(F(0xA0), u(a2)); // output_ptr
        if (static_cast<int32_t>(u(a0)) <= 0)
            continue;

        for (uint32_t blockRow = 0;;)
        {
            const uint32_t rowAt = F(0x98);
            const uint32_t bufferPtr0 = g.ld32(g.ld32(rowAt) + blockRow * 4u);
            uint32_t bufferPtr = bufferPtr0;
            a3 = sext(g.ld32(F(0xAC)));
            a2 = sext(g.ld32(rowAt));
            a0 = sext(g.ld32(rowAt));
            if (u(a3) != 0 && blockRow == 0)
                g.st32(F(0x9C), bufferPtr); // prev_block_row
            else
                g.st32(F(0x9C), g.ld32(g.ld32(rowAt) + blockRow * 4u - 4u));
            a2 = sext(g.ld32(F(0xB0)));
            a3 = sext(g.ld32(F(0x94)));
            uint32_t next;
            if (u(a2) != 0 && blockRow == u(a3) - 1u)
                next = bufferPtr;
            else
                next = g.ld32(g.ld32(rowAt) + blockRow * 4u + 4u);
            const uint32_t prev0 = g.ld32(F(0x9C));
            a2 = sext(prev0);
            a1 = sext(blockRow + 1u);
            const uint64_t q01Shift = g.ld64(F(0xC0)) << 8;
            int32_t dc3 = static_cast<int16_t>(g.ld16(prev0));
            g.st32(F(0x12C), blockRow + 1u);
            int32_t dc6 = static_cast<int16_t>(g.ld16(bufferPtr));
            g.st32(F(0xA4), 0u); // output_col
            int32_t dc9 = static_cast<int16_t>(g.ld16(next));
            g.st32(F(0xEC), static_cast<uint32_t>(dc3)); // DC2
            g.st32(F(0x90), g.ld32(comp + 0x1Cu) - 1u);   // last_block_column
            g.st32(F(0xE8), static_cast<uint32_t>(dc3)); // DC1
            g.st32(F(0xF4), static_cast<uint32_t>(dc6)); // DC5
            g.st32(F(0xF0), static_cast<uint32_t>(dc6)); // DC4
            g.st32(F(0xFC), static_cast<uint32_t>(dc9)); // DC8
            g.st32(F(0xF8), static_cast<uint32_t>(dc9)); // DC7
            g.st32(F(0x8C), 0u);                         // block_num
            g.st64(F(0x100), q01Shift);
            g.st64(F(0x108), g.ld64(F(0xD0)) << 8);
            g.st64(F(0x110), g.ld64(F(0xE0)) << 8);
            g.st64(F(0x118), g.ld64(F(0xD8)) << 8);
            g.st64(F(0x120), g.ld64(F(0xC8)) << 8);
            a3 = q01Shift;
            a0 = g.ld64(F(0xD8)) << 8;
            a1 = g.ld64(F(0xC8)) << 8;

            for (;;) // one block
            {
                a0 = sext(bufferPtr);
                a1 = sext(ws);
                a2 = 1;
                callAt(0x212248u); // jcopy_block_row(buffer_ptr, workspace, 1)
                a2 = sext(g.ld32(F(0x8C)));
                a3 = sext(g.ld32(F(0x90)));
                if (u(a2) < u(a3))
                {
                    dc6 = static_cast<int16_t>(g.ld16(bufferPtr + 0x80u));
                    dc3 = static_cast<int16_t>(g.ld16(g.ld32(F(0x9C)) + 0x80u));
                    dc9 = static_cast<int16_t>(g.ld16(next + 0x80u));
                }
                // one AC estimate: num = Q00 * k * (DC combination), pred = (Q << 7 +- num) / (Q << 8), clamped
                // to the coefficient's known bits. dc2 / dc1: the DC value the game leaves in a3 while working.
                const auto estimate = [&](uint32_t bitsIndex, uint32_t coefAt, bool signedLoad, int32_t k,
                                          int32_t dcs, uint32_t qAt, uint32_t qShiftAt, int a3From,
                                          bool negLoadsA2) {
                    const uint32_t al = g.ld32(g.ld32(F(0xB4)) + bitsIndex * 4u);
                    const uint32_t c = signedLoad ? static_cast<uint32_t>(static_cast<int16_t>(g.ld16(coefAt)))
                                                  : g.ld16(coefAt);
                    if (al == 0 || c != 0)
                        return;
                    if (a3From != 0)
                        a3 = sext(g.ld32(F(static_cast<uint32_t>(a3From))));
                    const int64_t product = mult(static_cast<uint32_t>(dcs), static_cast<uint32_t>(k));
                    a0 = g.ld64(F(0xB8));
                    a1 = static_cast<uint64_t>(product);
                    const uint64_t num = callAt(0x1F9390u); // muldi3
                    const uint64_t q = g.ld64(F(qAt));
                    a1 = g.ld64(F(qShiftAt));
                    if (static_cast<int64_t>(num) >= 0)
                        a0 = (q << 7) + num;
                    else
                    {
                        if (negLoadsA2)
                            a2 = q;
                        a0 = (q << 7) - num;
                    }
                    int32_t pred = static_cast<int32_t>(u(callAt(0x328AE0u))); // __divdi3
                    const uint32_t limit = 1u << (al & 31u);
                    if (static_cast<int32_t>(al) > 0 && !(pred < static_cast<int32_t>(limit)))
                        pred = static_cast<int32_t>(limit - 1u);
                    if (static_cast<int64_t>(num) < 0)
                        pred = -pred;
                    a0 = sext(static_cast<uint32_t>(pred));
                    g.st16(coefAt, static_cast<uint16_t>(pred));
                };
                const auto dc = [&](uint32_t off) { return static_cast<int32_t>(g.ld32(F(off))); };
                a2 = sext(g.ld32(F(0xB4)));
                estimate(1, ws + 2u, false, 36, dc(0xF0) - dc6, 0xC0, 0x100, 0, false);        // AC01
                a2 = sext(g.ld32(F(0xB4)));
                estimate(2, ws + 0x10u, true, 36, dc(0xEC) - dc(0xFC), 0xD0, 0x108, 0xEC, false); // AC10
                a2 = sext(g.ld32(F(0xB4)));
                estimate(3, ws + 0x20u, true, 9, dc(0xEC) + dc(0xFC) - dc(0xF4) * 2, 0xE0, 0x110, 0xEC, false); // AC20
                a2 = sext(g.ld32(F(0xB4)));
                estimate(4, ws + 0x12u, true, 5, dc(0xE8) - dc3 - dc(0xF8) + dc9, 0xD8, 0x118, 0xE8, true); // AC11
                a3 = sext(g.ld32(F(0xB4)));
                estimate(5, ws + 4u, false, 9, dc(0xF0) + dc6 - dc(0xF4) * 2, 0xC8, 0x120, 0, false); // AC02

                // the inverse DCT
                a0 = sext(cinfo);
                t0 = sext(g.ld32(F(0xA4)));
                a1 = sext(comp);
                a3 = sext(g.ld32(F(0xA0)));
                a2 = sext(ws);
                bufferPtr += 0x80u;
                g.st32(F(0xE8), g.ld32(F(0xEC))); // DC1 = DC2
                next += 0x80u;
                callAt(g.ld32(F(0xA8)));
                // slide the DC values along
                g.st32(F(0xF0), g.ld32(F(0xF4))); // DC4 = DC5
                const uint32_t scaled = g.ld32(comp + 0x24u);
                a1 = sext(g.ld32(F(0xFC)));
                a2 = sext(g.ld32(F(0x8C)) + 1u);
                a3 = sext(g.ld32(F(0x9C)) + 0x80u);
                a0 = sext(g.ld32(F(0x90)));
                g.st32(F(0xF8), u(a1));                  // DC7 = DC8
                g.st32(F(0xA4), g.ld32(F(0xA4)) + scaled); // output_col
                g.st32(F(0x8C), u(a2));
                g.st32(F(0xEC), static_cast<uint32_t>(dc3)); // DC2 = DC3
                g.st32(F(0xF4), static_cast<uint32_t>(dc6)); // DC5 = DC6
                g.st32(F(0xFC), static_cast<uint32_t>(dc9)); // DC8 = DC9
                g.st32(F(0x9C), u(a3));
                if (u(a0) < u(a2))
                {
                    a2 = sext(g.ld32(F(0xA0)) + scaled * 4u);
                    a1 = sext(g.ld32(F(0x12C)));
                    a3 = sext(g.ld32(F(0x94)));
                    g.st32(F(0xA0), u(a2)); // output_ptr
                    break;
                }
            }
            blockRow = u(a1);
            if (!(static_cast<int32_t>(blockRow) < static_cast<int32_t>(u(a3))))
                break;
        }
    }

    const uint32_t row = g.ld32(cinfo + 0x9Cu) + 1u;
    g.st32(cinfo + 0x9Cu, row);
    finish(row < g.ld32(cinfo + 0x140u) ? 3u : 4u);
}
} // namespace fn_0021ca68

// ===== 0x21D2A0 InitCoefController_21D2A0 (was 0021d2a0_InitCoefController_21D2A0.cpp) =====
// 0x21D2A0 InitCoefController(cinfo, needFullBuffer): libjpeg jinit_d_coef_controller. A 0x74-byte controller from
// the image pool (+0x1AC) with start_input_pass / start_output_pass. With a full buffer, a virtual block array per
// component (+0xD8, 0x54 each; rows v_samp_factor, three times that when progressive +0xDC), sizes rounded up
// (jround_up 0x2121A0) to the sampling factors, and the multi-scan consume / decompress; otherwise ten block
// pointers into one 0x500-byte block (0x80 apart) and the single-pass ones. Returns what the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_0021d2a0 {
PS2X_DECOMP(0x21D2A0, InitCoefController, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), needFull = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {20, 0x50}, {21, 0x40}, {17, 0x80}, {18, 0x70},
                             {19, 0x60}, {22, 0x30}, {23, 0x20}, {30, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // alloc_small(cinfo, JPOOL_IMAGE, 0x74); a0 is still cinfo
    const uint32_t coef = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x74u});
    g.st32(cinfo + 0x1ACu, coef);
    g.st32(coef, 0x21D450u);      // start_input_pass
    g.st32(coef + 8u, 0x21D4A0u); // start_output_pass
    g.st32(coef + 0x70u, 0u);
    const auto roundUp = [&](uint32_t a, uint32_t b) {
        setReg64(ctx, 4, a); // lwu: zero-extended
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x2121A0u, {}); // jround_up
        return reg(ctx, 2);
    };
    if (needFull != 0)
    {
        const uint32_t wholeImage = coef + 0x48u;
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
        {
            uint32_t accessRows = g.ld32(comp + 0xCu);
            if (g.ld32(cinfo + 0xDCu) != 0) // progressive_mode
                accessRows *= 3u;
            const uint32_t width = roundUp(g.ld32(comp + 0x1Cu), g.ld32(comp + 8u));
            const uint32_t mem = g.ld32(cinfo + 4u);
            const uint32_t height = roundUp(g.ld32(comp + 0x20u), g.ld32(comp + 0xCu));
            // request_virt_barray(cinfo, JPOOL_IMAGE, TRUE, width, height, access rows)
            const uint32_t arr = call(rdram, ctx, runtime, g.ld32(mem + 0x14u), {cinfo, 1u, 1u, width, height, accessRows});
            g.st32(wholeImage + static_cast<uint32_t>(ci) * 4u, arr);
        }
        g.st32(coef + 0x10u, wholeImage);
        g.st32(coef + 4u, 0x21C450u);   // consume_data
        g.st32(coef + 0xCu, 0x21C6C8u); // decompress_data
        return ret(ctx, 0x21C6C8u);
    }
    // alloc_large(cinfo, JPOOL_IMAGE, 10 blocks)
    const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 4u), {cinfo, 1u, 0x500u});
    for (int32_t i = 9; i >= 0; --i)
        g.st32(coef + 0x20u + static_cast<uint32_t>(i) * 4u, buffer + static_cast<uint32_t>(i) * 0x80u);
    g.st32(coef + 4u, 0x21D510u);   // dummy_consume_data
    g.st32(coef + 0xCu, 0x21C120u); // decompress_onepass
    g.st32(coef + 0x10u, 0u);
    ret(ctx, 0x21C120u);
}
} // namespace fn_0021d2a0

// ===== 0x21D450 ResetPlayback1AC (was 0021d450_ResetPlayback1AC.cpp) =====
// 0x21D450 ResetPlayback1AC(obj): obj+0x94 = 0; with s = word obj+0x1AC: s+0x1C = 1 when the count at obj+0x148 is
// 2 or more (returns 1); otherwise s+0x1C = word (word obj+0x14C)+0x48 when obj+0x140 is 1, else +0xC of it
// (returns word obj+0x14C). Then s+0x18 = 0 and s+0x14 = 0.
#include "ps2x_decomp.h"
namespace fn_0021d450 {
PS2X_DECOMP(0x21D450, ResetPlayback1AC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(ld32(rdram, obj + 0x148u));
    const uint32_t state = ld32(rdram, obj + 0x1ACu);
    setReg(ctx, 5, state);
    st32(rdram, obj + 0x94u, 0);
    uint32_t result;
    if (count >= 2)
    {
        result = 1;
        st32(rdram, state + 0x1Cu, 1);
    }
    else
    {
        const bool first = ld32(rdram, obj + 0x140u) - 1u == 0;
        result = ld32(rdram, obj + 0x14Cu);
        const uint32_t value = ld32(rdram, result + (first ? 0x48u : 0xCu));
        setReg(ctx, 3, value);
        st32(rdram, state + 0x1Cu, value);
    }
    st32(rdram, state + 0x18u, 0);
    st32(rdram, state + 0x14u, 0);
    ret(ctx, result);
}
} // namespace fn_0021d450

// ===== 0x21D4A0 PickStepper1AC (was 0021d4a0_PickStepper1AC.cpp) =====
// 0x21D4A0 PickStepper1AC(obj): with s = word obj+0x1AC: when s+0x10 is set, s+0xC = 0x21CA68 if obj+0x50 is set
// and 0x21C918(obj) says yes, else 0x21C6C8 (that address is returned). obj+0x9C = 0 either way.
#include "ps2x_decomp.h"
namespace fn_0021d4a0 {
PS2X_DECOMP(0x21D4A0, PickStepper1AC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1ACu);
    if (ld32(rdram, state + 0x10u) == 0)
    {
        st32(rdram, obj + 0x9Cu, 0);
        ret(ctx, 0);
        return;
    }
    uint32_t stepper = 0x21C6C8u;
    if (ld32(rdram, obj + 0x50u) != 0 && call(rdram, ctx, runtime, 0x21C918u, {obj}) != 0)
        stepper = 0x21CA68u;
    st32(rdram, state + 0xCu, stepper);
    st32(rdram, obj + 0x9Cu, 0);
    ret(ctx, stepper);
}
} // namespace fn_0021d4a0

// ===== 0x21D510 ReturnZero_21D510 (was 0021d510_ReturnZero_21D510.cpp) =====
// 0x21D510 ReturnZero_21D510(): returns 0.
#include "ps2x_decomp.h"
namespace fn_0021d510 {
PS2X_DECOMP(0x21D510, ReturnZero_21D510, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
} // namespace fn_0021d510

// ===== 0x21D518 BuildYccRgbTable_21D518 (was 0021d518_BuildYccRgbTable_21D518.cpp) =====
// 0x21D518 BuildYccRgbTable_21D518(cinfo): libjpeg's build_ycc_rgb_table for the colour converter (+0x1C8): four tables are allocated (the
// memory manager +4's first callback(cinfo, 1, size) for 0x400, 0x400, 0x800 and 0x800 bytes, kept at +0x8, +0xC,
// +0x10, +0x14) and filled for x = i - 128, i = 0..255: Cr->R and Cb->B as 32-bit (FIX(1.402) x + 0.5) >> 16 and
// (FIX(1.772) x + 0.5) >> 16, Cr->G and Cb->G as 64-bit -FIX(0.71414) x and -FIX(0.34414) x + 0.5 (16.16 fixed
// point). Returns the last table.
#include "ps2x_decomp.h"
namespace fn_0021d518 {
PS2X_DECOMP(0x21D518, BuildYccRgbTable_21D518, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x30);

    const uint32_t state = g.ld32(cinfo + 0x1C8u);
    static const uint32_t kOffsets[4] = {0x8u, 0xCu, 0x10u, 0x14u};
    static const uint32_t kSizes[4] = {0x400u, 0x400u, 0x800u, 0x800u};
    for (int k = 0; k < 4; ++k)
    {
        const uint32_t mem = g.ld32(cinfo + 4u);
        const uint32_t fn = g.ld32(mem);
        setReg(ctx, 2, fn);
        setReg(ctx, 3, mem);
        g.st32(state + kOffsets[k], call(rdram, ctx, runtime, fn, {cinfo, 1u, kSizes[k]}));
    }
    // the four running sums, 64-bit as the game keeps them: x = -128 to start
    int64_t crR = static_cast<int32_t>(0xFF4D0B80u), cbB = static_cast<int32_t>(0xFF1DAF00u);
    int64_t crG = 0x5B6900, cbG = 0x2C8D00;
    const auto high = [](int64_t v) { return static_cast<uint32_t>(static_cast<int64_t>(static_cast<uint64_t>(v) << 16) >> 32); };
    uint32_t last = 0;
    for (uint32_t i = 0; i < 256; ++i)
    {
        g.st32(g.ld32(state + 0x8u) + i * 4u, high(crR));
        crR += 0x166E9;
        g.st32(g.ld32(state + 0xCu) + i * 4u, high(cbB));
        cbB += 0x1C5A2;
        g.st64(g.ld32(state + 0x10u) + i * 8u, static_cast<uint64_t>(crG));
        crG += static_cast<int32_t>(0xFFFF492Eu);
        last = g.ld32(state + 0x14u);
        g.st64(last + i * 8u, static_cast<uint64_t>(cbG));
        cbG -= 0x581A;
    }
    ret(ctx, last);
}
} // namespace fn_0021d518

// ===== 0x21D650 InitColorDeconverter_21D650 (was 0021d650_InitColorDeconverter_21D650.cpp) =====
// 0x21D650 InitColorDeconverter(cinfo): libjpeg jdcolor jinit_color_deconverter (this build's variant: 4-byte
// RGB, and RGB in only from grayscale or YCbCr). The 0x18-byte converter comes from alloc_small (cinfo +4: +0)
// into cinfo +0x1C8 with start_pass_dcolor (0x21DCE0). The component count (+0x24) must suit the JPEG colour
// space (+0x28; error 0xA). The output colour space (+0x2C) picks the converter method (+4) and output
// components (+0x78), building the YCC tables (0x21D518) where needed; others are error 0x1B. Output components
// (+0x7C) is 1 when quantizing (+0x54). Returns that value.
#include "ps2x_decomp.h"
namespace fn_0021d650 {
PS2X_DECOMP(0x21D650, InitColorDeconverter, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto error = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        setReg(ctx, 3, code);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
    };

    const uint32_t conv = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x18u}); // alloc_small
    g.st32(cinfo + 0x1C8u, conv);
    g.st32(conv, 0x21DCE0u); // start_pass_dcolor

    // the JPEG colour space against the component count
    const uint32_t jcs = g.ld32(cinfo + 0x28u);
    switch (jcs)
    {
    case 1: // JCS_GRAYSCALE
    case 2: // JCS_RGB
    case 3: // JCS_YCbCr
    case 4: // JCS_CMYK
    case 5: // JCS_YCCK
    {
        const uint32_t want = jcs == 1 ? 1u : jcs <= 3 ? 3u : 4u;
        if (g.ld32(cinfo + 0x24u) != want)
            error(0xAu); // JERR_BAD_J_COLORSPACE
        break;
    }
    default:
        if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
            error(0xAu);
        break;
    }

    const uint32_t outSpace = g.ld32(cinfo + 0x2Cu);
    switch (outSpace)
    {
    case 1: // JCS_GRAYSCALE
    {
        const uint32_t in = g.ld32(cinfo + 0x28u);
        g.st32(cinfo + 0x78u, 1u);
        if (in == 1u || in == 3u)
        {
            g.st32(conv + 4u, 0x21DAB8u); // grayscale_convert
            for (int32_t ci = 1; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci)
                g.st32(g.ld32(cinfo + 0xD8u) + static_cast<uint32_t>(ci) * 0x54u + 0x30u, 0u); // component_needed
        }
        else
            error(0x1Bu); // JERR_CONVERSION_NOTIMPL
        break;
    }
    case 2: // JCS_RGB
    {
        const uint32_t in = g.ld32(cinfo + 0x28u);
        g.st32(cinfo + 0x78u, 4u);
        if (in == 3u)
        {
            g.st32(conv + 4u, 0x21D8C0u); // ycc_rgb_convert
            call(rdram, ctx, runtime, 0x21D518u, {cinfo}); // BuildYccRgbTable
        }
        else if (in == 1u)
            g.st32(conv + 4u, 0x21DAE8u); // gray_rgb_convert
        else
            error(0x1Bu);
        break;
    }
    case 4: // JCS_CMYK
    {
        const uint32_t in = g.ld32(cinfo + 0x28u);
        g.st32(cinfo + 0x78u, 4u);
        if (in == 5u)
        {
            g.st32(conv + 4u, 0x21DB58u); // ycck_cmyk_convert
            call(rdram, ctx, runtime, 0x21D518u, {cinfo});
        }
        else if (in == 4u)
            g.st32(conv + 4u, 0x21DA20u); // null_convert
        else
            error(0x1Bu);
        break;
    }
    default:
        if (outSpace == g.ld32(cinfo + 0x28u))
        {
            g.st32(cinfo + 0x78u, g.ld32(cinfo + 0x24u));
            g.st32(conv + 4u, 0x21DA20u); // null_convert
        }
        else
            error(0x1Bu);
        break;
    }
    const uint32_t outComponents = g.ld32(cinfo + 0x54u) != 0 ? 1u : g.ld32(cinfo + 0x78u);
    g.st32(cinfo + 0x7Cu, outComponents);
    ret(ctx, outComponents);
}
} // namespace fn_0021d650

// ===== 0x21D8C0 YccRgbConvert_21D8C0 (was 0021d8c0_YccRgbConvert_21D8C0.cpp) =====
// 0x21D8C0 YccRgbConvert(cinfo, in, row, out, rows t0): libjpeg jdcolor ycc_rgb_convert, writing 4 bytes per pixel
// (R, G, B, the fourth left alone). The converter (+0x1C8) has Cr->R (+8) and Cb->B (+0xC) int tables and Cr->G
// (+0x10) / Cb->G (+0x14) 64-bit tables (their sum >> 16); range_limit is +0x144, the width +0x70. A leaf that
// saves its s-registers on the stack. Returns what the game leaves in v0 (the last blue byte, the last row's Cr
// pointer slot with no pixels, or the converter with no rows).
#include "ps2x_decomp.h"
namespace fn_0021d8c0 {
PS2X_DECOMP(0x21D8C0, YccRgbConvert, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1);
    uint32_t row = arg(ctx, 2), out = arg(ctx, 3);
    int32_t rows = static_cast<int32_t>(reg(ctx, 8));
    const Frame frame(ctx, 0x70);
    for (int s = 0; s <= 6; ++s)
        std::memcpy(mem(rdram, frame.at(0x60u - 0x10u * static_cast<uint32_t>(s))), &ctx->r[16 + s], 16);

    const uint32_t conv = g.ld32(cinfo + 0x1C8u);
    const uint32_t range = g.ld32(cinfo + 0x144u), width = g.ld32(cinfo + 0x70u);
    const uint32_t cbG = g.ld32(conv + 0x14u), crR = g.ld32(conv + 8u), cbB = g.ld32(conv + 0xCu), crG = g.ld32(conv + 0x10u);
    uint32_t result = conv;
    while (--rows >= 0)
    {
        const uint32_t y0 = g.ld32(g.ld32(in) + row * 4u);
        const uint32_t cb0 = g.ld32(g.ld32(in + 4u) + row * 4u);
        const uint32_t crSlot = g.ld32(in + 8u) + row * 4u;
        const uint32_t cr0 = g.ld32(crSlot);
        uint32_t dst = g.ld32(out);
        ++row;
        out += 4u;
        result = crSlot;
        for (uint32_t col = 0; col < width; ++col, dst += 4u)
        {
            const uint32_t y = g.ld8(y0 + col), cb = g.ld8(cb0 + col), cr = g.ld8(cr0 + col);
            g.st8(dst, g.ld8(range + y + g.ld32(crR + cr * 4u)));
            const uint64_t sum = g.ld64(cbG + cb * 8u) + g.ld64(crG + cr * 8u);
            const uint32_t green = static_cast<uint32_t>(sum >> 16);
            g.st8(dst + 1u, g.ld8(range + y + green));
            result = g.ld8(range + y + g.ld32(cbB + cb * 4u));
            g.st8(dst + 2u, static_cast<uint8_t>(result));
        }
    }
    ret(ctx, result);
}
} // namespace fn_0021d8c0

// ===== 0x21DA20 JpegNullConvert (was 0021da20_JpegNullConvert.cpp) =====
// 0x21DA20 JpegNullConvert(cinfo, input_buf, input_row, output_buf, num_rows): libjpeg's null_convert: for each
// row, interleaves the num_components (cinfo+0x24) planes into the output row, output_width (cinfo+0x70) samples
// each. v0 is left as the last value the game's loop put there (num_components * 4, or untouched).
#include "ps2x_decomp.h"
namespace fn_0021da20 {
PS2X_DECOMP(0x21DA20, JpegNullConvert, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t cinfo = arg(ctx, 0), inputBuf = arg(ctx, 1);
    uint32_t inputRow = arg(ctx, 2), outputBuf = arg(ctx, 3);
    int32_t numRows = static_cast<int32_t>(arg(ctx, 4));
    const uint32_t numCols = g.ld32(cinfo + 0x70u);
    const int32_t numComponents = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    while (--numRows >= 0)
    {
        if (numComponents > 0)
        {
            for (int32_t ci = 0; ci < numComponents; ++ci)
            {
                uint32_t in = g.ld32(g.ld32(inputBuf + static_cast<uint32_t>(ci) * 4u) + inputRow * 4u);
                uint32_t out = g.ld32(outputBuf) + static_cast<uint32_t>(ci);
                for (uint32_t count = numCols; count != 0; --count)
                {
                    g.st8(out, g.ld8(in++));
                    out += static_cast<uint32_t>(numComponents);
                }
            }
            setReg(ctx, 2, static_cast<uint32_t>(numComponents) << 2);
        }
        ++inputRow;
        outputBuf += 4u;
    }
    retVoid(ctx);
}
} // namespace fn_0021da20

// ===== 0x21DAB8 Call2121D0From70 (was 0021dab8_Call2121D0From70.cpp) =====
// 0x21DAB8 Call2121D0From70(obj, holder, b, c): 0x2121D0(word holder+0, b, c, 0, (t0 as given), word obj+0x70);
// returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0021dab8 {
PS2X_DECOMP(0x21DAB8, Call2121D0From70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), holder = arg(ctx, 1);
    setReg(ctx, 2, obj);
    call(rdram, ctx, runtime, 0x2121D0u,
         {ld32(rdram, holder), arg(ctx, 2), arg(ctx, 3), 0u, arg(ctx, 4), ld32(rdram, obj + 0x70u)});
    retVoid(ctx);
}
} // namespace fn_0021dab8

// ===== 0x21DAE8 JpegGrayRgbConvert (was 0021dae8_JpegGrayRgbConvert.cpp) =====
// 0x21DAE8 JpegGrayRgbConvert(cinfo, input_buf, input_row, output_buf, num_rows): libjpeg's gray_rgb_convert (this
// build writes 4-byte pixels): for num_rows rows from input_row, each grey sample of input_buf[0][row] (width =
// output_width, cinfo+0x70) becomes one pixel of output_buf[i] with that byte in bytes 0, 1 and 2 (byte 3 kept).
#include "ps2x_decomp.h"
namespace fn_0021dae8 {
PS2X_DECOMP(0x21DAE8, JpegGrayRgbConvert, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), rowsPtr = arg(ctx, 1);
    uint32_t row = arg(ctx, 2), dstList = arg(ctx, 3);
    int32_t left = static_cast<int32_t>(arg(ctx, 4)) - 1;
    const uint32_t width = ld32(rdram, obj + 0x70u);
    while (left >= 0)
    {
        const uint32_t rows = ld32(rdram, rowsPtr);
        const uint32_t slot = (row << 2) + rows;
        uint32_t out = ld32(rdram, dstList);
        --left;
        ++row;
        const uint32_t src = ld32(rdram, slot);
        dstList += 4u;
        setReg(ctx, 2, slot);
        for (uint32_t x = 0; x < width;)
        {
            const uint8_t grey = ld8(rdram, src + x);
            ++x;
            st8(rdram, out + 0u, grey);
            st8(rdram, out + 2u, grey);
            st8(rdram, out + 1u, grey);
            out += 4u;
            setReg(ctx, 2, x < width ? 1u : 0u);
        }
    }
    retVoid(ctx);
}
} // namespace fn_0021dae8

// ===== 0x21DB58 YcckCmykConvert_21DB58 (was 0021db58_YcckCmykConvert_21DB58.cpp) =====
// 0x21DB58 YcckCmykConvert(cinfo, in, row, out, rows t0): libjpeg jdcolor ycck_cmyk_convert. Like
// YccRgbConvert_21D8C0, but each of C, M, Y is 255 minus the converted R, G, B (range_limit read backwards from
// +0xFF) and K is copied from the fourth input. range_limit (+0x144) is kept on the stack. A leaf that saves its
// s-registers on the stack. Returns what the game leaves in v0 (the last Y byte, the last row's K pointer slot with
// no pixels, or the converter with no rows).
#include "ps2x_decomp.h"
namespace fn_0021db58 {
PS2X_DECOMP(0x21DB58, YcckCmykConvert, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1);
    uint32_t row = arg(ctx, 2), out = arg(ctx, 3);
    int32_t rows = static_cast<int32_t>(reg(ctx, 8));
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {18, 0x70}, {17, 0x80}, {19, 0x60}, {20, 0x50}, {21, 0x40}, {22, 0x30}, {23, 0x20}, {30, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);

    g.st32(frame.at(0), g.ld32(cinfo + 0x144u));
    const uint32_t conv = g.ld32(cinfo + 0x1C8u);
    const uint32_t width = g.ld32(cinfo + 0x70u);
    const uint32_t cbG = g.ld32(conv + 0x14u), crR = g.ld32(conv + 8u), cbB = g.ld32(conv + 0xCu), crG = g.ld32(conv + 0x10u);
    uint32_t result = conv;
    while (--rows >= 0)
    {
        const uint32_t y0 = g.ld32(g.ld32(in) + row * 4u);
        const uint32_t cb0 = g.ld32(g.ld32(in + 4u) + row * 4u);
        const uint32_t cr0 = g.ld32(g.ld32(in + 8u) + row * 4u);
        const uint32_t kSlot = g.ld32(in + 0xCu) + row * 4u;
        const uint32_t k0 = g.ld32(kSlot);
        uint32_t dst = g.ld32(out);
        ++row;
        out += 4u;
        result = kSlot;
        if (width == 0)
            continue;
        const uint32_t top = g.ld32(frame.at(0)) + 0xFFu; // range_limit + MAXJSAMPLE
        for (uint32_t col = 0; col < width; ++col, dst += 4u)
        {
            const uint32_t y = g.ld8(y0 + col), cb = g.ld8(cb0 + col), cr = g.ld8(cr0 + col);
            g.st8(dst, g.ld8(top - (y + g.ld32(crR + cr * 4u))));
            const uint64_t sum = g.ld64(cbG + cb * 8u) + g.ld64(crG + cr * 8u);
            g.st8(dst + 1u, g.ld8(top - (y + static_cast<uint32_t>(sum >> 16))));
            result = g.ld8(top - (y + g.ld32(cbB + cb * 4u)));
            g.st8(dst + 2u, static_cast<uint8_t>(result));
            g.st8(dst + 3u, g.ld8(k0 + col));
        }
    }
    ret(ctx, result);
}
} // namespace fn_0021db58

// ===== 0x21DCE0 DoNothing_21DCE0 (was 0021dce0_DoNothing_21DCE0.cpp) =====
// 0x21DCE0 DoNothing_21DCE0(): returns straight away.
#include "ps2x_decomp.h"
namespace fn_0021dce0 {
PS2X_DECOMP(0x21DCE0, DoNothing_21DCE0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
} // namespace fn_0021dce0

// ===== 0x21DCE8 StartPassIdct_21DCE8 (was 0021dce8_StartPassIdct_21DCE8.cpp) =====
// 0x21DCE8 StartPassIdct(cinfo): libjpeg jddctmgr start_pass. For each component it picks the inverse DCT routine
// for its scaled size (1x1 0x221F10, 2x2 0x221BD8, 4x4 0x221638; 8x8 by dct_method: islow 0x220DE8, ifast
// 0x220820, float 0x220310), else JERR_BAD_DCTSIZE / JERR_NOT_COMPILED. When the component is needed, has a
// quantisation table and its multiplier table was built for another method, the table is rebuilt: islow copies
// the quantisation values, ifast scales them by the AAN scales (0x6A65B0, __muldi3 then DESCALE by 12), float
// multiplies by the AAN scale factors of row and column (0x6A6630) in soft double math and stores floats.
#include "ps2x_decomp.h"
namespace fn_0021dce8 {
PS2X_DECOMP(0x21DCE8, StartPassIdct, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0xC0);
    const int saves[9][2] = {{17, 0xA0}, {22, 0x50}, {16, 0xB0}, {18, 0x90}, {19, 0x80},
                             {20, 0x70}, {21, 0x60}, {23, 0x40}, {30, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t aanScales = 0x6A65B0u, aanScaleFactor = 0x6A6630u;
    enum { kIslow = 0, kIfast = 1, kFloat = 2 };

    const uint32_t idct = g.ld32(cinfo + 0x1C0u);
    const int32_t numComponents = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    if (numComponents <= 0)
        return ret(ctx, static_cast<uint32_t>(numComponents));
    const auto errorExit = [&]() {
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {}); // err->error_exit(cinfo)
    };

    int32_t method = 0;
    uint32_t methodPtr = 0;
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        const int32_t size = static_cast<int32_t>(g.ld32(comp + 0x24u)); // DCT_scaled_size
        if (size == 1 || size == 2 || size == 4)
        {
            method = kIslow;
            methodPtr = size == 1 ? 0x221F10u : size == 2 ? 0x221BD8u : 0x221638u;
        }
        else if (size == 8)
        {
            const int32_t dctMethod = static_cast<int32_t>(g.ld32(cinfo + 0x48u));
            if (dctMethod == 1)
                method = kIfast, methodPtr = 0x220820u;
            else if (dctMethod == 0)
                method = kIslow, methodPtr = 0x220DE8u;
            else if (dctMethod == 2)
                method = kFloat, methodPtr = 0x220310u;
            else
            {
                g.st32(g.ld32(cinfo) + 0x14u, 0x30u); // JERR_NOT_COMPILED
                errorExit();
            }
        }
        else
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 7u); // JERR_BAD_DCTSIZE
            g.st32(err + 0x18u, static_cast<uint32_t>(size));
            setReg(ctx, 5, g.ld32(cinfo));
            errorExit();
        }
        g.st32(idct + 4u + static_cast<uint32_t>(ci) * 4u, methodPtr); // inverse_DCT[ci]

        if (g.ld32(comp + 0x30u) == 0) // component_needed
            continue;
        const uint32_t curMethod = idct + 0x2Cu + static_cast<uint32_t>(ci) * 4u;
        if (static_cast<int32_t>(g.ld32(curMethod)) == method)
            continue;
        const uint32_t qtbl = g.ld32(comp + 0x4Cu);
        if (qtbl == 0)
            continue;
        g.st32(curMethod, static_cast<uint32_t>(method));
        const uint32_t table = g.ld32(comp + 0x50u); // dct_table

        if (method == kIfast)
        {
            for (uint32_t i = 0; i < 64; ++i)
            {
                setReg(ctx, 4, g.ld16(qtbl + i * 2u));
                setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(aanScales + i * 2u)))));
                call(rdram, ctx, runtime, 0x1F9390u, {}); // __muldi3
                const uint64_t scaled = (reg64(ctx, 2) + 0x800u) << 20;
                g.st32(table + i * 4u, static_cast<uint32_t>(static_cast<int64_t>(scaled) >> 32)); // DESCALE(, 12)
            }
        }
        else if (method == kIslow)
        {
            for (uint32_t i = 0; i < 64; ++i)
                g.st32(table + i * 4u, g.ld16(qtbl + i * 2u));
        }
        else if (method == kFloat)
        {
            uint32_t i = 0;
            for (uint32_t row = 0; row < 8; ++row)
            {
                setReg(ctx, 5, row + 1u);
                const uint64_t rowScale = g.ld64(aanScaleFactor + row * 8u);
                for (uint32_t col = 0; col < 8; ++col, ++i)
                {
                    const int32_t q = static_cast<int16_t>(g.ld16(qtbl + i * 2u));
                    setReg(ctx, 4, static_cast<uint32_t>(q));
                    call(rdram, ctx, runtime, 0x1F7C40u, {}); // __floatsidf
                    uint64_t d = reg64(ctx, 2);
                    if (q < 0)
                    {
                        // the unsigned fix-up: + 65536.0
                        setReg64(ctx, 4, d);
                        setReg64(ctx, 5, 0x40F0000000000000ull);
                        call(rdram, ctx, runtime, 0x1F7608u, {}); // __adddf3
                        d = reg64(ctx, 2);
                    }
                    setReg64(ctx, 4, d);
                    setReg64(ctx, 5, rowScale);
                    call(rdram, ctx, runtime, 0x1F76C8u, {}); // __muldf3
                    setReg64(ctx, 4, reg64(ctx, 2));
                    setReg64(ctx, 5, g.ld64(aanScaleFactor + col * 8u));
                    call(rdram, ctx, runtime, 0x1F76C8u, {}); // __muldf3
                    setReg64(ctx, 4, reg64(ctx, 2));
                    call(rdram, ctx, runtime, 0x1F7E60u, {}); // __truncdfsf2
                    g.stf(table + i * 4u, ctx->f[0]);
                }
            }
        }
        else
        {
            g.st32(g.ld32(cinfo) + 0x14u, 0x30u); // JERR_NOT_COMPILED
            errorExit();
        }
    }
    ret(ctx, 0u);
}
} // namespace fn_0021dce8

// ===== 0x21E088 InitState1C0 (was 0021e088_InitState1C0.cpp) =====
// 0x21E088 InitState1C0(cinfo): a libjpeg-style module init: allocates the 0x54-byte state (cinfo->mem->alloc_small,
// pool 1) as cinfo+0x1C0 with its method 0x21DCE8 at +0; then for each of the num_components (+0x24) components
// (comp_info at +0xD8, 0x54 bytes each) a cleared 0x100-byte table (alloc_small, then 0x3124F4 = memset) goes to
// the component's +0x50, and the state's +0x2C + 4 * ci is set to -1. v0 is what the game leaves there (0 after
// the loop, or the method address when there are no components).
#include "ps2x_decomp.h"
namespace fn_0021e088 {
PS2X_DECOMP(0x21E088, InitState1C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const uint32_t state = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, 0x54u});
    g.st32(cinfo + 0x1C0u, state);
    g.st32(state + 0x0u, 0x21DCE8u);
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
    {
        ret(ctx, 0x21DCE8u);
        return;
    }
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        const uint32_t table = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x4u)), {cinfo, 1u, 0x100u});
        g.st32(comp + 0x50u, table);
        call(rdram, ctx, runtime, 0x3124F4u, {table, 0u, 0x100u});
        g.st32(state + 0x2Cu + static_cast<uint32_t>(ci) * 4u, 0xFFFFFFFFu);
    }
    ret(ctx, 0);
}
} // namespace fn_0021e088

// ===== 0x21E150 StartPassHuffDecoder_21E150 (was 0021e150_StartPassHuffDecoder_21E150.cpp) =====
// 0x21E150 StartPassHuffDecoder(cinfo): libjpeg jdhuff start_pass_huff_decoder. Anything but a plain sequential
// scan (Ss 0, Se 63 as one 64-bit compare at +0x190, Ah / Al 0 at +0x198) is warning 0x7A. Each scan component
// (+0x148 of them at +0x14C) gets its DC and AC derived tables (0x21E2F8 jpeg_make_d_derived_tbl into the entropy
// decoder +0x1BC's +0x34 / +0x44 slots) and its last DC value cleared (+0x20); each MCU block (+0x164, membership
// +0x168) gets its current tables (+0x54 / +0x7C) and whether its DC / AC are needed (+0xA4 / +0xCC). The bit
// reader is emptied and restarts_to_go (+0x30) set from restart_interval (+0x114), which is returned.
#include "ps2x_decomp.h"
namespace fn_0021e150 {
PS2X_DECOMP(0x21E150, StartPassHuffDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{18, 0x40}, {16, 0x60}, {17, 0x50}, {19, 0x30}, {20, 0x20}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    if (g.ld64(cinfo + 0x190u) != (0x3Full << 32) || g.ld64(cinfo + 0x198u) != 0)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x7Au); // JWRN_NOT_SEQUENTIAL
        const uint32_t e = g.ld32(cinfo);
        const uint32_t fn = g.ld32(e + 4u);
        setReg(ctx, 2, e);
        setReg(ctx, 3, fn);
        setReg(ctx, 6, err);
        call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu}); // emit_message(cinfo, -1)
    }
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        const uint32_t dc = g.ld32(comp + 0x14u), ac = g.ld32(comp + 0x18u);
        call(rdram, ctx, runtime, 0x21E2F8u, {cinfo, 1u, dc, entropy + 0x34u + dc * 4u}); // jpeg_make_d_derived_tbl
        call(rdram, ctx, runtime, 0x21E2F8u, {cinfo, 0u, ac, entropy + 0x44u + ac * 4u});
        g.st32(entropy + 0x20u + static_cast<uint32_t>(ci) * 4u, 0u); // last_dc_val
    }
    for (int32_t b = 0; b < static_cast<int32_t>(g.ld32(cinfo + 0x164u)); ++b)
    {
        const uint32_t k = static_cast<uint32_t>(b) * 4u;
        const uint32_t ci = g.ld32(cinfo + 0x168u + k);
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + ci * 4u);
        g.st32(entropy + 0x54u + k, g.ld32(entropy + 0x34u + g.ld32(comp + 0x14u) * 4u));
        g.st32(entropy + 0x7Cu + k, g.ld32(entropy + 0x44u + g.ld32(comp + 0x18u) * 4u));
        if (g.ld32(comp + 0x30u) != 0) // component_needed
        {
            g.st32(entropy + 0xA4u + k, 1u);
            g.st32(entropy + 0xCCu + k, static_cast<int32_t>(g.ld32(comp + 0x24u)) < 2 ? 0u : 1u);
        }
        else
        {
            g.st32(entropy + 0xCCu + k, 0u);
            g.st32(entropy + 0xA4u + k, 0u);
        }
    }
    g.st32(entropy + 0x18u, 0u);
    g.st64(entropy + 0x10u, 0u);
    g.st32(entropy + 8u, 0u);
    const uint32_t interval = g.ld32(cinfo + 0x114u);
    g.st32(entropy + 0x30u, interval);
    ret(ctx, interval);
}
} // namespace fn_0021e150

// ===== 0x21E2F8 MakeDDerivedTbl_21E2F8 (was 0021e2f8_MakeDDerivedTbl_21E2F8.cpp) =====
// 0x21E2F8 MakeDDerivedTbl(cinfo, isDC, tblno, pdtbl): libjpeg jdhuff jpeg_make_d_derived_tbl. Checks the table
// number and that the DC / AC Huffman table exists (JERR_NO_HUFF_TABLE), allocates the 0x620-byte derived table
// when missing, builds the code sizes (figure C.1) and codes (C.2) on the stack, then maxcode / valoffset (64-bit
// here, F.15) and the 8-bit lookahead tables look_nbits / look_sym. A table with too many codes or codes out of
// range raises JERR_BAD_HUFF_TABLE; for a DC table every symbol must be under 16. The register values the game
// leaves before its calls are kept where the error / memset calls see them.
#include "ps2x_decomp.h"
namespace fn_0021e2f8 {
PS2X_DECOMP(0x21E2F8, MakeDDerivedTbl, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), isDC = arg(ctx, 1), tblno = arg(ctx, 2), pdtbl = arg(ctx, 3);
    const Frame frame(ctx, 0x5D0);
    const int saves[9][2] = {{16, 0x5C0}, {17, 0x5B0}, {19, 0x590}, {18, 0x5A0}, {20, 0x580},
                             {21, 0x570}, {22, 0x560}, {23, 0x550}, {30, 0x540}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x530), reg64(ctx, 31));
    g.st32(frame.at(0x520), isDC);
    const uint32_t huffsize = frame.at(0), huffcode = frame.at(0x110);
    const auto errorExit = [&](uint32_t code, bool setA1) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        if (setA1)
            setReg(ctx, 5, g.ld32(cinfo));
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {});
    };
    const auto noTable = [&]() { // ERREXIT1(cinfo, JERR_NO_HUFF_TABLE, tblno)
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x32u);
        g.st32(g.ld32(cinfo) + 0x18u, tblno);
        setReg(ctx, 5, err);
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {});
    };

    if (tblno >= 4u)
        noTable();
    const uint32_t htbl = g.ld32(cinfo + (isDC != 0 ? 0xB4u : 0xC4u) + tblno * 4u);
    if (htbl == 0)
        noTable();
    if (g.ld32(pdtbl) == 0)
    {
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, 0x620u);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {}); // alloc_small(cinfo, JPOOL_IMAGE, 0x620)
        g.st32(pdtbl, static_cast<uint32_t>(reg64(ctx, 2)));
    }
    const uint32_t dtbl = g.ld32(pdtbl);
    g.st32(dtbl + 0x118u, htbl); // pub

    // figure C.1: code sizes
    int32_t p = 0;
    for (int32_t l = 1; l <= 16; ++l)
    {
        const int32_t count = g.ld8(htbl + static_cast<uint32_t>(l));
        if (p + count > 256)
            errorExit(8u, false); // JERR_BAD_HUFF_TABLE
        for (int32_t i = 0; i < count; ++i)
            g.st8(huffsize + static_cast<uint32_t>(p++), static_cast<uint8_t>(l));
    }
    g.st8(huffsize + static_cast<uint32_t>(p), 0u);
    const int32_t numsymbols = p;
    g.st32(frame.at(0x524), static_cast<uint32_t>(numsymbols));

    // figure C.2: the codes
    uint32_t code = 0;
    int32_t si = static_cast<int8_t>(g.ld8(huffsize));
    p = 0;
    if (si != 0)
    {
        do
        {
            setReg(ctx, 5, static_cast<uint32_t>(si));
            while (static_cast<int8_t>(g.ld8(huffsize + static_cast<uint32_t>(p))) == si)
            {
                g.st32(huffcode + static_cast<uint32_t>(p) * 4u, code);
                ++p;
                ++code;
            }
            if (static_cast<int64_t>(static_cast<uint64_t>(code)) >= (static_cast<int64_t>(1) << (static_cast<uint32_t>(si) & 63u)))
                errorExit(8u, false);
            code <<= 1;
            ++si;
        } while (g.ld8(huffsize + static_cast<uint32_t>(p)) != 0);
    }

    // figure F.15: maxcode / valoffset
    p = 0;
    for (uint32_t l = 1; l <= 16; ++l)
    {
        const uint32_t count = g.ld8(htbl + l);
        if (count != 0)
        {
            g.st64(dtbl + 0x90u + l * 8u, static_cast<uint64_t>(static_cast<int64_t>(p)) - g.ld32(huffcode + static_cast<uint32_t>(p) * 4u));
            p += static_cast<int32_t>(count);
            g.st64(dtbl + l * 8u, g.ld32(huffcode + static_cast<uint32_t>(p - 1) * 4u));
        }
        else
            g.st64(dtbl + l * 8u, ~0ull);
    }
    g.st64(dtbl + 0x88u, 0xFFFFFu); // maxcode[17]

    const uint32_t lookNbits = dtbl + 0x11Cu, lookSym = dtbl + 0x51Cu;
    setReg(ctx, 4, lookNbits);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x400u);
    setReg(ctx, 7, huffcode);
    setReg(ctx, 8, dtbl + 0x88u);
    setReg64(ctx, 9, ~0ull);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(look_nbits, 0, 1024)

    // lookahead tables
    p = 0;
    for (int32_t l = 1; l <= 8; ++l)
    {
        // bits[l] and the symbol are read again each time: a broken table can write over them
        for (int32_t i = 1; g.ld8(htbl + static_cast<uint32_t>(l)) != 0 && i <= static_cast<int32_t>(g.ld8(htbl + static_cast<uint32_t>(l))); ++i, ++p)
        {
            const uint32_t shift = static_cast<uint32_t>(8 - l);
            uint32_t lookbits = g.ld32(huffcode + static_cast<uint32_t>(p) * 4u) << (shift & 31u);
            for (int32_t ctr = 1 << (shift & 31u); ctr > 0; --ctr, ++lookbits)
            {
                g.st32(lookNbits + lookbits * 4u, static_cast<uint32_t>(l));
                g.st8(lookSym + lookbits, g.ld8(htbl + 0x11u + static_cast<uint32_t>(p)));
            }
            setReg(ctx, 4, lookbits);
            setReg(ctx, 5, lookNbits + lookbits * 4u);
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, lookSym);
            setReg(ctx, 8, htbl + 0x11u + static_cast<uint32_t>(p));
            setReg(ctx, 9, shift);
            setReg(ctx, 10, static_cast<uint32_t>(p + 1));
            setReg(ctx, 11, static_cast<uint32_t>(i + 1));
        }
    }

    if (isDC == 0 || numsymbols <= 0)
        return ret(ctx, static_cast<uint32_t>(numsymbols));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(frame.at(0x524))); ++i)
        if (g.ld8(htbl + 0x11u + static_cast<uint32_t>(i)) >= 16u)
            errorExit(8u, false);
    ret(ctx, 0u);
}
} // namespace fn_0021e2f8

// ===== 0x21E6D0 HuffDecode_21E6D0 (was 0021e6d0_HuffDecode_21E6D0.cpp) =====
// 0x21E6D0 HuffDecode(state, get_buffer, bits_left, htbl, min_bits): libjpeg jdhuff jpeg_huff_decode, the slow
// Huffman decode, with jpeg_fill_bit_buffer inline twice. Makes sure min_bits are in the buffer, reads a code of that
// length and adds one bit at a time while it is above maxcode[l] (64-bit longs in this build); past 16 bits it warns
// JWRN_HUFF_BAD_CODE and returns 0, else it returns huffval[code + valoffset[l]]. Refilling reads bytes from the
// source (fill_input_buffer when empty) up to 25 bits, unstuffs FF 00, stops at a marker (saved as unread_marker);
// with no more data it warns JWRN_HIT_MARKER once and pads with zeros. A failed fill_input_buffer returns -1.
#include "ps2x_decomp.h"
namespace fn_0021e6d0 {
PS2X_DECOMP(0x21E6D0, HuffDecode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0), htbl = arg(ctx, 3);
    uint64_t buffer = reg64(ctx, 5);
    uint32_t bits = arg(ctx, 2);
    uint32_t l = static_cast<uint32_t>(reg64(ctx, 8)); // min_bits (t0), then the code length
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{30, 0x20}, {20, 0x60}, {16, 0xA0}, {17, 0x90}, {18, 0x80},
                             {19, 0x70}, {21, 0x50}, {22, 0x40}, {23, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    g.st32(frame.at(0), htbl);
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };

    // jpeg_fill_bit_buffer(state, buffer, bits, nbits): 1 = done (state updated), 0 = fill_input_buffer failed.
    // a2 carries the bytes read, as in the game, since the source's fill_input_buffer sees it.
    const auto fill = [&](uint32_t nbits) {
        const uint32_t cinfo = g.ld32(state + 0x14u);
        uint32_t next = g.ld32(state), left = g.ld32(state + 4u);
        uint64_t buf = buffer;
        uint32_t nb = bits;
        const auto readByte = [&](uint32_t &c) {
            if (left == 0)
            {
                setReg(ctx, 4, cinfo);
                call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x18u) + 0xCu), {}); // fill_input_buffer
                if (reg64(ctx, 2) == 0)
                    return false;
                const uint32_t src = g.ld32(cinfo + 0x18u);
                left = g.ld32(src + 4u);
                next = g.ld32(src);
            }
            c = g.ld8(next);
            setReg(ctx, 6, c);
            --left;
            ++next;
            return true;
        };
        bool marker = g.ld32(cinfo + 0x1A0u) != 0;
        if (!marker)
        {
            while (lt(nb, 25u))
            {
                uint32_t c;
                if (!readByte(c))
                    return false;
                if (c == 0xFFu)
                {
                    do
                    {
                        if (!readByte(c))
                            return false;
                    } while (c == 0xFFu);
                    if (c != 0)
                    {
                        g.st32(cinfo + 0x1A0u, c); // a marker: stop here
                        marker = true;
                        break;
                    }
                    c = 0xFFu;
                    setReg(ctx, 6, c);
                }
                buf = (buf << 8) | c;
                nb += 8u;
            }
        }
        if (marker && lt(nb, nbits))
        {
            const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
            if (g.ld32(entropy + 8u) == 0)
            {
                const uint32_t err = g.ld32(cinfo);
                g.st32(err + 0x14u, 0x75u); // WARNMS(cinfo, JWRN_HIT_MARKER)
                setReg(ctx, 4, cinfo);
                setReg(ctx, 5, 0xFFFFFFFFu);
                setReg(ctx, 6, err);
                call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {}); // emit_message
                g.st32(g.ld32(cinfo + 0x1BCu) + 8u, 1u); // insufficient_data
            }
            buf <<= ((25u - nb) & 63u);
            nb = 25u;
        }
        g.st32(state, next);
        g.st32(state + 4u, left);
        g.st64(state + 8u, buf);
        g.st32(state + 0x10u, nb);
        return true;
    };
    const auto bitsOf = [&](uint32_t shift) {
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(
            static_cast<uint32_t>(static_cast<int64_t>(buffer) >> (shift & 63u)))));
    };
    const auto failed = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
        ret(ctx, 0xFFFFFFFFu);
    };

    if (lt(bits, l)) // CHECK_BIT_BUFFER(min_bits)
    {
        if (!fill(l))
            return failed();
        buffer = g.ld64(state + 8u);
        setReg64(ctx, 5, buffer);
        bits = g.ld32(state + 0x10u);
    }
    bits -= l;
    setReg(ctx, 6, bits);
    setReg(ctx, 8, htbl);
    uint32_t maxAt = htbl + l * 8u;
    setReg(ctx, 7, maxAt);
    uint64_t code = bitsOf(bits) & static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>((1u << (l & 31u)) - 1u)));
    if (static_cast<int64_t>(g.ld64(maxAt)) < static_cast<int64_t>(code))
        g.st32(frame.at(4), maxAt);
    while (static_cast<int64_t>(g.ld64(maxAt)) < static_cast<int64_t>(code))
    {
        code <<= 1;
        if (!lt(0u, bits)) // CHECK_BIT_BUFFER(1)
        {
            if (!fill(1u))
                return failed();
            buffer = g.ld64(state + 8u);
            setReg64(ctx, 5, buffer);
            bits = g.ld32(state + 0x10u);
        }
        --bits;
        setReg(ctx, 6, bits);
        maxAt = g.ld32(frame.at(4)) + 8u;
        g.st32(frame.at(4), maxAt);
        code |= bitsOf(bits) & 1u;
        ++l;
    }
    g.st64(state + 8u, buffer);
    g.st32(state + 0x10u, bits);
    uint32_t result = 0;
    if (lt(l, 17u))
    {
        const uint64_t at = code + g.ld64(htbl + l * 8u + 0x90u); // valoffset[l]
        result = g.ld8(g.ld32(htbl + 0x118u) + static_cast<uint32_t>(at) + 0x11u); // huffval
    }
    else
    {
        const uint32_t cinfo = g.ld32(state + 0x14u);
        g.st32(g.ld32(cinfo) + 0x14u, 0x76u); // WARNMS(cinfo, JWRN_HUFF_BAD_CODE)
        setReg(ctx, 4, g.ld32(state + 0x14u));
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, g.ld32(g.ld32(g.ld32(state + 0x14u)) + 4u), {});
    }
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
    ret(ctx, result);
}
} // namespace fn_0021e6d0

// ===== 0x21EAC0 DecodeMcu_21EAC0 (was 0021eac0_DecodeMcu_21EAC0.cpp) =====
// 0x21EAC0 DecodeMcu(cinfo, MCU_data): libjpeg jdhuff.c decode_mcu (baseline Huffman), with process_restart and
// six copies of jpeg_fill_bit_buffer written in line. For every block of the MCU: the DC symbol (lookahead table, or
// jpeg_huff_decode 0x21E6D0) gives a size s, s more bits give the difference (HUFF_EXTEND with extend_test 0x6A6670 /
// extend_offset 0x6A66B0), which is added to last_dc_val of the block's component and stored; then 63 AC
// coefficients by run / size symbols into natural order (0x6A56B8), or, for a component nothing needs, the same
// symbols only skipped. Filling the bit buffer reads bytes through the source (fill_input_buffer when empty), stops
// at a marker (kept in unread_marker), and past the data pads with zeros once with a JWRN_HIT_MARKER warning. The bit
// buffer is shifted arithmetically (dsrav), as the game does. Out of data returns 0 with nothing saved; else the
// source position, bit state and DC values are saved, restarts_to_go goes down and it returns 1.
// a0-t1 are mirrored as the game leaves them, since every call sees them.
#include "ps2x_decomp.h"
namespace fn_0021eac0 {
PS2X_DECOMP(0x21EAC0, DecodeMcu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0xF0);
    const auto F = [&](uint32_t off) { return frame.at(off); };
    const int saves[10][2] = {{16, 0xE0}, {17, 0xD0}, {18, 0xC0}, {19, 0xB0}, {20, 0xA0},
                              {21, 0x90}, {22, 0x80}, {23, 0x70}, {30, 0x60}, {31, 0x50}};
    for (const auto &sv : saves) // the registers are kept in the frame and come back from it
        std::memcpy(mem(rdram, F(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, F(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    constexpr uint32_t kExtendTest = 0x6A6670u, kExtendOffset = 0x6A66B0u, kNaturalOrder = 0x6A56B8u;

    uint64_t r[6]; // a0-t1 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 6; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 6; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5];
    const auto u = [](uint64_t v) { return static_cast<uint32_t>(v); };
    const auto lt = [](uint64_t a, uint64_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return reg64(ctx, 2);
    };
    reload();

    g.st32(F(0x30), cinfo);
    g.st32(F(0x34), arg(ctx, 1));
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    g.st32(F(0x38), entropy);

    // jpeg_fill_bit_buffer as written in line, copy 0-5 (DC symbol, DC bits, AC symbol, AC bits, skipped AC symbol,
    // skipped AC bits): fills the state at sp from get_buffer t1 / bits_left a2. The copies differ only in the
    // registers they leave behind.
    const auto fill = [&](int copy, uint32_t nbits) {
        const uint32_t ci = g.ld32(F(0x14));
        uint64_t buffer = t1;
        uint32_t bits = u(a2);
        uint32_t next = g.ld32(F(0)), left = g.ld32(F(4));
        const auto getByte = [&]() {
            if (left == 0)
            {
                a0 = sext(ci);
                if (callAt(g.ld32(g.ld32(ci + 0x18u) + 0xCu)) == 0) // fill_input_buffer
                    return false;
                const uint32_t src = g.ld32(ci + 0x18u);
                left = g.ld32(src + 4u);
                next = g.ld32(src);
            }
            a2 = g.ld8(next);
            --left;
            ++next;
            return true;
        };
        bool noMore = g.ld32(ci + 0x1A0u) != 0; // unread_marker
        if (!noMore && lt(bits, 25))
            for (;;)
            {
                if (!getByte())
                    return false;
                if (copy == 3)
                    a1 = 0xFF;
                if (copy == 5)
                    a3 = 0xFF;
                if (u(a2) == 0xFF)
                {
                    do
                        if (!getByte())
                            return false;
                    while (u(a2) == 0xFF);
                    if (u(a2) != 0) // a marker: keep it and stop
                    {
                        g.st32(ci + 0x1A0u, u(a2));
                        noMore = true;
                        break;
                    }
                    a2 = 0xFF; // FF 00 is a data FF
                }
                buffer = (buffer << 8) | a2;
                bits += 8;
                if (!lt(bits, 25))
                    break;
            }
        const bool symbol = copy == 0 || copy == 2 || copy == 4;
        if (noMore && (symbol ? lt(bits, 0) : lt(bits, nbits)))
        {
            if (copy == 0 || copy == 2 || copy == 3)
                t0 = 25;
            if (copy >= 4)
                a0 = 25;
            const uint32_t ent = g.ld32(ci + 0x1BCu);
            if (g.ld32(ent + 8u) == 0) // insufficient_data
            {
                const uint32_t err = g.ld32(ci);
                g.st32(err + 0x14u, 0x75u); // JWRN_HIT_MARKER
                if (copy < 2)
                    a2 = sext(err);
                else if (copy < 4)
                    a2 = 0x75;
                else
                    t0 = 0x75;
                a0 = sext(ci);
                a1 = ~0ull;
                callAt(g.ld32(g.ld32(ci) + 4u)); // emit_message(cinfo, -1)
                const uint32_t ent2 = g.ld32(ci + 0x1BCu);
                if (copy < 2)
                    a0 = sext(ent2);
                else if (copy < 4)
                    a3 = 1;
                g.st32(ent2 + 8u, 1u);
                if (copy == 0 || copy == 2 || copy == 3)
                    t0 = 25;
                if (copy >= 4)
                    a0 = 25;
            }
            buffer <<= (25u - bits) & 63u;
            bits = 25;
        }
        g.st32(F(0x10), bits);
        g.st32(F(0), next);
        g.st32(F(4), left);
        g.st64(F(8), buffer);
        return true;
    };
    // one Huffman symbol (HUFF_DECODE) from the table at tblAt (a frame slot) or tbl; copy picks the fill
    const auto decodeSymbol = [&](int copy, uint32_t tbl, bool tblInA3Slot, int32_t &symbol) {
        bool slow = false;
        if (lt(a2, 8))
        {
            if (!fill(copy, 0u))
                return false;
            a2 = sext(g.ld32(F(0x10)));
            t1 = g.ld64(F(8));
            if (lt(a2, 8))
            {
                t0 = 1;
                slow = true;
            }
        }
        if (!slow)
        {
            if (copy == 2)
                a0 = sext(tbl);
            if (copy == 4)
                a1 = sext(tbl);
            const uint32_t look =
                static_cast<uint32_t>(static_cast<int64_t>(t1) >> ((u(a2) - 8u) & 63u)) & 0xFFu;
            t0 = sext(g.ld32(tbl + look * 4u + 0x11Cu)); // look_nbits
            if (u(t0) != 0)
            {
                a2 = sext(u(a2) - u(t0));
                symbol = g.ld8(tbl + look + 0x51Cu); // look_sym
                return true;
            }
            t0 = 9;
        }
        a3 = sext(tbl);
        (void)tblInA3Slot;
        a1 = t1;
        a0 = sext(F(0));
        symbol = static_cast<int32_t>(u(callAt(0x21E6D0u))); // jpeg_huff_decode
        t1 = g.ld64(F(8));
        if (symbol < 0)
            return false;
        a2 = sext(g.ld32(F(0x10)));
        return true;
    };
    // GET_BITS(s) and HUFF_EXTEND, leaving a1 / a3 / t0 as the game does; the value ends in valueReg
    const auto getExtended = [&](int32_t s, uint64_t &valueReg) {
        a3 = sext(static_cast<uint32_t>(s) * 4u);
        a2 = sext(u(a2) - static_cast<uint32_t>(s));
        t0 = sext(kExtendTest);
        a1 = sext(u(a3) + kExtendTest);
        const uint32_t mask = (1u << (static_cast<uint32_t>(s) & 31u)) - 1u;
        a0 = sext(static_cast<uint32_t>(static_cast<int64_t>(t1) >> (u(a2) & 63u))) & sext(mask);
        uint32_t v = u(a0);
        if (static_cast<int32_t>(v) < static_cast<int32_t>(g.ld32(u(a1)))) // extend_test[s]
            v += g.ld32(u(a3) + kExtendOffset);
        valueReg = sext(v);
    };

    if (g.ld32(cinfo + 0x114u) != 0) // restart_interval
    {
        t0 = sext(entropy);
        if (g.ld32(entropy + 0x30u) == 0) // restarts_to_go: process_restart
        {
            a2 = sext(g.ld32(entropy + 0x18u));
            a3 = sext(g.ld32(cinfo + 0x1B8u));
            a1 = lt(~0ull, a2) ? 1 : 0;
            const int32_t bits = static_cast<int32_t>(u(a2));
            g.st32(u(a3) + 0x18u, g.ld32(u(a3) + 0x18u) + static_cast<uint32_t>(bits / 8)); // discarded_bytes
            a1 = sext(entropy);
            g.st32(entropy + 0x18u, 0u);
            a2 = sext(cinfo);
            if (callAt(g.ld32(g.ld32(cinfo + 0x1B8u) + 8u)) == 0) // read_restart_marker
                return finish(0u);
            a3 = sext(cinfo);
            a0 = 0;
            if (static_cast<int32_t>(g.ld32(cinfo + 0x148u)) > 0)
            {
                t0 = sext(entropy);
                do
                {
                    g.st32(entropy + 0x20u + u(a0) * 4u, 0u); // last_dc_val
                    a0 = sext(u(a0) + 1u);
                    a1 = sext(cinfo);
                } while (lt(a0, g.ld32(cinfo + 0x148u)));
            }
            a2 = sext(cinfo);
            a3 = sext(entropy);
            g.st32(entropy + 0x30u, g.ld32(cinfo + 0x114u));
            if (g.ld32(cinfo + 0x1A0u) == 0)
                g.st32(entropy + 8u, 0u); // insufficient_data
        }
    }
    t0 = sext(entropy);

    if (g.ld32(entropy + 8u) == 0) // insufficient_data: skip the data
    {
        g.st32(F(0x3C), 0u);
        g.st32(F(0x14), cinfo);
        const uint32_t src = g.ld32(cinfo + 0x18u);
        a0 = sext(src);
        a1 = sext(g.ld32(cinfo + 0x164u)); // blocks_in_MCU
        g.st32(F(0), g.ld32(src));
        g.st32(F(4), g.ld32(src + 4u));
        t1 = g.ld64(entropy + 0x10u); // get_buffer
        a2 = sext(g.ld32(entropy + 0x18u)); // bits_left
        const uint64_t dc0 = g.ldu64(entropy + 0x20u), dc1 = g.ldu64(entropy + 0x28u);
        a0 = dc1;
        g.stu64(F(0x20), dc0); // last_dc_val[], saved state
        g.stu64(F(0x28), dc1);
        if (static_cast<int32_t>(u(a1)) > 0)
        {
            g.st32(F(0x48), 0u);
            for (;;)
            {
                const uint32_t blk4 = g.ld32(F(0x48));
                a1 = sext(entropy);
                a3 = sext(blk4);
                g.st32(F(0x40), g.ld32(g.ld32(F(0x34)) + blk4)); // block
                const uint32_t actbl = g.ld32(entropy + blk4 + 0x7Cu);
                a0 = sext(actbl);
                const uint32_t dctbl = g.ld32(entropy + blk4 + 0x54u);
                g.st32(F(0x44), actbl);

                // the DC difference
                int32_t s;
                if (!decodeSymbol(0, dctbl, false, s))
                    return finish(0u);
                uint64_t diff = sext(static_cast<uint32_t>(s));
                if (s != 0)
                {
                    if (lt(a2, static_cast<uint32_t>(s)))
                    {
                        if (!fill(1, static_cast<uint32_t>(s)))
                            return finish(0u);
                        t1 = g.ld64(F(8));
                        a2 = sext(g.ld32(F(0x10)));
                    }
                    getExtended(s, diff);
                }
                a0 = sext(entropy);
                a1 = sext(g.ld32(F(0x48)));
                a3 = sext(cinfo);
                if (g.ld32(entropy + u(a1) + 0xA4u) != 0) // dc_needed
                {
                    const uint32_t at = F(0x20) + g.ld32(cinfo + u(a1) + 0x168u) * 4u; // MCU_membership
                    const uint32_t dc = u(diff) + g.ld32(at);
                    a0 = sext(at);
                    g.st32(at, dc);
                    t0 = sext(g.ld32(F(0x40)));
                    g.st16(u(t0), static_cast<uint16_t>(dc));
                }
                a0 = sext(g.ld32(F(0x48)));
                const bool acNeeded = g.ld32(entropy + u(a0) + 0xCCu) != 0;

                // the AC coefficients
                for (uint32_t k = 1;;)
                {
                    if (!decodeSymbol(acNeeded ? 2 : 4, g.ld32(F(0x44)), true, s))
                        return finish(0u);
                    const int32_t run = s >> 4;
                    s &= 15;
                    a0 = sext(static_cast<uint32_t>(run));
                    if (s != 0)
                    {
                        k += static_cast<uint32_t>(run);
                        if (acNeeded)
                        {
                            if (lt(a2, static_cast<uint32_t>(s)))
                            {
                                if (!fill(3, static_cast<uint32_t>(s)))
                                    return finish(0u);
                                t1 = g.ld64(F(8));
                                a2 = sext(g.ld32(F(0x10)));
                            }
                            getExtended(s, a1);
                            a0 = sext(kNaturalOrder);
                            a3 = sext(g.ld32(F(0x40)));
                            g.st16(u(a3) + g.ld32(kNaturalOrder + k * 4u) * 2u, static_cast<uint16_t>(u(a1)));
                        }
                        else
                        {
                            if (lt(a2, static_cast<uint32_t>(s)))
                            {
                                if (!fill(5, static_cast<uint32_t>(s)))
                                    return finish(0u);
                                t1 = g.ld64(F(8));
                                a2 = sext(g.ld32(F(0x10)));
                            }
                            a2 = sext(u(a2) - static_cast<uint32_t>(s)); // DROP_BITS
                        }
                    }
                    else
                    {
                        a1 = sext(cinfo);
                        if (run != 15) // end of block
                            break;
                        k += 15;
                    }
                    if (++k >= 64)
                        break;
                }

                a1 = sext(cinfo);
                const uint32_t blkn = g.ld32(F(0x3C)) + 1u;
                a3 = sext(blkn);
                t0 = sext(g.ld32(F(0x48)) + 4u);
                g.st32(F(0x3C), blkn);
                g.st32(F(0x48), u(t0));
                if (!lt(blkn, g.ld32(cinfo + 0x164u)))
                    break;
            }
        }
        // save the source position, bit state and DC values
        const uint32_t src2 = g.ld32(cinfo + 0x18u);
        g.st32(src2, g.ld32(F(0)));
        g.st32(g.ld32(cinfo + 0x18u) + 4u, g.ld32(F(4)));
        g.st64(entropy + 0x10u, t1);
        g.st32(entropy + 0x18u, u(a2));
        g.stu64(entropy + 0x20u, g.ldu64(F(0x20)));
        g.stu64(entropy + 0x28u, g.ldu64(F(0x28)));
    }
    g.st32(entropy + 0x30u, g.ld32(entropy + 0x30u) - 1u); // restarts_to_go
    finish(1u);
}
} // namespace fn_0021eac0

// ===== 0x21F7F0 CreateState1BC (was 0021f7f0_CreateState1BC.cpp) =====
// 0x21F7F0 CreateState1BC(obj): s = obj's allocator (first function of the table at obj+4) called with (obj, 1,
// 0xF8); obj+0x1BC = s, s {+0 0x21E150, +4 0x21EAC0, +0x34 .. +0x40 and +0x44 .. +0x50 all 0}. Returns -1 (what
// the loop counter ends at).
#include "ps2x_decomp.h"
namespace fn_0021f7f0 {
PS2X_DECOMP(0x21F7F0, CreateState1BC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // the new block may sit at any address, special ones included
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = ld32(rdram, obj + 4u);
    const uint32_t allocFn = ld32(rdram, table);
    setReg(ctx, 3, table);
    setReg(ctx, 2, allocFn);
    const uint32_t state = call(rdram, ctx, runtime, allocFn, {obj, 1u, 0xF8u});
    st32(rdram, obj + 0x1BCu, state);
    g.st32(state, 0x21E150u);
    g.st32(state + 4u, 0x21EAC0u);
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st32(state + 0x34u + i * 4u + 0x10u, 0);
        g.st32(state + 0x34u + i * 4u, 0);
    }
    setReg(ctx, 3, state + 0x44u);
    setReg(ctx, 4, 0x21EAC0u);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_0021f7f0

// ===== 0x21F860 FillBitBuffer_21F860 (was 0021f860_FillBitBuffer_21F860.cpp) =====
// 0x21F860 FillBitBuffer(state, buffer, bitsLeft, nbits): libjpeg jdhuff jpeg_fill_bit_buffer. The bit reader
// state {+0 next byte, +4 bytes left, +8 64-bit buffer, +0x10 bits left, +0x14 cinfo} takes bytes from the input
// (refilling through the source manager, cinfo +0x18's +0xC; a suspend returns 0) until it holds 25 bits; an 0xFF
// 0x00 pair is a stuffed 0xFF, an 0xFF and anything else a marker (saved at cinfo +0x1A0), after which, as when a
// marker was already pending, missing bits are made up with zeros (warning 0x75 once, entropy +0x1BC's +8 set).
// Writes the state back and returns 1.
#include "ps2x_decomp.h"
namespace fn_0021f860 {
PS2X_DECOMP(0x21F860, FillBitBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0);
    uint64_t buffer = reg64(ctx, 5);
    int32_t bits = static_cast<int32_t>(arg(ctx, 2));
    const int32_t nbits = static_cast<int32_t>(arg(ctx, 3));
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{19, 0x60}, {21, 0x40}, {22, 0x30}, {23, 0x20}, {16, 0x90}, {17, 0x80}, {20, 0x50}, {30, 0x10}, {18, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t cinfo = g.ld32(state + 0x14u);
    uint32_t next = g.ld32(state), left = g.ld32(state + 4u);
    const auto readByte = [&](uint32_t &value) {
        if (left == 0)
        {
            const uint32_t src = g.ld32(cinfo + 0x18u);
            const uint32_t fn = g.ld32(src + 0xCu);
            setReg(ctx, 3, src);
            if (call(rdram, ctx, runtime, fn, {cinfo}) == 0)
                return false;
            const uint32_t src2 = g.ld32(cinfo + 0x18u);
            left = g.ld32(src2 + 4u);
            next = g.ld32(src2);
        }
        value = g.ld8(next);
        --left;
        ++next;
        return true;
    };

    bool marker = g.ld32(cinfo + 0x1A0u) != 0;
    if (!marker)
    {
        while (bits < 25)
        {
            uint32_t c = 0;
            if (!readByte(c))
                return ret(ctx, 0u);
            if (c == 0xFFu)
            {
                do
                {
                    if (!readByte(c))
                        return ret(ctx, 0u);
                } while (c == 0xFFu);
                if (c != 0)
                {
                    g.st32(cinfo + 0x1A0u, c); // unread_marker
                    marker = true;
                    break;
                }
                c = 0xFFu;
            }
            buffer = (buffer << 8) | c;
            bits += 8;
        }
    }
    if (marker && bits < nbits) // no more bytes: zeros for the missing bits
    {
        if (g.ld32(g.ld32(cinfo + 0x1BCu) + 8u) == 0)
        {
            const uint32_t err = g.ld32(cinfo);
            g.st32(err + 0x14u, 0x75u); // JWRN_HIT_MARKER
            const uint32_t e = g.ld32(cinfo);
            const uint32_t fn = g.ld32(e + 4u);
            setReg(ctx, 2, e);
            setReg(ctx, 3, fn);
            setReg(ctx, 6, err);
            call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu}); // emit_message(cinfo, -1)
            g.st32(g.ld32(cinfo + 0x1BCu) + 8u, 1u);
        }
        buffer <<= static_cast<uint32_t>(25 - bits) & 63u;
        bits = 25;
    }
    g.st32(state + 0x10u, static_cast<uint32_t>(bits));
    g.st32(state, next);
    g.st32(state + 4u, left);
    g.st64(state + 8u, buffer);
    ret(ctx, 1u);
}
} // namespace fn_0021f860

// ===== 0x21FA08 MakeFunnyPointers_21FA08 (was 0021fa08_MakeFunnyPointers_21FA08.cpp) =====
// 0x21FA08 MakeFunnyPointers(cinfo): libjpeg jdmainct make_funny_pointers. For each component (+0x24 of them,
// 0x54-byte infos from +0xD8) with rgroup = v_samp_factor (+0xC) * DCT_scaled_size (+0x24) / M (+0x13C): both
// funny-pointer lists (main controller +0x1A8's +0x38 / +0x3C) start as copies of the buffer's rgroup * (M + 2) row
// pointers (+8 + ci * 4); the second list swaps the last two row groups (M - 2 and M); the first list's rgroup
// entries before its start all point at its first row. An M of 0 hits the game's divide-by-zero break. Returns 0,
// or the component count when there are none.
#include "ps2x_decomp.h"
namespace fn_0021fa08 {
PS2X_DECOMP(0x21FA08, MakeFunnyPointers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    for (int s = 0; s <= 3; ++s)
        std::memcpy(mem(rdram, frame.at(0x30u - 0x10u * static_cast<uint32_t>(s))), &ctx->r[16 + s], 16);
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };
    const auto multiply = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        setLoHi(static_cast<uint32_t>(p), static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    const int32_t components = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    const uint32_t main = g.ld32(cinfo + 0x1A8u);
    const uint32_t m = g.ld32(cinfo + 0x13Cu);
    if (components <= 0)
    {
        ret(ctx, static_cast<uint32_t>(components));
        return;
    }
    uint32_t info = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < components; ++ci, info += 0x54u)
    {
        const uint32_t scaled = multiply(g.ld32(info + 0xCu), g.ld32(info + 0x24u));
        const int32_t divisor = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
        // PS2RECOMP-QUIRK: div by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the break 7 goes to
        // handleBreak and the game keeps going; on the PS2 the break traps first.
        if (divisor == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7 (divide by zero)
        const int32_t dividend = static_cast<int32_t>(scaled);
        int32_t rgroup;
        if (divisor == 0)
        {
            rgroup = dividend < 0 ? 1 : -1;
            setLoHi(static_cast<uint32_t>(rgroup), static_cast<uint32_t>(dividend));
        }
        else if (divisor == -1 && dividend == INT32_MIN)
        {
            rgroup = INT32_MIN;
            setLoHi(static_cast<uint32_t>(INT32_MIN), 0);
        }
        else
        {
            rgroup = dividend / divisor;
            setLoHi(static_cast<uint32_t>(rgroup), static_cast<uint32_t>(dividend % divisor));
        }
        const uint32_t r = static_cast<uint32_t>(rgroup);
        const uint32_t buf = g.ld32(main + 8u + static_cast<uint32_t>(ci) * 4u);
        const uint32_t xbuf0 = g.ld32(g.ld32(main + 0x38u) + static_cast<uint32_t>(ci) * 4u);
        const uint32_t xbuf1 = g.ld32(g.ld32(main + 0x3Cu) + static_cast<uint32_t>(ci) * 4u);

        const int32_t all = static_cast<int32_t>(multiply(r, m + 2u));
        for (int32_t i = 0; i < all; ++i)
        {
            const uint32_t p = g.ld32(buf + static_cast<uint32_t>(i) * 4u);
            g.st32(xbuf1 + static_cast<uint32_t>(i) * 4u, p);
            g.st32(xbuf0 + static_cast<uint32_t>(i) * 4u, p);
        }
        const int32_t two = static_cast<int32_t>(r * 2u);
        const uint32_t atM = multiply(r, m) * 4u;
        if (two > 0)
        {
            const uint32_t atM2 = multiply(r, m - 2u) * 4u;
            for (int32_t i = 0; i < two; ++i)
            {
                const uint32_t k = static_cast<uint32_t>(i) * 4u;
                g.st32(xbuf1 + atM2 + k, g.ld32(buf + atM + k));
                g.st32(xbuf1 + atM + k, g.ld32(buf + atM2 + k));
            }
        }
        for (int32_t i = 0; i < rgroup; ++i)
            g.st32(xbuf0 - r * 4u + static_cast<uint32_t>(i) * 4u, g.ld32(xbuf0));
    }
    ret(ctx, 0);
}
} // namespace fn_0021fa08

// ===== 0x21FB78 SetWraparoundPointers_21FB78 (was 0021fb78_SetWraparoundPointers_21FB78.cpp) =====
// 0x21FB78 SetWraparoundPointers(cinfo): libjpeg's jdmainct set_wraparound_pointers. For each component (+0x24
// of them, 0x54-byte infos from +0xD8) with rgroup = v_samp_factor (+0xC) * DCT_scaled_size (+0x24) / M (+0x13C),
// both funny-pointer lists (main controller +0x1A8's +0x38 / +0x3C) get rgroup entries copied from rgroup*(M+1)
// on into the rgroup before the start, and the first rgroup copied into rgroup*(M+2) on. An M of 0 hits the
// game's divide-by-zero break (PS2Recomp: handleBreak, then its division by 0). Returns 0 (the count with none).
#include "ps2x_decomp.h"
namespace fn_0021fb78 {
PS2X_DECOMP(0x21FB78, SetWraparoundPointers, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };
    const auto multiply = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        setLoHi(static_cast<uint32_t>(p), static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    const int32_t components = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    const uint32_t main = g.ld32(cinfo + 0x1A8u);
    const uint32_t m = g.ld32(cinfo + 0x13Cu);
    if (components <= 0) // PS2Recomp's blez looks at the low 32 bits (the same here)
        return ret(ctx, static_cast<uint32_t>(components));
    uint32_t info = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < components; ++ci, info += 0x54u)
    {
        const uint32_t scaled = multiply(g.ld32(info + 0xCu), g.ld32(info + 0x24u));
        const int32_t divisor = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
        // PS2RECOMP-QUIRK: div by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the break 7 goes to
        // handleBreak and the game keeps going; on the PS2 the break traps first.
        if (divisor == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7 (divide by zero)
        const int32_t dividend = static_cast<int32_t>(scaled);
        int32_t rgroup;
        if (divisor == 0)
        {
            rgroup = dividend < 0 ? 1 : -1;
            setLoHi(static_cast<uint32_t>(rgroup), static_cast<uint32_t>(dividend));
        }
        else if (divisor == -1 && dividend == INT32_MIN)
        {
            rgroup = INT32_MIN;
            setLoHi(static_cast<uint32_t>(INT32_MIN), 0);
        }
        else
        {
            rgroup = dividend / divisor;
            setLoHi(static_cast<uint32_t>(rgroup), static_cast<uint32_t>(dividend % divisor));
        }
        const uint32_t xbuf0 = g.ld32(g.ld32(main + 0x38u) + static_cast<uint32_t>(ci) * 4u);
        const uint32_t xbuf1 = g.ld32(g.ld32(main + 0x3Cu) + static_cast<uint32_t>(ci) * 4u);
        if (rgroup <= 0) // PS2Recomp's blez looks at the low 32 bits (the same here)
            continue;
        const uint32_t r = static_cast<uint32_t>(rgroup);
        const uint32_t far = multiply(r, m + 1u) * 4u;
        const uint32_t past = multiply(r, m + 2u) * 4u;
        for (uint32_t i = 0; i < r; ++i)
        {
            g.st32(xbuf0 - r * 4u + i * 4u, g.ld32(xbuf0 + far + i * 4u));
            g.st32(xbuf1 - r * 4u + i * 4u, g.ld32(xbuf1 + far + i * 4u));
            g.st32(xbuf0 + past + i * 4u, g.ld32(xbuf0 + i * 4u));
            g.st32(xbuf1 + past + i * 4u, g.ld32(xbuf1 + i * 4u));
        }
    }
    ret(ctx, 0);
}
} // namespace fn_0021fb78

// ===== 0x21FCA8 ProcessDataContextMain_21FCA8 (was 0021fca8_ProcessDataContextMain_21FCA8.cpp) =====
// 0x21FCA8 ProcessDataContextMain(cinfo, output_buf, out_row_ctr, out_rows_avail): libjpeg jdmainct
// process_data_context_main, with set_bottom_pointers inline. Main controller (cinfo +0x1A8): +0x30 buffer_full,
// +0x34 rowgroup_ctr, +0x38 xbuffer[2], +0x40 whichptr, +0x44 context_state, +0x48 rowgroups_avail,
// +0x4C iMCU_row_ctr. Fills the buffer through the coefficient controller (+0x1AC, decompress_data +0xC), then
// hands row groups to the post-processor (+0x1B0, post_process_data +4): postponed row (2), prepare (0), process (1).
#include "ps2x_decomp.h"
namespace fn_0021fca8 {
PS2X_DECOMP(0x21FCA8, ProcessDataContextMain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), outRowCtr = arg(ctx, 2);
    const uint64_t outputBuf = reg64(ctx, 5), outRowCtr64 = reg64(ctx, 6), outRowsAvail = reg64(ctx, 7);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t main = g.ld32(cinfo + 0x1A8u);
    const auto xbuffer = [&]() { return g.ld32(main + 0x38u + g.ld32(main + 0x40u) * 4u); };
    const auto postProcess = [&]() {
        const uint32_t fn = g.ld32(g.ld32(cinfo + 0x1B0u) + 4u);
        const uint32_t avail = g.ld32(main + 0x48u), xb = xbuffer();
        setReg64(ctx, 8, outputBuf);
        setReg64(ctx, 9, outRowCtr64);
        setReg64(ctx, 10, outRowsAvail);
        setReg(ctx, 11, fn);
        call(rdram, ctx, runtime, fn, {cinfo, xb, main + 0x34u, avail});
    };
    const auto setLoHi = [&](uint32_t lo, uint32_t hi) { ctx->lo = sext(lo); ctx->hi = sext(hi); };
    // div: PS2RECOMP-QUIRK: by 0 gives lo = dividend < 0 ? 1 : -1 and hi = dividend, and the game's break 7 goes to
    // handleBreak and the game keeps going; on the PS2 the break traps first.
    const auto divide = [&](int32_t a, int32_t b) {
        if (b == 0)
            runtime->handleBreak(rdram, ctx);
        int32_t q, r;
        if (b == 0)
            q = a < 0 ? 1 : -1, r = a;
        else if (b == -1 && a == INT32_MIN)
            q = a, r = 0;
        else
            q = a / b, r = a % b;
        setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(r));
        return q;
    };

    if (g.ld32(main + 0x30u) == 0)
    {
        const uint32_t xb = xbuffer();
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 0x1ACu) + 0xCu), {cinfo, xb}); // decompress_data
        if (reg64(ctx, 2) == 0)
            return retVoid(ctx);
        g.st32(main + 0x30u, 1);
        g.st32(main + 0x4Cu, g.ld32(main + 0x4Cu) + 1u);
    }

    const int32_t state = static_cast<int32_t>(g.ld32(main + 0x44u));
    if (state != 1)
    {
        if (state > 2)
            return ret(ctx, 2u);
        if (state < 0)
            return ret(ctx, 1u);
        if (state == 2) // CTX_POSTPONED_ROW
        {
            postProcess();
            if (g.ld32(main + 0x34u) < g.ld32(main + 0x48u))
                return ret(ctx, 1u);
            g.st32(main + 0x44u, 0);
            if (!(static_cast<uint64_t>(sext(g.ld32(outRowCtr))) < outRowsAvail)) // sltu on the whole a3
                return ret(ctx, 0u);
        }
        // CTX_PREPARE_FOR_IMCU
        g.st32(main + 0x34u, 0);
        g.st32(main + 0x48u, g.ld32(cinfo + 0x13Cu) - 1u);
        if (g.ld32(main + 0x4Cu) == g.ld32(cinfo + 0x140u))
        {
            // set_bottom_pointers: repeat each component's last real row over the rows past the image's bottom
            const uint32_t m = g.ld32(cinfo + 0x1A8u);
            uint32_t comp = g.ld32(cinfo + 0xD8u);
            for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
            {
                const int64_t prod = static_cast<int64_t>(static_cast<int32_t>(g.ld32(comp + 0xCu))) *
                                     static_cast<int32_t>(g.ld32(comp + 0x24u));
                const uint32_t iMcuHeight = static_cast<uint32_t>(prod);
                setLoHi(iMcuHeight, static_cast<uint32_t>(static_cast<uint64_t>(prod) >> 32));
                const int32_t minScaled = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
                const uint32_t height = g.ld32(comp + 0x2Cu);
                const int32_t rgroup = divide(static_cast<int32_t>(iMcuHeight), minScaled);
                // divu: PS2RECOMP-QUIRK: by 0 (no break check here) gives lo = all ones and hi = the dividend
                const uint32_t left = iMcuHeight != 0 ? height % iMcuHeight : height;
                setLoHi(iMcuHeight != 0 ? height / iMcuHeight : 0xFFFFFFFFu, left);
                const uint32_t rowsLeft = left != 0 ? left : iMcuHeight;
                if (ci == 0)
                    g.st32(m + 0x48u, static_cast<uint32_t>(divide(static_cast<int32_t>(rowsLeft - 1u), rgroup)) + 1u);
                const uint32_t xbuf = g.ld32(g.ld32(m + 0x38u + g.ld32(m + 0x40u) * 4u) + static_cast<uint32_t>(ci) * 4u);
                int32_t n = static_cast<int32_t>(static_cast<uint32_t>(rgroup) << 1);
                if (n > 0)
                {
                    const uint32_t row = xbuf + rowsLeft * 4u;
                    for (uint32_t dst = row; n != 0; --n, dst += 4u)
                        g.st32(dst, g.ld32(row - 4u));
                }
            }
        }
        g.st32(main + 0x44u, 1);
    }

    // CTX_PROCESS_IMCU
    postProcess();
    if (g.ld32(main + 0x34u) < g.ld32(main + 0x48u))
        return ret(ctx, 1u);
    if (g.ld32(main + 0x4Cu) == 1)
        call(rdram, ctx, runtime, 0x21FB78u, {cinfo}); // set_wraparound_pointers
    g.st32(main + 0x30u, 0);
    g.st32(main + 0x40u, g.ld32(main + 0x40u) ^ 1u);
    const uint32_t ctr = g.ld32(cinfo + 0x13Cu) + 1u;
    g.st32(main + 0x34u, ctr);
    g.st32(main + 0x44u, 2);
    g.st32(main + 0x48u, g.ld32(cinfo + 0x13Cu) + 2u);
    ret(ctx, ctr);
}
} // namespace fn_0021fca8

// ===== 0x21FF50 InitMainController_21FF50 (was 0021ff50_InitMainController_21FF50.cpp) =====
// 0x21FF50 InitMainController(cinfo, needFullBuffer): libjpeg jdmainct jinit_d_main_controller. The 0x50-byte
// main controller comes from the memory manager's alloc_small (cinfo +4: +0), goes in cinfo +0x1A8 with
// start_pass_main (0x220178). A full buffer is an error (4). When the upsampler needs context rows
// (+0x1C4: +8) it checks min_DCT_scaled_size (+0x13C) >= 2 (error 0x2F) and sets up the two funny pointer lists
// (+0x38 / +0x3C, alloc_funny_pointers inline); then each component (+0xD8, 0x54 bytes) gets its sample rows
// from alloc_sarray (+8) in main +8.
#include "ps2x_decomp.h"
namespace fn_0021ff50 {
PS2X_DECOMP(0x21FF50, InitMainController, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), needFullBuffer = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{16, 0x80}, {18, 0x60}, {23, 0x10}, {17, 0x70}, {19, 0x50}, {20, 0x40}, {21, 0x30}, {22, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto setLoHi = [ctx](uint32_t lo, uint32_t hi) {
        ctx->lo = sext(lo);
        ctx->hi = sext(hi);
    };
    const auto mult = [&](int32_t a, int32_t b) {
        const int64_t product = static_cast<int64_t>(a) * b;
        setLoHi(static_cast<uint32_t>(product), static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<int32_t>(product);
    };
    // the game's `beql $v0, $zero / break 0, 7` then `div`
    const auto divide = [&](int32_t a, int32_t b) {
        int32_t q, r;
        if (b == 0)
        {
            // PS2RECOMP-QUIRK: the break 7 goes to handleBreak and the game keeps going (the PS2 traps); the div by 0
            // then leaves lo = dividend < 0 ? 1 : -1 and hi = dividend
            runtime->handleBreak(rdram, ctx);
            q = a < 0 ? 1 : -1;
            r = a;
        }
        else if (b == -1 && a == INT32_MIN)
        {
            q = INT32_MIN;
            r = 0;
        }
        else
        {
            q = a / b;
            r = a % b;
        }
        setLoHi(static_cast<uint32_t>(q), static_cast<uint32_t>(r));
        return q;
    };
    // a memory manager method: cinfo +4, then the slot
    const auto method = [&](uint32_t slot) { return g.ld32(g.ld32(cinfo + 4u) + slot); };
    const auto errorExit = [&](uint32_t code) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        setReg(ctx, 5, g.ld32(cinfo));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo});
    };

    const uint32_t mainc = call(rdram, ctx, runtime, method(0), {cinfo, 1u, 0x50u}); // alloc_small
    g.st32(cinfo + 0x1A8u, mainc);
    g.st32(mainc, 0x220178u); // start_pass_main
    if (needFullBuffer != 0)
        errorExit(4u); // JERR_BAD_BUFFER_MODE

    int32_t ngroups;
    if (g.ld32(g.ld32(cinfo + 0x1C4u) + 8u) != 0) // the upsampler needs context rows
    {
        if (static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)) < 2)
        {
            setReg(ctx, 3, 0x2Fu);
            errorExit(0x2Fu); // JERR_NOTIMPL
        }
        // alloc_funny_pointers
        const int32_t m = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));
        const uint32_t lists = call(rdram, ctx, runtime, method(0), {cinfo, 1u, g.ld32(cinfo + 0x24u) << 3});
        g.st32(mainc + 0x38u, lists);
        g.st32(mainc + 0x3Cu, lists + (g.ld32(cinfo + 0x24u) << 2));
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
        {
            const int32_t scaled = mult(static_cast<int32_t>(g.ld32(comp + 0xCu)), static_cast<int32_t>(g.ld32(comp + 0x24u)));
            const int32_t rgroup = divide(scaled, static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)));
            const int32_t rows = mult(rgroup, m + 4);
            const uint32_t block = call(rdram, ctx, runtime, method(0), {cinfo, 1u, static_cast<uint32_t>(rows) << 3});
            const uint32_t xbuf = block + (static_cast<uint32_t>(rgroup) << 2);
            g.st32(g.ld32(mainc + 0x38u) + static_cast<uint32_t>(ci) * 4u, xbuf);
            g.st32(g.ld32(mainc + 0x3Cu) + static_cast<uint32_t>(ci) * 4u, xbuf + (static_cast<uint32_t>(rows) << 2));
        }
        ngroups = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)) + 2;
    }
    else
        ngroups = static_cast<int32_t>(g.ld32(cinfo + 0x13Cu));

    uint32_t last = g.ld32(cinfo + 0x24u);
    uint32_t comp = g.ld32(cinfo + 0xD8u);
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
    {
        const int32_t dctSize = static_cast<int32_t>(g.ld32(comp + 0x24u));
        const int32_t scaled = mult(static_cast<int32_t>(g.ld32(comp + 0xCu)), dctSize);
        const int32_t rgroup = divide(scaled, static_cast<int32_t>(g.ld32(cinfo + 0x13Cu)));
        const int32_t width = mult(static_cast<int32_t>(g.ld32(comp + 0x1Cu)), dctSize);
        const int32_t rows = mult(rgroup, ngroups);
        setReg(ctx, 8, static_cast<uint32_t>(dctSize));
        const uint32_t buffer = call(rdram, ctx, runtime, method(8), {cinfo, 1u, static_cast<uint32_t>(width), static_cast<uint32_t>(rows)}); // alloc_sarray
        g.st32(mainc + 8u + static_cast<uint32_t>(ci) * 4u, buffer);
        last = 0;
    }
    ret(ctx, last);
}
} // namespace fn_0021ff50

// ===== 0x220178 SetCodecMode (was 00220178_SetCodecMode.cpp) =====
// 0x220178 SetCodecMode(codec, mode): mode 0 picks the handler at +4 of codec's state (+0x1A8): 0x21FCA8 after
// 0x21FA08(codec) when the info at +0x1C4 has +8 set (and clears state +0x40/+0x44/+0x4C), else 0x220220; either
// way clears state +0x30/+0x34. Mode 2 picks 0x2202D8. Any other mode reports error 4 (codec->err +0x14) and calls
// the error handler codec->err->fn(codec). v0 is left as the game leaves it.
#include "ps2x_decomp.h"
namespace fn_00220178 {
PS2X_DECOMP(0x220178, SetCodecMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t codec = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 5);
    const uint32_t state = g.ld32(codec + 0x1A8);
    setReg(ctx, 6, codec);
    if (mode == 0)
    {
        const uint32_t info = g.ld32(codec + 0x1C4);
        const uint32_t flag = g.ld32(info + 8);
        setReg(ctx, 3, flag);
        if (flag != 0)
        {
            g.st32(state + 4, 0x21FCA8u);
            setReg(ctx, 2, 0x21FCA8u);
            call(rdram, ctx, runtime, 0x21FA08u, {codec});
            g.st32(state + 0x40, 0);
            g.st32(state + 0x44, 0);
            g.st32(state + 0x4C, 0);
        }
        else
        {
            g.st32(state + 4, 0x220220u);
            setReg(ctx, 2, 0x220220u);
        }
        g.st32(state + 0x34, 0);
        g.st32(state + 0x30, 0);
    }
    else if (mode == 2)
    {
        g.st32(state + 4, 0x2202D8u);
        setReg(ctx, 2, 0x2202D8u);
    }
    else
    {
        const uint32_t err = g.ld32(codec);
        g.st32(err + 0x14, 4);
        setReg(ctx, 3, 4);
        const uint32_t fn = g.ld32(g.ld32(codec));
        setReg(ctx, 2, g.ld32(codec));
        call(rdram, ctx, runtime, fn, {codec, err});
    }
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00220178
