// Hand-written game functions 0x24A008 to 0x24D348 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x24A008 SelectDeviceBlock
//   0x24A048 DecrementCount6B3F5C_24A048
//   0x24A068 FillCurrentSlot
//   0x24A0D8 TakeCurrentSlot
//   0x24A120 DebugPrintf
//   0x24A160 NewArray24A160
//   0x24A268 ClearField4_24A268
//   0x24A270 GrowArrayAppend24A270
//   0x24A378 ArrayAddSpace24A378
//   0x24A498 SubFromField4
//   0x24A4A8 GetIfCountSet24A4A8
//   0x24A4C8 FreeBlockAndData
//   0x24A530 GetField4
//   0x24A538 FreeBlockKeepData
//   0x24A5B8 ArrayAt
//   0x24A5D0 GetField0_24A5D0
//   0x24A5D8 ArrayElementAddr
//   0x24A5F0 MatrixMultiplyFpu24A5F0
//   0x24A850 OrthonormalizeMatrix
//   0x24AD80 InvertRigidMatrix
//   0x24AE78 MatrixInvertAffine24AE78
//   0x24B0B8 SetSlotHandler8
//   0x24B0E8 SetSlotField4At6B3F60
//   0x24B108 TripleProduct
//   0x24B188 SumSquaredDots
//   0x24B220 SumSquaredUnitErrors
//   0x24B2C8 MatrixIdentityError
//   0x24B378 ReleaseCurrentSlot6B3F60
//   0x24B3F8 OpenMatrixPlugin24B3F8
//   0x24B4B8 GetSlotVector
//   0x24B4F0 SetSlotVector
//   0x24B528 MatrixOptimize24B528
//   0x24B650 ClearFlags20003
//   0x24B670 MatrixMultiply24B670
//   0x24B6F0 OrthonormalizeMatrixCall
//   0x24B710 MatrixRotateAxis24B710
//   0x24B8C8 MatrixRotate24B8C8
//   0x24B9F0 CopyMatrixFast
//   0x24BA90 MatrixScale24BA90
//   0x24BCD0 MatrixTranslate24BCD0
//   0x24BE90 MatrixTransform24BE90
//   0x24BF90 ModuleFreeListFree
//   0x24BFD0 NewIdentityMatrix
//   0x24C060 SetGpWord7AC8_24C060
//   0x24C068 FreeListModuleOpen
//   0x24C0F8 FreeListDestroyAll
//   0x24C150 CreateFreeList24C150
//   0x24C310 RwFreeListCreate
//   0x24C338 RwFreeListCreateAndPreallocateSpace
//   0x24C358 DestroyListOwner24C358
//   0x24C418 UnlinkAndCall24C358
//   0x24C458 RwFreeListAlloc24C458
//   0x24C608 AllBytesZero
//   0x24C638 RwFreeListFree24C638
//   0x24C758 FreeListPurge24C758
//   0x24C840 ForAllPoolItems24C840
//   0x24C9C8 SumPositiveResults24C758
//   0x24CA30 MemoryModuleMalloc_24CA30
//   0x24CA50 MemoryModuleLockedCall316060_24CA50
//   0x24CA70 MemoryModuleLockedCall314FA0_24CA70
//   0x24CA90 MemoryModuleOpen
//   0x24CB30 FreeListModuleClose
//   0x24CB50 Global7310D0
//   0x24CB60 HeapInit24CB60
//   0x24CC58 OpenEngineModule
//   0x24CCC0 CloseModule6B4198
//   0x24CD58 ResourceEntryFree
//   0x24CE00 SpliceCurrentLists
//   0x24CE90 ResourcesAllocateEntry24CE90
//   0x24D038 FlushPendingList
//   0x24D108 OpenFreeListPlugin24D108
//   0x24D190 Release6B3F70
//   0x24D1F0 SetIdIfValid
//   0x24D240 StreamOpenFile24D240
//   0x24D348 SetStreamPosition

// ===== 0x24A008 SelectDeviceBlock (was 0024a008_SelectDeviceBlock.cpp) =====
// 0x24A008 SelectDeviceBlock(x, offset): counts up 0x6B3F5C, remembers offset at 0x6B3F58 and resets the engine
// block at 0x730FC8 + offset (+0 = 0, +4 = 0x80000000); returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024a008 {
PS2X_DECOMP(0x24A008, SelectDeviceBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = arg(ctx, 1);
    const uint32_t block = offset + rw_engine::kGlobals;
    g.st32(0x6B3F5Cu, g.ld32(0x6B3F5Cu) + 1u);
    g.st32(block + 4u, 0x80000000u);
    g.st32(0x6B3F58u, offset);
    g.st32(block, 0);
    setReg(ctx, 3, block);
    setReg(ctx, 6, 0x80000000u);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, reg64(ctx, 4));
}
} // namespace fn_0024a008

// ===== 0x24A048 DecrementCount6B3F5C_24A048 (was 0024a048_DecrementCount6B3F5C_24A048.cpp) =====
// 0x24A048 DecrementCount6B3F5C_24A048(x): the counter word at 0x6B3F5C - 1; returns x unchanged (all 64 bits).
#include "ps2x_decomp.h"
namespace fn_0024a048 {
PS2X_DECOMP(0x24A048, DecrementCount6B3F5C_24A048, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B3F5Cu, g.ld32(0x6B3F5Cu) - 1u);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024a048

// ===== 0x24A068 FillCurrentSlot (was 0024a068_FillCurrentSlot.cpp) =====
// 0x24A068 FillCurrentSlot(pair): the slot (two words) at 0x730FC8 + the offset held at 0x6B3F58 is filled from
// pair when it is empty (0, 0x80000000): slot = { pair[1] >= 0 ? pair[0] : 0, pair[1] }. Returns pair. 195 calls.
// (Name is a guess.)
#include "ps2x_decomp.h"
namespace fn_0024a068 {
PS2X_DECOMP(0x24A068, FillCurrentSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pair = arg(ctx, 0);
    const uint32_t slot = 0x730FC8u + g.ld32(0x6B3F58u);
    if (g.ld32(slot) == 0 && g.ld32(slot + 4) == 0x80000000u)
    {
        const int32_t second = static_cast<int32_t>(g.ld32(pair + 4));
        g.st32(slot, second >= 0 ? g.ld32(pair) : 0u);
        g.st32(0x730FC8u + g.ld32(0x6B3F58u) + 4, g.ld32(pair + 4)); // re-read as the game does
    }
    ret(ctx, pair);
}
} // namespace fn_0024a068

// ===== 0x24A0D8 TakeCurrentSlot (was 0024a0d8_TakeCurrentSlot.cpp) =====
// 0x24A0D8 TakeCurrentSlot(out): copies the slot at 0x730FC8 + the offset at 0x6B3F58 (8 bytes) to out and empties it
// (0, 0x80000000); returns out. The other half of FillCurrentSlot.
#include "ps2x_decomp.h"
namespace fn_0024a0d8 {
PS2X_DECOMP(0x24A0D8, TakeCurrentSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0);
    const uint32_t slot = 0x730FC8u + g.ld32(0x6B3F58u);
    for (uint32_t i = 0; i < 8; ++i) // any alignment
        g.st8(out + i, g.ld8(slot + i));
    const uint32_t again = 0x730FC8u + g.ld32(0x6B3F58u);
    g.st32(again + 4, 0x80000000u);
    g.st32(again, 0);
    ret(ctx, out);
}
} // namespace fn_0024a0d8

// ===== 0x24A120 DebugPrintf (was 0024a120_DebugPrintf.cpp) =====
// 0x24A120 DebugPrintf(format, ...): the game's debug print, empty in the retail game (it only saves its arguments
// in its own stack frame, varargs style, and returns). Returns its first argument, as it leaves it in v0. 218 calls.
#include "ps2x_decomp.h"
namespace fn_0024a120 {
PS2X_DECOMP(0x24A120, DebugPrintf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = a0, all 64 bits
    retVoid(ctx);
}
} // namespace fn_0024a120

// ===== 0x24A160 NewArray24A160 (was 0024a160_NewArray24A160.cpp) =====
// 0x24A160 NewArray(capacity, hint): a 0x10-byte header (RwMalloc, hint 0x30000) = {items, count 0, item size
// 0x14, capacity} and capacity * 0x14 bytes of items (RwMalloc, hint | 0x1000000). Out of memory reports error
// {1, 0x24A120(0x80000013, bytes)} (RwFreeing the header when the items failed) and returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024a160 {
PS2X_DECOMP(0x24A160, NewArray24A160, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t capacity = arg(ctx, 0), hint = arg(ctx, 1);
    const uint32_t error = stackFrame.at(0);
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p >> 32)));
        return static_cast<uint32_t>(p);
    };
    const auto report = [&](uint32_t bytes) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    const uint32_t header = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {0x10, 0x30000u});
    if (header == 0) {
        report(0x10);
        return ret(ctx, 0);
    }
    g.st32(header + 4u, 0);
    const uint32_t bytes = mult(capacity, 0x14);
    g.st32(header + 8u, 0x14);
    g.st32(header + 0xCu, capacity);
    const uint32_t items = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                {bytes, hint | 0x1000000u});
    g.st32(header, items);
    if (items != 0)
        return ret(ctx, header);
    report(mult(g.ld32(header + 8u), g.ld32(header + 0xCu)));
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {header});
    return ret(ctx, 0);
}
} // namespace fn_0024a160

// ===== 0x24A268 ClearField4_24A268 (was 0024a268_ClearField4_24A268.cpp) =====
// 0x24A268 ClearField4_24A268(obj): the word at +4 of the object = 0.
#include "ps2x_decomp.h"
namespace fn_0024a268 {
PS2X_DECOMP(0x24A268, ClearField4_24A268, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 4, 0);
    retVoid(ctx);
}
} // namespace fn_0024a268

// ===== 0x24A270 GrowArrayAppend24A270 (was 0024a270_GrowArrayAppend24A270.cpp) =====
// 0x24A270 GrowArrayAppend24A270(array, hint): hands out the next element of a growable array (+0 data, +4 used,
// +8 capacity, +0xC element size). A full array grows by a quarter (capacity / 4, rounded toward zero) with the
// engine's realloc and the caller's hint. A failed realloc reports error 0x80000013 with the byte count and gives
// NULL; the array is left as it was.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0024a270 {
namespace
{
int32_t quarter(int32_t n) { return (n < 0 ? n + 3 : n) >> 2; } // signed n / 4, as the game works it out
int32_t multLo(R5900Context* ctx, int32_t a, int32_t b) // mult: rd, lo and hi
{
    const int64_t product = static_cast<int64_t>(a) * b;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return static_cast<int32_t>(product);
}
} // namespace

PS2X_DECOMP(0x24A270, GrowArrayAppend24A270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t array = arg(ctx, 0), hint = arg(ctx, 1);
    const int32_t capacity = static_cast<int32_t>(g.ld32(array + 8u));
    if (!(static_cast<int32_t>(g.ld32(array + 4u)) < capacity))
    {
        const int32_t grown = capacity + quarter(capacity);
        const int32_t bytes = multLo(ctx, grown, static_cast<int32_t>(g.ld32(array + 0xCu)));
        const uint32_t data = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u),
                                   {g.ld32(array), static_cast<uint32_t>(bytes), hint, hint});
        if (data == 0)
        {
            const int32_t cap = static_cast<int32_t>(g.ld32(array + 8u));
            const uint32_t size = g.ld32(array + 0xCu);
            const int32_t q = quarter(cap);
            const int32_t failed = multLo(ctx, cap + q, static_cast<int32_t>(size));
            const uint32_t error = frame.at(0);
            g.st32(error, 1);
            setReg(ctx, 2, static_cast<uint32_t>(q));
            g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, static_cast<uint32_t>(failed), 1u, size}));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        g.st32(array, data);
        const int32_t cap = static_cast<int32_t>(g.ld32(array + 8u));
        g.st32(array + 8u, static_cast<uint32_t>(cap + quarter(cap)));
    }
    const int32_t used = static_cast<int32_t>(g.ld32(array + 4u));
    const int32_t offset = multLo(ctx, used, static_cast<int32_t>(g.ld32(array + 0xCu)));
    g.st32(array + 4u, static_cast<uint32_t>(used + 1));
    return ret(ctx, g.ld32(array) + static_cast<uint32_t>(offset));
}
} // namespace fn_0024a270

// ===== 0x24A378 ArrayAddSpace24A378 (was 0024a378_ArrayAddSpace24A378.cpp) =====
// 0x24A378 ArrayAddSpace24A378(array, n) (RenderWare SLList-style array {data, count +4, capacity +8, itemSize +0xC}):
// when count + n doesn't fit below capacity the data grows to capacity + n + capacity / 4 items (RwRealloc, the hook
// at engine globals + 0x110; NULL = error 0x80000013 with the byte size (0x24A120 / 0x24A068), return NULL). Then
// count += n and the address of the first new item (data + old count * itemSize) is returned.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024a378 {
PS2X_DECOMP(0x24A378, ArrayAddSpace24A378, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t array = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(arg(ctx, 1));
    const auto mult = [&](int32_t a, int32_t b) {
        const int64_t product = static_cast<int64_t>(a) * b;
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        return static_cast<uint32_t>(product);
    };
    const auto grown = [&](int32_t capacity) { return capacity + n + capacity / 4; }; // sra of the rounded value
    const int32_t capacity = static_cast<int32_t>(g.ld32(array + 8u));
    if (!(static_cast<int32_t>(g.ld32(array + 4u)) + n < capacity))
    {
        const uint32_t bytes = mult(grown(capacity), static_cast<int32_t>(g.ld32(array + 0xCu)));
        setReg(ctx, 3, 0x730000);
        const uint32_t data = call(rdram, ctx, runtime, g.ld32(rw_engine::kGlobals + 0x110u), {g.ld32(array), bytes});
        if (data == 0)
        {
            const int32_t cap = static_cast<int32_t>(g.ld32(array + 8u));
            const uint32_t size = mult(grown(cap), static_cast<int32_t>(g.ld32(array + 0xCu)));
            const uint32_t error = stackFrame.at(0);
            g.st32(error, 1);
            setReg(ctx, 6, 1);
            setReg(ctx, 7, g.ld32(array + 0xCu));
            setReg(ctx, 3, cap > -1 ? 1 : 0);
            call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size});
            g.st32(error + 4u, reg(ctx, 2));
            call(rdram, ctx, runtime, 0x24A068u, {error});
            return ret(ctx, 0);
        }
        g.st32(array, data);
        g.st32(array + 8u, static_cast<uint32_t>(grown(static_cast<int32_t>(g.ld32(array + 8u)))));
    }
    const int32_t count = static_cast<int32_t>(g.ld32(array + 4u));
    const uint32_t offset = mult(count, static_cast<int32_t>(g.ld32(array + 0xCu)));
    g.st32(array + 4u, static_cast<uint32_t>(count + n));
    setReg(ctx, 3, g.ld32(array + 0xCu));
    setReg(ctx, 4, static_cast<uint32_t>(count + n));
    setReg(ctx, 5, g.ld32(array));
    return ret(ctx, g.ld32(array) + offset);
}
} // namespace fn_0024a378

// ===== 0x24A498 SubFromField4 (was 0024a498_SubFromField4.cpp) =====
// 0x24A498 SubFromField4(obj, n): +4 -= n; returns the new value.
#include "ps2x_decomp.h"
namespace fn_0024a498 {
PS2X_DECOMP(0x24A498, SubFromField4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = g.ld32(obj + 4) - arg(ctx, 1);
    g.st32(obj + 4, v);
    ret(ctx, v);
}
} // namespace fn_0024a498

// ===== 0x24A4A8 GetIfCountSet24A4A8 (was 0024a4a8_GetIfCountSet24A4A8.cpp) =====
// 0x24A4A8 GetIfCountSet24A4A8(pair {items, count}): items when count (+4) is non-zero, else NULL.
#include "ps2x_decomp.h"
namespace fn_0024a4a8 {
PS2X_DECOMP(0x24A4A8, GetIfCountSet24A4A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (g.ld32(p + 4u) == 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(p));
}
} // namespace fn_0024a4a8

// ===== 0x24A4C8 FreeBlockAndData (was 0024a4c8_FreeBlockAndData.cpp) =====
// 0x24A4C8 FreeBlockAndData(block): when block->data (+0) and block->owned (+8) are both set, frees data with RwFree
// and clears both; then frees block itself with RwFree. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024a4c8 {
PS2X_DECOMP(0x24A4C8, FreeBlockAndData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = arg(ctx, 0);
    const uint32_t data = g.ld32(block);
    setReg(ctx, 4, data);
    if (data != 0)
    {
        const uint32_t owned = g.ld32(block + 8u);
        setReg(ctx, 2, owned);
        if (owned != 0)
        {
            const uint32_t rwFree = g.ld32(rw_engine::kFree);
            setReg(ctx, 2, rw_engine::kGlobals);
            setReg(ctx, 3, rwFree);
            call(rdram, ctx, runtime, rwFree);
            g.st32(block, 0);
            g.st32(block + 8u, 0);
        }
    }
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree, {block});
    ret(ctx, 1);
}
} // namespace fn_0024a4c8

// ===== 0x24A530 GetField4 (was 0024a530_GetField4.cpp) =====
// 0x24A530 GetField4(obj): the word at +4. (Name from what it does.)
#include "ps2x_decomp.h"
namespace fn_0024a530 {
PS2X_DECOMP(0x24A530, GetField4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4));
}
} // namespace fn_0024a530

// ===== 0x24A538 FreeBlockKeepData (was 0024a538_FreeBlockKeepData.cpp) =====
// 0x24A538 FreeBlockKeepData(block): when block->keep (+4) is set, the data (+0) is handed back to the caller;
// otherwise the data is freed with RwFree (when set, clearing it) and NULL is handed back. The block itself is
// always freed with RwFree. Returns the kept data or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024a538 {
PS2X_DECOMP(0x24A538, FreeBlockKeepData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t block = arg(ctx, 0);
    const uint32_t keep = g.ld32(block + 4u);
    setReg(ctx, 2, keep);
    uint32_t kept = 0;
    if (keep != 0)
        kept = g.ld32(block);
    else
    {
        const uint32_t data = g.ld32(block);
        setReg(ctx, 4, data);
        if (data != 0)
        {
            const uint32_t rwFree = g.ld32(rw_engine::kFree);
            setReg(ctx, 2, rw_engine::kGlobals);
            setReg(ctx, 3, rwFree);
            call(rdram, ctx, runtime, rwFree);
            g.st32(block, 0);
        }
    }
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree, {block});
    ret(ctx, kept);
}
} // namespace fn_0024a538

// ===== 0x24A5B8 ArrayAt (was 0024a5b8_ArrayAt.cpp) =====
// 0x24A5B8 ArrayAt(array, i): the address of element i of array = {data +0, ..., element size +0xC}.
#include "ps2x_decomp.h"
namespace fn_0024a5b8 {
PS2X_DECOMP(0x24A5B8, ArrayAt, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0);
    ret(ctx, g.ld32(array) + g.ld32(array + 0xC) * arg(ctx, 1));
}
} // namespace fn_0024a5b8

// ===== 0x24A5D0 GetField0_24A5D0 (was 0024a5d0_GetField0_24A5D0.cpp) =====
// 0x24A5D0 GetField0_24A5D0(obj): the word at +0x0.
#include "ps2x_decomp.h"
namespace fn_0024a5d0 {
PS2X_DECOMP(0x24A5D0, GetField0_24A5D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x0));
}
} // namespace fn_0024a5d0

// ===== 0x24A5D8 ArrayElementAddr (was 0024a5d8_ArrayElementAddr.cpp) =====
// 0x24A5D8 ArrayElementAddr(arr): base (+0) + count field (+0xC) * stride (+4) (32-bit product). 8 call sites.
#include "ps2x_decomp.h"
namespace fn_0024a5d8 {
PS2X_DECOMP(0x24A5D8, ArrayElementAddr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0);
    ret(ctx, g.ld32(a) + g.ld32(a + 0xC) * g.ld32(a + 4));
}
} // namespace fn_0024a5d8

// ===== 0x24A5F0 MatrixMultiplyFpu24A5F0 (was 0024a5f0_MatrixMultiplyFpu24A5F0.cpp) =====
// 0x24A5F0 MatrixMultiplyFpu24A5F0(out, a, b): out = a * b for RenderWare matrices (rows right +0, up +0x10, at
// +0x20, pos +0x30, 3 floats each): out row i = a row i times b's 3x3 part, plus b's pos for the pos row. Element by
// element, each loaded just before it is worked out (out may overlap a or b). The FPU version of 0x24B670.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024a5f0 {
PS2X_DECOMP(0x24A5F0, MatrixMultiplyFpu24A5F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    float x = 0, y = 0, z = 0, bx = 0, by = 0, bz = 0, bt = 0, sum = 0; // the last element's values, left in f0-f4
    for (uint32_t row = 0; row < 4; ++row)
        for (uint32_t col = 0; col < 3; ++col)
        {
            const uint32_t ar = a + 0x10u * row, bc = b + 4u * col;
            bx = g.ldf(bc);
            by = g.ldf(bc + 0x10u);
            x = mul_s(g.ldf(ar), bx);
            y = mul_s(g.ldf(ar + 4u), by);
            bz = g.ldf(bc + 0x20u);
            if (row == 3)
                bt = g.ldf(bc + 0x30u);
            z = mul_s(g.ldf(ar + 8u), bz);
            sum = add_s(add_s(x, y), z);
            if (row == 3)
                sum = add_s(sum, bt);
            g.stf(out + 0x10u * row + 4u * col, sum);
        }
    // the registers the last element (pos z) leaves
    ctx->f[0] = sum;
    ctx->f[1] = z;
    ctx->f[2] = y;
    ctx->f[3] = bz;
    ctx->f[4] = bt;
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024a5f0

// ===== 0x24A850 OrthonormalizeMatrix (was 0024a850_OrthonormalizeMatrix.cpp) =====
// 0x24A850 OrthonormalizeMatrix(out, m): out = m (4 rows of 3 floats, 16 bytes apart) with the 3x3 part made
// orthonormal: each row normalized (as 0x24EA20 Vec3Normalize: rows of length 0 or less are multiplied by their
// length), then the pair of rows that is most nearly perpendicular is kept (a row whose length was not above 0 is
// rebuilt instead) and the third row rebuilt as their cross product, the second of the pair as the cross product
// of that and the first; both normalized. out+0xC gets bits 0-1 set and bit 17 cleared. Returns out; f0 = the
// second rebuilt row's x.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include <cstring>
namespace fn_0024a850 {
PS2X_DECOMP(0x24A850, OrthonormalizeMatrix, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    float r[4][3];
    for (uint32_t i = 0; i < 4; ++i)
        for (uint32_t k = 0; k < 3; ++k)
            r[i][k] = g.ldf(m + i * 0x10 + k * 4);
    auto normalize = [](float *v, float len) // len = sqrt of the squared length
    {
        const float s = lt_s(0.0f, len) ? div_s(1.0f, len) : len;
        for (int k = 0; k < 3; ++k)
            v[k] = mul_s(v[k], s);
        return s;
    };
    auto len = [](const float *v)
    { return sqrt_s(add_s(add_s(mul_s(v[0], v[0]), mul_s(v[1], v[1])), mul_s(v[2], v[2]))); };
    auto dotAbs = [](const float *a, const float *b)
    {
        const float d = add_s(add_s(mul_s(a[0], b[0]), mul_s(a[1], b[1])), mul_s(a[2], b[2]));
        return le_s(0.0f, d) ? d : neg_s(d);
    };
    float inv[3];
    for (int i = 0; i < 3; ++i)
        inv[i] = normalize(r[i], len(r[i]));
    // (a, b, c): c = a x b, then b = c x a
    int a, b, c;
    if (!lt_s(0.0f, inv[0]))
        a = 1, b = 2, c = 0;
    else if (!lt_s(0.0f, inv[1]))
        a = 2, b = 0, c = 1;
    else if (!lt_s(0.0f, inv[2]))
        a = 0, b = 1, c = 2;
    else
    {
        const float d12 = dotAbs(r[1], r[2]), d20 = dotAbs(r[2], r[0]), d01 = dotAbs(r[0], r[1]);
        if (lt_s(d12, d20))
        {
            if (lt_s(d12, d01))
                a = 1, b = 2, c = 0;
            else
                a = 0, b = 1, c = 2;
        }
        else if (lt_s(d20, d01))
            a = 2, b = 0, c = 1;
        else
            a = 0, b = 1, c = 2;
    }
    float *A = r[a], *B = r[b], *C = r[c];
    C[0] = sub_s(mul_s(A[1], B[2]), mul_s(A[2], B[1]));
    C[1] = sub_s(mul_s(A[2], B[0]), mul_s(A[0], B[2]));
    C[2] = sub_s(mul_s(A[0], B[1]), mul_s(A[1], B[0]));
    normalize(C, len(C));
    B[0] = sub_s(mul_s(C[1], A[2]), mul_s(C[2], A[1]));
    B[1] = sub_s(mul_s(C[2], A[0]), mul_s(C[0], A[2]));
    B[2] = sub_s(mul_s(C[0], A[1]), mul_s(C[1], A[0]));
    normalize(B, len(B));
    for (uint32_t i = 0; i < 4; ++i)
    {
        uint64_t xy;
        std::memcpy(&xy, r[i], 8);
        uint32_t z;
        std::memcpy(&z, &r[i][2], 4);
        g.stu64(out + i * 0x10, xy);
        g.st32(out + i * 0x10 + 8, z);
    }
    g.st32(out + 0xC, (g.ld32(out + 0xC) | 3u) & 0xFFFDFFFFu);
    ctx->f[0] = B[0];
    ret(ctx, out);
}
} // namespace fn_0024a850

// ===== 0x24AD80 InvertRigidMatrix (was 0024ad80_InvertRigidMatrix.cpp) =====
// 0x24AD80 InvertRigidMatrix(out, m): out = the inverse of a rotation + translation 4x4 matrix (rows 16 bytes):
// the 3x3 part transposed, translation = -(t . each column). Sets out+0xC to 3 (the flags word). Returns out; f0 =
// m[0x38] * m[0x28].
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0024ad80 {
PS2X_DECOMP(0x24AD80, InvertRigidMatrix, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    for (uint32_t r = 0; r < 3; ++r)
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(out + r * 0x10 + c * 4, g.ldf(m + c * 0x10 + r * 4));
    float last = 0.0f;
    for (uint32_t c = 0; c < 3; ++c)
    {
        const float a = g.ldf(m + c * 0x10), b = g.ldf(m + c * 0x10 + 4), cc = g.ldf(m + c * 0x10 + 8);
        last = mul_s(g.ldf(m + 0x38), cc);
        g.stf(out + 0x30 + c * 4, neg_s(add_s(add_s(mul_s(g.ldf(m + 0x30), a), mul_s(g.ldf(m + 0x34), b)), last)));
    }
    g.st32(out + 0xC, 3);
    ctx->f[0] = last;
    ret(ctx, out);
}
} // namespace fn_0024ad80

// ===== 0x24AE78 MatrixInvertAffine24AE78 (was 0024ae78_MatrixInvertAffine24AE78.cpp) =====
// 0x24AE78 MatrixInvertAffine24AE78(out, m): inverts the 3x4 matrix m (rows at +0, +0x10, +0x20, position +0x30)
// into out: the 3x3 part by cofactors over the determinant (1 / det, or 1 when det's bits are 0, so -0 divides),
// the position as -(pos * inverse); out's flags (+0xC) become 0. Returns out. The reads and writes keep the game's
// order, so out == m works as it does there.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <bit>
namespace fn_0024ae78 {
PS2X_DECOMP(0x24AE78, MatrixInvertAffine24AE78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), m = arg(ctx, 1);
    auto M = [&](uint32_t o) { return g.ldf(m + o); };
    // a*b - c*d, loaded in the game's order (b, d, a, c or as listed)
    auto cross = [&](uint32_t a, uint32_t b, uint32_t c, uint32_t d) { return sub_s(mul_s(M(a), M(b)), mul_s(M(c), M(d))); };

    const float c00 = cross(0x14u, 0x28u, 0x18u, 0x24u);
    g.stf(out, c00);
    const float c01 = neg_s(cross(0x04u, 0x28u, 0x08u, 0x24u));
    g.stf(out + 4u, c01);
    const float c02 = cross(0x04u, 0x18u, 0x08u, 0x14u);
    g.stf(out + 8u, c02);
    const float det = add_s(add_s(mul_s(c00, M(0x00u)), mul_s(c01, M(0x10u))), mul_s(c02, M(0x20u)));
    const float inv = std::bit_cast<uint32_t>(det) != 0 ? div_s(1.0f, det) : 1.0f;
    const float i00 = mul_s(g.ldf(out), inv), i01 = mul_s(g.ldf(out + 4u), inv), i02 = mul_s(g.ldf(out + 8u), inv);
    g.stf(out, i00);
    g.stf(out + 4u, i01);
    g.stf(out + 8u, i02);
    const float i10 = mul_s(neg_s(cross(0x10u, 0x28u, 0x18u, 0x20u)), inv);
    g.stf(out + 0x10u, i10);
    const float i11 = mul_s(cross(0x00u, 0x28u, 0x08u, 0x20u), inv);
    g.stf(out + 0x14u, i11);
    const float i12 = mul_s(neg_s(cross(0x00u, 0x18u, 0x08u, 0x10u)), inv);
    g.stf(out + 0x18u, i12);
    const float i20 = mul_s(cross(0x10u, 0x24u, 0x14u, 0x20u), inv);
    g.stf(out + 0x20u, i20);
    const float i21 = mul_s(neg_s(cross(0x00u, 0x24u, 0x04u, 0x20u)), inv);
    g.stf(out + 0x24u, i21);
    const float i22 = mul_s(cross(0x00u, 0x14u, 0x04u, 0x10u), inv);
    g.stf(out + 0x28u, i22);

    g.stf(out + 0x30u, neg_s(add_s(add_s(mul_s(M(0x30u), i00), mul_s(M(0x34u), i10)), mul_s(M(0x38u), i20))));
    g.stf(out + 0x34u, neg_s(add_s(add_s(mul_s(M(0x30u), i01), mul_s(M(0x34u), i11)), mul_s(M(0x38u), i21))));
    const float x = mul_s(M(0x30u), i02), y = mul_s(M(0x34u), i12);
    const float zIn = M(0x38u);
    g.st32(out + 0xCu, 0);
    const float z = mul_s(zIn, i22);
    const float last = neg_s(add_s(add_s(x, y), z));
    g.stf(out + 0x38u, last);
    ctx->f[0] = z;
    ctx->f[1] = last;
    return ret(ctx, out);
}
} // namespace fn_0024ae78

// ===== 0x24B0B8 SetSlotHandler8 (was 0024b0b8_SetSlotHandler8.cpp) =====
// 0x24B0B8 SetSlotHandler8(fn): +8 of the slot (block 0x730FC8) at the offset held at gp-0x7110 = fn, or the default
// 0x24A5F0 when fn is 0; returns 1.
#include "ps2x_decomp.h"
namespace fn_0024b0b8 {
PS2X_DECOMP(0x24B0B8, SetSlotHandler8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t off = g.ld32(gp - 0x7110);
    g.st32(off + 0x730FC8u + 8, reg64(ctx, 4) != 0 ? arg(ctx, 0) : 0x24A5F0u);
    ret(ctx, 1);
}
} // namespace fn_0024b0b8

// ===== 0x24B0E8 SetSlotField4At6B3F60 (was 0024b0e8_SetSlotField4At6B3F60.cpp) =====
// 0x24B0E8 SetSlotField4At6B3F60(value): the word +4 of the slot (block 0x730FC8) at the offset held at 0x6B3F60 =
// value; returns 1.
#include "ps2x_decomp.h"
namespace fn_0024b0e8 {
PS2X_DECOMP(0x24B0E8, SetSlotField4At6B3F60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = 0x730FC8u + g.ld32(0x6B3F60u);
    g.st32(t1 + 4, value);
    ret(ctx, 1);
}
} // namespace fn_0024b0e8

// ===== 0x24B108 TripleProduct (was 0024b108_TripleProduct.cpp) =====
// 0x24B108 TripleProduct(m): m = three vectors a (+0), b (+0x10), c (+0x20): returns a . (b x c) in f0 (the cross
// product's local copy on the stack isn't kept; v0 = m + 0x10, as the code leaves it).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0024b108 {
PS2X_DECOMP(0x24B108, TripleProduct, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const float by = g.ldf(m + 0x14), bz = g.ldf(m + 0x18), cy = g.ldf(m + 0x24), cz = g.ldf(m + 0x28);
    const float bx = g.ldf(m + 0x10), cx = g.ldf(m + 0x20);
    const float x = sub_s(mul_s(by, cz), mul_s(bz, cy));
    const float z = sub_s(mul_s(bx, cy), mul_s(by, cx));
    const float y = sub_s(mul_s(bz, cx), mul_s(bx, cz));
    const float ax = g.ldf(m), ay = g.ldf(m + 4), az = g.ldf(m + 8);
    ctx->f[0] = add_s(add_s(mul_s(x, ax), mul_s(y, ay)), mul_s(z, az));
    ret(ctx, m + 0x10);
}
} // namespace fn_0024b108

// ===== 0x24B188 SumSquaredDots (was 0024b188_SumSquaredDots.cpp) =====
// 0x24B188 SumSquaredDots(m): m = three vectors a (+0), b (+0x10), c (+0x20): (b.c)^2 + (c.a)^2 + (a.b)^2 in f0 (how
// far from orthogonal the three are; the dots' local copy on the stack isn't kept; v0 = m + 0x10).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0024b188 {
PS2X_DECOMP(0x24B188, SumSquaredDots, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const float ax = g.ldf(m), ay = g.ldf(m + 4), az = g.ldf(m + 8);
    const float bx = g.ldf(m + 0x10), by = g.ldf(m + 0x14), bz = g.ldf(m + 0x18);
    const float cx = g.ldf(m + 0x20), cy = g.ldf(m + 0x24), cz = g.ldf(m + 0x28);
    const float bc = add_s(add_s(mul_s(bx, cx), mul_s(by, cy)), mul_s(bz, cz));
    const float ca = add_s(add_s(mul_s(cx, ax), mul_s(cy, ay)), mul_s(cz, az));
    const float ab = add_s(add_s(mul_s(ax, bx), mul_s(ay, by)), mul_s(az, bz));
    ctx->f[0] = add_s(add_s(mul_s(bc, bc), mul_s(ca, ca)), mul_s(ab, ab));
    ret(ctx, m + 0x10);
}
} // namespace fn_0024b188

// ===== 0x24B220 SumSquaredUnitErrors (was 0024b220_SumSquaredUnitErrors.cpp) =====
// 0x24B220 SumSquaredUnitErrors(m): m = three vectors a (+0), b (+0x10), c (+0x20): (|a|^2 - 1)^2 + (|b|^2 - 1)^2 +
// (|c|^2 - 1)^2 in f0 (how far from unit length they are; the local copy on the stack isn't kept; v0 = m + 0x10).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_0024b220 {
PS2X_DECOMP(0x24B220, SumSquaredUnitErrors, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const float ax = g.ldf(m), ay = g.ldf(m + 4), az = g.ldf(m + 8);
    const float bx = g.ldf(m + 0x10), by = g.ldf(m + 0x14), bz = g.ldf(m + 0x18);
    const float cx = g.ldf(m + 0x20), cy = g.ldf(m + 0x24), cz = g.ldf(m + 0x28);
    const float b = sub_s(add_s(add_s(mul_s(bx, bx), mul_s(by, by)), mul_s(bz, bz)), 1.0f);
    const float a = sub_s(add_s(add_s(mul_s(ax, ax), mul_s(ay, ay)), mul_s(az, az)), 1.0f);
    const float c = sub_s(add_s(add_s(mul_s(cx, cx), mul_s(cy, cy)), mul_s(cz, cz)), 1.0f);
    ctx->f[0] = add_s(add_s(mul_s(a, a), mul_s(b, b)), mul_s(c, c));
    ret(ctx, m + 0x10);
}
} // namespace fn_0024b220

// ===== 0x24B2C8 MatrixIdentityError (was 0024b2c8_MatrixIdentityError.cpp) =====
// 0x24B2C8 MatrixIdentityError(m): how far a matrix is from identity: the sum of the squared differences of its
// right / up / at rows from the unit axes plus the squared position (f0), in the game's exact order of operations.
// v0 is left as m + 0x30.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024b2c8 {
PS2X_DECOMP(0x24B2C8, MatrixIdentityError, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const float one = 1.0f;
    auto sq = [](float v) { return mul_s(v, v); };
    float f9 = sq(sub_s(g.ldf(m + 0x00), one));
    const float f4 = sq(sub_s(g.ldf(m + 0x14), one));
    const float f0a = sq(g.ldf(m + 0x04));
    const float f6a = sq(g.ldf(m + 0x10));
    const float f10a = sub_s(g.ldf(m + 0x28), one);
    f9 = add_s(f9, f0a);
    const float f5a = sq(g.ldf(m + 0x08));
    const float f2a = sq(g.ldf(m + 0x20));
    const float f7 = sq(g.ldf(m + 0x24));
    const float f6 = add_s(f6a, f4);
    const float f8 = sq(g.ldf(m + 0x18));
    f9 = add_s(f9, f5a);
    const float f0b = sq(f10a);
    const float f2 = add_s(f2a, f7);
    const float f5 = add_s(f6, f8);
    const float f1a = sq(g.ldf(m + 0x30));
    const float f3 = sq(g.ldf(m + 0x34));
    const float f10 = add_s(f2, f0b);
    float f0 = add_s(f9, f5);
    float f1 = add_s(f1a, f3);
    const float f4b = sq(g.ldf(m + 0x38));
    f0 = add_s(f0, f10);
    f1 = add_s(f1, f4b);
    f0 = add_s(f0, f1);
    ctx->f[0] = f0;
    ctx->f[1] = f1;
    ctx->f[2] = f2;
    ctx->f[3] = f3;
    ctx->f[4] = f4b;
    ctx->f[5] = f5;
    ctx->f[6] = f6;
    ctx->f[7] = f7;
    ctx->f[8] = f8;
    ctx->f[9] = f9;
    ctx->f[10] = f10;
    setReg(ctx, 3, m + 0x20);
    ret(ctx, m + 0x30);
}
} // namespace fn_0024b2c8

// ===== 0x24B378 ReleaseCurrentSlot6B3F60 (was 0024b378_ReleaseCurrentSlot6B3F60.cpp) =====
// 0x24B378 ReleaseCurrentSlot6B3F60(x): if the engine-globals word at the offset in 0x6B3F60 is set, frees it
// (0x24C418) and clears it; then decrements the counter at 0x6B3F64. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024b378 {
PS2X_DECOMP(0x24B378, ReleaseCurrentSlot6B3F60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    const uint32_t slot = g.ld32(0x6B3F60u) + rw_engine::kGlobals;
    const uint32_t obj = g.ld32(slot);
    if (obj != 0)
    {
        call(rdram, ctx, runtime, 0x24C418u, {obj});
        g.st32(g.ld32(0x6B3F60u) + rw_engine::kGlobals, 0);
    }
    g.st32(0x6B3F64u, g.ld32(0x6B3F64u) - 1);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024b378

// ===== 0x24B3F8 OpenMatrixPlugin24B3F8 (was 0024b3f8_OpenMatrixPlugin24B3F8.cpp) =====
// 0x24B3F8 OpenMatrixPlugin24B3F8(instance, offset): an engine plugin's open callback. Keeps its offset at
// 0x6B3F60 and creates its free list (0x24C338 RwFreeListCreateAndPreallocateSpace: 0x40-byte entries, the count
// per block at gp - 0x7AD0, alignment 0x10, gp - 0x7ACC blocks preallocated in the space at 0x7041A8, flags
// 0x4000D) at the engine instance (0x730FC8) + offset. Without a list it returns 0. Else it sets up the slot:
// 0x24B0E8(0x20000), 0x24B0B8(0) and 0x24B4F0 with the 12-byte vector copied from 0x6AB790; counts the open
// (0x6B3F64) and returns instance.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024b3f8 {
PS2X_DECOMP(0x24B3F8, OpenMatrixPlugin24B3F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    uint64_t instance = reg64(ctx, 4);
    g.st32(0x6B3F60u, reg(ctx, 5));
    setReg64(ctx, 16, instance); // s0 (callees save it)
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x40u, g.ld32(gp - 0x7AD0u), 0x10u, g.ld32(gp - 0x7ACCu), 0x7041A8u, 0x4000Du});
    g.st32(0x730FC8u + g.ld32(0x6B3F60u), list);
    if (list == 0)
        instance = 0;
    else
    {
        const uint32_t from = 0x6AB790u, vec = frame.at(0);
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8u);
        g.stu64(vec, xy);
        g.st32(vec + 8u, z);
        setReg64(ctx, 5, sext(z));
        setReg64(ctx, 7, from);
        call(rdram, ctx, runtime, 0x24B0E8u, {0x20000u});
        call(rdram, ctx, runtime, 0x24B0B8u, {0u});
        call(rdram, ctx, runtime, 0x24B4F0u, {vec});
        g.st32(0x6B3F64u, g.ld32(0x6B3F64u) + 1u);
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 2, instance);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024b3f8

// ===== 0x24B4B8 GetSlotVector (was 0024b4b8_GetSlotVector.cpp) =====
// 0x24B4B8 GetSlotVector(obj): copies 12 bytes from the slot (block 0x730FC8, offset at 0x6B3F60) +0xC to out;
// returns 1.
#include "ps2x_decomp.h"
namespace fn_0024b4b8 {
PS2X_DECOMP(0x24B4B8, GetSlotVector, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = 0x730FD4u + g.ld32(0x6B3F60u);
    const uint64_t t2 = g.ldu64(t1);
    const uint32_t t3 = g.ld32(t1 + 8);
    g.stu64(obj, t2);
    g.st32(obj + 8, t3);
    ret(ctx, 1);
}
} // namespace fn_0024b4b8

// ===== 0x24B4F0 SetSlotVector (was 0024b4f0_SetSlotVector.cpp) =====
// 0x24B4F0 SetSlotVector(obj): copies 12 bytes from p to the slot (block 0x730FC8, offset at 0x6B3F60) +0xC; returns
// 1.
#include "ps2x_decomp.h"
namespace fn_0024b4f0 {
PS2X_DECOMP(0x24B4F0, SetSlotVector, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = 0x730FD4u + g.ld32(0x6B3F60u);
    const uint64_t t2 = g.ldu64(obj);
    const uint32_t t3 = g.ld32(obj + 8);
    g.stu64(t1, t2);
    g.st32(t1 + 8, t3);
    ret(ctx, 1);
}
} // namespace fn_0024b4f0

// ===== 0x24B528 MatrixOptimize24B528 (was 0024b528_MatrixOptimize24B528.cpp) =====
// 0x24B528 MatrixOptimize24B528(matrix, tolerance) (RenderWare RwMatrixOptimize): tolerance NULL = the default at
// engine globals + 0xC + *0x6B3F60. Normal = 0x24B220(matrix) <= tolerance[0], orthogonal = 0x24B188(matrix) <=
// tolerance[1], and, when both, identity = 0x24B2C8(matrix) <= tolerance[2]. Sets or clears flag bits 1 / 2 /
// 0x20000 of matrix->flags (+0xC) by those. Returns matrix.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024b528 {
PS2X_DECOMP(0x24B528, MatrixOptimize24B528, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame
    const uint64_t matrix64 = reg64(ctx, 4);
    const uint32_t matrix = static_cast<uint32_t>(matrix64);
    uint32_t tolerance = arg(ctx, 1);
    if (tolerance == 0)
    {
        setReg(ctx, 3, g.ld32(0x6B3F60u));
        setReg(ctx, 2, 0x730FD4u);
        tolerance = g.ld32(0x6B3F60u) + 0x730FD4u;
    }
    call(rdram, ctx, runtime, 0x24B220u, {matrix});
    ctx->f[1] = g.ldf(tolerance);
    const bool normal = le_s(ctx->f[0], ctx->f[1]);
    call(rdram, ctx, runtime, 0x24B188u, {matrix});
    ctx->f[1] = g.ldf(tolerance + 4u);
    const bool orthogonal = le_s(ctx->f[0], ctx->f[1]);
    bool identity = false;
    if (normal && orthogonal)
    {
        call(rdram, ctx, runtime, 0x24B2C8u, {matrix});
        ctx->f[1] = g.ldf(tolerance + 8u);
        identity = le_s(ctx->f[0], ctx->f[1]);
    }
    uint32_t flags = g.ld32(matrix + 0xCu);
    flags = normal ? flags | 1u : flags & 0xFFFFFFFEu;
    flags = orthogonal ? flags | 2u : flags & 0xFFFFFFFDu;
    flags = identity ? flags | 0x20000u : flags & 0xFFFDFFFFu;
    g.st32(matrix + 0xCu, flags);
    setReg(ctx, 3, flags);
    setReg64(ctx, 2, matrix64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024b528

// ===== 0x24B650 ClearFlags20003 (was 0024b650_ClearFlags20003.cpp) =====
// 0x24B650 ClearFlags20003(obj): clears bits 0x20003 of the flags word at +0xC; returns obj. (Name from what it does.)
#include "ps2x_decomp.h"
namespace fn_0024b650 {
PS2X_DECOMP(0x24B650, ClearFlags20003, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC, g.ld32(obj + 0xC) & ~0x20003u);
    ret(ctx, obj);
}
} // namespace fn_0024b650

// ===== 0x24B670 MatrixMultiply24B670 (was 0024b670_MatrixMultiply24B670.cpp) =====
// 0x24B670 MatrixMultiply24B670(out, a, b) (RenderWare's VU0 matrix product, out = a * b): a's rows in vf1-vf4,
// b's in vf5-vf8 (lqc2, the address's low 4 bits dropped). Each of out's first three rows (vf9-vf11, xyz only) is
// b0 * a.x + b1 * a.y + b2 * a.z, through ACC (vmulax / vmadday / vmaddz); the position row (vf12) adds b3 * vf0.w.
// The w lanes of vf9-vf12 and ACC keep what they held, and go to memory with the rows (sqc2); then out's flags word
// (+0xC) becomes a's flags & b's flags. Returns out.
// PS2RECOMP-QUIRK: the VU0 products go through PS2Recomp's PS2_VMUL / PS2_VADD (host rounding), as the
// recompiled code does; the real VU0 rounds toward zero.
#include "upper_fpu.h"
#include <cstring>
namespace fn_0024b670 {
PS2X_DECOMP(0x24B670, MatrixMultiply24B670, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    __m128 *const vf = ctx->vu0_vf;
    const uint64_t out64 = reg64(ctx, 4);
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), b = reg(ctx, 6);
    auto lq = [&](int r, uint32_t at)
    {
        at &= ~0xFu;
        vf[r] = _mm_castsi128_ps(_mm_set_epi32(static_cast<int>(g.ld32(at + 12u)), static_cast<int>(g.ld32(at + 8u)),
                                               static_cast<int>(g.ld32(at + 4u)), static_cast<int>(g.ld32(at))));
    };
    auto splat = [&](int r, int lane)
    {
        switch (lane)
        {
        case 0: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(0, 0, 0, 0));
        case 1: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(1, 1, 1, 1));
        case 2: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(2, 2, 2, 2));
        default: return _mm_shuffle_ps(vf[r], vf[r], _MM_SHUFFLE(3, 3, 3, 3));
        }
    };
    const __m128 xyz = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, -1));
    auto toAcc = [&](__m128 v) { ctx->vu0_acc = _mm_blendv_ps(ctx->vu0_acc, v, xyz); PS2_VU0_SET_MAC(ctx, ctx->vu0_acc, 0xEu); };
    auto toReg = [&](int r, __m128 v) { vf[r] = _mm_blendv_ps(vf[r], v, xyz); PS2_VU0_SET_MAC(ctx, vf[r], 0xEu); };

    for (int i = 0; i < 4; ++i)
        lq(1 + i, a + 0x10u * i);
    const uint32_t flagsA = g.ld32(a + 0xCu);
    for (int i = 0; i < 4; ++i)
        lq(5 + i, b + 0x10u * i);
    const uint32_t flagsB = g.ld32(b + 0xCu);

    for (int i = 0; i < 4; ++i)
    {
        toAcc(PS2_VMUL(vf[5], splat(1 + i, 0)));
        toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[6], splat(1 + i, 1))));
        if (i < 3)
            toReg(9 + i, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[7], splat(1 + i, 2))));
        else
        {
            toAcc(PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[7], splat(4, 2))));
            toReg(12, PS2_VADD(ctx->vu0_acc, PS2_VMUL(vf[8], splat(0, 3))));
        }
    }
    for (int i = 0; i < 4; ++i)
    {
        uint32_t w[4];
        std::memcpy(w, &vf[9 + i], 16);
        for (int k = 0; k < 4; ++k)
            g.st32(((out + 0x10u * i) & ~0xFu) + 4u * k, w[k]);
    }
    g.st32(out + 0xCu, flagsA & flagsB);
    setReg64(ctx, 4, flagsA);
    setReg64(ctx, 3, static_cast<uint64_t>(flagsA & flagsB));
    setReg64(ctx, 2, out64);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024b670

// ===== 0x24B6F0 OrthonormalizeMatrixCall (was 0024b6f0_OrthonormalizeMatrixCall.cpp) =====
// 0x24B6F0 OrthonormalizeMatrixCall(out, m): calls 0x24A850 OrthonormalizeMatrix(out, m) and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_0024b6f0 {
PS2X_DECOMP(0x24B6F0, OrthonormalizeMatrixCall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x24A850u, {arg(ctx, 0), arg(ctx, 1)});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_0024b6f0

// ===== 0x24B710 MatrixRotateAxis24B710 (was 0024b710_MatrixRotateAxis24B710.cpp) =====
// 0x24B710 MatrixRotateAxis24B710(matrix, axis, mode, f12 = 1 - cos, f13 = sin): builds the rotation about a unit
// axis (flags word 3, last row 0 0 0) and, by mode, replaces the matrix (0) or combines it with 0x24B670 as
// rotation * matrix (1) or matrix * rotation (2); another mode reports error 0x80000003 (with 0x6AB7A0) and gives
// NULL. The unused words at +0x1C / +0x2C / +0x3C of the local rotation are left as they were on the stack.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0024b710 {
PS2X_DECOMP(0x24B710, MatrixRotateAxis24B710, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t matrix = arg(ctx, 0), axis = arg(ctx, 1), mode = arg(ctx, 2);
    const float c = ctx->f[12], s = ctx->f[13];
    Frame frame(ctx, 0xE0);
    std::memcpy(mem(rdram, frame.at(0xD0)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0xC0), reg64(ctx, 31));
    const float one = 1.0f;
    const float x = g.ldf(axis), y = g.ldf(axis + 4u), z = g.ldf(axis + 8u);
    const float zz = mul_s(sub_s(one, mul_s(z, z)), c), xx = mul_s(sub_s(one, mul_s(x, x)), c),
                yy = mul_s(sub_s(one, mul_s(y, y)), c);
    const uint32_t t = frame.at(0x80); // the game's scratch copies of the terms
    g.stf(t, xx);
    g.stf(t + 4u, yy);
    g.stf(t + 8u, zz);
    const float yz = mul_s(mul_s(y, z), c), zx = mul_s(mul_s(z, x), c), xy = mul_s(mul_s(x, y), c);
    g.stf(t + 0x20u, yz);
    g.stf(t + 0x28u, xy);
    g.stf(t + 0x24u, zx);
    const float xs = mul_s(x, s), zs = mul_s(z, s), ys = mul_s(y, s);
    g.stf(t + 0x10u, xs);
    g.stf(t + 0x18u, zs);
    g.stf(t + 0x14u, ys);
    const uint32_t rot = frame.at(0);
    g.stf(rot, sub_s(one, xx));
    g.stf(rot + 4u, add_s(xy, zs));
    g.stf(rot + 8u, sub_s(zx, ys));
    g.st32(rot + 0xCu, 3);
    g.stf(rot + 0x10u, sub_s(xy, zs));
    g.stf(rot + 0x14u, sub_s(one, yy));
    g.stf(rot + 0x18u, add_s(yz, xs));
    g.stf(rot + 0x20u, add_s(zx, ys));
    g.stf(rot + 0x24u, sub_s(yz, xs));
    g.stf(rot + 0x28u, sub_s(one, zz));
    g.st32(rot + 0x30u, 0);
    g.st32(rot + 0x34u, 0);
    g.st32(rot + 0x38u, 0);
    ctx->f[0] = sub_s(yz, xs);
    const uint32_t out = matrix & ~15u; // sq ignores the low 4 address bits
    if (mode == 0)
    {
        std::memcpy(mem(rdram, out), mem(rdram, rot), 0x40);
        return ret(ctx, matrix);
    }
    if (mode == 1 || mode == 2)
    {
        const uint32_t product = frame.at(0x40);
        if (mode == 1)
            call(rdram, ctx, runtime, 0x24B670u, {product, rot, matrix});
        else
            call(rdram, ctx, runtime, 0x24B670u, {product, matrix, rot});
        std::memcpy(mem(rdram, out), mem(rdram, product), 0x40);
        return ret(ctx, matrix);
    }
    g.st32(frame.at(0xB0), 1);
    const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {0x80000003u, 0x6AB7A0u});
    g.st32(frame.at(0xB4), code);
    call(rdram, ctx, runtime, 0x24A068u, {frame.at(0xB0)});
    return ret(ctx, 0);
}
} // namespace fn_0024b710

// ===== 0x24B8C8 MatrixRotate24B8C8 (was 0024b8c8_MatrixRotate24B8C8.cpp) =====
// 0x24B8C8 MatrixRotate24B8C8(matrix, axis, angle, combine) (RwMatrixRotate): normalizes the axis (1 / length,
// left as it is when its length is 0 or less) into a vector on the stack, takes the angle from degrees to radians
// and has 0x24B710 (matrix, unit axis, combine, 1 - cos, sin) do the rotation, sin and cos going through the
// soft-double sin / cos (0x26BF28 / 0x26BE20, float to double 0x1F8150, back 0x1F7E60). Gives the matrix.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_0024b8c8 {
PS2X_DECOMP(0x24B8C8, MatrixRotate24B8C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    // the game's own frame holds what its prologue saved (0x24B710 gets a pointer into it)
    g.stf(frame.at(0x48), savedF21);
    g.stf(frame.at(0x40), savedF20);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t matrix = arg(ctx, 0), axis = arg(ctx, 1), combine = arg(ctx, 2);
    const float radians = mul_s(farg(ctx, 0), fbits(0x3C8EFA35u)); // pi / 180
    const float x = g.ldf(axis), y = g.ldf(axis + 4u), z = g.ldf(axis + 8u);
    const float length = sqrt_s(add_s(add_s(mul_s(x, x), mul_s(y, y)), mul_s(z, z)));
    const float scale = lt_s(0.0f, length) ? div_s(1.0f, length) : length;
    const uint32_t unit = frame.at(0);
    ctx->f[0] = mul_s(g.ldf(axis + 8u), scale);
    ctx->f[1] = mul_s(g.ldf(axis), scale);
    ctx->f[2] = mul_s(g.ldf(axis + 4u), scale);
    ctx->f[3] = scale;
    g.stf(unit + 8u, ctx->f[0]);
    g.stf(unit, ctx->f[1]);
    g.stf(unit + 4u, ctx->f[2]);
    ctx->f[21] = radians;
    // one soft-double trig call: float to double, the function, double back to float (in f0)
    auto trig = [&](uint32_t fn)
    {
        ctx->f[12] = radians;
        call(rdram, ctx, runtime, 0x1F8150u, {});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, fn, {});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1F7E60u, {});
        return ctx->f[0];
    };
    const float sine = trig(0x26BF28u);
    ctx->f[20] = sine;
    const float cosine = trig(0x26BE20u);
    ctx->f[12] = sub_s(1.0f, cosine);
    ctx->f[13] = sine;
    call(rdram, ctx, runtime, 0x24B710u, {matrix, unit, combine});
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    return ret(ctx, matrix);
}
} // namespace fn_0024b8c8

// ===== 0x24B9F0 CopyMatrixFast (was 0024b9f0_CopyMatrixFast.cpp) =====
// 0x24B9F0 CopyMatrixFast(dst, src): when src's flags (+0xC) have bit 0x20000 and so does the engine's matrix
// state word (engine globals + the offset at 0x6B3F60, +4), copies the 64-byte matrix with quadword moves.
// Otherwise copies it with 0x24AD80 (flags & 3 == 3) or 0x24AE78. Returns dst.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
#include "rw_engine.h"
namespace fn_0024b9f0 {
PS2X_DECOMP(0x24B9F0, CopyMatrixFast, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t dst = reg64(ctx, 4);
    const uint32_t d = static_cast<uint32_t>(dst), src = arg(ctx, 1);
    const uint32_t flags = g.ld32(src + 0xC);
    setReg(ctx, 6, flags);
    const uint32_t state = g.ld32(g.ld32(0x6B3F60u) + rw_engine::kGlobals + 4);
    if ((flags & 0x20000u & state) != 0)
    {
        for (uint32_t i = 0; i < 0x40; i += 0x10)
            WRITE128((d + i) & ~0xFu, READ128((src + i) & ~0xFu));
        ctx->r[2] = READ128((src + 0x20) & ~0xFu);
        ctx->r[3] = READ128((src + 0x30) & ~0xFu);
        setReg(ctx, 4, g.ld32(0x6B3F60u) + rw_engine::kGlobals);
    }
    else
    {
        setReg(ctx, 3, flags & 3);
        setReg(ctx, 2, 3);
        call(rdram, ctx, runtime, (flags & 3) == 3 ? 0x24AD80u : 0x24AE78u, {d});
    }
    setReg64(ctx, 2, dst);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024b9f0

// ===== 0x24BA90 MatrixScale24BA90 (was 0024ba90_MatrixScale24BA90.cpp) =====
// 0x24BA90 MatrixScale24BA90(matrix, v, mode): mode 0 makes the matrix a pure scale by v (diagonal v, flags +0xC
// |= 3), mode 1 scales its rows (row i *= v[i]), mode 2 its columns (every row, the position too, *= v). Every mode
// then clears flag bits 0, 1 and 17 and returns the matrix. Any other mode reports error 0x80000003 (0x24A120 /
// 0x24A068) and returns 0 after clearing those bits in the word at address 0xC, as the game does.
// v is read again before every product, as the game does (v may lie inside the matrix).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024ba90 {
PS2X_DECOMP(0x24BA90, MatrixScale24BA90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    uint32_t m = arg(ctx, 0);
    const uint32_t v = arg(ctx, 1);
    const uint32_t mode = arg(ctx, 2);

    if (mode == 0)
    {
        g.stf(m + 0x30u, 0.0f);
        g.stf(m, 1.0f);
        g.st32(m + 0xCu, g.ld32(m + 0xCu) | 0x20003u);
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        for (uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(m + o, 0.0f);
        g.stf(m, g.ldf(v));
        ctx->f[0] = g.ldf(v + 4u);
        g.stf(m + 0x14u, ctx->f[0]);
        ctx->f[1] = g.ldf(v + 8u);
        g.stf(m + 0x28u, ctx->f[1]);
    }
    else if (mode == 1 || mode == 2)
    {
        const uint32_t rows = mode == 1 ? 3u : 4u;
        for (uint32_t r = 0; r < rows; ++r)
            for (uint32_t c = 0; c < 3; ++c)
            {
                const uint32_t at = m + 0x10u * r + 4u * c;
                const float x = g.ldf(at);
                ctx->f[0] = g.ldf(v + 4u * (mode == 1 ? r : c));
                g.stf(at, mul_s(x, ctx->f[0]));
            }
    }
    else
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000003u, 0x6AB7A0u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        m = 0;
    }
    const uint32_t flags = g.ld32(m + 0xCu) & 0xFFFDFFFCu;
    g.st32(m + 0xCu, flags);
    setReg(ctx, 3, 0xFFFDFFFCu);
    setReg(ctx, 4, flags);
    setReg(ctx, 7, m);
    return ret(ctx, m);
}
} // namespace fn_0024ba90

// ===== 0x24BCD0 MatrixTranslate24BCD0 (was 0024bcd0_MatrixTranslate24BCD0.cpp) =====
// 0x24BCD0 MatrixTranslate24BCD0(matrix, v, mode): mode 0 makes the matrix a pure translation by v (identity
// rotation, flags +0xC |= 3), mode 1 moves it by v in its own axes (pos += v.x * right + v.y * up + v.z * at),
// mode 2 adds v to the position. Every mode then clears flag bit 17 and returns the matrix. Any other mode reports
// error 0x80000003 (0x24A120 / 0x24A068) and returns 0 after clearing bit 17 of the word at address 0xC, as the
// game does (its "matrix" is NULL by then).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0024bcd0 {
PS2X_DECOMP(0x24BCD0, MatrixTranslate24BCD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    uint32_t m = arg(ctx, 0);
    const uint32_t v = arg(ctx, 1);
    const uint32_t mode = arg(ctx, 2);

    if (mode == 0)
    {
        g.stf(m + 0x30u, 0.0f);
        g.stf(m, 1.0f);
        g.st32(m + 0xCu, g.ld32(m + 0xCu) | 0x20003u);
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        for (uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.stf(m + o, 0.0f);
        g.stf(m + 0x30u, g.ldf(v));
        ctx->f[0] = g.ldf(v + 4u);
        g.stf(m + 0x34u, ctx->f[0]);
        ctx->f[1] = g.ldf(v + 8u);
        g.stf(m + 0x38u, ctx->f[1]);
    }
    else if (mode == 1)
    {
        float row[3][4];
        for (int c = 0; c < 3; ++c)
            for (int r = 0; r < 4; ++r)
                row[c][r] = g.ldf(m + 0x10u * r + 4u * c);
        for (int c = 0; c < 3; ++c)
        {
            const float sum = add_s(add_s(mul_s(g.ldf(v), row[c][0]), mul_s(g.ldf(v + 4u), row[c][1])),
                                    mul_s(g.ldf(v + 8u), row[c][2]));
            g.stf(m + 0x30u + 4u * c, add_s(row[c][3], sum));
            ctx->f[0] = sum;
        }
    }
    else if (mode == 2)
    {
        const float x = g.ldf(m + 0x30u), y = g.ldf(m + 0x34u), z = g.ldf(m + 0x38u);
        g.stf(m + 0x30u, add_s(x, g.ldf(v)));
        g.stf(m + 0x34u, add_s(y, g.ldf(v + 4u)));
        ctx->f[0] = g.ldf(v + 8u);
        g.stf(m + 0x38u, add_s(z, ctx->f[0]));
    }
    else
    {
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000003u, 0x6AB7A0u}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        m = 0;
    }
    const uint32_t flags = g.ld32(m + 0xCu) & 0xFFFDFFFFu;
    g.st32(m + 0xCu, flags);
    setReg(ctx, 3, 0xFFFDFFFFu);
    setReg(ctx, 4, flags);
    setReg(ctx, 7, m);
    return ret(ctx, m);
}
} // namespace fn_0024bcd0

// ===== 0x24BE90 MatrixTransform24BE90 (was 0024be90_MatrixTransform24BE90.cpp) =====
// 0x24BE90 MatrixTransform(matrix, other, combine) (RenderWare RwMatrixTransform): combine 0 = replace (copies
// other), 1 = precombine (matrix = other * matrix via 0x24B670), 2 = postcombine (matrix = matrix * other).
// Any other combine reports error {1, 0x24A120(0x80000003, 0x6AB7A0)} and returns NULL. Returns matrix.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0024be90 {
PS2X_DECOMP(0x24BE90, MatrixTransform24BE90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: callees see the same stack addresses
    const uint32_t matrix = arg(ctx, 0), other = arg(ctx, 1);
    const uint64_t combine = reg64(ctx, 6);
    const auto copy64 = [&](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 0x40u; i += 0x10u)
            WRITE128((to + i) & ~0xFu, READ128((from + i) & ~0xFu));
    };
    if (combine == 1) {
        const uint32_t temp = stackFrame.at(0);
        call(rdram, ctx, runtime, 0x24B670u, {temp, other, matrix});
        copy64(matrix, temp);
        return ret(ctx, matrix);
    }
    if (combine == 0) {
        copy64(matrix, other);
        return ret(ctx, matrix);
    }
    if (combine == 2) {
        const uint32_t temp = stackFrame.at(0x40);
        call(rdram, ctx, runtime, 0x24B670u, {temp, matrix, other});
        copy64(matrix, temp);
        return ret(ctx, matrix);
    }
    const uint32_t error = stackFrame.at(0x80);
    g.st32(error, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x24A120u, {0x80000003u, 0x6AB7A0u});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
} // namespace fn_0024be90

// ===== 0x24BF90 ModuleFreeListFree (was 0024bf90_ModuleFreeListFree.cpp) =====
// 0x24BF90 ModuleFreeListFree(obj): gives obj back to the free list kept in a module's globals (the module's offset
// into RwEngineInstance is at 0x6B3F60; the free list is the first word there) with RwFreeListFree (memoryFuncs).
// Always returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024bf90 {
PS2X_DECOMP(0x24BF90, ModuleFreeListFree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t moduleGlobals = g.ld32(0x6B3F60u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 6, moduleGlobals);
    setReg64(ctx, 5, obj);
    setReg(ctx, 4, g.ld32(moduleGlobals));
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree);
    ret(ctx, 1);
}
} // namespace fn_0024bf90

// ===== 0x24BFD0 NewIdentityMatrix (was 0024bfd0_NewIdentityMatrix.cpp) =====
// 0x24BFD0 NewIdentityMatrix(): allocates a matrix from the free list in the engine-globals word at the offset in
// 0x6B3F60 (the RwFreeList alloc hook, hint 0x3000D) and sets it to identity with flags (+0xC) 0x20003. Returns it,
// or NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024bfd0 {
PS2X_DECOMP(0x24BFD0, NewIdentityMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t list = g.ld32(g.ld32(0x6B3F60u) + rw_engine::kGlobals);
    setReg(ctx, 3, g.ld32(0x6B3F60u) + rw_engine::kGlobals);
    const uint32_t m = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {list, 0x3000D});
    const uint64_t mv = reg64(ctx, 2);
    if (mv == 0)
        return ret(ctx, 0);
    const uint32_t zero = 0, one = 0x3F800000u;
    g.st32(m + 0x30, zero);
    g.st32(m + 0x00, one);
    g.st32(m + 0x0C, 0x20003);
    g.st32(m + 0x28, one);
    g.st32(m + 0x14, one);
    g.st32(m + 0x10, zero);
    g.st32(m + 0x08, zero);
    g.st32(m + 0x04, zero);
    g.st32(m + 0x24, zero);
    g.st32(m + 0x20, zero);
    g.st32(m + 0x18, zero);
    g.st32(m + 0x38, zero);
    g.st32(m + 0x34, zero);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    setReg64(ctx, 3, mv);
    setReg64(ctx, 2, mv);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024bfd0

// ===== 0x24C060 SetGpWord7AC8_24C060 (was 0024c060_SetGpWord7AC8_24C060.cpp) =====
// 0x24C060 SetGpWord7AC8_24C060(value): the word at gp - 0x7AC8 = value.
#include "ps2x_decomp.h"
namespace fn_0024c060 {
PS2X_DECOMP(0x24C060, SetGpWord7AC8_24C060, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t value = arg(ctx, 0);
    g.st32(gp - 0x7AC8, value);
    retVoid(ctx);
}
} // namespace fn_0024c060

// ===== 0x24C068 FreeListModuleOpen (was 0024c068_FreeListModuleOpen.cpp) =====
// 0x24C068 FreeListModuleOpen() (RenderWare, free list module start-up): marks the module open (gp-0x7AC4 = 1),
// empties the global list of free lists (head 0x6B3F68 pointing at itself both ways), then creates the module's
// own free list (0x24C150: entries of 0x24 bytes, 0x10 per block, alignment 0x10, no existing memory, 0x7041D0,
// flags 0x40000) and keeps it at gp-0x7AC0, taken back off the global list (its link: next +0x1C, prev +0x20).
// Returns 1; if the free list cannot be made, marks the module closed again and returns 0.
#include "ps2x_decomp.h"
namespace fn_0024c068 {
PS2X_DECOMP(0x24C068, FreeListModuleOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kAllFreeLists = 0x6B3F68u;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t moduleOpen = gp - 0x7AC4u, moduleFreeList = gp - 0x7AC0u;
    g.st32(moduleOpen, 1);
    g.st32(kAllFreeLists + 4u, kAllFreeLists);
    g.st32(kAllFreeLists, kAllFreeLists);
    setReg(ctx, 1, 0x6B0000u);
    call(rdram, ctx, runtime, 0x24C150u, {0x24u, 0x10u, 0x10u, 0u, 0x7041D0u, 0x40000u});
    const uint32_t freeList = reg(ctx, 2);
    g.st32(moduleFreeList, freeList);
    if (freeList == 0)
    {
        g.st32(moduleOpen, 0);
        return ret(ctx, 0);
    }
    g.st32(g.ld32(freeList + 0x20u), g.ld32(freeList + 0x1Cu));
    const uint32_t own = g.ld32(moduleFreeList);
    const uint32_t prev = g.ld32(own + 0x20u), next = g.ld32(own + 0x1Cu);
    setReg(ctx, 4, own);
    setReg(ctx, 5, prev);
    setReg(ctx, 3, next);
    g.st32(next + 4u, prev);
    return ret(ctx, 1);
}
} // namespace fn_0024c068

// ===== 0x24C0F8 FreeListDestroyAll (was 0024c0f8_FreeListDestroyAll.cpp) =====
// 0x24C0F8 FreeListDestroyAll() (RenderWare memory module close): destroys (0x24C418 RwFreeListDestroy) every free
// list still on the global list (head at 0x6B3F68; each free list's link is at +0x1C), then the module's own free list
// at gp-0x7AC0, and clears gp-0x7AC0 and gp-0x7AC4. Returns what the last destroy returns.
#include "ps2x_decomp.h"
namespace fn_0024c0f8 {
PS2X_DECOMP(0x24C0F8, FreeListDestroyAll, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = 0x6B3F68u;
    for (uint32_t link = g.ld32(list); link != list; link = g.ld32(list))
        call(rdram, ctx, runtime, 0x24C418u, {link - 0x1C});
    call(rdram, ctx, runtime, 0x24C418u, {g.ld32(reg(ctx, 28) - 0x7AC0u)});
    g.st32(reg(ctx, 28) - 0x7AC0u, 0);
    g.st32(reg(ctx, 28) - 0x7AC4u, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024c0f8

// ===== 0x24C150 CreateFreeList24C150 (was 0024c150_CreateFreeList24C150.cpp) =====
// 0x24C150 CreateFreeList24C150(count, size, align, blocks, header, hint) (RenderWare's RwFreeListCreate-style pool):
// takes the 0x24 byte header given (it is then marked 3) or allocates one (0x7310D0 with 0x24, or 0x7310E0 with the
// heap at gp - 0x7AC0 when that is set; marked 2; NULL returns 0). The header holds the entry count rounded up to the
// alignment (default 0x10) at +0, the entry size +4, the bitmap size in bytes ((size + 7) / 8) +8, the alignment
// +0xC and a ring of blocks at +0x10 (empty: pointing at itself). When the global at gp - 0x7AC8 is set, `blocks`
// blocks are allocated (0x730FC8 +0x108, size bitmap + count * size + 8 + align - 1, with the hint), linked at
// the ring's tail and their bitmaps cleared; one that fails frees the whole list (0x24C358) and returns 0. The
// header is put at the head of the global list of free lists (0x6B3F68, its link at +0x1C) and returned.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024c150 {
PS2X_DECOMP(0x24C150, CreateFreeList24C150, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const uint32_t kAt[8] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&]()
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t gp = reg(ctx, 28);
    const uint32_t count = reg(ctx, 4), size = reg(ctx, 5), hint = reg(ctx, 9);
    const uint64_t hint64 = reg64(ctx, 9);
    uint32_t blocks = g.ld32(gp - 0x7AC8u) != 0 ? reg(ctx, 7) : 0u;
    const uint32_t align = reg(ctx, 6) != 0 ? reg(ctx, 6) : 0x10u;
    uint64_t header = reg64(ctx, 8);
    uint32_t kind;
    if (header == 0)
    {
        const uint32_t heap = g.ld32(gp - 0x7AC0u);
        if (heap != 0) // the heap's own allocator: a0 stays the heap (the game skips the size)
            call(rdram, ctx, runtime, g.ld32(0x7310E0u), {heap, hint & 0xFF0000u});
        else
            call(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x24u, hint & 0xFF0000u});
        header = reg64(ctx, 2);
        if (static_cast<uint32_t>(header) == 0)
        {
            setReg(ctx, 2, 0);
            return finish();
        }
        kind = 2;
    }
    else
        kind = 3;
    const uint32_t h = static_cast<uint32_t>(header);
    g.st32(h + 0x18u, kind);
    const uint32_t entries = (count - 1u + align) & (0u - align);
    const uint32_t bitmap = (size + 7u) >> 3;
    const uint32_t ring = h + 0x10u;
    g.st32(h + 0u, entries);
    g.st32(h + 4u, size);
    g.st32(h + 0xCu, align);
    g.st32(h + 8u, bitmap);
    g.st32(ring, ring);
    g.st32(h + 0x14u, ring);
    if (blocks != 0)
    {
        const uint32_t blockSize = bitmap + (size * entries + 8u) + align;
        do
        {
            setReg64(ctx, 5, hint64); // the whole register, as the game's daddu copy
            call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x108u), {blockSize - 1u});
            const uint64_t got = reg64(ctx, 2);
            setReg64(ctx, 7, got);
            const uint32_t block = static_cast<uint32_t>(got);
            if (block == 0)
            {
                setReg64(ctx, 4, header);
                call(rdram, ctx, runtime, 0x24C358u);
                setReg(ctx, 2, 0);
                return finish();
            }
            g.st32(block + 4u, 0);
            g.st32(block + 0u, 0);
            --blocks;
            g.st32(block + 4u, ring);
            g.st32(block + 0u, g.ld32(ring));
            g.st32(g.ld32(ring) + 4u, block);
            g.st32(ring, block);
            call(rdram, ctx, runtime, 0x3124F4u, {block + 8u, 0u, bitmap});
        } while (blocks != 0);
    }
    const uint32_t lists = 0x6B3F68u;
    g.st32(h + 0x20u, lists);
    g.st32(h + 0x1Cu, g.ld32(lists));
    g.st32(g.ld32(lists) + 4u, h + 0x1Cu);
    g.st32(lists, h + 0x1Cu);
    setReg64(ctx, 2, header);
    finish();
}
} // namespace fn_0024c150

// ===== 0x24C310 RwFreeListCreate (was 0024c310_RwFreeListCreate.cpp) =====
// 0x24C310 RwFreeListCreate(entrySize, entriesPerBlock, alignment, hint) (RenderWare): a free list with one block
// allocated up front and no in-place space: 0x24C150 _rwFreeListCreateAndPreallocateSpace(entrySize,
// entriesPerBlock, alignment, 1, NULL, hint). Returns the free list.
#include "ps2x_decomp.h"
namespace fn_0024c310 {
PS2X_DECOMP(0x24C310, RwFreeListCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t hint = reg64(ctx, 7);
    setReg64(ctx, 7, 1);    // numBlocksToPreallocate
    setReg64(ctx, 8, 0);    // inPlaceSpace
    setReg64(ctx, 9, hint); // a0-a2 (entrySize, entriesPerBlock, alignment) stay as they are
    call(rdram, ctx, runtime, 0x24C150u);
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
} // namespace fn_0024c310

// ===== 0x24C338 RwFreeListCreateAndPreallocateSpace (was 0024c338_RwFreeListCreateAndPreallocateSpace.cpp) =====
// 0x24C338 RwFreeListCreateAndPreallocateSpace(entrySize, entriesPerBlock, alignment, numBlocks, inPlaceSpace, hint)
// (RenderWare): the public name of 0x24C150 _rwFreeListCreateAndPreallocateSpace; same arguments, same result.
#include "ps2x_decomp.h"
namespace fn_0024c338 {
PS2X_DECOMP(0x24C338, RwFreeListCreateAndPreallocateSpace, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x24C150u); // all six arguments passed through
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024c338

// ===== 0x24C358 DestroyListOwner24C358 (was 0024c358_DestroyListOwner24C358.cpp) =====
// 0x24C358 DestroyListOwner(owner): unlinks and RwFrees every node of owner's list (head at +0x10). Unless flag
// bit 0 of owner+0x18 is set (then it returns 1 and keeps owner), owner itself is freed too: back into the free
// list at gp-0x7AC0 (RwFreeListFree) when there is one and it isn't owner itself, else with RwFree.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024c358 {
PS2X_DECOMP(0x24C358, DestroyListOwner24C358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t owner = arg(ctx, 0);
    const uint32_t head = owner + 0x10u;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head)) {
        g.st32(g.ld32(node + 4u), g.ld32(node));
        const uint32_t next = g.ld32(node);
        g.st32(next + 4u, g.ld32(node + 4u));
        setReg(ctx, 5, next); // the game's a1 / a2 at the free call
        setReg(ctx, 6, node);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {node});
    }
    setReg(ctx, 6, head); // a2 = the head word the loop test read last
    if (g.ld32(owner + 0x18u) & 1u)
        return ret(ctx, 1);
    const uint32_t freeList = g.ld32(reg(ctx, 28) - 0x7AC0u);
    if (freeList != owner && freeList != 0)
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {freeList, owner});
    else
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {owner});
    ctx->pc = reg(ctx, 31); // returns what the free call returned
}
} // namespace fn_0024c358

// ===== 0x24C418 UnlinkAndCall24C358 (was 0024c418_UnlinkAndCall24C358.cpp) =====
// 0x24C418 UnlinkAndCall24C358(node): takes the node out of its list (next at +0x1C, prev at +0x20), then
// 0x24C358(node, next, prev); returns 1.
#include "ps2x_decomp.h"
namespace fn_0024c418 {
PS2X_DECOMP(0x24C418, UnlinkAndCall24C358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t node = arg(ctx, 0);
    const uint32_t prev = g.ld32(node + 0x20u);
    g.st32(prev, g.ld32(node + 0x1Cu));
    const uint32_t next = g.ld32(node + 0x1Cu);
    const uint32_t prev2 = g.ld32(node + 0x20u);
    g.st32(next + 4u, prev2);
    setReg64(ctx, 2, reg64(ctx, 4));
    setReg(ctx, 3, prev2);
    setReg(ctx, 5, next);
    setReg(ctx, 6, prev);
    call(rdram, ctx, runtime, 0x24C358u);
    return ret(ctx, 1);
}
} // namespace fn_0024c418

// ===== 0x24C458 RwFreeListAlloc24C458 (was 0024c458_RwFreeListAlloc24C458.cpp) =====
// 0x24C458 RwFreeListAlloc24C458(list, hint): takes an entry from a free list (layout as for 0x24C638
// RwFreeListFree: +0 entry size, +4 entries per block, +8 bitmap size, +0xC alignment, +0x10 the block ring; each
// block: +0 next, +4 prev, +8 the bitmap, one bit per entry, high bit first, then the aligned entries).
// Walks the blocks and their bitmaps for the first clear bit, skipping full bytes (0xFF) and stopping a block's scan
// once its entry count is used up; sets that bit and returns
//   align_up(block + 8 + bitmap size, alignment) + index * entry size.
// With no clear bit (or an entry that works out to address 0) it allocates a new block (memoryFuncs malloc at
// 0x730FC8 + 0x108 with hint: entries * size + 8 + bitmap size + alignment - 1), clears its bitmap (0x3124F4
// memset), links it at the front of the ring, marks entry 0 used and returns it. 0 when the malloc fails.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024c458 {
PS2X_DECOMP(0x24C458, RwFreeListAlloc24C458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t list = reg64(ctx, 4), hint = reg64(ctx, 5);
    const uint32_t l = reg(ctx, 4);
    const uint32_t ring = l + 0x10u, bitmapSize = g.ld32(l + 0x8u);
    // the registers the game leaves behind (it scans in temporaries): start from what they hold now
    uint64_t v0 = reg64(ctx, 2), v1 = reg64(ctx, 3), a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7);
    uint64_t t[8], s0 = reg64(ctx, 16), t8 = reg64(ctx, 24);
    for (int i = 0; i < 8; ++i)
        t[i] = reg64(ctx, 8 + i);
    uint32_t entry = 0; // a0
    auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };

    uint32_t block = g.ld32(ring);
    if (block != ring)
    {
        const uint32_t header = bitmapSize + 8u;
        t8 = sext(header);
        v0 = sext(block + 8u);
        while (true)
        {
            int32_t left = static_cast<int32_t>(g.ld32(l + 0x4u)); // entries this block still has to look at
            uint32_t byteIndex = 0;
            bool next = false; // the block pointer already moved on (an entry was found)
            if (bitmapSize != 0)
            {
                uint32_t cursor = static_cast<uint32_t>(v0);
                s0 = 0xFF;
                const uint32_t data = block + header;
                a2 = sext(data);
                do
                {
                    const uint8_t bits = g.ld8(cursor);
                    t[2] = bits;
                    if (bits == 0xFF)
                        left -= 8;
                    else
                    {
                        uint32_t bit = 0;
                        if (left != 0)
                        {
                            t[6] = 0x80;
                            v0 = 0x80u >> bit;
                            while (true)
                            {
                                const uint32_t mask = static_cast<uint32_t>(v0) & 0xFFu;
                                a3 = mask;
                                v1 = bits & mask;
                                if (v1 == 0)
                                {
                                    // a free entry: mark it used
                                    g.st8(cursor, static_cast<uint8_t>(mask | g.ld8(cursor)));
                                    const uint32_t size = g.ld32(l + 0x0u), align = g.ld32(l + 0xCu);
                                    a1 = sext(size);
                                    const uint32_t offset = mult(byteIndex * 8u + bit, size);
                                    const uint32_t first = (data + align - 1u) & (0u - align);
                                    v1 = sext(0u - align);
                                    entry = first + offset;
                                    v0 = sext(first);
                                    break;
                                }
                                ++bit;
                                --left;
                                if (bit >= 8)
                                {
                                    v0 = 0;
                                    break;
                                }
                                v0 = 0x80u >> bit;
                                if (left == 0)
                                    break;
                            }
                        }
                        t[0] = bit;
                    }
                    if (entry != 0)
                    {
                        block = g.ld32(block);
                        next = true;
                        break;
                    }
                    ++byteIndex;
                    ++cursor;
                } while (byteIndex < bitmapSize);
                t[3] = sext(cursor);
            }
            t[1] = sext(static_cast<uint32_t>(left));
            t[4] = byteIndex;
            if (!next)
                block = g.ld32(block);
            if (block == ring)
                break;
            v0 = sext(block + 8u);
            if (entry != 0)
                break;
        }
    }
    t[5] = sext(block);
    t[7] = sext(ring);

    setReg64(ctx, 16, s0);
    setReg64(ctx, 17, list);
    setReg64(ctx, 18, sext(bitmapSize));
    setReg64(ctx, 24, t8);
    setReg64(ctx, 25, hint);
    uint64_t result = entry;
    if (entry == 0)
    {
        // no free entry: a new block
        const uint32_t align = g.ld32(l + 0xCu);
        const uint32_t size = mult(g.ld32(l + 0x4u), g.ld32(l + 0x0u)) + 8u + bitmapSize + align - 1u;
        setReg(ctx, 4, size);
        setReg64(ctx, 5, hint);
        setReg(ctx, 6, align);
        setReg64(ctx, 7, a3);
        for (int i = 0; i < 8; ++i)
            setReg64(ctx, 8 + i, t[i]);
        setReg(ctx, 3, 0x730000u);
        const uint32_t malloc = g.ld32(0x7310D0u);
        setReg(ctx, 2, malloc);
        call(rdram, ctx, runtime, malloc, {});
        const uint64_t newBlock = reg64(ctx, 2);
        setReg64(ctx, 16, newBlock);
        result = 0;
        if (newBlock != 0)
        {
            const uint32_t b = static_cast<uint32_t>(newBlock);
            call(rdram, ctx, runtime, 0x3124F4u, {b + 8u, 0u, bitmapSize}); // clear the bitmap
            const uint32_t oldFirst = g.ld32(ring);
            g.st32(b + 0x4u, ring);
            g.st32(b + 0x0u, oldFirst);
            g.st32(g.ld32(ring) + 0x4u, b);
            g.st32(ring, b);
            g.st8(b + 0x8u, 0x80); // entry 0 used
            const uint32_t newAlign = g.ld32(l + 0xCu);
            const uint32_t end = b + bitmapSize + 8u + newAlign - 1u;
            result = sext(end & (0u - newAlign));
            setReg(ctx, 3, end);
            setReg(ctx, 5, 0x80);
            setReg64(ctx, 4, result);
        }
    }
    else
    {
        setReg64(ctx, 3, v1);
        setReg64(ctx, 4, sext(entry));
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        for (int i = 0; i < 8; ++i)
            setReg64(ctx, 8 + i, t[i]);
        result = sext(entry);
    }
    (void)v0;
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024c458

// ===== 0x24C608 AllBytesZero (was 0024c608_AllBytesZero.cpp) =====
// 0x24C608 AllBytesZero(bytes, count): 1 if the count bytes add up to 0 (all are zero), else 0.
#include "ps2x_decomp.h"
namespace fn_0024c608 {
PS2X_DECOMP(0x24C608, AllBytesZero, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bytes = arg(ctx, 0);
    const uint64_t count = reg64(ctx, 5);
    uint64_t sum = 0, i = 0;
    if (count != 0)
    {
        do
        {
            sum = static_cast<uint32_t>(sum) + g.ld8(bytes + static_cast<uint32_t>(i));
            sum = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(sum)));
            i = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(i) + 1u)));
            setReg(ctx, 3, g.ld8(bytes + static_cast<uint32_t>(i) - 1u));
        } while (i < count);
    }
    setReg64(ctx, 6, i);
    setReg64(ctx, 7, sum);
    return ret(ctx, sum < 1u ? 1u : 0u);
}
} // namespace fn_0024c608

// ===== 0x24C638 RwFreeListFree24C638 (was 0024c638_RwFreeListFree24C638.cpp) =====
// 0x24C638 RwFreeListFree24C638(list, entry): gives an entry back to a free list. The list: +0 entry size, +4
// entries per block, +8 the bitmap size, +0x10 the block ring (head sentinel), +0x18 flags. Each block: +0 next,
// +4 prev, +8 the bitmap (one bit per entry, high bit first), then the entries. The block holding entry gets its
// bit cleared; with flags bit 1 a block left empty (0x24C608 AllBytesZero over its bitmap) is unlinked and freed
// (the memory hook at 0x730FC8 + 0x10C). Returns list, or 0 when no block holds the entry.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024c638 {
PS2X_DECOMP(0x24C638, RwFreeListFree24C638, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    static const uint32_t kSave[3] = {0x30, 0x20, 0x10}; // s0-s2
    for (int i = 0; i < 3; ++i)
        std::memcpy(&rdram[frame.at(kSave[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t list = reg64(ctx, 4);
    const uint32_t l = reg(ctx, 4), entry = reg(ctx, 5);
    const uint32_t ring = l + 0x10u, bitmapSize = g.ld32(l + 8u), header = bitmapSize + 8u;
    setReg64(ctx, 17, list); // s0-s2 as the game keeps them (callees save them)
    setReg64(ctx, 18, sext(0x730FC8u));
    // PS2RECOMP-QUIRK: divu by 0 (an entry size of 0) gives 0xFFFFFFFF here and the game's break 7 goes to
    // handleBreak; the EE traps.
    auto divu = [](uint32_t a, uint32_t b) { return b != 0 ? a / b : 0xFFFFFFFFu; };
    uint64_t result = 0;
    for (uint32_t block = g.ld32(ring); block != ring; block = g.ld32(block))
    {
        setReg64(ctx, 16, sext(block));
        const uint32_t first = block + header;
        if (entry < first)
            continue;
        const uint32_t size = g.ld32(l);
        if (g.ld32(l + 4u) * size + first < entry)
            continue;
        if (size == 0)
            runtime->handleBreak(rdram, ctx); // break 0, 7
        const uint32_t index = divu(entry - first, size);
        const uint32_t bitmap = block + 8u, at = bitmap + (index >> 3);
        const uint32_t bit = static_cast<uint32_t>(static_cast<int32_t>(0x80) >> ((index - ((index >> 3) << 3)) & 31u));
        g.st8(at, static_cast<uint8_t>(g.ld8(at) & ~(bit & 0xFFu)));
        result = list;
        if ((g.ld32(l + 0x18u) & 2u) != 0)
        {
            setReg64(ctx, 6, sext(bitmap));
            setReg64(ctx, 7, sext(header));
            if (call(rdram, ctx, runtime, 0x24C608u, {bitmap, bitmapSize}) != 0) // the block is empty: free it
            {
                g.st32(g.ld32(block + 4u), g.ld32(block));
                const uint32_t next = g.ld32(block);
                g.st32(next + 4u, g.ld32(block + 4u));
                setReg64(ctx, 5, sext(next));
                call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu), {block});
            }
        }
        break;
    }
    for (int i = 0; i < 3; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kSave[i])], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024c638

// ===== 0x24C758 FreeListPurge24C758 (was 0024c758_FreeListPurge24C758.cpp) =====
// 0x24C758 FreeListPurge24C758(freeList) (RenderWare RwFreeListPurge): walks the list of blocks (ring at +0x10;
// next +0, prev +4). Each block is unlinked; when 0x24C608(block + 8, the list's word at +8) says it is unused the
// block is RwFreed and counted, else it goes back at the front of the ring. Returns the count times the word at +0.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024c758 {
PS2X_DECOMP(0x24C758, FreeListPurge24C758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the game's stack frame: callees see the same stack addresses
    const uint32_t list = arg(ctx, 0), head = list + 0x10u;
    const uint32_t entries = g.ld32(list + 8u);
    int32_t freed = 0;
    uint32_t block = g.ld32(head);
    while (block != head)
    {
        const uint32_t prev = g.ld32(block + 4u);
        g.st32(prev, g.ld32(block));
        g.st32(g.ld32(block) + 4u, g.ld32(block + 4u));
        const uint32_t next = g.ld32(block);
        setReg(ctx, 6, prev);
        if (call(rdram, ctx, runtime, 0x24C608u, {block + 8u, entries}) != 0)
        {
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {block});
            ++freed;
        }
        else
        {
            g.st32(block + 4u, head);
            g.st32(block, g.ld32(head));
            g.st32(g.ld32(head) + 4u, block);
            g.st32(head, block);
        }
        block = next;
    }
    const int64_t product = static_cast<int64_t>(freed) * static_cast<int32_t>(g.ld32(list));
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    return ret(ctx, static_cast<uint32_t>(product));
}
} // namespace fn_0024c758

// ===== 0x24C840 ForAllPoolItems24C840 (was 0024c840_ForAllPoolItems24C840.cpp) =====
// 0x24C840 ForAllPoolItems24C840(list, callback, data): runs callback(item, data) for every item in use in a
// pooled free list (+0 item size, +8 bitmap bytes per pool, +0xC alignment, +0x10 the ring of pools, each
// {+0 next, +8 bitmap, then the items from the next aligned address}). Each pool's bitmap is copied first
// (RwMalloc, hint 0x10000, then 0x1D7F70) and walked from that copy, bit 7 of byte 0 first; the copy is freed
// afterwards. Returns the list, or NULL when a copy cannot be allocated.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0024c840 {
PS2X_DECOMP(0x24C840, ForAllPoolItems24C840, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0), callback = arg(ctx, 1), data = arg(ctx, 2);
    // a1-a3 as the game leaves them for each call
    uint64_t a1 = reg64(ctx, 5), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7);
    Frame frame(ctx, 0xD0);
    const int saved[] = {21, 16, 17, 18, 19, 20, 23, 30, 22};
    const uint32_t at[] = {0x70, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x50, 0x40, 0x60};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));
    g.st32(frame.at(0), callback);
    g.st32(frame.at(4), data);
    const uint32_t ring = list + 0x10u;
    g.st32(frame.at(8), ring);
    const uint32_t mapBytes = g.ld32(list + 8u);
    uint32_t pool = g.ld32(list + 0x10u);
    while (pool != ring)
    {
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        const uint32_t copy = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {mapBytes, 0x10000u});
        if (copy == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x1D7F70u, {copy, pool + 8u, mapBytes});
        a1 = reg64(ctx, 5); // as the copy leaves them
        a2 = reg64(ctx, 6);
        a3 = reg64(ctx, 7);
        const uint32_t next = g.ld32(pool);
        g.st32(frame.at(0xC), next);
        if (mapBytes != 0)
            a3 = sext(mapBytes + 8u);
        for (uint32_t i = 0; i < mapBytes; ++i)
        {
            const uint32_t bits = g.ld8(copy + i);
            if (bits == 0)
                continue;
            a2 = 0x80;
            for (uint32_t bit = 0; bit < 8; ++bit)
            {
                if ((bits & ((0x80u >> bit) & 0xFFu)) == 0)
                    continue;
                const uint32_t size = g.ld32(list), align = g.ld32(list + 0xCu);
                const uint32_t first = (pool + mapBytes + 8u + align - 1u) & (0u - align);
                a1 = sext(g.ld32(frame.at(4)));
                setReg64(ctx, 7, a3);
                call(rdram, ctx, runtime, g.ld32(frame.at(0)),
                     {first + (8u * i + bit) * size, static_cast<uint32_t>(a1), 0x80u});
            }
        }
        setReg64(ctx, 5, a1);
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {copy});
        pool = g.ld32(frame.at(0xC));
    }
    return ret(ctx, list);
}
} // namespace fn_0024c840

// ===== 0x24C9C8 SumPositiveResults24C758 (was 0024c9c8_SumPositiveResults24C758.cpp) =====
// 0x24C9C8 SumPositiveResults24C758(): adds up 0x24C758(entry) over the list at 0x6B3F68 (entries 0x1C before their
// links), counting only positive results (each multiplied by result > 0, as the original does).
#include "ps2x_decomp.h"
namespace fn_0024c9c8 {
PS2X_DECOMP(0x24C9C8, SumPositiveResults24C758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kHead = 0x6B3F68u;
    uint32_t total = 0;
    uint32_t link = g.ld32(kHead);
    while (link != kHead)
    {
        call(rdram, ctx, runtime, 0x24C758u, {link - 0x1Cu});
        const int64_t v = static_cast<int64_t>(reg64(ctx, 2));
        const uint32_t positive = v > 0 ? 1u : 0u;
        link = g.ld32(link);
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(positive)) * static_cast<int32_t>(v);
        ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
        ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
        setReg(ctx, 3, positive);
        setReg(ctx, 4, static_cast<uint32_t>(product));
        total += static_cast<uint32_t>(product);
    }
    return ret(ctx, total);
}
} // namespace fn_0024c9c8

// ===== 0x24CA30 MemoryModuleMalloc_24CA30 (was 0024ca30_MemoryModuleMalloc_24CA30.cpp) =====
// 0x24CA30 MemoryModuleMalloc_24CA30(a0, a1, ...): the memory module's wrapper: calls 0x3151C8 with the arguments as they came
// and returns its result.
#include "ps2x_decomp.h"
namespace fn_0024ca30 {
PS2X_DECOMP(0x24CA30, MemoryModuleMalloc_24CA30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x3151C8u, {});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ca30

// ===== 0x24CA50 MemoryModuleLockedCall316060_24CA50 (was 0024ca50_MemoryModuleLockedCall316060_24CA50.cpp) =====
// 0x24CA50 MemoryModuleLockedCall316060_24CA50(a0, a1, ...): the memory module's wrapper: calls 0x316060 with the arguments as they came
// and returns its result.
#include "ps2x_decomp.h"
namespace fn_0024ca50 {
PS2X_DECOMP(0x24CA50, MemoryModuleLockedCall316060_24CA50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x316060u, {});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ca50

// ===== 0x24CA70 MemoryModuleLockedCall314FA0_24CA70 (was 0024ca70_MemoryModuleLockedCall314FA0_24CA70.cpp) =====
// 0x24CA70 MemoryModuleLockedCall314FA0_24CA70(a0, a1, ...): the memory module's wrapper: calls 0x314FA0 with the arguments as they came
// and returns its result.
#include "ps2x_decomp.h"
namespace fn_0024ca70 {
PS2X_DECOMP(0x24CA70, MemoryModuleLockedCall314FA0_24CA70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    call(rdram, ctx, runtime, 0x314FA0u, {});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ca70

// ===== 0x24CA90 MemoryModuleOpen (was 0024ca90_MemoryModuleOpen.cpp) =====
// 0x24CA90 MemoryModuleOpen(memoryFuncs) (RenderWare, memory start-up): opens the free list module (0x24C068;
// failure returns 0), then installs the memory functions (RwEngineInstance +0x108..+0x117: malloc, free, realloc,
// calloc): a copy of the caller's four if given (copied with unaligned 8-byte moves), else the defaults 0x24CA30,
// 0x315218 (free), 0x24CA50, 0x24CA70. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024ca90 {
PS2X_DECOMP(0x24CA90, MemoryModuleOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t userFuncs = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24C068u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t memoryFuncs = rw_engine::kGlobals + 0x108u;
    if (userFuncs != 0)
    {
        const uint32_t from = static_cast<uint32_t>(userFuncs);
        uint8_t bytes[16];
        for (uint32_t i = 0; i < 16; ++i)
            bytes[i] = g.ld8(from + i);
        for (uint32_t i = 0; i < 16; ++i)
            g.st8(memoryFuncs + i, bytes[i]);
        uint64_t low = 0, high = 0;
        for (int i = 7; i >= 0; --i)
        {
            low = (low << 8) | bytes[i];
            high = (high << 8) | bytes[8 + i];
        }
        setReg64(ctx, 3, low);
        setReg64(ctx, 4, high);
        return ret(ctx, 1);
    }
    g.st32(memoryFuncs + 0xCu, 0x24CA70u);
    g.st32(memoryFuncs + 0x0u, 0x24CA30u);
    g.st32(memoryFuncs + 0x4u, 0x315218u);
    g.st32(memoryFuncs + 0x8u, 0x24CA50u);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 4, 0x24CA30u);
    setReg(ctx, 5, 0x315218u);
    setReg(ctx, 6, 0x24CA50u);
    return ret(ctx, 1);
}
} // namespace fn_0024ca90

// ===== 0x24CB30 FreeListModuleClose (was 0024cb30_FreeListModuleClose.cpp) =====
// 0x24CB30 FreeListModuleClose() (RenderWare memory module): 0x24C0F8 destroys every free list still on the global
// list (0x6B3F68) and the module's own one (gp-0x7AC0). Returns what that returns.
#include "ps2x_decomp.h"
namespace fn_0024cb30 {
PS2X_DECOMP(0x24CB30, FreeListModuleClose, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x24C0F8u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024cb30

// ===== 0x24CB50 Global7310D0 (was 0024cb50_Global7310D0.cpp) =====
// 0x24CB50 Global7310D0(): the address 0x7310D0 (a game object kept there; 45 callers ask for it this way).
#include "ps2x_decomp.h"
namespace fn_0024cb50 {
PS2X_DECOMP(0x24CB50, Global7310D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x7310D0u);
}
} // namespace fn_0024cb50

// ===== 0x24CB60 HeapInit24CB60 (was 0024cb60_HeapInit24CB60.cpp) =====
// 0x24CB60 HeapInit(heap, size): heap = {size, 0, 0, memory (+0xC), free list (+0x10), used list (+0x18), and the
// two list ends at +0x20/+0x24}. With a size it gets size bytes (RwMalloc, hint 0x4040B) and formats them
// (0x24EDA8(memory, size)); out of memory reports error {1, 0x24A120(0x80000013, size)}, a failed format RwFrees
// the memory and reports {1, 0x24A120(0xC, 0)}; both return NULL. Size 0 leaves memory NULL. Returns heap.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024cb60 {
PS2X_DECOMP(0x24CB60, HeapInit24CB60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t heap = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t error = stackFrame.at(0);
    const auto fail = [&](uint32_t code, uint32_t detail) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        call(rdram, ctx, runtime, 0x24A120u, {code, detail});
        g.st32(error + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    };
    if (reg64(ctx, 5) == 0) {
        g.st32(heap + 0xCu, 0);
    } else {
        const uint32_t memory = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc),
                                     {size, 0x4040Bu});
        g.st32(heap + 0xCu, memory);
        if (memory == 0)
            return fail(0x80000013u, size);
        if (call(rdram, ctx, runtime, 0x24EDA8u, {memory, size}) == 0) {
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {g.ld32(heap + 0xCu)});
            return fail(0xC, 0);
        }
    }
    const uint32_t freeList = heap + 0x10u, usedList = heap + 0x18u;
    g.st32(heap + 0x24u, freeList);
    g.st32(heap + 0x20u, usedList);
    g.st32(heap, size);
    g.st32(heap + 0x10u, freeList);
    g.st32(heap + 0x14u, freeList);
    g.st32(heap + 0x18u, usedList);
    g.st32(heap + 0x1Cu, usedList);
    g.st32(heap + 4u, 0);
    g.st32(heap + 8u, 0);
    setReg(ctx, 3, freeList);
    return ret(ctx, heap);
}
} // namespace fn_0024cb60

// ===== 0x24CC58 OpenEngineModule (was 0024cc58_OpenEngineModule.cpp) =====
// 0x24CC58 OpenEngineModule(x, offset): remembers offset at gp - 0x6ED8 and runs 0x24CB60(0x730FC8 + offset, the
// engine word at 0x7310F0); on success counts up 0x6B419C and returns x, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024cc58 {
PS2X_DECOMP(0x24CC58, OpenEngineModule, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint64_t offset = reg64(ctx, 5);
    setReg64(ctx, 3, offset);
    setReg(ctx, 2, rw_engine::kGlobals);
    setReg(ctx, 5, g.ld32(rw_engine::kGlobals + 0x128u));
    setReg(ctx, 4, static_cast<uint32_t>(offset) + rw_engine::kGlobals);
    g.st32(reg(ctx, 28) - 0x6ED8u, static_cast<uint32_t>(offset));
    call(rdram, ctx, runtime, 0x24CB60u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(0x6B419Cu) + 1u;
    g.st32(0x6B419Cu, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
} // namespace fn_0024cc58

// ===== 0x24CCC0 CloseModule6B4198 (was 0024ccc0_CloseModule6B4198.cpp) =====
// 0x24CCC0 CloseModule6B4198(x): calls 0x24D038, then, if the engine-globals block at the offset in 0x6B4198 has
// an object at +0xC, destroys it (0x24EE00), frees it with the engine's free hook (0x7310D4) and clears the word.
// Decrements the counter at 0x6B419C. Returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024ccc0 {
PS2X_DECOMP(0x24CCC0, CloseModule6B4198, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24D038u);
    const uint32_t object = g.ld32(g.ld32(0x6B4198u) + rw_engine::kGlobals + 0xC);
    setReg(ctx, 2, 0x730000);
    if (object != 0)
    {
        call(rdram, ctx, runtime, 0x24EE00u, {object});
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, g.ld32(0x6B4198u) + rw_engine::kGlobals);
        call(rdram, ctx, runtime, fn, {g.ld32(g.ld32(0x6B4198u) + rw_engine::kGlobals + 0xC), fn});
        g.st32(g.ld32(0x6B4198u) + rw_engine::kGlobals + 0xC, 0);
    }
    g.st32(0x6B419Cu, g.ld32(0x6B419Cu) - 1);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024ccc0

// ===== 0x24CD58 ResourceEntryFree (was 0024cd58_ResourceEntryFree.cpp) =====
// 0x24CD58 ResourceEntryFree(entry) (RenderWare resources arena, _rwResourcesFreeResEntry): calls the entry's
// destroy callback (+0x14) with the entry if it has one, clears the owner's pointer to it (*(+0x10) = NULL), then:
// an entry on the arena's list (link next +0, prev +4) is taken off it, its size (+8) taken from the arena's used
// total (arena at RwEngineInstance + the offset in 0x6B4198, +4) and it is handed to 0x24EE08; one that is not is
// freed (memoryFuncs rwfree). Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024cd58 {
PS2X_DECOMP(0x24CD58, ResourceEntryFree, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kArenaOffset = 0x6B4198u;
    const uint64_t entry = reg64(ctx, 4);
    const uint32_t e = static_cast<uint32_t>(entry);
    const uint32_t destroy = g.ld32(e + 0x14u);
    if (destroy != 0)
        call(rdram, ctx, runtime, destroy);
    const uint32_t owner = g.ld32(e + 0x10u);
    if (owner != 0)
        g.st32(owner, 0);
    const uint32_t next = g.ld32(e);
    setReg(ctx, 3, next);
    setReg(ctx, 6, 0x730000u);
    if (next == 0)
    {
        setReg64(ctx, 4, entry);
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
        return ret(ctx, 1);
    }
    g.st32(g.ld32(e + 4u), next);
    g.st32(g.ld32(e) + 4u, g.ld32(e + 4u));
    const uint32_t arena = g.ld32(kArenaOffset) + rw_engine::kGlobals;
    const uint32_t size = g.ld32(e + 8u);
    g.st32(arena + 4u, g.ld32(arena + 4u) - size);
    setReg(ctx, 2, g.ld32(arena + 4u));
    setReg(ctx, 3, arena);
    setReg(ctx, 5, size);
    setReg(ctx, 6, rw_engine::kGlobals);
    setReg64(ctx, 4, entry);
    call(rdram, ctx, runtime, 0x24EE08u);
    return ret(ctx, 1);
}
} // namespace fn_0024cd58

// ===== 0x24CE00 SpliceCurrentLists (was 0024ce00_SpliceCurrentLists.cpp) =====
// 0x24CE00 SpliceCurrentLists(): r = 0x730FC8 + the offset at 0x6B4198 (the current record, see 0x24A068); a =
// r->+0x20 and b = r->+0x24 are ring lists (next +0, prev +4). Unless a is empty, all of a's nodes are moved to the
// end of b and a is made empty (an empty b is handled on its own). Then the two are swapped: r->+0x24 = a,
// r->+0x20 = b, r->+8 = 0, and r is returned. Quirk of the original: when a is empty, the record used for the swap is
// 0x730FC8 + the word at gp-0x6ED8 instead.
#include "ps2x_decomp.h"
namespace fn_0024ce00 {
PS2X_DECOMP(0x24CE00, SpliceCurrentLists, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = g.ld32(0x6B4198u) + 0x730FC8u;
    const uint32_t a = g.ld32(r + 0x20), b = g.ld32(r + 0x24);
    const uint32_t first = g.ld32(a);
    const uint32_t gpOff = g.ld32(reg(ctx, 28) - 0x6ED8u);
    uint32_t rec;
    if (first == a)
        rec = gpOff + 0x730FC8u;
    else
    {
        if (g.ld32(b) != b)
        {
            const uint32_t last = g.ld32(b + 4);
            g.st32(last, first);
            g.st32(first + 4, last);
            const uint32_t aLast = g.ld32(a + 4);
            g.st32(aLast, b);
            g.st32(b + 4, aLast);
        }
        else
        {
            g.st32(b, first);
            g.st32(first + 4, b);
            const uint32_t aLast = g.ld32(a + 4);
            g.st32(b + 4, aLast);
            g.st32(aLast, b);
        }
        g.st32(a, a);
        g.st32(a + 4, a);
        rec = g.ld32(0x6B4198u) + 0x730FC8u;
    }
    g.st32(rec + 0x24, a);
    g.st32(rec + 0x20, b);
    g.st32(rec + 8, 0);
    ret(ctx, rec);
}
} // namespace fn_0024ce00

// ===== 0x24CE90 ResourcesAllocateEntry24CE90 (was 0024ce90_ResourcesAllocateEntry24CE90.cpp) =====
// 0x24CE90 ResourcesAllocateEntry24CE90(owner, ownerRef, size, destroyNotify) (RenderWare
// _rwResourcesAllocateResEntry): takes size + 0x18 bytes from the resource arena's free list (module +0xC,
// 0x24EEC0) for an entry {next, prev, size, owner, ownerRef, destroyNotify} linked in at the head of the used list
// (module +0x24); the arena's used size (+4) grows by size and *ownerRef (when given) points at the entry. When the
// arena is full the oldest entry of the list at +0x20 is freed (0x24CD58), else (that list empty) the oldest at
// +0x24, its size added to +8; with both empty, *ownerRef = 0, error 0xC with the size and 0. The module is the
// engine + the word at 0x6B4198, but the retries read its offset through the gp alias (gp-0x6ED8), as the game does.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0024ce90 {
PS2X_DECOMP(0x24CE90, ResourcesAllocateEntry24CE90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t owner = arg(ctx, 0), ownerRef = arg(ctx, 1), size = arg(ctx, 2), destroyNotify = arg(ctx, 3);
    const uint32_t engine = rw_engine::kGlobals;
    const uint32_t gpOffset = reg(ctx, 28) - 0x6ED8u;
    auto module = [&] { return engine + g.ld32(0x6B4198u); };

    uint32_t offset = g.ld32(0x6B4198u);
    for (;;)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x24EEC0u, {g.ld32(engine + offset + 0xCu), size + 0x18u});
        if (entry != 0)
        {
            const uint32_t head = g.ld32(module() + 0x24u);
            g.st32(entry, g.ld32(head));
            g.st32(entry + 4u, g.ld32(module() + 0x24u));
            g.st32(g.ld32(g.ld32(module() + 0x24u)) + 4u, entry);
            g.st32(g.ld32(module() + 0x24u), entry);
            g.st32(entry + 0xCu, owner);
            g.st32(entry + 0x14u, destroyNotify);
            g.st32(entry + 8u, size);
            g.st32(entry + 0x10u, ownerRef);
            const uint32_t m = module();
            g.st32(m + 4u, g.ld32(m + 4u) + size);
            if (ownerRef != 0)
                g.st32(ownerRef, entry);
            return ret(ctx, entry);
        }
        offset = g.ld32(gpOffset);
        const uint32_t m = engine + offset;
        const uint32_t list = g.ld32(m + 0x20u), oldest = g.ld32(list + 4u);
        if (oldest != list)
        {
            setReg(ctx, 6, m);
            call(rdram, ctx, runtime, 0x24CD58u, {oldest, 0}); // a1: the NULL entry
            continue;
        }
        const uint32_t used = g.ld32(m + 0x24u), last = g.ld32(used + 4u);
        if (last == used)
            break;
        g.st32(m + 8u, g.ld32(m + 8u) + g.ld32(last + 8u));
        setReg(ctx, 6, m);
        call(rdram, ctx, runtime, 0x24CD58u, {last, last});
    }
    if (ownerRef != 0)
        g.st32(ownerRef, 0);
    const uint32_t error = frame.at(0);
    g.st32(error, 1);
    g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0xC, size}));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
} // namespace fn_0024ce90

// ===== 0x24D038 FlushPendingList (was 0024d038_FlushPendingList.cpp) =====
// 0x24D038 FlushPendingList(): for the two list heads at engine globals + 0x10 and + 0x18 (plus the offset at
// 0x6B4198): appends the second list to the first (the first's last entry, head +4, gets the second's first entry),
// releases every entry from the first's first entry up to the second head with 0x24CD58 (each entry's next is read
// before the call), then empties both lists and clears the word 8 bytes before the first head. Returns 1.
// The offset is read again for the clean-up only when an entry was released; otherwise the game uses the copy it
// read gp-relative (gp - 0x6ED8) next to the loop test. In the game both are very likely the same word (it would
// need gp = 0x6BB070); the test keeps them apart, so the C reads each where the game does.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_0024d038 {
PS2X_DECOMP(0x24D038, FlushPendingList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    constexpr uint32_t kOffset = 0x6B4198u;
    const uint32_t base = rw_engine::kGlobals + 0x10u;

    const uint32_t offset = g.ld32(kOffset);
    const uint32_t first = offset + base, second = offset + base + 8u;
    g.st32(g.ld32(first + 4u), g.ld32(second));
    // a1 / a3 as the game leaves them (the release callee is fake in the test and sees them)
    setReg(ctx, 5, first);
    setReg(ctx, 7, base + 8u);

    const uint32_t loopOffset = g.ld32(kOffset);
    const uint32_t stop = loopOffset + base + 8u;
    uint32_t entry = g.ld32(loopOffset + base);
    const uint32_t gpOffset = g.ld32(reg(ctx, 28) - 0x6ED8u);
    setReg(ctx, 6, gpOffset);
    uint32_t endOffset = gpOffset;
    if (entry != stop)
    {
        do
        {
            const uint32_t next = g.ld32(entry);
            call(rdram, ctx, runtime, 0x24CD58u, {entry});
            entry = next;
        } while (entry != stop);
        endOffset = g.ld32(kOffset);
    }
    const uint32_t head1 = endOffset + base, head2 = endOffset + base + 8u;
    g.st32(head1 + 4u, head1);
    g.st32(head1, head1);
    g.st32(head2 + 4u, head2);
    g.st32(head2, head2);
    g.st32(base + endOffset - 8u, 0);
    ret(ctx, 1);
}
} // namespace fn_0024d038

// ===== 0x24D108 OpenFreeListPlugin24D108 (was 0024d108_OpenFreeListPlugin24D108.cpp) =====
// 0x24D108 OpenFreeListPlugin24D108(instance, offset): an engine plugin's open callback. Keeps its offset in the engine instance at
// 0x6B3F70, creates its free list (0x24C338 RwFreeListCreateAndPreallocateSpace: entries of 0x24 bytes, the count per
// block at gp - 0x7AB8, alignment 4, gp - 0x7AB4 blocks preallocated in the space at 0x7041F8, flags 0x40404) and stores it
// at the engine instance (0x730FC8) + that offset. With a list it counts the open (+1 at 0x6B3F74) and returns
// instance; else 0.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024d108 {
PS2X_DECOMP(0x24D108, OpenFreeListPlugin24D108, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint64_t instance = reg64(ctx, 4);
    g.st32(0x6B3F70u, reg(ctx, 5));
    setReg64(ctx, 16, instance); // s0 (the callee saves it)
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x24u, g.ld32(gp - 0x7AB8u), 4u, g.ld32(gp - 0x7AB4u), 0x7041F8u, 0x40404u});
    g.st32(0x730FC8u + g.ld32(0x6B3F70u), list);
    uint64_t result = 0;
    if (list != 0)
    {
        g.st32(0x6B3F74u, g.ld32(0x6B3F74u) + 1u);
        result = instance;
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024d108

// ===== 0x24D190 Release6B3F70 (was 0024d190_Release6B3F70.cpp) =====
// 0x24D190 Release6B3F70(x): unlinks the entry in the engine slot 0x730FC8 + (the offset at 0x6B3F70) when there is one (0x24C418),
// then counts down 0x6B3F74; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_0024d190 {
PS2X_DECOMP(0x24D190, Release6B3F70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t slot = g.ld32(0x6B3F70u) + rw_engine::kGlobals;
    const uint32_t entry = g.ld32(slot);
    setReg(ctx, 3, slot);
    setReg(ctx, 2, rw_engine::kGlobals);
    if (entry != 0)
        call(rdram, ctx, runtime, 0x24C418u, {entry});
    const uint32_t count = g.ld32(0x6B3F74u) - 1u;
    g.st32(0x6B3F74u, count);
    setReg(ctx, 3, count);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, x);
}
} // namespace fn_0024d190

// ===== 0x24D1F0 SetIdIfValid (was 0024d1f0_SetIdIfValid.cpp) =====
// 0x24D1F0 SetIdIfValid(obj, x): if 0x2734D0(x) (the 32-bit value at x+0x10) is not -1, obj+0xC = x and returns obj;
// else returns 0.
#include "ps2x_decomp.h"
namespace fn_0024d1f0 {
PS2X_DECOMP(0x24D1F0, SetIdIfValid, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x2734D0u, {x});
    if (reg64(ctx, 2) == ~0ull)
        return ret(ctx, 0);
    g.st32(obj + 0xC, x);
    ret(ctx, obj);
}
} // namespace fn_0024d1f0

// ===== 0x24D240 StreamOpenFile24D240 (was 0024d240_StreamOpenFile24D240.cpp) =====
// 0x24D240 StreamOpenFile24D240(stream, mode, name) (RenderWare file stream open): modes 1 / 2 / 3 open name with
// the mode strings at 0x6B35C0 / 0x6B35C8 / 0x6B35D0 (0x2731A0); another mode reports error 0xD. A file goes in
// +0xC and the stream is returned; otherwise error 0x80000002 (with the name) is reported and NULL returned.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_0024d240 {
PS2X_DECOMP(0x24D240, StreamOpenFile24D240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (the error report gets a pointer into it)
    for (int i = 0; i < 4; ++i) // s3 at +0x20 up to s0 at +0x50, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[19 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), mode = arg(ctx, 1), name = arg(ctx, 2), error = frame.at(0);
    const auto report = [&](uint32_t code, std::initializer_list<uint32_t> args) {
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        (void)code;
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, args));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    };
    uint32_t file = 0;
    if (mode >= 1u && mode <= 3u)
    {
        static const uint32_t kModes[] = {0x6B35C0u, 0x6B35C8u, 0x6B35D0u};
        file = call(rdram, ctx, runtime, 0x2731A0u, {name, kModes[mode - 1u]});
    }
    else
    {
        setReg(ctx, 4, 0xD);
        report(0xD, {0xD});
    }
    if (file != 0)
    {
        g.st32(stream + 0xCu, file);
        return ret(ctx, stream);
    }
    report(0x80000002u, {0x80000002u, name});
    return ret(ctx, 0);
}
} // namespace fn_0024d240

// ===== 0x24D348 SetStreamPosition (was 0024d348_SetStreamPosition.cpp) =====
// 0x24D348 SetStreamPosition(stream, mode, pos): mode 1: +0xC = 0, +0x10 = pos[1], +0x14 = pos[0]; mode 2: clears
// +0xC/+0x10/+0x14; mode 3: +0xC = +0x10 = pos[1], +0x14 = pos[0]. Returns stream; any other mode reports error
// {1, 0x24A120(0xD)} with 0x24A068 and returns 0.
#include "ps2x_decomp.h"
namespace fn_0024d348 {
PS2X_DECOMP(0x24D348, SetStreamPosition, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t stream = reg64(ctx, 4), mode = reg64(ctx, 5);
    const uint32_t s = static_cast<uint32_t>(stream), pos = arg(ctx, 2);
    if (mode == 2)
    {
        g.st32(s + 0xC, 0);
        g.st32(s + 0x10, 0);
        g.st32(s + 0x14, 0);
    }
    else if (mode == 1)
    {
        g.st32(s + 0xC, 0);
        const uint32_t hi = g.ld32(pos + 4);
        g.st32(s + 0x10, hi);
        const uint32_t lo = g.ld32(pos);
        g.st32(s + 0x14, lo);
        setReg(ctx, 3, lo);
        setReg(ctx, 2, hi);
    }
    else if (mode == 3)
    {
        g.st32(s + 0xC, g.ld32(pos + 4));
        const uint32_t hi = g.ld32(pos + 4);
        g.st32(s + 0x10, hi);
        setReg(ctx, 3, hi);
        const uint32_t lo = g.ld32(pos);
        g.st32(s + 0x14, lo);
        setReg(ctx, 2, lo);
    }
    else
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0xD}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    setReg64(ctx, 2, stream);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_0024d348
