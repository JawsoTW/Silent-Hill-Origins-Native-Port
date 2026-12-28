// Hand-written game functions 0x283998 to 0x289698 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x283998 Return1_283998
//   0x2839A0 Return1_2839A0
//   0x2839A8 SetMaterialMode
//   0x283A78 StreamReadTextBlock283A78
//   0x283C08 FreeRecord2C
//   0x283C68 MaterialPluginStreamWrite
//   0x283D20 StreamSize30
//   0x283D58 BuildSplineTables
//   0x283F90 SplineInverseMatrix
//   0x2846F0 SetSplinePoints
//   0x2856A0 OpenSplineSystem
//   0x2858A8 StreamReadNamedPointSet
//   0x2859C0 SplineFindPosition
//   0x285DF8 CreateTypedBlock
//   0x286008 Register225798Type102
//   0x286040 FreeTwoBuffersAndSelf
//   0x2860B8 ModeOffset
//   0x286128 ReleaseShapeBuffers
//   0x286128 ReleaseSharedBuffers
//   0x286208 CopyUserDataArray286208
//   0x2863B0 StreamReadEntry16
//   0x2865E0 UserDataEntryStreamWrite
//   0x2867C0 CopyTrackList2867C0
//   0x286970 UserDataArrayStreamSize
//   0x286B08 RegisterShapeTypeHandlers
//   0x286D58 GetTableEntry16_286D58
//   0x286D88 CountUsedPluginEntries_286D88
//   0x286E60 GetTableEntry16_286E60
//   0x286E90 CountUsedPluginEntries_286E90
//   0x286F78 GetTableEntry16_286F78
//   0x286FA8 CountUsedPluginEntries_286FA8
//   0x287080 GetField0_287080
//   0x287088 GetField4_287088
//   0x287090 GetArrayEntry_287090
//   0x2870B0 GetArrayEntry_2870B0
//   0x2870E0 FourForModes1To3
//   0x287120 IncrementCountGp7054
//   0x287138 DecrementCountGp7054
//   0x287150 ClearPairAtOffset
//   0x287168 DestroyEntryArray16
//   0x2872B8 CopyPluginData2867C0
//   0x2872E8 PluginStreamReadList
//   0x2873A8 UserDataArrayStreamWrite
//   0x287520 CallAtOffset286970
//   0x287570 PushMatrix
//   0x287680 UpdateViewMatrix287680
//   0x287818 TakePendingLevel
//   0x287850 PushLevelMatrix
//   0x287920 GetCurrentLevelEntry
//   0x287950 GetLevelScaleSquared
//   0x2879F8 PathClose
//   0x287C68 SplitBezier2D
//   0x287D88 PathFlattenCurve
//   0x288120 PathFlattenInto
//   0x2883E8 PointArrayStreamWrite
//   0x288648 ReadPointArray18
//   0x2888C0 ReadObjectFromStream2888C0
//   0x288A28 NewChannelRecord
//   0x288A98 FreeChunkChain
//   0x288B40 OwnShapeLists
//   0x288C40 ResolveChainHandles
//   0x288CA8 ListStreamSize
//   0x288D50 ResetCurrentChannel
//   0x288DA8 PathExtendBBox
//   0x289130 ReadChunkVersion1
//   0x2891A0 FreeRecordChain
//   0x289298 BuildShapeFromDesc
//   0x289410 IsWord1
//   0x289420 IsState2
//   0x289430 ReplaceTypedObject
//   0x2894F0 AllocFromList7068DC
//   0x289520 DestroyTypedObject
//   0x2895E0 DispatchByType2895E0
//   0x289668 CopyQwords17
//   0x289698 FreeToList7068DC

// ===== 0x283998 Return1_283998 (was 00283998_Return1_283998.cpp) =====
// 0x283998 Return1_283998(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00283998 {
PS2X_DECOMP(0x283998, Return1_283998, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00283998

// ===== 0x2839A0 Return1_2839A0 (was 002839a0_Return1_2839A0.cpp) =====
// 0x2839A0 Return1_2839A0(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_002839a0 {
PS2X_DECOMP(0x2839A0, Return1_2839A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_002839a0

// ===== 0x2839A8 SetMaterialMode (was 002839a8_SetMaterialMode.cpp) =====
// 0x2839A8 SetMaterialMode(object, mode): picks a pipeline id for the mode and stores 0x265168(id) at +0x6C:
// mode 2: 0x11014 when bit 7 of the object's +0x18 record's +8 is set, else 0x11013; mode 0: the same when the
// object's byte at plugin 0x120's offset (0x255F90) is set, else 0x11002; other modes: 0x11002. Returns object.
#include "ps2x_decomp.h"
namespace fn_002839a8 {
PS2X_DECOMP(0x2839A8, SetMaterialMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    const uint64_t mode = reg64(ctx, 5);
    const bool bit7 = ((static_cast<int32_t>(g.ld32(g.ld32(object + 0x18u) + 8u)) >> 7) & 1) != 0;
    const uint32_t offset = call(rdram, ctx, runtime, 0x255F90u, {0x120});
    const bool flagged = g.ld8(object + offset) != 0;
    uint32_t id = 0x11002u;
    if (mode == 0)
    {
        if (flagged)
            id = bit7 ? 0x11014u : 0x11013u;
    }
    else if (mode == 2u)
        id = bit7 ? 0x11014u : 0x11013u;
    g.st32(object + 0x6Cu, call(rdram, ctx, runtime, 0x265168u, {id}));
    return ret(ctx, object);
}
} // namespace fn_002839a8

// ===== 0x283A78 StreamReadTextBlock283A78 (was 00283a78_StreamReadTextBlock283A78.cpp) =====
// 0x283A78 StreamReadTextBlock283A78(stream, object): reads three ints (first, count, extra) from the stream
// (0x249EF8); with count > 0 it runs 0x283C08(object), allocates object[0] + 2 * count + 2 * extra bytes (RwMalloc,
// hint 0x30116, cleared with 0x3124F4) and sets object+0x2C first, +0x30 count, +0x34 extra, +0x38 the block, +0x3C
// block + object[0], +0x40 that + 2 * count, then reads the halfwords into the block (0x24D518). A short read frees
// object+0x2C itself (not the block), as the game does. Returns the stream, or NULL on a failure.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_00283a78 {
PS2X_DECOMP(0x283A78, StreamReadTextBlock283A78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), object = arg(ctx, 1);
    Frame frame(ctx, 0xB0);
    const int saved[] = {20, 21, 17, 16, 18, 19, 22, 23, 30};
    const uint32_t at[] = {0x60, 0x50, 0x90, 0xA0, 0x80, 0x70, 0x40, 0x30, 0x20};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t ints = frame.at(0);
    for (uint32_t i = 0; i < 3; ++i)
        if (call(rdram, ctx, runtime, 0x249EF8u, {stream, ints + 4u * i, 4u}) == 0)
            return ret(ctx, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(ints + 4u));
    if (count <= 0)
        return ret(ctx, stream);
    const uint32_t extra = g.ld32(ints + 8u), countBytes = static_cast<uint32_t>(count) << 1;
    g.st32(ints + 0xCu, g.ld32(ints));
    const uint32_t head = g.ld32(object);
    call(rdram, ctx, runtime, 0x283C08u, {object});
    const uint32_t bytes = head + countBytes + (extra << 1);
    const uint32_t info = object + 0x2Cu;
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x30116u});
    g.st32(info + 0xCu, block);
    if (block == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {block, 0u, bytes});
    const uint32_t text = g.ld32(info + 0xCu) + head;
    g.st32(object + 0x2Cu, g.ld32(ints + 0xCu));
    g.st32(info + 4u, static_cast<uint32_t>(count));
    g.st32(info + 8u, extra);
    g.st32(info + 0x14u, text + countBytes);
    g.st32(info + 0x10u, text);
    if (object == 0)
        return ret(ctx, 0);
    const uint32_t length = g.ld32(object) + (g.ld32(info + 4u) << 1) + (g.ld32(info + 8u) << 1);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, g.ld32(info + 0xCu), length}) != 0)
        return ret(ctx, stream);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {info});
    return ret(ctx, 0);
}
} // namespace fn_00283a78

// ===== 0x283C08 FreeRecord2C (was 00283c08_FreeRecord2C.cpp) =====
// 0x283C08 FreeRecord2C(obj): frees the buffer at obj+0x38 with RwFree when set, then clears the six words
// obj+0x2C..0x40. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00283c08 {
PS2X_DECOMP(0x283C08, FreeRecord2C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0), record = obj + 0x2Cu;
    const uint32_t buffer = g.ld32(record + 0xCu);
    setReg(ctx, 4, buffer);
    setReg(ctx, 3, 0x730000u);
    if (buffer != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree);
    }
    g.st32(obj + 0x2Cu, 0);
    g.st32(record + 0x14u, 0);
    g.st32(record + 4u, 0);
    g.st32(record + 8u, 0);
    g.st32(record + 0xCu, 0);
    g.st32(record + 0x10u, 0);
    ret(ctx, 1);
}
} // namespace fn_00283c08

// ===== 0x283C68 MaterialPluginStreamWrite (was 00283c68_MaterialPluginStreamWrite.cpp) =====
// 0x283C68 MaterialPluginStreamWrite(stream, data): writes the plugin data's three counts (+0x2C, +0x30, +0x34, 4
// bytes each, 0x249E08 RwStreamWrite) and, when +0x30 isn't 0, its table (0x24D6A8(stream, +0x38, base +0 + 2 *
// (+0x30) + 2 * (+0x34))); returns stream, or 0 when a write fails.
#include "ps2x_decomp.h"
namespace fn_00283c68 {
PS2X_DECOMP(0x283C68, MaterialPluginStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0), data = arg(ctx, 1);
    for (uint32_t o : {0x2Cu, 0x30u, 0x34u})
        if (call(rdram, ctx, runtime, 0x249E08u, {stream, data + o, 4}) == 0)
            return ret(ctx, 0);
    if (g.ld32(data + 0x30u) == 0)
        return ret(ctx, stream);
    const uint32_t table = g.ld32(data) + (g.ld32(data + 0x30u) << 1) + (g.ld32(data + 0x34u) << 1);
    const uint32_t written = call(rdram, ctx, runtime, 0x24D6A8u, {stream, g.ld32(data + 0x38u), table});
    return ret(ctx, written != 0 ? stream : 0u);
}
} // namespace fn_00283c68

// ===== 0x283D20 StreamSize30 (was 00283d20_StreamSize30.cpp) =====
// 0x283D20 StreamSize30(obj): 0xC when the count at +0x30 is 0, else 0xC + the word at +0 + 2 * (+0x30) + 2 * (+0x34).
#include "ps2x_decomp.h"
namespace fn_00283d20 {
PS2X_DECOMP(0x283D20, StreamSize30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t count = g.ld32(obj + 0x30u);
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg(ctx, 4, count);
    if (count == 0)
        return ret(ctx, 0xCu);
    const uint32_t total = g.ld32(obj) + (count << 1) + (g.ld32(obj + 0x34u) << 1);
    setReg(ctx, 4, count << 1);
    setReg(ctx, 3, total);
    return ret(ctx, total + 0xCu);
}
} // namespace fn_00283d20

// ===== 0x283D58 BuildSplineTables (was 00283d58_BuildSplineTables.cpp) =====
// 0x283D58 BuildSplineTables(): allocates 12 tables of 257 floats (0x3030 bytes, *0x7310D0 with flags 0x40102; the
// table pointers go to gp-0x77A4 ... gp-0x7778) and fills them for t = i / 256 with the cubic B-spline basis and its
// derivatives: k = gp[-0x7FA8] (1/6) times t^3, ((-3t + 3) t + 3) t + 1, (3t - 6) t^2 + 4, ((-t + 3) t - 3) t + 1;
// half of t^2, (-3t + 2) t + 1, (3t - 4) t, (-t + 2) t - 1; then t, -3t + 1, 3t - 2, -t + 1.
// Returns 1, or 0 with error {0x102, 0x24A120(0x80000013, 0x3030)} (0x24A068) when the allocation fails.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00283d58 {
PS2X_DECOMP(0x283D58, BuildSplineTables, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the error record is built at +0
    constexpr uint32_t kTableSize = 0x404u, kTables = 12, kSteps = 257;
    const uint32_t gp = reg(ctx, 28);
    const uint32_t tablesAt = gp - 0x77A4u; // 12 pointers

    setReg(ctx, 4, kTableSize * kTables);
    setReg(ctx, 5, 0x40102u);
    const uint32_t base = call(rdram, ctx, runtime, g.ld32(0x7310D0u));
    g.st32(tablesAt, base);
    if (base == 0)
    {
        const uint32_t record = stackFrame.at(0);
        g.st32(record, 0x102u);
        setReg(ctx, 4, 0x80000013u);
        setReg(ctx, 5, kTableSize * kTables);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return ret(ctx, g.ld32(tablesAt) != 0 ? 1u : 0u);
    }
    for (uint32_t k = 1; k < kTables; ++k)
        g.st32(tablesAt + 4u * k, base + kTableSize * k);

    const float step = fbits(0x3B800000u), minusThree = fbits(0xC0400000u), three = fbits(0x40400000u);
    const float one = fbits(0x3F800000u), six = fbits(0x40C00000u), four = fbits(0x40800000u);
    const float half = fbits(0x3F000000u), two = fbits(0x40000000u), minusFour = fbits(0xC0800000u);
    const float sixth = g.ldf(gp - 0x7FA8u);
    float f[11] = {};
    for (uint32_t i = 0; i < kSteps; ++i)
    {
        auto table = [&](uint32_t k) { return base + kTableSize * k + 4u * i; };
        const float t = mul_s(cvtsw(static_cast<int32_t>(i)), step);
        const float minus3t = mul_s(t, minusThree), plus3t = mul_s(t, three), minusT = neg_s(t);
        const float t2 = mul_s(t, t), t3 = mul_s(t2, t);
        // the cubic basis, times 1/6
        const float b1 = add_s(mul_s(add_s(mul_s(add_s(minus3t, three), t), three), t), one);
        const float b2 = add_s(mul_s(mul_s(sub_s(plus3t, six), t), t), four);
        const float b3 = add_s(mul_s(sub_s(mul_s(add_s(minusT, three), t), three), t), one);
        g.stf(table(0), mul_s(t3, sixth));
        g.stf(table(1), mul_s(b1, sixth));
        g.stf(table(2), mul_s(b2, sixth));
        g.stf(table(3), mul_s(b3, sixth));
        // the first derivative, halved
        const float d1 = add_s(mul_s(add_s(minus3t, two), t), one);
        const float d2 = mul_s(add_s(plus3t, minusFour), t);
        const float d3 = sub_s(mul_s(add_s(minusT, two), t), one);
        g.stf(table(4), mul_s(t2, half));
        g.stf(table(5), mul_s(d1, half));
        g.stf(table(6), mul_s(d2, half));
        g.stf(table(7), mul_s(d3, half));
        // the second derivative
        g.stf(table(8), t);
        g.stf(table(9), add_s(minus3t, one));
        g.stf(table(10), sub_s(plus3t, two));
        const float last = add_s(minusT, one);
        g.stf(table(11), last);
        // what the game leaves in f0 - f10 after the last step
        f[0] = d3, f[1] = b3, f[2] = t;
        f[3] = b2, f[4] = d1, f[5] = d2, f[6] = minus3t, f[7] = plus3t, f[8] = minusT, f[9] = t2, f[10] = last;
    }
    for (int r = 0; r <= 10; ++r)
        ctx->f[r] = f[r];
    ctx->f[11] = one, ctx->f[12] = three, ctx->f[13] = half, ctx->f[14] = sixth, ctx->f[15] = two;
    ctx->f[16] = minusFour, ctx->f[17] = four, ctx->f[18] = six, ctx->f[19] = minusThree;
    return ret(ctx, g.ld32(tablesAt) != 0 ? 1u : 0u);
}
} // namespace fn_00283d58

// ===== 0x283F90 SplineInverseMatrix (was 00283f90_SplineInverseMatrix.cpp) =====
// 0x283F90 SplineInverseMatrix(n): makes the n x n float matrix (RwMalloc through RwEngineInstance +0x108, hint
// 0x30102, zeroed with memset 0x3124F4) that inverts the cubic-spline system 4 on the diagonal, 1 beside it, from two
// integer recurrences x[k] = 4 x[k-1] - x[k-2]: A (n-1 entries, 1, 4, ...; only A[n-2] = the determinant is kept)
// and B (n entries, 1, 2, ...; then every second entry from B[n-2] down is negated). Row i gets B[n-1-i] / det at
// column 0 and B[j] * B[n-1-i] * (n odd ? 2 : -2) / det at columns 1..i; the last element is set to the first, and
// the upper part is mirrored (row i, columns n-1 down to i+1, from row n-1-i, columns 0 up). A failed allocation
// reports error 0x80000013 with its size (0x24A120 / 0x24A068, plugin 0x102) and gives 0 (freeing the matrix when
// it was made). Returns the matrix.
// The game unrolls every loop (by 4, the negation by 8): the registers it leaves for the (RwEngineInstance) free
// calls are kept, and so is its order of loads and stores where the scratch arrays might overlap the matrix.
// PS2RECOMP-QUIRK: cvt.s.w / div.s as in the game (f0 at each exit).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00283f90 {
PS2X_DECOMP(0x283F90, SplineInverseMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xD0); // the game's stack frame: the error records at +0 / +0x10 / +0x20
    constexpr uint32_t kMalloc = 0x7310D0u, kFree = 0x7310D4u; // RwEngineInstance (0x730FC8) +0x108 / +0x10C
    constexpr uint32_t kHint = 0x30102u;
    const int64_t nWide = static_cast<int64_t>(reg64(ctx, 4)); // the game compares the whole register
    const uint32_t n = arg(ctx, 0);
    const uint32_t last = n - 1u; // s6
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
    constexpr struct { uint32_t offset; int r; } kSaved[] = {{0xA0, 18}, {0xC0, 16}, {0x90, 19}, {0x70, 21}, {0x40, 30},
                                                             {0xB0, 17}, {0x80, 20}, {0x60, 22}, {0x50, 23}};
    for (const auto &s : kSaved)
        saveRegister(s.offset, s.r, true);
    saveRegister(0x30, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &s : kSaved)
            loadRegister(s.offset, s.r, true);
        loadRegister(0x30, 31, false);
        return ret(ctx, value);
    };
    auto fail = [&](uint32_t record, uint32_t size) { // plugin 0x102, error 0x80000013 (out of memory) with the size
        g.st32(record, 0x102u);
        const uint32_t code = call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size});
        g.st32(record + 4u, code);
        call(rdram, ctx, runtime, 0x24A068u, {record});
    };
    auto at = [](uint32_t base, uint32_t index) { return base + 4u * index; };

    // the matrix, zeroed
    const uint32_t matrixBytes = n * (n << 2);
    const uint32_t matrix = call(rdram, ctx, runtime, g.ld32(kMalloc), {matrixBytes, kHint});
    setReg(ctx, 6, n * n);
    if (matrix == 0)
    {
        fail(stackFrame.at(0), matrixBytes);
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x3124F4u, {matrix, 0, (n * n) << 2});

    // A: 1, 4, 15, ... (n - 1 entries); only its last one (the determinant) is used
    const uint32_t aBytes = last << 2;
    const uint32_t a = call(rdram, ctx, runtime, g.ld32(kMalloc), {aBytes, kHint});
    if (a == 0)
    {
        fail(stackFrame.at(0x10), aBytes);
        call(rdram, ctx, runtime, g.ld32(kFree), {matrix});
        return finish(0);
    }
    g.st32(a, 1);
    g.st32(a + 4u, 4);
    setReg(ctx, 8, 2); // t0
    if (2 < static_cast<int32_t>(last))
    {
        const uint32_t count = n - 3u;
        for (uint32_t k = 2; k < 2u + count; ++k)
            g.st32(at(a, k), (g.ld32(at(a, k - 1u)) << 2) - g.ld32(at(a, k - 2u)));
        setReg(ctx, 8, 0);
        setReg(ctx, 5, at(a, 2u + count)); // the game's pointers after its unrolled loop
        if (count >= 4u)
        {
            setReg(ctx, 6, at(a, 2u + count));
            setReg(ctx, 7, at(a, 2u + count));
        }
        else
            setReg(ctx, 6, a + 8u);
    }
    const uint32_t determinant = g.ld32(at(a, n) - 8u); // A[n - 2]
    call(rdram, ctx, runtime, g.ld32(kFree), {a});

    // B: 1, 2, 7, ... (n entries), every second one from B[n - 2] down negated
    const uint32_t bBytes = n << 2;
    const uint32_t b = call(rdram, ctx, runtime, g.ld32(kMalloc), {bBytes, kHint});
    setReg(ctx, 8, b); // t0
    if (b == 0)
    {
        fail(stackFrame.at(0x20), bBytes);
        setReg(ctx, 9, n - 2u); // t1
        call(rdram, ctx, runtime, g.ld32(kFree), {matrix});
        return finish(0);
    }
    g.st32(b, 1);
    g.st32(b + 4u, 2);
    setReg(ctx, 7, 2); // a3
    if (2 < nWide)
    {
        const uint32_t count = n - 2u;
        for (uint32_t k = 2; k < 2u + count; ++k)
            g.st32(at(b, k), (g.ld32(at(b, k - 1u)) << 2) - g.ld32(at(b, k - 2u)));
        setReg(ctx, 7, 0);
    }
    setReg(ctx, 9, n - 2u);
    for (int32_t k = static_cast<int32_t>(n - 2u); k >= 0; k -= 2)
        g.st32(at(b, static_cast<uint32_t>(k)), 0u - g.ld32(at(b, static_cast<uint32_t>(k))));
    setReg(ctx, 7, n & 1u);
    const uint32_t sign = (n & 1u) != 0 ? 2u : 0xFFFFFFFEu; // t3
    setReg(ctx, 11, sign);

    // the lower part: row i, columns 0..i
    if (nWide > 0)
    {
        const float det = cvtsw(static_cast<int32_t>(determinant));
        for (uint32_t i = 0; static_cast<int64_t>(static_cast<int32_t>(i)) < nWide; ++i)
        {
            const uint32_t row = at(matrix, n * i);
            const uint32_t factor = g.ld32(at(b, n - (i + 1u)));
            g.st32(row, std::bit_cast<uint32_t>(div_s(cvtsw(static_cast<int32_t>(factor)), det)));
            auto element = [&](uint32_t bj) {
                return std::bit_cast<uint32_t>(div_s(cvtsw(static_cast<int32_t>(bj * factor * sign)), det));
            };
            uint32_t j = 1;
            for (uint32_t prefix = i & 3u; prefix > 0; --prefix, ++j) // one at a time first
                g.st32(at(row, j), element(g.ld32(at(b, j))));
            for (; j <= i; j += 4) // then four loads before four stores
            {
                const uint32_t b0 = g.ld32(at(b, j)), b1 = g.ld32(at(b, j + 1u)), b2 = g.ld32(at(b, j + 2u)),
                               b3 = g.ld32(at(b, j + 3u));
                const uint32_t e0 = element(b0), e1 = element(b1), e2 = element(b2), e3 = element(b3);
                g.st32(at(row, j), e0);
                g.st32(at(row, j + 1u), e1);
                g.st32(at(row, j + 2u), e2);
                g.st32(at(row, j + 3u), e3);
            }
        }
    }

    // the last element is the first; then the upper part mirrored
    uint32_t f0 = g.ld32(matrix);
    g.st32(at(matrix, n * n) - 4u, f0);
    setReg(ctx, 9, 0);
    if (nWide > 0)
    {
        setReg(ctx, 11, last << 2);
        setReg(ctx, 10, ~last);
        for (uint32_t i = 0; static_cast<int64_t>(static_cast<int32_t>(i)) < nWide; ++i)
        {
            setReg(ctx, 9, i + 1u);
            if (static_cast<int32_t>(i) >= static_cast<int32_t>(last))
                continue;
            const uint32_t to = at(matrix, i * n + last), from = at(matrix, n * (n - i) + ~last);
            for (uint32_t k = 0; k < last - i; ++k)
            {
                f0 = g.ld32(from + 4u * k);
                g.st32(to - 4u * k, f0);
            }
            setReg(ctx, 4, from + 4u * (last - i)); // the game's pointers after its last copy (one element)
            setReg(ctx, 5, 0);
            setReg(ctx, 6, to);
            setReg(ctx, 8, from);
        }
        setReg(ctx, 7, last);
    }
    ctx->f[0] = std::bit_cast<float>(f0);
    call(rdram, ctx, runtime, g.ld32(kFree), {b});
    return finish(matrix);
}
} // namespace fn_00283f90

// ===== 0x2846F0 SetSplinePoints (was 002846f0_SetSplinePoints.cpp) =====
// 0x2846F0 SetSplinePoints (spline, points): fits the spline's control points (+0x38, 12-byte vectors; count from 0x2860B8) to pass through
// `points`. Open splines (+0xC == 1) blend up to 10 points per control point with the weight matrix for that size (table at
// 0x706380; error 0x80000016 when missing), the first and last half using the end rows, then copy point 2 to 0 and n-1 to
// n+1. Closed splines (+0xC == 2) use two integer series k[i] = 4k[i-1] - k[i-2] (start 1,3 / 1,5 for odd sizes, 1,4 / 1,2
// for even; scratch from the allocator hooks, error 0x80000013 when one can't be had), weigh the points on both sides of
// each one (wrapping round) with the second, divide by the last term of the first, and wrap points 0 / n+1 / n+2. Any
// other type reports error 1. Returns the spline, or 0 on an error
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002846f0 {
PS2X_DECOMP(0x2846F0, SetSplinePoints, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x130);
    const uint32_t spline = arg(ctx, 0), points = arg(ctx, 1);
    const uint32_t sp = frame.at(0), cps = spline + 0x38, hooks = 0x730FC8u;
    g.st32(sp + 0x70, spline);
    g.st32(sp + 0x74, cps);
    jal(rdram, ctx, runtime, 0x2860B8u, {spline});
    const int32_t n = static_cast<int32_t>(reg64(ctx, 2));
    const auto fail = [&](uint32_t record, uint32_t code, uint32_t detail) {
        g.st32(record, 0x102);
        jal(rdram, ctx, runtime, 0x24A120u, {code, detail});
        g.st32(record + 4, static_cast<uint32_t>(reg64(ctx, 2)));
        jal(rdram, ctx, runtime, 0x24A068u, {record});
        ret(ctx, 0);
    };
    const auto copyVector = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(to + k, g.ld32(from + k));
    };
    const auto point = [&](int32_t index) { return cps + static_cast<uint32_t>(index) * 12; };
    const auto source = [&](int32_t index) { return points + static_cast<uint32_t>(index) * 12; };
    const uint32_t type = g.ld32(spline + 0xC);
    const int32_t m = n < 11 ? n : 10; // points blended per control point
    const int32_t half = m / 2;
    if (type == 1)
    {
        const uint32_t weights = g.ld32(0x706380u + static_cast<uint32_t>(m) * 4);
        if (weights == 0)
        {
            fail(sp + 0x10, 0x80000016u, 1);
            return;
        }
        for (int32_t i = 0; i < n; ++i)
        {
            int32_t row, first;
            if (i < half)
                row = i, first = 0; // the start rows
            else if (i < n - half)
                row = half, first = i - half; // the middle row, sliding along
            else
                row = m - n + i, first = n - m; // the end rows
            float x = 0.0f, y = 0.0f, z = 0.0f;
            for (int32_t k = 0; k < m; ++k)
            {
                const float w = g.ldf(weights + static_cast<uint32_t>(row * m + k) * 4);
                const uint32_t p = source(first + k);
                const float px = mul_s(g.ldf(p), w), py = mul_s(g.ldf(p + 4), w), pz = mul_s(g.ldf(p + 8), w);
                if (k == 0 && (m & 1)) // the game starts odd sizes with a product, even ones by adding to 0
                    x = px, y = py, z = pz;
                else
                    x = add_s(x, px), y = add_s(y, py), z = add_s(z, pz);
            }
            g.stf(sp, x);
            g.stf(sp + 4, y);
            g.stf(sp + 8, z);
            copyVector(point(i + 1), sp);
            ctx->f[0] = x; // left in f0
        }
        copyVector(point(0), point(2));
        copyVector(point(n + 1), point(n - 1));
        ret(ctx, spline);
        return;
    }
    if (type != 2)
    {
        setReg(ctx, 5, 1); // a1 still 1 from the type test
        fail(sp + 0x60, 1, 1);
        return;
    }
    const bool odd = (m & 1) != 0;
    const auto series = [&](uint32_t at, uint32_t second, int32_t length) {
        g.st32(at, 1);
        g.st32(at + 4, second);
        for (int32_t k = 2; k < length; ++k)
            g.st32(at + k * 4, (g.ld32(at + (k - 1) * 4) << 2) - g.ld32(at + (k - 2) * 4));
    };
    g.st32(sp + 0x78, static_cast<uint32_t>(m >> 31));
    const int32_t firstLength = odd ? half + 1 : half;
    const uint32_t firstSize = static_cast<uint32_t>(firstLength) * 4;
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {firstSize, 0x30102});
    const uint32_t first = static_cast<uint32_t>(reg64(ctx, 2));
    if (first == 0)
    {
        fail(sp + (odd ? 0x20 : 0x40), 0x80000013u, firstSize);
        return;
    }
    series(first, odd ? 3 : 4, firstLength);
    const float scale = div_s(1.0f, cvtsw(static_cast<int32_t>(g.ld32(first + static_cast<uint32_t>(firstLength - 1) * 4))));
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x10C), {first});
    const uint32_t secondSize = static_cast<uint32_t>(half + 1) * 4;
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {secondSize, 0x30102});
    const uint32_t k = static_cast<uint32_t>(reg64(ctx, 2));
    if (k == 0)
    {
        setReg(ctx, 8, 0); // t0 holds the failed result
        fail(sp + (odd ? 0x30 : 0x50), 0x80000013u, secondSize);
        return;
    }
    series(k, odd ? 5 : 2, half + 1);
    for (int32_t j = half - 1; j >= 0; j -= 2)
        g.st32(k + j * 4, 0u - g.ld32(k + j * 4));
    const auto term = [&](int32_t j) { return cvtsw(static_cast<int32_t>(g.ld32(k + static_cast<uint32_t>(j) * 4))); };
    if (n > 0)
    {
        const float centre = term(half);
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t p = source(i % n);
            float x = mul_s(g.ldf(p), centre), y = mul_s(g.ldf(p + 4), centre), z = mul_s(g.ldf(p + 8), centre);
            const auto add = [&](uint32_t q, float w) {
                x = add_s(x, mul_s(g.ldf(q), w));
                y = add_s(y, mul_s(g.ldf(q + 4), w));
                z = add_s(z, mul_s(g.ldf(q + 8), w));
            };
            for (int32_t a = 1; a < half + 1; ++a) // the points after it
                add(source((i + a) % n), term(half - a));
            if (1 < (m + 1) / 2)
                for (int32_t b = 0; b < ((m + 1) >> 1) - 1; ++b) // and before it
                    add(source((n + i - 1 - b) % n), term(half - 1 - b));
            g.stf(sp, x);
            g.stf(sp + 4, y);
            g.stf(sp + 8, z);
            const uint32_t out = point(i + 1);
            g.stf(out, mul_s(x, scale));
            g.stf(out + 4, mul_s(y, scale));
            g.stf(out + 8, mul_s(z, scale));
        }
    }
    copyVector(point(0), point(n));
    copyVector(point(n + 1), point(1));
    copyVector(point(n + 2), point(2));
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x10C), {k});
    ret(ctx, spline);
}
} // namespace fn_002846f0

// ===== 0x2856A0 OpenSplineSystem (was 002856a0_OpenSplineSystem.cpp) =====
// 0x2856A0 OpenSplineSystem(context): counted open (gp-0x705C). The first open builds the spline tables (0x283D58)
// and the 7 objects 0x283F90(4) ... 0x283F90(10), kept at 0x706380 + 4 * n. When one of them can't be made, the ones
// already made are freed (*0x7310D4, newest first, each slot cleared). Any failure sets error {0x102, 0x24A120(3)}
// (0x24A068) and returns 0 without counting the open; else returns the context it was given.
#include "ps2x_decomp.h"
namespace fn_002856a0 {
PS2X_DECOMP(0x2856A0, OpenSplineSystem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // error records at +0 (tables) and +0x10 (objects)
    constexpr uint32_t kSlots = 0x706380u, kFree = 0x730FC8u + 0x10Cu;
    const uint32_t context = arg(ctx, 0);
    const uint32_t openAt = reg(ctx, 28) - 0x705Cu;

    auto fail = [&](uint32_t at) {
        const uint32_t record = stackFrame.at(at);
        g.st32(record, 0x102u);
        setReg(ctx, 4, 3);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return ret(ctx, 0);
    };

    if (g.ld32(openAt) == 0)
    {
        if (call(rdram, ctx, runtime, 0x283D58u) == 0)
            return fail(0x00);
        for (int32_t n = 4; n < 11; ++n)
        {
            const uint32_t object = call(rdram, ctx, runtime, 0x283F90u, {static_cast<uint32_t>(n)});
            g.st32(kSlots + 4u * static_cast<uint32_t>(n), object);
            if (object != 0)
                continue;
            for (int32_t k = n - 1; k >= 4; --k) // free what was made, newest first
            {
                const uint32_t slot = kSlots + 4u * static_cast<uint32_t>(k);
                setReg(ctx, 4, g.ld32(slot));
                call(rdram, ctx, runtime, g.ld32(kFree));
                g.st32(slot, 0);
            }
            return fail(0x10);
        }
    }
    g.st32(openAt, g.ld32(openAt) + 1u);
    return ret(ctx, context);
}
} // namespace fn_002856a0

// ===== 0x2858A8 StreamReadNamedPointSet (was 002858a8_StreamReadNamedPointSet.cpp) =====
// 0x2858A8 StreamReadNamedPointSet(stream): reads a 0x28-byte header (0x24D518; anything short gives 0): a
// 0x20-byte name, a count (+0x20) and a value (+0x24); reads count 12-byte entries into a temporary buffer
// (RwEngineInstance malloc, hint 0x10102; on failure reports RwError 0x80000013 through 0x24A120 / 0x24A068 and gives
// 0) with 0x249EA8 (0 on failure, the buffer not freed), builds the set from them with 0x285DF8(count, value,
// entries), copies the name into its +0x18 (strncpy, 0x20), sets its type byte (+0) to 0xC and frees the buffer;
// returns the set.
#include "ps2x_decomp.h"
namespace fn_002858a8 {
PS2X_DECOMP(0x2858A8, StreamReadNamedPointSet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game's stack frame: the header is at its +0, the error at +0x30
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t stream = arg(ctx, 0);
    const uint32_t header = stackFrame.at(0);
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x28u}) != 0x28u)
        return ret(ctx, 0);
    const uint32_t count = g.ld32(header + 0x20u);
    const uint32_t bytes = count * 12u;
    const uint32_t entries = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {bytes, 0x10102u});
    if (entries == 0)
    {
        const uint32_t error = stackFrame.at(0x30);
        g.st32(error, 0x102);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, bytes}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x249EA8u, {stream, entries, bytes}) == 0)
        return ret(ctx, 0);
    const uint32_t set = call(rdram, ctx, runtime, 0x285DF8u, {count, g.ld32(header + 0x24u), entries});
    call(rdram, ctx, runtime, g.ld32(kEngine + 0xD0u), {set + 0x18u, header, 0x20u});
    g.st8(set, 0xC);
    call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {entries});
    return ret(ctx, set);
}
} // namespace fn_002858a8

// ===== 0x2859C0 SplineFindPosition (was 002859c0_SplineFindPosition.cpp) =====
// 0x2859C0 SplineFindPosition(spline, path, point, tangent, f12 where) (RenderWare RpSplineFindPosition): the point
// (and, when tangent is not 0, the unit tangent) at |where| along a B-spline (control point count +8, type +0xC,
// control points of 12 bytes from +0x38).
//   A closed spline (type 2) wraps where > 1 to its fraction (cvt.w.s, then the game's unsigned fix for a negative).
//   path 10 (smooth) uses where as it is; 11 (nice ends) eases it: 2t^2 up to 0.5, else -2t^2 - 1 + 4t; any other
//   path is an error (0x24A120(1) with code 0x102, set through 0x24A068) and gives 0.
//   where == 1 takes segment count - 4 and basis entry 255; else the segment is cvt.w.s((count - 3) * t) and the
//   entry cvt.w.s(its fraction * 256), the rest of that times 256 the blend between basis entries i and i + 1.
//   The point is P0 * B + P1 * A + P2 * C + P3 * D from the basis tables at gp-0x7798 (B), -0x779C (A), -0x77A0 (C),
//   -0x77A4 (D); the tangent the same from gp-0x7788, -0x778C, -0x7790, -0x7794, then normalised (0x24E998), and
//   {0, 1, 0} when its length is 0. Returns the point.
// PS2RECOMP-QUIRK: abs.s, c.lt.s / c.le.s / c.eq.s, cvt.w.s / cvt.s.w and float math through the upper_fpu helpers;
// f0 as the game leaves it.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_002859c0 {
PS2X_DECOMP(0x2859C0, SplineFindPosition, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the error record at +0
    const uint32_t spline = arg(ctx, 0), path = arg(ctx, 1), point = arg(ctx, 2), tangent = arg(ctx, 3);
    const uint32_t gp = reg(ctx, 28);
    auto ldf = [&](uint32_t a) { return fbits(g.ld32(a)); };
    auto stf = [&](uint32_t a, float v) { g.st32(a, std::bit_cast<uint32_t>(v)); };
    const uint32_t points = spline + 0x38u;
    const uint32_t count = g.ld32(spline + 8u);
    float t = abs_s(ctx->f[12]);

    if (g.ld32(spline + 0xCu) == 2u)
    {
        ctx->f[0] = 1.0f;
        if (lt_s(1.0f, t)) // a closed loop: keep the fraction
        {
            const int32_t whole = cvtws(t);
            if (whole >= 0)
                ctx->f[0] = cvtsw(whole);
            else
            {
                const uint32_t u = static_cast<uint32_t>(whole);
                const float half = cvtsw(static_cast<int32_t>((u & 1u) | (u >> 1)));
                ctx->f[0] = add_s(half, half);
            }
            t = sub_s(t, ctx->f[0]);
        }
    }
    if (path == 0xBu) // nice ends
    {
        if (le_s(t, 0.5f))
        {
            ctx->f[0] = add_s(t, t);
            t = mul_s(t, ctx->f[0]);
        }
        else
        {
            const float four = mul_s(t, 4.0f);
            ctx->f[0] = add_s(mul_s(t, mul_s(t, -2.0f)), -1.0f);
            t = add_s(ctx->f[0], four);
        }
    }
    else if (path != 0xAu)
    {
        ctx->f[12] = t;
        g.st32(stackFrame.at(0), 0x102u);
        g.st32(stackFrame.at(4), call(rdram, ctx, runtime, 0x24A120u, {1}));
        call(rdram, ctx, runtime, 0x24A068u, {stackFrame.at(0)});
        return ret(ctx, 0);
    }

    uint32_t segment = count - 4u, entry = 0xFFu;
    if (!eq_s(t, 1.0f))
    {
        const float along = mul_s(cvtsw(static_cast<int32_t>(count - 3u)), t);
        segment = static_cast<uint32_t>(cvtws(along));
        const float fraction = mul_s(sub_s(along, cvtsw(static_cast<int32_t>(segment))), 256.0f);
        entry = static_cast<uint32_t>(cvtws(fraction));
        t = sub_s(fraction, cvtsw(static_cast<int32_t>(entry)));
    }
    else
        t = 1.0f;
    ctx->f[12] = t;
    const uint32_t p0 = segment * 12u + points;

    // basis table weight: entry i blended toward entry i + 1 by t
    auto weight = [&](uint32_t table) {
        const uint32_t at = entry * 4u + g.ld32(gp - table);
        const float w = ldf(at);
        return add_s(w, mul_s(t, sub_s(ldf(at + 4u), w)));
    };
    // out = P0 * w0 + P1 * w1 + P2 * w2 + P3 * w3, stored as the game goes; f0 ends as the last product
    auto blend = [&](uint32_t out, float w0, float w1, float w2, float w3) {
        float x = mul_s(ldf(p0), w0);
        stf(out, x);
        float y = mul_s(ldf(p0 + 4u), w0);
        stf(out + 4u, y);
        float z = mul_s(ldf(p0 + 8u), w0);
        stf(out + 8u, z);
        const float ws[3] = {w1, w2, w3};
        for (uint32_t k = 0; k < 3u; ++k)
        {
            const uint32_t pk = p0 + 12u * (k + 1u);
            x = add_s(x, mul_s(ldf(pk), ws[k]));
            stf(out, x);
            y = add_s(y, mul_s(ldf(pk + 4u), ws[k]));
            stf(out + 4u, y);
            ctx->f[0] = mul_s(ldf(pk + 8u), ws[k]);
            z = add_s(z, ctx->f[0]);
            stf(out + 8u, z);
        }
    };

    {
        const float a = weight(0x779Cu), b = weight(0x7798u), c = weight(0x77A0u), d = weight(0x77A4u);
        blend(point, b, a, c, d);
    }
    if (tangent != 0)
    {
        const float a = weight(0x778Cu), b = weight(0x7788u), c = weight(0x7790u), d = weight(0x7794u);
        blend(tangent, b, a, c, d);
        setReg(ctx, 6, p0);
        setReg(ctx, 7, p0 + 0xCu);
        call(rdram, ctx, runtime, 0x24E998u, {tangent, tangent});
        ctx->f[1] = 0.0f;
        if (eq_s(ctx->f[0], 0.0f))
        {
            ctx->f[0] = 1.0f;
            stf(tangent + 8u, 0.0f);
            stf(tangent + 4u, 1.0f);
            stf(tangent, 0.0f);
        }
    }
    return ret(ctx, point);
}
} // namespace fn_002859c0

// ===== 0x285DF8 CreateTypedBlock (was 00285df8_CreateTypedBlock.cpp) =====
// 0x285DF8 CreateTypedBlock(count, kind, data): makes a block of kind 1 or 2 holding `count` 12-byte records copied
// from data. The header is (count + kind) * 12 + 0x44 bytes from the RenderWare allocator (*(0x730FC8 + 0x108),
// flags 0x3000C): +0 byte = 12, +8 = count + kind + 1, +0xC = kind, +0x10 = 0, +0x18 byte = 0; it is then set up
// by 0x2846F0(block, data) (0 = failed: the header is freed with *(0x730FC8 + 0x10C) and 0 returned). The records
// get their own count * 12 bytes (+0x14) and are copied with 0x1D7F70. Out of memory: error {0x102,
// 0x24A120(0x80000013, size)} is set with 0x24A068 and 0 returned; another kind sets {0x102, 0x24A120(1, kind)}.
#include "ps2x_decomp.h"
namespace fn_00285df8 {
PS2X_DECOMP(0x285DF8, CreateTypedBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the error records are built at +0x00 / +0x10 / +0x20 / +0x30
    const uint32_t count = arg(ctx, 0), kind = arg(ctx, 1), data = arg(ctx, 2);
    constexpr uint32_t kRw = 0x730FC8u, kNoMemory = 0x80000013u, kErrorCode = 0x102u;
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
    saveRegister(0x80, 18, true);
    saveRegister(0x70, 19, true);
    saveRegister(0x50, 21, true);
    saveRegister(0xA0, 16, true);
    saveRegister(0x90, 17, true);
    saveRegister(0x60, 20, true);
    saveRegister(0x40, 31, false);
    auto finish = [&](uint32_t value) {
        loadRegister(0xA0, 16, true);
        loadRegister(0x90, 17, true);
        loadRegister(0x80, 18, true);
        loadRegister(0x70, 19, true);
        loadRegister(0x60, 20, true);
        loadRegister(0x50, 21, true);
        loadRegister(0x40, 31, false);
        return ret(ctx, value);
    };

    // the error record {0x102, 0x24A120(code, value)} at the given frame offset, then 0x24A068(record)
    auto setError = [&](uint32_t at, uint32_t code, uint32_t value) {
        const uint32_t record = stackFrame.at(at);
        g.st32(record, kErrorCode);
        setReg(ctx, 4, code);
        setReg(ctx, 5, value);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return finish(0);
    };

    if (kind != 1 && kind != 2)
        return setError(0x20, 1, kind); // a1 / a2 still hold kind / data

    const uint32_t headerSize = (count + kind) * 12u + 0x44u;
    setReg(ctx, 4, headerSize);
    setReg(ctx, 5, 0x3000Cu);
    setReg(ctx, 6, 0x730000u); // what the game leaves in a2
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(kRw + 0x108u));
    if (block == 0)
        return setError(kind == 1 ? 0x00 : 0x10, kNoMemory, headerSize);

    g.st32(block + 8u, count + kind + 1u);
    g.st32(block + 0xCu, kind);
    g.st32(block + 0x10u, 0);
    g.st8(block + 0x18u, 0);
    g.st8(block + 0x0u, 12);
    setReg(ctx, 4, block);
    setReg(ctx, 5, data);
    if (call(rdram, ctx, runtime, 0x2846F0u) == 0)
    {
        setReg(ctx, 4, block);
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu));
        return finish(0);
    }
    g.st8(block + 0x0u, 12); // stored again after the set-up

    const uint32_t recordsSize = count * 12u;
    setReg(ctx, 4, recordsSize);
    setReg(ctx, 5, 0x3000Cu);
    const uint32_t records = call(rdram, ctx, runtime, g.ld32(kRw + 0x108u));
    g.st32(block + 0x14u, records);
    if (records == 0)
    {
        setReg(ctx, 4, block);
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu));
        return setError(0x30, kNoMemory, recordsSize);
    }
    setReg(ctx, 4, records);
    setReg(ctx, 5, data);
    setReg(ctx, 6, recordsSize);
    call(rdram, ctx, runtime, 0x1D7F70u);
    return finish(block);
}
} // namespace fn_00285df8

// ===== 0x286008 Register225798Type102 (was 00286008_Register225798Type102.cpp) =====
// 0x286008 Register225798Type102(): 0x225798(0, 0x102, 0x2856A0, 0x286128); returns 1 unless that gives a negative
// number.
#include "ps2x_decomp.h"
namespace fn_00286008 {
PS2X_DECOMP(0x286008, Register225798Type102, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x225798u, {0, 0x102u, 0x2856A0u, 0x286128u});
    return ret(ctx, static_cast<int64_t>(reg64(ctx, 2)) < 0 ? 0u : 1u);
}
} // namespace fn_00286008

// ===== 0x286040 FreeTwoBuffersAndSelf (was 00286040_FreeTwoBuffersAndSelf.cpp) =====
// 0x286040 FreeTwoBuffersAndSelf(obj): frees obj's buffers at +0x14 and +0x10 with RwFree (each only when set,
// clearing it), then obj itself. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00286040 {
PS2X_DECOMP(0x286040, FreeTwoBuffersAndSelf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    for (const uint32_t offset : {0x14u, 0x10u})
    {
        const uint32_t buffer = g.ld32(obj + offset);
        setReg(ctx, 4, buffer);
        setReg(ctx, 3, rw_engine::kGlobals);
        if (buffer == 0)
            continue;
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree);
        g.st32(obj + offset, 0);
    }
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree, {obj});
    ret(ctx, 1);
}
} // namespace fn_00286040

// ===== 0x2860B8 ModeOffset (was 002860b8_ModeOffset.cpp) =====
// 0x2860B8 ModeOffset(obj): obj's +8 - 2 for mode (+0xC) 1, +8 - 3 for mode 2; any other mode reports error 0x102
// (code 1 via 0x24A120, the error block on the stack to 0x24A068) and returns 0.
#include "ps2x_decomp.h"
namespace fn_002860b8 {
PS2X_DECOMP(0x2860B8, ModeOffset, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t mode = g.ld32(obj + 0xCu);
    setReg(ctx, 3, mode);
    if (mode == 1)
        return ret(ctx, g.ld32(obj + 8u) - 2u);
    if (mode == 2)
        return ret(ctx, g.ld32(obj + 8u) - 3u);
    const uint32_t error = stackFrame.at(0);
    g.st32(error, 0x102u);
    setReg(ctx, 2, 0x102u);
    call(rdram, ctx, runtime, 0x24A120u, {1});
    g.st32(error + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {error});
    return ret(ctx, 0);
}
} // namespace fn_002860b8

// ===== 0x286128 ReleaseShapeBuffers (was 00286128_ReleaseShapeBuffers.cpp) =====
// Placeholder with no code (decomp cleanup thread, 2026-11-19): this address was written twice, by batch 0560 here and
// earlier in 00286128_ReleaseSharedBuffers.cpp, which stays. Both registered the same address. The removed copy is in
// decomp/removed/00286128_ReleaseShapeBuffers.cpp. The file stays only because BATCHES.txt is append only and a 0560 line names it.
namespace fn_00286128 {
} // namespace fn_00286128

// ===== 0x286128 ReleaseSharedBuffers (was 00286128_ReleaseSharedBuffers.cpp) =====
// 0x286128 ReleaseSharedBuffers(x) (reached through a pointer; its funcs2 entry 0x286120 starts with a dead
// epilogue): one user less at gp - 0x705C; when that reaches 0 the seven buffers at 0x7063A8 down to 0x706390 and
// the one at gp - 0x77A4 are freed (RwEngineInstance +0x10C) and cleared, in the game's order (each next pointer is
// loaded before the one just freed is cleared). Returns x.
#include "ps2x_decomp.h"
namespace fn_00286128 {
PS2X_DECOMP(0x286128, ReleaseSharedBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFree = 0x7310D4u; // RwEngineInstance (0x730FC8) +0x10C
    const uint32_t x = arg(ctx, 0), gp = reg(ctx, 28);
    const uint32_t users = g.ld32(gp - 0x705Cu) - 1u;
    g.st32(gp - 0x705Cu, users);
    if (users != 0)
        return ret(ctx, x);
    auto release = [&](uint32_t buffer) { call(rdram, ctx, runtime, g.ld32(kFree), {buffer}); };
    release(g.ld32(0x7063A8u));
    g.st32(0x7063A8u, 0);
    release(g.ld32(0x7063A4u));
    for (uint32_t at = 0x7063A0u; at >= 0x706394u; at -= 4u)
    {
        const uint32_t buffer = g.ld32(at);
        g.st32(at + 4u, 0);
        release(buffer);
    }
    g.st32(0x706394u, 0);
    release(g.ld32(0x706390u));
    g.st32(0x706390u, 0);
    release(g.ld32(gp - 0x77A4u));
    g.st32(gp - 0x77A4u, 0);
    return ret(ctx, x);
}
} // namespace fn_00286128

// ===== 0x286208 CopyUserDataArray286208 (was 00286208_CopyUserDataArray286208.cpp) =====
// 0x286208 CopyUserDataArray286208(dst, src) (RenderWare user data array copy): type (+4) and count (+8) copied;
// a source name (+0) is duplicated (strlen hook, RwMalloc hint 0x30002, strcpy hook; dst's name is cleared first,
// and left as it was when the source has none). With data (+0xC) a block of count * element size (0x2870E0(type))
// is allocated (hint 0x3011F): type 3 (strings) duplicates each string (NULL stays NULL), other types memcpy
// (0x1D7F70). v0 is left as the game leaves it.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00286208 {
PS2X_DECOMP(0x286208, CopyUserDataArray286208, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x70);
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1), gl = rw_engine::kGlobals;
    const auto duplicate = [&](uint32_t to, uint32_t from) { // *to = a copy of the string at *from
        const uint32_t length = call(rdram, ctx, runtime, g.ld32(gl + 0xF4u), {g.ld32(from)});
        const uint32_t copy = call(rdram, ctx, runtime, g.ld32(gl + 0x108u), {length + 1u, 0x30002u});
        g.st32(to, copy);
        if (copy != 0)
            call(rdram, ctx, runtime, g.ld32(gl + 0xCCu), {copy, g.ld32(from)});
    };
    g.st32(dst + 4u, g.ld32(src + 4u));
    g.st32(dst + 8u, g.ld32(src + 8u));
    if (g.ld32(src) != 0)
    {
        g.st32(dst, 0);
        if (g.ld32(src) != 0)
            duplicate(dst, src);
    }
    if (g.ld32(src + 0xCu) == 0)
        return ret(ctx, 0);
    const uint32_t elementSize = call(rdram, ctx, runtime, 0x2870E0u, {g.ld32(dst + 4u)});
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(dst + 8u))) * static_cast<int32_t>(elementSize);
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product))); // mult: LO / HI
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(product >> 32)));
    const uint32_t bytes = static_cast<uint32_t>(product);
    const uint32_t mallocHook = g.ld32(gl + 0x108u);
    const uint32_t data = call(rdram, ctx, runtime, mallocHook, {bytes, 0x3011Fu, mallocHook}); // the game's jalr a2
    setReg(ctx, 6, data); // daddu a2, v0: the string loop's calls see it
    g.st32(dst + 0xCu, data);
    if (g.ld32(dst + 4u) != 3u)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x1D7F70u, {data, g.ld32(src + 0xCu), bytes});
        return ret(ctx, r);
    }
    const int32_t count = static_cast<int32_t>(g.ld32(dst + 8u));
    setReg(ctx, 4, g.ld32(src + 0xCu));
    if (count <= 0)
        return ret(ctx, static_cast<uint32_t>(count));
    uint32_t from = g.ld32(src + 0xCu), to = data;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(dst + 8u)); ++i, to += 4u, from += 4u)
    {
        g.st32(to, 0);
        if (g.ld32(from) != 0)
            duplicate(to, from);
    }
    return ret(ctx, 0);
}
} // namespace fn_00286208

// ===== 0x2863B0 StreamReadEntry16 (was 002863b0_StreamReadEntry16.cpp) =====
// 0x2863B0 StreamReadEntry16(entry, stream): reads what 0x2865E0 writes into a 0x10-byte entry {name, kind, n,
// list}: the name's length (0x249EF8, 4 bytes) and, when above 0, the name into a new block (RwEngineInstance
// malloc +0x108, hint 0x3011F; 0x24D518), then kind and n; kind 1: n words read as they are (0x249EF8), kind 2: n
// words converted (0x249EA8), both into a new n * 4 block at +0xC; kind 3: n string pointers at +0xC, each string
// read like the name (0 for an empty one). Returns the stream, or 0 when a read or an allocation fails or for any
// other kind.
#include "ps2x_decomp.h"
namespace fn_002863b0 {
PS2X_DECOMP(0x2863B0, StreamReadEntry16, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: lengths are read into its +0
    constexpr uint32_t kMalloc = 0x7310D0u; // RwEngineInstance +0x108
    const uint32_t entry = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t lengthAt = stackFrame.at(0);
    auto allocate = [&](uint32_t bytes) {
        setReg(ctx, 3, 0x730000u);
        return call(rdram, ctx, runtime, g.ld32(kMalloc), {bytes, 0x3011Fu});
    };
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, lengthAt, 4}) == 0)
        return ret(ctx, 0);
    if (static_cast<int32_t>(g.ld32(lengthAt)) > 0)
    {
        const uint32_t name = allocate(g.ld32(lengthAt));
        g.st32(entry, name);
        if (name == 0 || call(rdram, ctx, runtime, 0x24D518u, {stream, name, g.ld32(lengthAt)}) == 0)
            return ret(ctx, 0);
    }
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, entry + 4u, 4}) == 0 ||
        call(rdram, ctx, runtime, 0x249EF8u, {stream, entry + 8u, 4}) == 0)
        return ret(ctx, 0);
    const uint32_t kind = g.ld32(entry + 4u);
    if (kind == 1 || kind == 2)
    {
        const uint32_t words = allocate(g.ld32(entry + 8u) << 2);
        g.st32(entry + 0xCu, words);
        if (words == 0)
            return ret(ctx, 0);
        const uint32_t reader = kind == 1 ? 0x249EF8u : 0x249EA8u;
        return ret(ctx, call(rdram, ctx, runtime, reader, {stream, words, g.ld32(entry + 8u) << 2}) != 0 ? stream : 0);
    }
    if (kind != 3)
        return ret(ctx, 0);
    const uint32_t list = allocate(g.ld32(entry + 8u) << 2);
    g.st32(entry + 0xCu, list);
    if (list == 0)
        return ret(ctx, 0);
    for (int32_t j = 0; j < static_cast<int32_t>(g.ld32(entry + 8u)); ++j)
    {
        const uint32_t slot = list + static_cast<uint32_t>(j) * 4u;
        if (call(rdram, ctx, runtime, 0x249EF8u, {stream, lengthAt, 4}) == 0)
            return ret(ctx, 0);
        if (static_cast<int32_t>(g.ld32(lengthAt)) <= 0)
        {
            g.st32(slot, 0);
            continue;
        }
        const uint32_t text = allocate(g.ld32(lengthAt));
        g.st32(slot, text);
        if (text == 0 || call(rdram, ctx, runtime, 0x24D518u, {stream, text, g.ld32(lengthAt)}) == 0)
            return ret(ctx, 0);
    }
    return ret(ctx, stream);
}
} // namespace fn_002863b0

// ===== 0x2865E0 UserDataEntryStreamWrite (was 002865e0_UserDataEntryStreamWrite.cpp) =====
// 0x2865E0 UserDataEntryStreamWrite(entry, stream): writes one user-data entry ({name +0, format +4, count +8,
// data +0xC}): the name's size with its 0 (strlen through RwEngineInstance +0xF4, 0 for no name; 0x249E08 from the
// stack) and the name itself when that is above 0 (RwStreamWrite 0x24D6A8), the format and the count (0x249E08),
// then the data: ints (format 1, 0x249E08) or reals (format 2, 0x249D70), count * 4 bytes, or strings (format 3:
// per string its size the same way, and the string when the size is above 0). Returns the stream, or 0 when a write
// fails or the format is none of those.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002865e0 {
PS2X_DECOMP(0x2865E0, UserDataEntryStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: each size goes out from +0
    const uint32_t entry = arg(ctx, 0), stream = arg(ctx, 1);
    constexpr uint32_t kStrlen = 0x7310BCu; // RwEngineInstance (0x730FC8) +0xF4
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x50, 17}, {0x30, 19}, {0x60, 16}, {0x40, 18}, {0x20, 20}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x10, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x10, 31, false);
        return ret(ctx, value);
    };

    // a string: its size (with the 0; 0 when there is none), then the string when the size is above 0
    const uint32_t sizeAt = stackFrame.at(0);
    auto writeString = [&](uint32_t text) {
        g.st32(sizeAt, text != 0 ? call(rdram, ctx, runtime, g.ld32(kStrlen), {text}) + 1u : 0u);
        if (call(rdram, ctx, runtime, 0x249E08u, {stream, sizeAt, 4u}) == 0)
            return false;
        const uint32_t size = g.ld32(sizeAt);
        setReg(ctx, 6, size);
        if (static_cast<int32_t>(size) <= 0)
            return true;
        return call(rdram, ctx, runtime, 0x24D6A8u, {stream, text, size}) != 0;
    };
    if (!writeString(g.ld32(entry)))
        return finish(0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, entry + 4u, 4u}) == 0)
        return finish(0);
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, entry + 8u, 4u}) == 0)
        return finish(0);

    switch (g.ld32(entry + 4u))
    {
    case 1: // ints
        return finish(call(rdram, ctx, runtime, 0x249E08u, {stream, g.ld32(entry + 0xCu), g.ld32(entry + 8u) << 2}) != 0
                          ? stream : 0);
    case 2: // reals
        return finish(call(rdram, ctx, runtime, 0x249D70u, {stream, g.ld32(entry + 0xCu), g.ld32(entry + 8u) << 2}) != 0
                          ? stream : 0);
    case 3: // strings
    {
        const uint32_t strings = g.ld32(entry + 0xCu);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(entry + 8u)); ++i)
            if (!writeString(g.ld32(strings + 4u * static_cast<uint32_t>(i))))
                return finish(0);
        return finish(stream);
    }
    default:
        return finish(0);
    }
}
} // namespace fn_002865e0

// ===== 0x2867C0 CopyTrackList2867C0 (was 002867c0_CopyTrackList2867C0.cpp) =====
// 0x2867C0 CopyTrackList2867C0(dst, src): frees dst's list (+0 count, +4 an array of 16-byte entries {+0 block,
// +4 type, +8 count, +0xC block}; a type-3 entry also owns its +8 blocks listed at +0xC) and the array, then gives
// dst src's count, a new array (RwMalloc, count * 16, hint 0x3011F) and copies each entry with 0x286208. The
// entries' +0xC blocks are freed for every type; only +0 and +0xC are cleared after their free, as in the game.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_002867c0 {
PS2X_DECOMP(0x2867C0, CopyTrackList2867C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    Frame frame(ctx, 0xA0);
    const int saved[] = {19, 23, 16, 17, 18, 20, 21, 22, 30};
    const uint32_t at[] = {0x60, 0x20, 0x90, 0x80, 0x70, 0x50, 0x40, 0x30, 0x10};
    for (int i = 0; i < 9; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto rwFree = [&](uint32_t block) { return call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {block}); };
    uint32_t v0 = 0; // what v0 holds when the function returns early
    if (g.ld32(dst + 4u) != 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(dst)); ++i)
        {
            const uint32_t entry = g.ld32(dst + 4u) + 16u * static_cast<uint32_t>(i);
            if (g.ld32(entry) != 0)
            {
                rwFree(g.ld32(entry));
                g.st32(entry, 0);
            }
            if (g.ld32(entry + 4u) == 3)
            {
                uint32_t block = g.ld32(entry + 0xCu);
                for (int32_t j = 0; j < static_cast<int32_t>(g.ld32(entry + 8u)); ++j, block += 4u)
                    if (g.ld32(block) != 0)
                        rwFree(g.ld32(block));
            }
            if (g.ld32(entry + 0xCu) != 0)
            {
                rwFree(g.ld32(entry + 0xCu));
                g.st32(entry + 0xCu, 0);
            }
        }
        v0 = rwFree(g.ld32(dst + 4u));
    }
    g.st32(dst, 0);
    g.st32(dst + 4u, 0);
    const int32_t count = static_cast<int32_t>(g.ld32(src));
    g.st32(dst, static_cast<uint32_t>(count));
    if (count <= 0)
        return ret(ctx, v0);
    const uint32_t array =
        call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {static_cast<uint32_t>(count) << 4, 0x3011Fu});
    g.st32(dst + 4u, array);
    if (static_cast<int32_t>(g.ld32(dst)) <= 0)
        return ret(ctx, array);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(dst)); ++i)
        call(rdram, ctx, runtime, 0x286208u,
             {g.ld32(dst + 4u) + 16u * static_cast<uint32_t>(i), g.ld32(src + 4u) + 16u * static_cast<uint32_t>(i)});
    return ret(ctx, 0);
}
} // namespace fn_002867c0

// ===== 0x286970 UserDataArrayStreamSize (was 00286970_UserDataArrayStreamSize.cpp) =====
// 0x286970 UserDataArrayStreamSize(array): the bytes UserDataArrayStreamWrite (0x2873A8) writes for the array
// ({count +0, entries +4, 16 bytes each}): per entry in use (format +4 not 0) 4 for its name's size plus the name
// with its 0 (strlen through RwEngineInstance +0xF4) when it has one, 8 for format and count, then count * 4 for
// ints (1) or reals (2), or per string 4 plus the string with its 0 when there is one (3). Any total above 0 gets 4
// more (the number of entries). 0 for no array. (The loop runs while the index is below the count the game last
// read, which a callee could have changed in a1 / a2: the registers are kept as the game has them.)
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_00286970 {
PS2X_DECOMP(0x286970, UserDataArrayStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame (only its register saves)
    const uint32_t array = arg(ctx, 0);
    constexpr uint32_t kStrlen = 0x7310BCu; // RwEngineInstance (0x730FC8) +0xF4
    // the game's prologue saves (sq / sd into its frame) and epilogue loads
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x40, 21}, {0x30, 22}, {0x90, 16}, {0x80, 17}, {0x70, 18},
                                                             {0x60, 19}, {0x50, 20}, {0x20, 23}, {0x10, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x00, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x00, 31, false);
        return ret(ctx, value);
    };
    auto strlen = [&](uint32_t text) { return call(rdram, ctx, runtime, g.ld32(kStrlen), {text}); };

    uint32_t total = 0;
    if (array == 0)
        return finish(0);
    setReg(ctx, 6, g.ld32(array));
    if (static_cast<int32_t>(reg(ctx, 6)) <= 0)
        return finish(0);
    for (uint32_t i = 0;; ++i)
    {
        setReg(ctx, 5, i);
        const uint32_t entry = (i << 4) + g.ld32(array + 4u);
        if (g.ld32(entry + 4u) != 0)
        {
            uint32_t size = 0;
            if (entry != 0)
            {
                const uint32_t name = g.ld32(entry);
                size = name != 0 ? strlen(name) + 5u : 4u;
                size += 8u;
                switch (g.ld32(entry + 4u))
                {
                case 1: // ints
                case 2: // reals
                    size += g.ld32(entry + 8u) << 2;
                    break;
                case 3: // strings
                {
                    const uint32_t strings = g.ld32(entry + 0xCu);
                    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(entry + 8u)); ++k)
                    {
                        const uint32_t text = g.ld32(strings + 4u * static_cast<uint32_t>(k));
                        size += 4u;
                        if (text != 0)
                            size += strlen(text) + 1u;
                    }
                    break;
                }
                default:
                    break;
                }
            }
            setReg(ctx, 6, g.ld32(array));
            total += size;
        }
        if (!(static_cast<int32_t>(i + 1u) < static_cast<int32_t>(reg(ctx, 6))))
            break;
    }
    return finish(static_cast<int32_t>(total) < 1 ? total : total + 4u);
}
} // namespace fn_00286970

// ===== 0x286B08 RegisterShapeTypeHandlers (was 00286b08_RegisterShapeTypeHandlers.cpp) =====
// 0x286B08 RegisterShapeTypeHandlers (): registers the handler tables of type 0x11F with fourteen subsystems, alternately (8, 0x11F, 0x287150,
// 0x287168, 0x2872B8) and (0x11F, 0x2872E8, 0x2873A8, 0x287520) style, after 0x225798(0, 0x11F, 0x287120, 0x287138);
// each id is kept at gp-0x776C .. gp-0x7738. Stops with 0 at the first negative id (the 4th and 5th steps check the
// 2nd and 3rd ids again instead of their own); returns 1 when the last one is >= 0 (funcs2 starts it 4 words early)
#include "decomp_d.h"
namespace fn_00286b08 {
PS2X_DECOMP(0x286B08, RegisterShapeTypeHandlers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const auto result = [&]() { return static_cast<int64_t>(reg64(ctx, 2)); };
    const auto slot = [](uint32_t off) { return 0x6BB070u - off; };
    jal(rdram, ctx, runtime, 0x225798u, {0, 0x11F, 0x287120u, 0x287138u});
    if (result() < 0)
    {
        ret(ctx, 0);
        return;
    }
    // the two argument styles
    const auto withEight = [&](uint32_t fn) { jal(rdram, ctx, runtime, fn, {8, 0x11F, 0x287150u, 0x287168u, 0x2872B8u}); };
    const auto withTables = [&](uint32_t fn) { jal(rdram, ctx, runtime, fn, {0x11F, 0x2872E8u, 0x2873A8u, 0x287520u}); };
    struct Step { uint32_t fn; bool eight; uint32_t keep; uint32_t check; };
    static const Step kSteps[] = {
        {0x256C90u, true, 0x776C, 0}, {0x256CD8u, false, 0x7768, 0}, {0x25B7A8u, true, 0x7764, 0x776C}, {0x25B7F0u, false, 0x7760, 0x7768},
        {0x226890u, true, 0x775C, 0}, {0x222E58u, false, 0x7758, 0}, {0x2251C0u, true, 0x7754, 0}, {0x303218u, false, 0x7750, 0},
        {0x2575C8u, true, 0x774C, 0}, {0x257610u, false, 0x7748, 0}, {0x257E00u, true, 0x7744, 0}, {0x257E48u, false, 0x7740, 0},
        {0x22B1E8u, true, 0x773C, 0}};
    for (const Step &step : kSteps)
    {
        if (step.eight)
            withEight(step.fn);
        else
            withTables(step.fn);
        g.st32(slot(step.keep), static_cast<uint32_t>(reg64(ctx, 2)));
        const bool failed = step.check != 0 ? static_cast<int32_t>(g.ld32(slot(step.check))) < 0 : result() < 0;
        if (failed)
        {
            ret(ctx, 0);
            return;
        }
    }
    withTables(0x223240u);
    g.st32(slot(0x7738), static_cast<uint32_t>(reg64(ctx, 2)));
    ret(ctx, result() < 0 ? 0 : 1);
}
} // namespace fn_00286b08

// ===== 0x286D58 GetTableEntry16_286D58 (was 00286d58_GetTableEntry16_286D58.cpp) =====
// 0x286D58 GetTableEntry16_286D58(base, i): with t = base + the offset held at gp-0x776C: the address of 16-byte
// entry i of the array at t+4 when i < the count t+0 (signed), else 0.
#include "ps2x_decomp.h"
namespace fn_00286d58 {
PS2X_DECOMP(0x286D58, GetTableEntry16_286D58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t t = arg(ctx, 0) + g.ld32(gp - 0x776C);
    if (!(static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(sext(g.ld32(t)))))
        return ret(ctx, 0);
    ret(ctx, g.ld32(t + 4) + (arg(ctx, 1) << 4));
}
} // namespace fn_00286d58

// ===== 0x286D88 CountUsedPluginEntries_286D88 (was 00286d88_CountUsedPluginEntries_286D88.cpp) =====
// 0x286D88 CountUsedPluginEntries(object): how many of the object's plugin entries (plugin at object + the offset at
// gp - 0x776C: count +0, 16-byte entries at +4) have their +0x0C word set. (The game's loop is unrolled four times.)
#include "ps2x_decomp.h"
namespace fn_00286d88 {
PS2X_DECOMP(0x286D88, CountUsedPluginEntries_286D88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plugin = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x776Cu);
    const int32_t count = static_cast<int32_t>(g.ld32(plugin));
    uint32_t used = 0;
    if (count > 0)
    {
        const uint32_t entries = g.ld32(plugin + 4u);
        for (int32_t i = 0; i < count; ++i)
            if (g.ld32(entries + 0x0Cu + static_cast<uint32_t>(i) * 16u) != 0)
                ++used;
    }
    setReg(ctx, 3, used);
    return ret(ctx, used);
}
} // namespace fn_00286d88

// ===== 0x286E60 GetTableEntry16_286E60 (was 00286e60_GetTableEntry16_286E60.cpp) =====
// 0x286E60 GetTableEntry16_286E60(base, i): with t = base + the offset held at gp-0x775C: the address of 16-byte
// entry i of the array at t+4 when i < the count t+0 (signed), else 0.
#include "ps2x_decomp.h"
namespace fn_00286e60 {
PS2X_DECOMP(0x286E60, GetTableEntry16_286E60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t t = arg(ctx, 0) + g.ld32(gp - 0x775C);
    if (!(static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(sext(g.ld32(t)))))
        return ret(ctx, 0);
    ret(ctx, g.ld32(t + 4) + (arg(ctx, 1) << 4));
}
} // namespace fn_00286e60

// ===== 0x286E90 CountUsedPluginEntries_286E90 (was 00286e90_CountUsedPluginEntries_286E90.cpp) =====
// 0x286E90 CountUsedPluginEntries(object): how many of the object's plugin entries (plugin at object + the offset at
// gp - 0x775C: count +0, 16-byte entries at +4) have their +0x0C word set. (The game's loop is unrolled four times.)
#include "ps2x_decomp.h"
namespace fn_00286e90 {
PS2X_DECOMP(0x286E90, CountUsedPluginEntries_286E90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plugin = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x775Cu);
    const int32_t count = static_cast<int32_t>(g.ld32(plugin));
    uint32_t used = 0;
    if (count > 0)
    {
        const uint32_t entries = g.ld32(plugin + 4u);
        for (int32_t i = 0; i < count; ++i)
            if (g.ld32(entries + 0x0Cu + static_cast<uint32_t>(i) * 16u) != 0)
                ++used;
    }
    setReg(ctx, 3, used);
    return ret(ctx, used);
}
} // namespace fn_00286e90

// ===== 0x286F78 GetTableEntry16_286F78 (was 00286f78_GetTableEntry16_286F78.cpp) =====
// 0x286F78 GetTableEntry16_286F78(base, i): with t = base + the offset held at gp-0x7744: the address of 16-byte
// entry i of the array at t+4 when i < the count t+0 (signed), else 0.
#include "ps2x_decomp.h"
namespace fn_00286f78 {
PS2X_DECOMP(0x286F78, GetTableEntry16_286F78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t t = arg(ctx, 0) + g.ld32(gp - 0x7744);
    if (!(static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(sext(g.ld32(t)))))
        return ret(ctx, 0);
    ret(ctx, g.ld32(t + 4) + (arg(ctx, 1) << 4));
}
} // namespace fn_00286f78

// ===== 0x286FA8 CountUsedPluginEntries_286FA8 (was 00286fa8_CountUsedPluginEntries_286FA8.cpp) =====
// 0x286FA8 CountUsedPluginEntries(object): how many of the object's plugin entries (plugin at object + the offset at
// gp - 0x7744: count +0, 16-byte entries at +4) have their +0x0C word set. (The game's loop is unrolled four times.)
#include "ps2x_decomp.h"
namespace fn_00286fa8 {
PS2X_DECOMP(0x286FA8, CountUsedPluginEntries_286FA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t plugin = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7744u);
    const int32_t count = static_cast<int32_t>(g.ld32(plugin));
    uint32_t used = 0;
    if (count > 0)
    {
        const uint32_t entries = g.ld32(plugin + 4u);
        for (int32_t i = 0; i < count; ++i)
            if (g.ld32(entries + 0x0Cu + static_cast<uint32_t>(i) * 16u) != 0)
                ++used;
    }
    setReg(ctx, 3, used);
    return ret(ctx, used);
}
} // namespace fn_00286fa8

// ===== 0x287080 GetField0_287080 (was 00287080_GetField0_287080.cpp) =====
// 0x287080 GetField0_287080(obj): the word at +0x0.
#include "ps2x_decomp.h"
namespace fn_00287080 {
PS2X_DECOMP(0x287080, GetField0_287080, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x0));
}
} // namespace fn_00287080

// ===== 0x287088 GetField4_287088 (was 00287088_GetField4_287088.cpp) =====
// 0x287088 GetField4_287088(obj): the word at +4 of the object.
#include "ps2x_decomp.h"
namespace fn_00287088 {
PS2X_DECOMP(0x287088, GetField4_287088, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 4));
}
} // namespace fn_00287088

// ===== 0x287090 GetArrayEntry_287090 (was 00287090_GetArrayEntry_287090.cpp) =====
// 0x287090 GetArrayEntry(object, index): the index-th word of the object's array (pointer at +0x0C).
#include "ps2x_decomp.h"
namespace fn_00287090 {
PS2X_DECOMP(0x287090, GetArrayEntry_287090, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = (arg(ctx, 1) << 2) + g.ld32(arg(ctx, 0) + 0x0Cu);
    setReg(ctx, 5, entry);
    return ret(ctx, g.ld32(entry));
}
} // namespace fn_00287090

// ===== 0x2870B0 GetArrayEntry_2870B0 (was 002870b0_GetArrayEntry_2870B0.cpp) =====
// 0x2870B0 GetArrayEntry(object, index): the index-th word of the object's array (pointer at +0x0C).
#include "ps2x_decomp.h"
namespace fn_002870b0 {
PS2X_DECOMP(0x2870B0, GetArrayEntry_2870B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = (arg(ctx, 1) << 2) + g.ld32(arg(ctx, 0) + 0x0Cu);
    setReg(ctx, 5, entry);
    return ret(ctx, g.ld32(entry));
}
} // namespace fn_002870b0

// ===== 0x2870E0 FourForModes1To3 (was 002870e0_FourForModes1To3.cpp) =====
// 0x2870E0 FourForModes1To3(mode): 4 for modes 1, 2 and 3, else 0.
#include "ps2x_decomp.h"
namespace fn_002870e0 {
PS2X_DECOMP(0x2870E0, FourForModes1To3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint64_t mode = reg64(ctx, 4);
    return ret(ctx, (mode == 1 || mode == 2 || mode == 3) ? 4u : 0u);
}
} // namespace fn_002870e0

// ===== 0x287120 IncrementCountGp7054 (was 00287120_IncrementCountGp7054.cpp) =====
// 0x287120 IncrementCountGp7054(object): adds 1 to the global count at gp - 0x7054; returns object.
#include "ps2x_decomp.h"
namespace fn_00287120 {
PS2X_DECOMP(0x287120, IncrementCountGp7054, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t counter = reg(ctx, 28) - 0x7054u;
    const uint32_t count = g.ld32(counter) + static_cast<uint32_t>(1);
    setReg(ctx, 3, count);
    g.st32(counter, count);
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00287120

// ===== 0x287138 DecrementCountGp7054 (was 00287138_DecrementCountGp7054.cpp) =====
// 0x287138 DecrementCountGp7054(object): adds -1 to the global count at gp - 0x7054; returns object.
#include "ps2x_decomp.h"
namespace fn_00287138 {
PS2X_DECOMP(0x287138, DecrementCountGp7054, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t counter = reg(ctx, 28) - 0x7054u;
    const uint32_t count = g.ld32(counter) + static_cast<uint32_t>(-1);
    setReg(ctx, 3, count);
    g.st32(counter, count);
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
} // namespace fn_00287138

// ===== 0x287150 ClearPairAtOffset (was 00287150_ClearPairAtOffset.cpp) =====
// 0x287150 ClearPairAtOffset(object, offset): zeroes the two words at object + offset; returns object.
#include "ps2x_decomp.h"
namespace fn_00287150 {
PS2X_DECOMP(0x287150, ClearPairAtOffset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t pair = reg(ctx, 2) + arg(ctx, 1);
    setReg(ctx, 5, pair);
    g.st32(pair + 4u, 0);
    g.st32(pair, 0);
    return retVoid(ctx);
}
} // namespace fn_00287150

// ===== 0x287168 DestroyEntryArray16 (was 00287168_DestroyEntryArray16.cpp) =====
// 0x287168 DestroyEntryArray16(object, offset) (plugin destructor): the object's {count, entries} pair at +offset
// holds 0x10-byte entries {data, kind, n, list}. For each entry: data is freed (and cleared) when set; for kind 3
// each of the n words in list is freed when set; list is freed (and cleared) when set. Then the entry array is
// freed (even when 0) and the pair cleared. All frees go through RwEngineInstance +0x10C. Returns the object.
#include "ps2x_decomp.h"
namespace fn_00287168 {
PS2X_DECOMP(0x287168, DestroyEntryArray16, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kFree = 0x7310D4u; // RwEngineInstance +0x10C
    const uint32_t object = arg(ctx, 0), pair = object + arg(ctx, 1);
    auto release = [&](uint32_t p) { call(rdram, ctx, runtime, g.ld32(kFree), {p}); };
    if (g.ld32(pair + 4u) != 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(pair)); ++i)
        {
            const uint32_t entry = g.ld32(pair + 4u) + static_cast<uint32_t>(i) * 0x10u;
            if (g.ld32(entry) != 0)
            {
                release(g.ld32(entry));
                g.st32(entry, 0);
            }
            if (g.ld32(entry + 4u) == 3)
            {
                const uint32_t list = g.ld32(entry + 0xCu);
                for (int32_t j = 0; j < static_cast<int32_t>(g.ld32(entry + 8u)); ++j)
                {
                    const uint32_t p = g.ld32(list + static_cast<uint32_t>(j) * 4u);
                    if (p != 0)
                        release(p);
                }
            }
            if (g.ld32(entry + 0xCu) != 0)
            {
                release(g.ld32(entry + 0xCu));
                g.st32(entry + 0xCu, 0);
            }
        }
        release(g.ld32(pair + 4u));
    }
    g.st32(pair, 0);
    g.st32(pair + 4u, 0);
    return ret(ctx, object);
}
} // namespace fn_00287168

// ===== 0x2872B8 CopyPluginData2867C0 (was 002872b8_CopyPluginData2867C0.cpp) =====
// 0x2872B8 CopyPluginData2867C0(dst, src, offset) (RenderWare plugin copy): 0x2867C0(dst+offset, src+offset);
// returns dst.
#include "ps2x_decomp.h"
namespace fn_002872b8 {
PS2X_DECOMP(0x2872B8, CopyPluginData2867C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t dst = reg64(ctx, 4);
    const uint32_t offset = arg(ctx, 2);
    setReg(ctx, 5, arg(ctx, 1) + offset);
    setReg(ctx, 4, static_cast<uint32_t>(dst) + offset);
    call(rdram, ctx, runtime, 0x2867C0u);
    setReg64(ctx, 2, dst);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002872b8

// ===== 0x2872E8 PluginStreamReadList (was 002872e8_PluginStreamReadList.cpp) =====
// 0x2872E8 PluginStreamReadList(stream, length, object, offset): RenderWare plugin "read" callback: reads the entry
// count (4 bytes, 0x249EF8 RwStreamRead) into the plugin (object + offset: +0 count, +4 16-byte entries allocated
// with RwEngineInstance malloc 0x7310D0, hint 0x3011F) and reads each entry (0x2863B0(entry, stream), which returns the
// stream to go on with). Returns stream (also when the read fails; no plugin: nothing is read).
#include "ps2x_decomp.h"
namespace fn_002872e8 {
PS2X_DECOMP(0x2872E8, PluginStreamReadList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: the count is read into its +0
    const uint32_t stream = arg(ctx, 0);
    const uint32_t plugin = arg(ctx, 2) + arg(ctx, 3);
    if (plugin == 0)
        return ret(ctx, stream);
    if (call(rdram, ctx, runtime, 0x249EF8u, {stream, stackFrame.at(0), 4}) == 0)
        return ret(ctx, stream);
    const uint32_t count = g.ld32(stackFrame.at(0));
    g.st32(plugin, count);
    setReg(ctx, 6, count); // the game's a2 still holds the count at the malloc call
    g.st32(plugin + 4u, call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count << 4, 0x3011F}));
    uint32_t from = stream;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(plugin)); ++i)
        from = call(rdram, ctx, runtime, 0x2863B0u, {g.ld32(plugin + 4u) + static_cast<uint32_t>(i) * 16u, from});
    return ret(ctx, stream);
}
} // namespace fn_002872e8

// ===== 0x2873A8 UserDataArrayStreamWrite (was 002873a8_UserDataArrayStreamWrite.cpp) =====
// 0x2873A8 UserDataArrayStreamWrite(stream, size, object, offset): writes the array at object + offset ({count +0,
// entries +4, 16 bytes each, an entry in use when its +4 is not 0}). Nothing when there is no array, it is empty or
// no entry is in use. Otherwise the number of entries in use goes out with RwStreamWriteInt32 (0x249E08, from the
// stack), and when that works each entry in use is written by 0x2865E0(entry, stream), each call given the stream
// the last one returned. Returns the stream as given.
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002873a8 {
PS2X_DECOMP(0x2873A8, UserDataArrayStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: the count goes out from +0
    const uint32_t stream = arg(ctx, 0);
    const uint32_t array = arg(ctx, 2) + arg(ctx, 3);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x20, 20}, {0x40, 18}, {0x30, 19}, {0x60, 16}, {0x50, 17}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x10, 31, false);
    auto finish = [&]() {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x10, 31, false);
        return ret(ctx, stream);
    };
    if (array == 0)
        return finish();
    const int32_t count = static_cast<int32_t>(g.ld32(array));
    if (count <= 0)
        return finish();

    uint32_t inUse = 0;
    const uint32_t entries = g.ld32(array + 4u);
    for (int32_t i = 0; i < count; ++i)
        if (g.ld32(entries + 16u * static_cast<uint32_t>(i) + 4u) != 0)
            ++inUse;
    const uint32_t countAt = stackFrame.at(0);
    g.st32(countAt, inUse);
    if (g.ld32(countAt) == 0)
        return finish();
    if (call(rdram, ctx, runtime, 0x249E08u, {stream, countAt, 4u}) == 0)
        return finish();

    uint32_t to = stream;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(array)); ++i)
    {
        const uint32_t entry = 16u * static_cast<uint32_t>(i) + g.ld32(array + 4u);
        if (g.ld32(entry + 4u) != 0)
            to = call(rdram, ctx, runtime, 0x2865E0u, {entry, to});
    }
    return finish();
}
} // namespace fn_002873a8

// ===== 0x287520 CallAtOffset286970 (was 00287520_CallAtOffset286970.cpp) =====
// 0x287520 CallAtOffset286970(object, offset, ...): calls 0x286970 on object + offset (the other arguments as given)
// and returns what it returns.
#include "ps2x_decomp.h"
namespace fn_00287520 {
PS2X_DECOMP(0x287520, CallAtOffset286970, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 4, arg(ctx, 0) + arg(ctx, 1));
    call(rdram, ctx, runtime, 0x286970u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00287520

// ===== 0x287570 PushMatrix (was 00287570_PushMatrix.cpp) =====
// 0x287570 PushMatrix(matrix): pushes a level on the matrix stack at 0x7063B0 (depth +0x610, under 31; slots
// +0x590, each created with 0x24BFD0 the first time it is used): the new top is a copy of the one below, or with a
// matrix given, matrix times the one below (0x24B670(top, matrix, below)). Marks the cached values (+0x6F0, +0x704)
// stale either way; returns 1, or 0 when the stack is full.
#include "ps2x_decomp.h"
namespace fn_00287570 {
PS2X_DECOMP(0x287570, PushMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kStack = 0x7063B0u, kSlots = kStack + 0x590u;
    const uint32_t matrix = arg(ctx, 0);
    const bool room = static_cast<int32_t>(g.ld32(kStack + 0x610u)) < 0x1F;
    if (room)
    {
        const uint32_t depth = g.ld32(kStack + 0x610u) + 1u;
        g.st32(kStack + 0x610u, depth);
        if (g.ld32(kSlots + depth * 4u) == 0)
        {
            const uint32_t created = call(rdram, ctx, runtime, 0x24BFD0u);
            g.st32(kSlots + g.ld32(kStack + 0x610u) * 4u, created);
        }
        const uint32_t top = g.ld32(kStack + 0x610u);
        const uint32_t to = g.ld32(kSlots + top * 4u), below = g.ld32(kSlots + (top - 1u) * 4u);
        if (matrix == 0)
        {
            for (uint32_t row = 0; row < 4; ++row) // lq / sq: 16-byte aligned
            {
                const uint32_t from = (below + row * 0x10u) & ~0xFu, at = (to + row * 0x10u) & ~0xFu;
                const uint64_t low = g.ld64(from), high = g.ld64(from + 8u);
                g.st64(at, low);
                g.st64(at + 8u, high);
            }
        }
        else
            call(rdram, ctx, runtime, 0x24B670u, {to, matrix, below});
    }
    g.st32(kStack + 0x704u, 0);
    g.st32(kStack + 0x6F0u, 0);
    return ret(ctx, room ? 1u : 0u);
}
} // namespace fn_00287570

// ===== 0x287680 UpdateViewMatrix287680 (was 00287680_UpdateViewMatrix287680.cpp) =====
// 0x287680 UpdateViewMatrix287680(): once (until the flag at 0x7063B0+0x6F0 is set) builds a 2D view matrix in the
// view block at 0x7063B0: 0x24B670(matrix, the camera at +0x590 picked by +0x610, +0x550), a scale by (k, k, 1) with
// k = 1, or +0x6F8 when the mode at [+0x724]+0x14 is not 2, a scale by (-m, m, 1) with m the smaller of the sizes at
// +0x614 / +0x618, and a move by (w * k / 2, -h * k / 2, 0) (0x24BA90 / 0x24BCD0); the matrix is kept at +0x630 and
// 0x24B9F0(+0x670, matrix) runs. Every call then refreshes the matrix at 0x706A60 from the one at 0x7069E0 and
// 0x226528([[0x706AD4] + 4]) (0x24B670). Returns 0x706A60.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00287680 {
PS2X_DECOMP(0x287680, UpdateViewMatrix287680, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));
    g.stf(frame.at(0xA8), ctx->f[21]);
    g.stf(frame.at(0xA0), ctx->f[20]);
    const float savedF20 = ctx->f[20], savedF21 = ctx->f[21];
    const uint32_t view = 0x7063B0u;
    if (g.ld32(view + 0x6F0u) == 0)
    {
        float k = 1.0f;
        if (g.ld32(g.ld32(view + 0x724u) + 0x14u) != 2)
            k = g.ldf(view + 0x6F8u);
        ctx->f[21] = k;
        ctx->f[20] = 1.0f;
        const uint32_t matrix = frame.at(0x20), scale = frame.at(0), move = frame.at(0x10), size = frame.at(0x60);
        call(rdram, ctx, runtime, 0x24B670u, {matrix, g.ld32(view + 0x590u + 4u * g.ld32(view + 0x610u)), view + 0x550u});
        g.st64(size, g.ldu64(view + 0x614u));
        g.stf(scale, k);
        g.stf(scale + 4u, k);
        g.stf(scale + 8u, 1.0f);
        call(rdram, ctx, runtime, 0x24BA90u, {matrix, scale, 2u});
        const float m = min_s(g.ldf(size + 4u), g.ldf(size));
        g.stf(scale + 8u, 1.0f);
        g.stf(scale + 4u, m);
        g.stf(scale, neg_s(m));
        ctx->f[0] = m;
        ctx->f[1] = neg_s(m);
        ctx->f[2] = g.ldf(size);
        call(rdram, ctx, runtime, 0x24BA90u, {matrix, scale, 2u});
        const float half = mul_s(k, 0.5f);
        g.st32(move + 8u, 0);
        const float y = neg_s(mul_s(g.ldf(size + 4u), half)), x = mul_s(g.ldf(size), half);
        g.stf(move, x);
        g.stf(move + 4u, y);
        ctx->f[0] = x;
        ctx->f[1] = y;
        ctx->f[2] = half;
        call(rdram, ctx, runtime, 0x24BCD0u, {matrix, move, 2u});
        // the four quadwords go through a3, t0, a2 and v0, which the next call still sees
        std::memcpy(&ctx->r[7], mem(rdram, matrix), 16);
        std::memcpy(&ctx->r[8], mem(rdram, matrix + 0x10u), 16);
        std::memcpy(&ctx->r[6], mem(rdram, matrix + 0x20u), 16);
        std::memcpy(&ctx->r[2], mem(rdram, matrix + 0x30u), 16);
        std::memcpy(mem(rdram, view + 0x630u), mem(rdram, matrix), 0x40);
        setReg(ctx, 3, view + 0x630u);
        call(rdram, ctx, runtime, 0x24B9F0u, {view + 0x670u, matrix});
        g.st32(view + 0x6F0u, 1);
    }
    const uint32_t matrix = 0x706A60u, base = matrix - 0x80u;
    const uint32_t scene = g.ld32(matrix + 0x74u);
    const uint32_t local = call(rdram, ctx, runtime, 0x226528u, {g.ld32(scene + 4u)});
    call(rdram, ctx, runtime, 0x24B670u, {matrix, base, local});
    ctx->f[20] = savedF20;
    ctx->f[21] = savedF21;
    return ret(ctx, matrix);
}
} // namespace fn_00287680

// ===== 0x287818 TakePendingLevel (was 00287818_TakePendingLevel.cpp) =====
// 0x287818 TakePendingLevel(): if the pending count at 0x7069C0 (0x7063B0 + 0x610) is positive, counts it down and
// clears 0x706AB4 and 0x706AA0; returns 1 then, else 0.
#include "ps2x_decomp.h"
namespace fn_00287818 {
PS2X_DECOMP(0x287818, TakePendingLevel, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kBase = 0x7063B0u;
    const int32_t pending = static_cast<int32_t>(g.ld32(kBase + 0x610u));
    setReg(ctx, 3, kBase);
    if (pending <= 0)
    {
        setReg(ctx, 4, 0);
        return ret(ctx, 0);
    }
    g.st32(kBase + 0x704u, 0);
    g.st32(kBase + 0x610u, static_cast<uint32_t>(pending - 1));
    g.st32(kBase + 0x6F0u, 0);
    setReg(ctx, 4, 1);
    return ret(ctx, 1);
}
} // namespace fn_00287818

// ===== 0x287850 PushLevelMatrix (was 00287850_PushLevelMatrix.cpp) =====
// 0x287850 PushLevelMatrix(matrix): pushes a copy of the 64-byte matrix on the stack at 0x7063B0 (depth +0x610 below
// 31; slot +0x590 + 4 * depth, a matrix made with 0x24BFD0 RwMatrixCreate the first time a slot is used) and clears
// +0x704 / +0x6F0 (the cached values); returns 1, or 0 when the stack is full (then only the clearing happens).
#include "ps2x_decomp.h"
namespace fn_00287850 {
PS2X_DECOMP(0x287850, PushLevelMatrix, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBase = 0x7063B0u, kSlots = kBase + 0x590u;
    const uint32_t matrix = arg(ctx, 0);
    const uint32_t room = static_cast<int32_t>(g.ld32(kBase + 0x610u)) < 31 ? 1u : 0u;
    if (room)
    {
        const uint32_t depth = g.ld32(kBase + 0x610u) + 1u;
        g.st32(kBase + 0x610u, depth);
        if (g.ld32(kSlots + (depth << 2)) == 0)
        {
            const uint32_t made = call(rdram, ctx, runtime, 0x24BFD0u);
            g.st32(kSlots + (g.ld32(kBase + 0x610u) << 2), made);
        }
        const uint32_t to = g.ld32(kSlots + (g.ld32(kBase + 0x610u) << 2));
        for (uint32_t o = 0; o < 0x40u; o += 0x10u) // lq / sq: 16-byte aligned addresses
        {
            const uint32_t from = (matrix + o) & ~15u, dst = (to + o) & ~15u;
            const uint64_t lo = g.ld64(from), hi = g.ld64(from + 8u);
            g.st64(dst, lo);
            g.st64(dst + 8u, hi);
        }
    }
    setReg(ctx, 3, kBase);
    g.st32(kBase + 0x704u, 0);
    g.st32(kBase + 0x6F0u, 0);
    return ret(ctx, room);
}
} // namespace fn_00287850

// ===== 0x287920 GetCurrentLevelEntry (was 00287920_GetCurrentLevelEntry.cpp) =====
// 0x287920 GetCurrentLevelEntry(): the entry for the current count of the table at 0x7063B0: word +0x590 + 4 *
// (word +0x610) (see TakePendingLevel 0x287818).
#include "ps2x_decomp.h"
namespace fn_00287920 {
PS2X_DECOMP(0x287920, GetCurrentLevelEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kBase = 0x7063B0u;
    const uint32_t entry = kBase + (g.ld32(kBase + 0x610u) << 2);
    setReg(ctx, 3, entry);
    return ret(ctx, g.ld32(entry + 0x590u));
}
} // namespace fn_00287920

// ===== 0x287950 GetLevelScaleSquared (was 00287950_GetLevelScaleSquared.cpp) =====
// 0x287950 GetLevelScaleSquared(): the cached squared length (0x7063B0 + 0x700, valid when +0x704 is set) of the
// vector (+0x614 / +0x61C * +0x6F8 * +0x6FC, 0, 0) transformed by the matrix at +0x670 (0x24EC28, after 0x287680
// brings it up to date); returns 1 with the value in f0 after working it out, or 0x700000 (the game's leftover v0) with
// the cached value.
// PS2RECOMP-QUIRK: float results round to the nearest float here (upper_fpu.h); the EE FPU chops (rounds toward zero).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00287950 {
PS2X_DECOMP(0x287950, GetLevelScaleSquared, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: the vector is at its +0
    constexpr uint32_t kBase = 0x7063B0u;
    if (g.ld32(kBase + 0x704u) != 0)
    {
        ctx->f[0] = g.ldf(kBase + 0x700u);
        return ret(ctx, 0x700000u);
    }
    call(rdram, ctx, runtime, 0x287680u);
    const uint32_t v = stackFrame.at(0);
    const float x = mul_s(mul_s(div_s(g.ldf(kBase + 0x614u), g.ldf(kBase + 0x61Cu)), g.ldf(kBase + 0x6F8u)),
                          g.ldf(kBase + 0x6FCu));
    g.st32(v + 4u, 0);
    g.st32(v + 8u, 0);
    g.stf(v, x);
    ctx->f[0] = x;
    ctx->f[1] = g.ldf(kBase + 0x61Cu);
    ctx->f[2] = g.ldf(kBase + 0x6FCu);
    ctx->f[3] = g.ldf(kBase + 0x6F8u);
    call(rdram, ctx, runtime, 0x24EC28u, {v, v, kBase + 0x670u});
    const float tx = g.ldf(v), ty = g.ldf(v + 4u), tz = g.ldf(v + 8u);
    const float length2 = add_s(add_s(mul_s(tx, tx), mul_s(ty, ty)), mul_s(tz, tz));
    g.st32(kBase + 0x704u, 1);
    g.stf(kBase + 0x700u, length2);
    ctx->f[0] = g.ldf(kBase + 0x700u);
    return ret(ctx, 1);
}
} // namespace fn_00287950

// ===== 0x2879F8 PathClose (was 002879f8_PathClose.cpp) =====
// 0x2879F8 PathClose(path): closes a 2D path. path[0x18] holds the segment list (+0: a growable array {data +0,
// count +4, capacity +8, element size +0xC} of 0x18-byte points {type +0, x +4, y +8, direction x / y +0xC / +0x10,
// distance along the path +0x14}) and a closed flag (+8). When the last point is not on the first one, appends a point
// (type 1) at the first point's position with the unit direction from the previous point and the distance so far, and
// folds that direction into the previous point's (when the path had 2 or more points, else copies it there). Then the
// closing point's (or the last point's) direction becomes the first point's direction folded in, and is copied back
// to the first point. Sets the closed flag and returns the path.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / sqrt.s / div.s as in the game (f0-f4, f20 = 0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_002879f8 {
PS2X_DECOMP(0x2879F8, PathClose, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x90); // the first point's position at +0, two directions at +0x10 / +0x20
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto copy8 = [&](uint32_t to, uint32_t from) { // ldl / ldr, sdl / sdr
        for (uint32_t b = 0; b < 8u; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x70, 16}, {0x50, 18}, {0x40, 19}, {0x60, 17}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    stf(stackFrame.at(0x80), ctx->f[20]);
    saveRegister(0x30, 31, false);

    const uint32_t path = arg(ctx, 0);
    setReg(ctx, 18, path);
    const uint32_t segments = g.ld32(path + 0x18u);
    setReg(ctx, 17, segments);
    ctx->f[20] = 0.0f;
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4];
    const uint32_t first = stackFrame.at(0), closing = stackFrame.at(0x10), step = stackFrame.at(0x20);

    const uint32_t count = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(segments)});
    setReg(ctx, 19, count);
    uint32_t head = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(segments)});
    setReg(ctx, 16, head);
    uint32_t tail = call(rdram, ctx, runtime, 0x24A5B8u, {g.ld32(segments), count - 1u});
    copy8(first, head + 4u);
    f1 = ldf(tail + 8u);
    f0 = ldf(first + 4u);
    f2 = ldf(first);
    f0 = sub_s(f0, f1);
    stf(closing, f0);
    f1 = sub_s(ldf(tail + 4u), f2);
    stf(closing + 4u, f1);
    if (!(eq_s(f0, ctx->f[20]) && eq_s(f1, ctx->f[20])))
    {
        // append the closing point
        const uint32_t points = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(g.ld32(path + 0x18u))});
        setReg(ctx, 16, points);
        const uint32_t point = call(rdram, ctx, runtime, 0x24A270u, {g.ld32(g.ld32(path + 0x18u)), 0x30190u});
        const uint32_t previous = point - 0x18u;
        f3 = ldf(previous + 8u);
        stf(point + 4u, ldf(first));
        g.st32(point, 1);
        stf(point + 8u, ldf(first + 4u));
        f1 = sub_s(ldf(first + 4u), f3);
        stf(step, f1);
        f0 = sub_s(ldf(previous + 4u), ldf(first));
        stf(step + 4u, f0);
        f1 = add_s(mul_s(f1, f1), mul_s(f0, f0));
        f4 = sqrt_s(f1);
        f3 = f4;
        if (lt_s(ctx->f[20], f4))
        {
            f0 = 1.0f;
            f4 = div_s(f0, f4);
        }
        f2 = mul_s(ldf(step), f4);
        stf(point + 0xCu, f2);
        f0 = mul_s(ldf(step + 4u), f4);
        stf(point + 0x10u, f0);
        f1 = add_s(ldf(previous + 0x14u), f3);
        stf(point + 0x14u, f1);
        if (static_cast<int32_t>(points) < 2)
            copy8(previous + 0xCu, point + 0xCu);
        else
        {
            // the previous point's direction: the sum of both, scaled by 1 / (old direction . sum)
            f1 = add_s(ldf(previous + 0xCu), f2);
            stf(step, f1);
            f2 = add_s(ldf(previous + 0x10u), ldf(point + 0x10u));
            stf(step + 4u, f2);
            f4 = 1.0f;
            f3 = add_s(mul_s(ldf(previous + 0xCu), f1), mul_s(ldf(previous + 0x10u), f2));
            f4 = div_s(f4, f3);
            stf(previous + 0xCu, mul_s(f1, f4));
            f0 = mul_s(ldf(step + 4u), f4);
            stf(previous + 0x10u, f0);
        }
        head = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(segments)});
        setReg(ctx, 16, head);
        tail = call(rdram, ctx, runtime, 0x24A5B8u, {g.ld32(segments), count});
    }
    // the first point's direction: the closing direction folded in the same way, copied to both
    f0 = ldf(tail + 0xCu);
    f2 = add_s(ldf(head + 0xCu), f0);
    stf(closing, f2);
    f1 = add_s(ldf(head + 0x10u), ldf(tail + 0x10u));
    stf(closing + 4u, f1);
    f4 = 1.0f;
    f3 = add_s(mul_s(ldf(head + 0xCu), f2), mul_s(ldf(head + 0x10u), f1));
    f4 = div_s(f4, f3);
    stf(tail + 0xCu, mul_s(f2, f4));
    f0 = mul_s(ldf(closing + 4u), f4);
    stf(tail + 0x10u, f0);
    copy8(head + 0xCu, tail + 0xCu);
    g.st32(segments + 8u, 1);

    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x30, 31, false);
    ctx->f[20] = ldf(stackFrame.at(0x80));
    return ret(ctx, path);
}
} // namespace fn_002879f8

// ===== 0x287C68 SplitBezier2D (was 00287c68_SplitBezier2D.cpp) =====
// 0x287C68 SplitBezier2D(curve, left, right): splits a cubic 2D Bezier (4 points of 8 bytes) at t = 1/2 by de
// Casteljau into left and right (4 points each), in the original's order of loads and stores (they may overlap).
// v0 = the last 8 bytes copied; f0 = the last midpoint x.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_00287c68 {
PS2X_DECOMP(0x287C68, SplitBezier2D, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t c = arg(ctx, 0), l = arg(ctx, 1), r = arg(ctx, 2);
    const float h = 0.5f;
    auto mid = [&](uint32_t a, uint32_t b, uint32_t out) // out = (a + b) / 2, reads both before writing
    {
        const float x = mul_s(add_s(g.ldf(a), g.ldf(b)), h), y = mul_s(add_s(g.ldf(a + 4), g.ldf(b + 4)), h);
        g.stf(out, x);
        g.stf(out + 4, y);
        return x;
    };
    const float p1x = g.ldf(c + 8), p1y = g.ldf(c + 0xC);
    const float mx = mul_s(add_s(p1x, g.ldf(c + 0x10)), h), my = mul_s(add_s(p1y, g.ldf(c + 0x14)), h); // p12
    const float p01x = mul_s(add_s(g.ldf(c), p1x), h), p01y = mul_s(add_s(g.ldf(c + 4), p1y), h);
    g.stf(l + 8, p01x);
    g.stf(l + 0xC, p01y);
    mid(c + 0x18, c + 0x10, r + 0x10);
    const float lx = mul_s(add_s(g.ldf(l + 8), mx), h), ly = mul_s(add_s(g.ldf(l + 0xC), my), h);
    g.stf(l + 0x10, lx);
    g.stf(l + 0x14, ly);
    const float rx = mul_s(add_s(g.ldf(r + 0x10), mx), h), ry = mul_s(add_s(g.ldf(r + 0x14), my), h);
    g.stf(r + 8, rx);
    g.stf(r + 0xC, ry);
    const float x = mul_s(add_s(g.ldf(l + 0x10), rx), h), y = mul_s(add_s(g.ldf(l + 0x14), ry), h);
    g.stf(l + 0x18, x);
    g.stf(l + 0x1C, y);
    g.stu64(l, g.ldu64(c));
    g.stu64(r, g.ldu64(l + 0x18));
    const uint64_t last = g.ldu64(c + 0x18);
    g.stu64(r + 0x18, last);
    ctx->f[0] = x;
    setReg64(ctx, 2, last);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00287c68

// ===== 0x287D88 PathFlattenCurve (was 00287d88_PathFlattenCurve.cpp) =====
// 0x287D88 PathFlattenCurve(path, curve, depth): appends a cubic Bezier curve {p0 +0, c1 +8, c2 +0x10, p3 +0x18} to
// the 2D path (path[0]: growable array of 0x18-byte points, see 0x2879F8) as line segments. When depth runs out, or
// both control points lie close enough to the chord p0 -> p3 ((|c - p0|^2 - tolerance) * |chord|^2 below ((c - p0) .
// chord)^2, the tolerance at 0x706AB0), p3 is appended as a line point (type 1) with the unit direction from the
// previous point and the distance so far, the direction folded into the previous point's as in 0x2879F8 (or copied
// there for the path's second point). Otherwise the curve is split in two (0x287C68, halves on the stack at +0x40 /
// +0x60) and each half flattened with depth - 1. Returns what the game's v0 holds at the end (no defined result).
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / sqrt.s / div.s / c.lt.s as in the game (f0-f9).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00287d88 {
PS2X_DECOMP(0x287D88, PathFlattenCurve, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xE0);
    const uint32_t path = arg(ctx, 0), curve = arg(ctx, 1);
    const uint32_t depth = arg(ctx, 2) - 1u;
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0xB0, 18}, {0xA0, 19}, {0x90, 20}, {0xD0, 16},
                                                             {0xC0, 17}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x80, 31, false);
    auto finish = [&](uint64_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x80, 31, false);
        setReg64(ctx, 2, value);
        retVoid(ctx);
    };
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3], &f4 = ctx->f[4], &f5 = ctx->f[5];
    float &f6 = ctx->f[6], &f7 = ctx->f[7], &f8 = ctx->f[8], &f9 = ctx->f[9];
    setReg(ctx, 18, curve);
    setReg(ctx, 19, path);
    setReg(ctx, 20, depth);

    // append p3 as a line point (scratch: the step direction on the stack)
    auto lineTo = [&](uint32_t step) {
        const uint32_t points = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(path)});
        setReg(ctx, 16, points);
        const uint32_t point = call(rdram, ctx, runtime, 0x24A270u, {g.ld32(path), 0x30190u});
        const uint32_t previous = point - 0x18u;
        f0 = ldf(curve + 0x18u);
        f3 = ldf(previous + 8u);
        stf(point + 4u, f0);
        g.st32(point, 1);
        f0 = ldf(curve + 0x1Cu);
        stf(point + 8u, f0);
        f1 = sub_s(ldf(curve + 0x1Cu), f3);
        f2 = ldf(curve + 0x18u);
        stf(step, f1);
        f0 = sub_s(ldf(previous + 4u), f2);
        stf(step + 4u, f0);
        f1 = add_s(mul_s(f1, f1), mul_s(f0, f0));
        f4 = sqrt_s(f1);
        f0 = 0.0f;
        f3 = f4;
        if (lt_s(f0, f4))
        {
            f0 = 1.0f;
            f4 = div_s(f0, f4);
        }
        f2 = mul_s(ldf(step), f4);
        stf(point + 0xCu, f2);
        f0 = mul_s(ldf(step + 4u), f4);
        stf(point + 0x10u, f0);
        f1 = add_s(ldf(previous + 0x14u), f3);
        stf(point + 0x14u, f1);
        if (static_cast<int32_t>(points) < 2)
        {
            const uint32_t x = g.ld32(point + 0xCu), y = g.ld32(point + 0x10u); // ldl / ldr, sdl / sdr
            g.st32(previous + 0xCu, x);
            g.st32(previous + 0x10u, y);
            const uint64_t direction = static_cast<uint64_t>(y) << 32 | x;
            return finish(direction);
        }
        // the previous point's direction: the sum of both, scaled by 1 / (old direction . sum)
        f1 = add_s(ldf(previous + 0xCu), f2);
        stf(step, f1);
        f2 = add_s(ldf(previous + 0x10u), ldf(point + 0x10u));
        stf(step + 4u, f2);
        f4 = 1.0f;
        f3 = add_s(mul_s(ldf(previous + 0xCu), f1), mul_s(ldf(previous + 0x10u), f2));
        f4 = div_s(f4, f3);
        f1 = mul_s(f1, f4);
        stf(previous + 0xCu, f1);
        f0 = mul_s(ldf(step + 4u), f4);
        stf(previous + 0x10u, f0);
        return finish(sext(point - 0x8000u));
    };
    if (static_cast<int32_t>(depth) < 0)
        return lineTo(stackFrame.at(0));

    // is the curve flat: both control points near the chord?
    f0 = ldf(curve + 0x18u);
    f7 = ldf(curve);
    f1 = ldf(curve + 0x1Cu);
    f5 = ldf(curve + 4u);
    f4 = sub_s(f0, f7);
    f6 = sub_s(f1, f5);
    stf(stackFrame.at(0x10), f4);
    stf(stackFrame.at(0x14), f6);
    f2 = mul_s(f4, f4);
    f1 = mul_s(f6, f6);
    f9 = add_s(f2, f1);
    const uint32_t control = stackFrame.at(0x20);
    auto nearChord = [&](uint32_t c) {
        f0 = sub_s(ldf(c), f7);
        f1 = sub_s(ldf(c + 4u), f5);
        stf(control, f0);
        stf(control + 4u, f1);
        f3 = mul_s(f0, f4);
        f8 = ldf(0x706AB0u);
        f2 = mul_s(f1, f1);
        f0 = mul_s(f0, f0);
        f1 = mul_s(f1, f6);
        f0 = add_s(f0, f2);
        f1 = add_s(f3, f1);
        f0 = sub_s(f0, f8);
        f1 = mul_s(f1, f1);
        f0 = mul_s(f0, f9);
        return lt_s(f0, f1);
    };
    const uint32_t first = stackFrame.at(0x40), second = stackFrame.at(0x60);
    const bool flat = nearChord(curve + 8u) && nearChord(curve + 0x10u);
    setReg(ctx, 16, first);
    if (flat)
        return lineTo(stackFrame.at(0x30));

    // split and flatten both halves
    setReg(ctx, 17, second);
    call(rdram, ctx, runtime, 0x287C68u, {curve, first, second});
    call(rdram, ctx, runtime, 0x287D88u, {path, first, depth});
    call(rdram, ctx, runtime, 0x287D88u, {path, second, depth});
    return finish(reg64(ctx, 2));
}
} // namespace fn_00287d88

// ===== 0x288120 PathFlattenInto (was 00288120_PathFlattenInto.cpp) =====
// 0x288120 PathFlattenInto(path, source): appends the source point set {points +0, count +4 (-1: +0 is a growable
// array), closed +8} to the 2D path (path[0]: growable array of 0x18-byte points {type +0, x +4, y +8, direction
// +0xC, distance +0x14}) with its curves flattened. The flattening tolerance comes from 0x287950 (kept at 0x706AB0),
// the depth from 0x706AB8. A curve point (type 2) takes the previous point, itself and the next two as a Bezier curve
// (on the stack) for 0x287D88 and uses up three points; a line point (type 1) is appended with the unit direction
// from the path's previous point and the distance so far, folded into the previous point's direction as in 0x2879F8
// (copied there for the path's second point); any other point is copied as it is. A closed source closes the path
// (0x2879F8). Returns the path.
// PS2RECOMP-QUIRK: sub.s / mul.s / add.s / sqrt.s / div.s / c.lt.s as in the game (f0-f3, f20 = 1, f21 = 0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00288120 {
PS2X_DECOMP(0x288120, PathFlattenInto, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xE0);
    const uint32_t path = arg(ctx, 0), source = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto copy8 = [&](uint32_t to, uint32_t from) { // ldl / ldr, sdl / sdr
        for (uint32_t b = 0; b < 8u; ++b)
            g.st8(to + b, g.ld8(from + b));
    };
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x90, 19}, {0x70, 21}, {0xC0, 16}, {0xB0, 17},
                                                             {0xA0, 18}, {0x80, 20}, {0x60, 22}, {0x50, 23},
                                                             {0x40, 30}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x30, 31, false);
    stf(stackFrame.at(0xD8), ctx->f[21]);
    stf(stackFrame.at(0xD0), ctx->f[20]);
    float &f0 = ctx->f[0], &f1 = ctx->f[1], &f2 = ctx->f[2], &f3 = ctx->f[3];
    setReg(ctx, 19, path);
    setReg(ctx, 21, source);

    call(rdram, ctx, runtime, 0x287950u, {});
    stf(0x706AB0u, f0);
    uint32_t point = g.ld32(source + 4u) == 0xFFFFFFFFu ? call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(source)})
                                                        : g.ld32(source);
    setReg(ctx, 16, point);
    const int32_t count = static_cast<int32_t>(g.ld32(source + 4u) == 0xFFFFFFFFu
                                                   ? call(rdram, ctx, runtime, 0x24A530u, {g.ld32(source)})
                                                   : g.ld32(source + 4u));
    setReg(ctx, 22, static_cast<uint32_t>(count));
    setReg(ctx, 18, 0);
    if (count > 0)
    {
        ctx->f[21] = 0.0f;
        setReg(ctx, 30, 2);
        ctx->f[20] = 1.0f;
        setReg(ctx, 23, 1);
        const uint32_t curve = stackFrame.at(0), step = stackFrame.at(0x20);
        for (int32_t i = 0; i < count; ++i, point += 0x18u)
        {
            setReg(ctx, 18, static_cast<uint32_t>(i));
            setReg(ctx, 16, point);
            const uint32_t type = g.ld32(point);
            setReg(ctx, 17, type);
            if (type == 2)
            {
                // the curve: the previous point, this one and the next two
                copy8(curve, point - 0x14u);
                i += 2;
                setReg(ctx, 18, static_cast<uint32_t>(i));
                copy8(curve + 8u, point + 4u);
                copy8(curve + 0x10u, point + 0x1Cu);
                copy8(curve + 0x18u, point + 0x34u);
                setReg64(ctx, 7, g.ld32(point + 0x34u) | static_cast<uint64_t>(g.ld32(point + 0x38u)) << 32);
                call(rdram, ctx, runtime, 0x287D88u, {path, curve, g.ld32(0x7063B0u + 0x708u)});
                point += 0x30u;
            }
            else if (type == 1)
            {
                const uint32_t points = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(path)});
                setReg(ctx, 20, points);
                const uint32_t added = call(rdram, ctx, runtime, 0x24A270u, {g.ld32(path), 0x30190u});
                const uint32_t previous = added - 0x18u;
                f0 = ldf(point + 4u);
                f2 = ldf(previous + 8u);
                stf(added + 4u, f0);
                g.st32(added, type);
                f0 = ldf(point + 8u);
                stf(added + 8u, f0);
                f1 = sub_s(ldf(point + 8u), f2);
                stf(step, f1);
                f2 = ldf(point + 4u);
                f0 = sub_s(ldf(previous + 4u), f2);
                stf(step + 4u, f0);
                f1 = sqrt_s(add_s(mul_s(f1, f1), mul_s(f0, f0)));
                f3 = f1;
                if (lt_s(ctx->f[21], f1))
                    f1 = div_s(ctx->f[20], f1);
                f2 = mul_s(ldf(step), f1);
                stf(added + 0xCu, f2);
                f0 = mul_s(ldf(step + 4u), f1);
                stf(added + 0x10u, f0);
                stf(added + 0x14u, add_s(ldf(previous + 0x14u), f3));
                if (static_cast<int32_t>(points) < 2)
                    copy8(previous + 0xCu, added + 0xCu);
                else
                {
                    // the previous point's direction: the sum of both, scaled by 1 / (old direction . sum)
                    f3 = add_s(ldf(previous + 0xCu), f2);
                    stf(step, f3);
                    f1 = add_s(ldf(previous + 0x10u), ldf(added + 0x10u));
                    stf(step + 4u, f1);
                    f0 = add_s(mul_s(ldf(previous + 0xCu), f3), mul_s(ldf(previous + 0x10u), f1));
                    f1 = div_s(ctx->f[20], f0);
                    f3 = mul_s(f3, f1);
                    stf(previous + 0xCu, f3);
                    f0 = mul_s(ldf(step + 4u), f1);
                    stf(previous + 0x10u, f0);
                }
            }
            else
            {
                const uint32_t added = call(rdram, ctx, runtime, 0x24A270u, {g.ld32(path), 0x301A1u});
                for (uint32_t b = 0; b < 0x18u; ++b)
                    g.st8(added + b, g.ld8(point + b));
            }
        }
    }
    if (g.ld32(source + 8u) != 0)
        call(rdram, ctx, runtime, 0x2879F8u, {path});
    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x30, 31, false);
    ctx->f[21] = ldf(stackFrame.at(0xD8));
    ctx->f[20] = ldf(stackFrame.at(0xD0));
    return ret(ctx, path);
}
} // namespace fn_00288120

// ===== 0x2883E8 PointArrayStreamWrite (was 002883e8_PointArrayStreamWrite.cpp) =====
// 0x2883E8 PointArrayStreamWrite(array, stream): writes the array read by 0x288648 (and its chain at +0x14) as a
// 0x1A1 chunk: the chunk header (0x249BD0(stream, 0x1A1, size, 0x37002, 0x65), size = 0x1C + count * 0x18 per
// array in the chain; a count of -1 means +0 is an array object, 0x24A530 / 0x24A4A8), then {1, count, flags
// (+8 == 1 -> 1, +0xC == 1 -> 2, a chain -> 4), the float at +0x10} (16 bytes, 0x24D6A8), then the count * 0x18
// bytes of data through a copy (*(0x730FC8 + 0x108), flags 0x301A1, 0x1D7F70; freed with +0x10C after), then the
// next array in the chain (itself). Returns the array, or 0 when anything fails (the copy is not freed when its
// write fails, as in the game).
// PS2RECOMP-QUIRK: the float at +0x10 is moved through f0 (left there as in the game).
// (The game has an empty delay loop over the count before the write; it does nothing and is left out.)
#include "ps2x_decomp.h"
#include <cstring>
#include "upper_fpu.h"
namespace fn_002883e8 {
PS2X_DECOMP(0x2883E8, PointArrayStreamWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0); // the header at +0
    constexpr uint32_t kRw = 0x730FC8u;
    const uint32_t array = arg(ctx, 0), stream = arg(ctx, 1);
    const uint32_t header = stackFrame.at(0);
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x60, 19}, {0x40, 21}, {0x90, 16}, {0x80, 17}, {0x70, 18}, {0x50, 20},
                                                             {0x30, 22}, {0x20, 23}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x10, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x10, 31, false);
        return ret(ctx, value);
    };
    if (array == 0 || stream == 0)
        return finish(0);

    // the count of one array: +4, or the array object's count when that is -1
    auto countOf = [&](uint32_t a) {
        if (g.ld32(a + 4u) != 0xFFFFFFFFu)
            return g.ld32(a + 4u);
        return call(rdram, ctx, runtime, 0x24A530u, {g.ld32(a)});
    };

    uint32_t size = 0;
    for (uint32_t a = array; a != 0; a = g.ld32(a + 0x14u))
        size += 0x10u + countOf(a) * 0x18u + 0xCu;
    setReg(ctx, 8, 0x65u);
    if (call(rdram, ctx, runtime, 0x249BD0u, {stream, 0x1A1u, size, 0x37002u}) == 0)
        return finish(0);

    g.st32(header, 1);
    const uint32_t count = countOf(array);
    g.st32(header + 4u, count);
    g.st32(header + 8u, 0);
    if (g.ld32(array + 8u) == 1)
        g.st32(header + 8u, 1);
    if (g.ld32(array + 0xCu) == 1)
        g.st32(header + 8u, g.ld32(header + 8u) | 2u);
    if (g.ld32(array + 0x14u) != 0)
        g.st32(header + 8u, g.ld32(header + 8u) | 4u);
    ctx->f[0] = fbits(g.ld32(array + 0x10u));
    g.st32(header + 0xCu, g.ld32(array + 0x10u));
    if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, header, 0x10}) == 0)
        return finish(0);

    if (count != 0)
    {
        const uint32_t data = g.ld32(array + 4u) != 0xFFFFFFFFu
                                  ? g.ld32(array)
                                  : call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(array)});
        const uint32_t bytes = count * 0x18u;
        const uint32_t copy = call(rdram, ctx, runtime, g.ld32(kRw + 0x108u), {bytes, 0x301A1u});
        if (copy == 0)
            return finish(0);
        call(rdram, ctx, runtime, 0x1D7F70u, {copy, data, bytes});
        if (call(rdram, ctx, runtime, 0x24D6A8u, {stream, copy, count * 0x18u}) == 0)
            return finish(0);
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {copy});
    }
    if (const uint32_t next = g.ld32(array + 0x14u); next != 0)
    {
        if (call(rdram, ctx, runtime, 0x2883E8u, {next, stream}) == 0)
            return finish(0);
    }
    return finish(array);
}
} // namespace fn_002883e8

// ===== 0x288648 ReadPointArray18 (was 00288648_ReadPointArray18.cpp) =====
// 0x288648 ReadPointArray18(array, params, stream): empties the array {data, count (-1 = data is an array
// object), flags +8, +0xC, float +0x10, +0x14 = chain of sub-objects, +0x18 = owner}: frees the data (0x24A4C8 for
// -1, else *(0x730FC8 + 0x10C)), then the first sub-object (0x2891A0, its data the same way, the node back to the
// free list *(0x7068D4) through *(0x730FC8 + 0x11C), and the rest of the chain with 0x288A98). Then sets it up from
// params {+4 count, +8 flags (bit 0 -> +8, bit 1 -> +0xC, bit 2 = sub-objects follow), +0xC float}, allocates
// count * 0x18 bytes (*(0x730FC8 + 0x108), flags 0x301A1) and reads them (0x24D518); with flag 4 it finds the
// 0x1A1 chunk (0x249C28) and reads the sub-objects (0x2888C0), pointing each one's +0x18 back at the array.
// Returns the array, or 0 when the allocation, the read or the chunk fails.
// PS2RECOMP-QUIRK: the float at params + 0xC is moved through f0 (left there as in the game).
// (The game has an empty delay loop over the count after the read; it does nothing and is left out.)
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00288648 {
PS2X_DECOMP(0x288648, ReadPointArray18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kRw = 0x730FC8u;
    const uint32_t array = arg(ctx, 0), params = arg(ctx, 1), stream = arg(ctx, 2);

    if (g.ld32(array + 4u) == 0xFFFFFFFFu)
        call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(array)});
    else if (const uint32_t data = g.ld32(array); data != 0)
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {data});
    g.st32(array + 0x0u, 0);
    g.st32(array + 0x4u, 0);
    if (const uint32_t first = g.ld32(array + 0x14u); first != 0)
    {
        call(rdram, ctx, runtime, 0x2891A0u, {first});
        if (const uint32_t sub = g.ld32(array + 0x14u); sub != 0)
        {
            const uint32_t rest = g.ld32(sub + 0x14u);
            if (const uint32_t data = g.ld32(sub); data != 0)
            {
                if (g.ld32(sub + 4u) == 0xFFFFFFFFu)
                    call(rdram, ctx, runtime, 0x24A4C8u, {data});
                else
                    call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu), {data});
            }
            g.st32(sub, 0);
            call(rdram, ctx, runtime, g.ld32(kRw + 0x11Cu), {g.ld32(0x7068D4u), sub});
            call(rdram, ctx, runtime, 0x288A98u, {rest});
        }
        g.st32(array + 0x14u, 0);
    }

    const uint32_t count = g.ld32(params + 4u);
    g.st32(array + 4u, count);
    ctx->f[0] = fbits(g.ld32(params + 0xCu));
    g.st32(array + 0x18u, array);
    g.st32(array + 0x8u, g.ld32(params + 8u) & 1u);
    g.st32(array + 0x10u, g.ld32(params + 0xCu));
    g.st32(array + 0xCu, static_cast<uint32_t>(static_cast<int32_t>(g.ld32(params + 8u)) >> 1) & 1u);
    const uint32_t data =
        call(rdram, ctx, runtime, g.ld32(kRw + 0x108u), {count * 0x18u, 0x301A1u, g.ld32(params + 8u) & 1u});
    if (data == 0)
        return ret(ctx, 0);
    if (const uint32_t n = g.ld32(array + 4u); n != 0)
    {
        if (call(rdram, ctx, runtime, 0x24D518u, {stream, data, n * 0x18u}) != g.ld32(array + 4u) * 0x18u)
            return ret(ctx, 0);
    }
    g.st32(array, data);
    if (g.ld32(params + 8u) & 4u)
    {
        if (call(rdram, ctx, runtime, 0x249C28u, {stream, 0x1A1u, 0, 0}) == 0)
            return ret(ctx, 0);
        g.st32(array + 0x14u, call(rdram, ctx, runtime, 0x2888C0u, {stream}));
    }
    for (uint32_t sub = g.ld32(array + 0x14u); sub != 0; sub = g.ld32(sub + 0x14u))
        g.st32(sub + 0x18u, array);
    return ret(ctx, array);
}
} // namespace fn_00288648

// ===== 0x2888C0 ReadObjectFromStream2888C0 (was 002888c0_ReadObjectFromStream2888C0.cpp) =====
// 0x2888C0 ReadObjectFromStream2888C0(stream) (RenderWare stream read): an object comes from the free list at
// 0x7068D4 (RwFreeListAlloc, hint 0x301A1); a new one has +0, +4, +8, +0x10, +0x14 cleared, +0xC = 1, +0x18 = itself,
// and is set up by 0x288B40. A 16-byte header is read (0x24D518); a short read gives NULL, a header kind other than 1
// returns the object as it is, and kind 1 returns 0x288648(object, header, stream). On NULL the object is undone:
// its data (+0) freed (0x24A4C8 when +4 is -1, else RwFree), the object put back on the free list (+0 cleared first)
// and its +0x14 released by 0x288A98.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>
namespace fn_002888c0 {
PS2X_DECOMP(0x2888C0, ReadObjectFromStream2888C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x80);
    // the game's own frame holds what its prologue saved (the callees are handed a pointer into it)
    for (int i = 0; i < 6; ++i) // s5 at +0x20 up to s0 at +0x70, 128 bits each (sq)
        std::memcpy(mem(rdram, frame.at(0x20u + 0x10u * i)), &ctx->r[21 - i], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t stream = arg(ctx, 0), base = 0x7063B0u, gl = rw_engine::kGlobals, header = frame.at(0);
    const uint32_t object = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(base + 0x524u), 0x301A1u});
    if (object != 0)
    {
        g.st32(object + 0u, 0);
        g.st32(object + 4u, 0);
        g.st32(object + 8u, 0);
        g.st32(object + 0x14u, 0);
        g.st32(object + 0x18u, object);
        g.st32(object + 0x10u, 0);
        g.st32(object + 0xCu, 1);
        call(rdram, ctx, runtime, 0x288B40u, {object});
    }
    uint32_t result = 0;
    if (call(rdram, ctx, runtime, 0x24D518u, {stream, header, 0x10}) == 0x10)
    {
        result = object;
        if (g.ld32(header) == 1)
            result = call(rdram, ctx, runtime, 0x288648u, {object, header, stream});
    }
    if (result != 0 || object == 0)
        return ret(ctx, result);
    const uint32_t data = g.ld32(object), owned = g.ld32(object + 0x14u);
    if (data != 0)
    {
        if (g.ld32(object + 4u) == 0xFFFFFFFFu)
            call(rdram, ctx, runtime, 0x24A4C8u, {data});
        else
            call(rdram, ctx, runtime, g.ld32(gl + 0x10Cu), {data});
    }
    g.st32(object, 0);
    call(rdram, ctx, runtime, g.ld32(gl + 0x11Cu), {g.ld32(base + 0x524u), object});
    call(rdram, ctx, runtime, 0x288A98u, {owned});
    return ret(ctx, 0);
}
} // namespace fn_002888c0

// ===== 0x288A28 NewChannelRecord (was 00288a28_NewChannelRecord.cpp) =====
// 0x288A28 NewChannelRecord(): takes a record from the free list at 0x7068D4 (RwFreeListAlloc, hint 0x301A1); if
// there was one, clears it (+0, +4, +8, +0x10, +0x14), points +0x18 at itself, sets +0xC to 1 and runs 0x288B40 on
// it. Returns the record (or NULL).
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00288a28 {
PS2X_DECOMP(0x288A28, NewChannelRecord, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t freeListAlloc = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x700000u);
    setReg(ctx, 2, freeListAlloc);
    call(rdram, ctx, runtime, freeListAlloc, {g.ld32(0x7068D4u), 0x301A1u});
    const uint64_t record = reg64(ctx, 2);
    if (record == 0)
        return ret(ctx, 0);
    const uint32_t r = static_cast<uint32_t>(record);
    g.st32(r, 0);
    g.st32(r + 4u, 0);
    g.st32(r + 8u, 0);
    g.st32(r + 0x14u, 0);
    g.st32(r + 0x18u, r);
    g.st32(r + 0x10u, 0);
    g.st32(r + 0xCu, 1);
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x288B40u, {r});
    setReg64(ctx, 2, record);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00288a28

// ===== 0x288A98 FreeChunkChain (was 00288a98_FreeChunkChain.cpp) =====
// 0x288A98 FreeChunkChain(chunk): frees a chain of chunks (next at +0x14, read first): each one's buffer (+0), if
// any, goes back through 0x24A4C8 when its size field (+4) is -1, else through memoryFuncs rwfree; the buffer
// pointer is cleared and the chunk goes back to the free list at 0x7068D4 (memoryFuncs freeListFree); then the
// rest of the chain. Returns 1 for a chunk, 0 for NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00288a98 {
PS2X_DECOMP(0x288A98, FreeChunkChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kChunkFreeList = 0x7068D4u;
    const uint64_t chunk = reg64(ctx, 4);
    if (chunk == 0)
        return ret(ctx, 0);
    const uint32_t c = static_cast<uint32_t>(chunk);
    const uint32_t buffer = g.ld32(c), next = g.ld32(c + 0x14u);
    if (buffer != 0)
    {
        setReg(ctx, 4, buffer);
        if (g.ld32(c + 4u) == 0xFFFFFFFFu)
            call(rdram, ctx, runtime, 0x24A4C8u);
        else
            call(rdram, ctx, runtime, g.ld32(rw_engine::kFree));
    }
    setReg(ctx, 3, rw_engine::kGlobals);
    g.st32(c, 0);
    setReg64(ctx, 5, chunk);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree), {g.ld32(kChunkFreeList)});
    call(rdram, ctx, runtime, 0x288A98u, {next});
    return ret(ctx, 1);
}
} // namespace fn_00288a98

// ===== 0x288B40 OwnShapeLists (was 00288b40_OwnShapeLists.cpp) =====
// 0x288B40 OwnShapeLists (node): for node and each node after it (+0x14), unless it is null or its list already belongs to it (+4 = -1):
// the list of 0x18-byte entries (+0) is copied into a new block (0x24A160(0x18, 0x301A1) as a pool, 0x24A378 for the
// entries; when +4 is -1 the list and count come from 0x24A4A8 / 0x24A530), the old list freed through the hook at
// 0x7310D4 (only when there were entries), then +0 = the new block and +4 = -1. Returns node (0 when the block failed)
#include "decomp_d.h"
namespace fn_00288b40 {
PS2X_DECOMP(0x288B40, OwnShapeLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t node = arg(ctx, 0);
    if (node == 0 || g.ld32(node + 4) == 0xFFFFFFFFu)
    {
        ret(ctx, node);
        return;
    }
    jal(rdram, ctx, runtime, 0x24A160u, {0x18, 0x301A1});
    const uint32_t block = static_cast<uint32_t>(reg64(ctx, 2));
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t list;
    if (g.ld32(node + 4) != 0xFFFFFFFFu)
        list = g.ld32(node);
    else
    {
        jal(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(node)});
        list = static_cast<uint32_t>(reg64(ctx, 2));
    }
    const uint32_t stored = g.ld32(node + 4);
    uint32_t count = stored;
    if (count == 0xFFFFFFFFu)
    {
        jal(rdram, ctx, runtime, 0x24A530u, {g.ld32(node)});
        count = static_cast<uint32_t>(reg64(ctx, 2));
    }
    setReg(ctx, 5, stored); // left in a1 (and a2 = 0x30000) when there is nothing to copy
    setReg(ctx, 6, 0x30000);
    if (count != 0)
    {
        jal(rdram, ctx, runtime, 0x24A378u, {block, count, 0x301A1});
        const uint32_t entries = static_cast<uint32_t>(reg64(ctx, 2));
        setReg(ctx, 6, 0x18);
        if (entries != 0)
            jal(rdram, ctx, runtime, 0x1D7F70u, {entries, list, count * 0x18});
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {list});
    }
    g.st32(node, block);
    const uint32_t next = g.ld32(node + 0x14);
    g.st32(node + 4, 0xFFFFFFFFu);
    jal(rdram, ctx, runtime, 0x288B40u, {next});
    ret(ctx, node);
}
} // namespace fn_00288b40

// ===== 0x288C40 ResolveChainHandles (was 00288c40_ResolveChainHandles.cpp) =====
// 0x288C40 ResolveChainHandles(node): for each node of the chain (next at +0x14) whose handle (+4) is still -1:
// handle = 0x24A530(node->id), node->id = 0x24A538(node->id); stops at the first node already resolved (or the end).
// Returns node. The game calls itself for the next node; so does this, each level with its own stack frame.
#include "ps2x_decomp.h"
namespace fn_00288c40 {
namespace
{
uint32_t resolveChain(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t node)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    if (node == 0)
        return 0;
    if (g.ld32(node + 4u) != 0xFFFFFFFFu)
        return node;
    const uint32_t handle = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(node)});
    const uint32_t id = call(rdram, ctx, runtime, 0x24A538u, {g.ld32(node)});
    g.st32(node + 4u, handle);
    const uint32_t next = g.ld32(node + 0x14u);
    g.st32(node, id);
    setReg(ctx, 4, next);
    resolveChain(rdram, ctx, runtime, next);
    return node;
}
}

PS2X_DECOMP(0x288C40, ResolveChainHandles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    ret(ctx, resolveChain(rdram, ctx, runtime, arg(ctx, 0)));
}
} // namespace fn_00288c40

// ===== 0x288CA8 ListStreamSize (was 00288ca8_ListStreamSize.cpp) =====
// 0x288CA8 ListStreamSize(list): the stream size of a linked list (next at +0x14): 0x1C bytes for each entry plus
// 0x18 for each of its items; an entry's item count is +4, or 0x24A530(entry +0) when that is -1. 0 for no list.
#include "ps2x_decomp.h"
namespace fn_00288ca8 {
PS2X_DECOMP(0x288CA8, ListStreamSize, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    uint32_t size = 0;
    for (uint32_t entry = arg(ctx, 0); entry != 0; entry = g.ld32(entry + 0x14u))
    {
        uint32_t items = g.ld32(entry + 4u);
        size += 0x10u;
        if (items == 0xFFFFFFFFu)
            items = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(entry)});
        size += items * 0x18u + 0x0Cu;
    }
    return ret(ctx, size);
}
} // namespace fn_00288ca8

// ===== 0x288D50 ResetCurrentChannel (was 00288d50_ResetCurrentChannel.cpp) =====
// 0x288D50 ResetCurrentChannel(): for the current record (the pointer at 0x7068D8): 0x288A98(record->word_14),
// clears word_14, 0x24A268(record->word_0), then word_18 = record itself, word_C = 1, word_8 = 0. Returns the
// pointer at 0x7068D8 (read again).
#include "ps2x_decomp.h"
namespace fn_00288d50 {
PS2X_DECOMP(0x288D50, ResetCurrentChannel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t current = 0x7063B0u + 0x528u;
    const uint32_t record = g.ld32(current);
    call(rdram, ctx, runtime, 0x288A98u, {g.ld32(record + 0x14u)});
    const uint32_t first = g.ld32(record);
    g.st32(record + 0x14u, 0);
    call(rdram, ctx, runtime, 0x24A268u, {first});
    g.st32(record + 0x18u, record);
    g.st32(record + 0xCu, 1);
    const uint32_t result = g.ld32(current);
    g.st32(record + 8u, 0);
    ret(ctx, result);
}
} // namespace fn_00288d50

// ===== 0x288DA8 PathExtendBBox (was 00288da8_PathExtendBBox.cpp) =====
// 0x288DA8 PathExtendBBox(points, box): grows the 2D box {min x +0, min y +4, max x +8, max y +0xC} to take in every
// point of a point set {points +0, count +4}: a count of -1 means +0 is a growable array (0x24A4A8 gives its first
// point, 0x24A530 its count). Points are 0x18 bytes, x at +4 and y at +8; a coordinate below the minimum becomes it,
// otherwise one above the maximum does. Returns the box.
// PS2RECOMP-QUIRK: c.lt.s on the coordinates as in the game (f0 / f1).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>
namespace fn_00288da8 {
PS2X_DECOMP(0x288DA8, PathExtendBBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t set = arg(ctx, 0), box = arg(ctx, 1);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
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
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x30, 16}, {0x20, 17}, {0x10, 18}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    setReg(ctx, 17, set);
    setReg(ctx, 16, box);

    const bool isArray = g.ld32(set + 4u) == 0xFFFFFFFFu;
    const uint32_t points = isArray ? call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(set)}) : g.ld32(set);
    setReg(ctx, 18, points);
    const int32_t count = static_cast<int32_t>(g.ld32(set + 4u) == 0xFFFFFFFFu
                                                   ? call(rdram, ctx, runtime, 0x24A530u, {g.ld32(set)})
                                                   : g.ld32(set + 4u));
    float &f0 = ctx->f[0], &f1 = ctx->f[1];
    // one axis: below the minimum (box + low) it becomes the minimum, else above the maximum (box + high) the maximum
    auto extend = [&](uint32_t at, uint32_t low, uint32_t high) {
        f1 = ldf(at);
        f0 = ldf(box + low);
        if (lt_s(f1, f0))
        {
            g.st32(box + low, std::bit_cast<uint32_t>(f1));
            return;
        }
        f0 = ldf(box + high);
        if (lt_s(f0, f1))
            g.st32(box + high, std::bit_cast<uint32_t>(f1));
    };
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t point = points + 0x18u * static_cast<uint32_t>(i);
        extend(point + 4u, 0u, 8u);
        extend(point + 8u, 4u, 0xCu);
    }
    for (const auto &r : kSaved)
        loadRegister(r.offset, r.n, true);
    loadRegister(0x0, 31, false);
    return ret(ctx, box);
}
} // namespace fn_00288da8

// ===== 0x289130 ReadChunkVersion1 (was 00289130_ReadChunkVersion1.cpp) =====
// 0x289130 ReadChunkVersion1(obj, stream): reads a 16-byte header from stream into a stack buffer (0x24D518
// RwStreamRead); returns NULL when fewer than 16 bytes came, obj when the header's first word is not 1, else
// 0x288648(obj, &header, stream).
#include "ps2x_decomp.h"
namespace fn_00289130 {
PS2X_DECOMP(0x289130, ReadChunkVersion1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t header = stackFrame.at(0);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, header);
    setReg(ctx, 6, 0x10);
    call(rdram, ctx, runtime, 0x24D518u);
    setReg(ctx, 3, 0x10);
    if (reg64(ctx, 2) != 0x10)
        return ret(ctx, 0);
    const uint32_t version = g.ld32(header);
    setReg(ctx, 3, version);
    if (version != 1)
    {
        setReg64(ctx, 2, obj);
        return retVoid(ctx);
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, header);
    setReg64(ctx, 6, stream);
    call(rdram, ctx, runtime, 0x288648u);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00289130

// ===== 0x2891A0 FreeRecordChain (was 002891a0_FreeRecordChain.cpp) =====
// 0x2891A0 FreeRecordChain(record): frees the record's data (+0; through 0x24A4C8 when +4 is -1, else
// RwEngineInstance free), clears +0 / +4, then frees its child chain (+0x14) the same way (the child's own chain
// first, its data, the child itself back to the free list at *0x7068D4, then the child's +0x14 list with 0x288A98)
// and clears +0x14. Returns the last call's result (the game's leftover v0).
#include "ps2x_decomp.h"
namespace fn_002891a0 {
PS2X_DECOMP(0x2891A0, FreeRecordChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t record = arg(ctx, 0);
    uint32_t result = g.ld32(record + 4u);
    const uint32_t data = g.ld32(record);
    if (result == 0xFFFFFFFFu)
        result = call(rdram, ctx, runtime, 0x24A4C8u, {data});
    else if (data != 0)
        result = call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {data});
    g.st32(record, 0);
    g.st32(record + 4u, 0);
    if (g.ld32(record + 0x14u) == 0)
        return ret(ctx, result);
    call(rdram, ctx, runtime, 0x2891A0u, {g.ld32(record + 0x14u)});
    const uint32_t child = g.ld32(record + 0x14u);
    if (child == 0)
        return ret(ctx, 0);
    const uint32_t childData = g.ld32(child), childList = g.ld32(child + 0x14u);
    if (childData != 0)
    {
        if (g.ld32(child + 4u) == 0xFFFFFFFFu)
            call(rdram, ctx, runtime, 0x24A4C8u, {childData});
        else
            call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {childData});
    }
    g.st32(child, 0);
    call(rdram, ctx, runtime, g.ld32(kEngine + 0x11Cu), {g.ld32(0x7068D4u), child});
    call(rdram, ctx, runtime, 0x288A98u, {childList});
    g.st32(record + 0x14u, 0);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002891a0

// ===== 0x289298 BuildShapeFromDesc (was 00289298_BuildShapeFromDesc.cpp) =====
// 0x289298 BuildShapeFromDesc (shape, desc): builds shape from a description by its kind (desc+0): 1 through 0x28B838, 2 through 0x28DBA0;
// 3 and 4 through two temporary path builders (0x24DAB8(3, 2 / 3, 1) with a stack result pair): the description is added
// to the first (0x2898F8), its result (0x24D9A8) goes to the second, which shape takes (0x2897A0, 0x289980), and the result
// buffer is freed through the hook at 0x7310D4. Returns shape, or 0 for other kinds or when a step fails
#include "decomp_d.h"
namespace fn_00289298 {
PS2X_DECOMP(0x289298, BuildShapeFromDesc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t shape = arg(ctx, 0), desc = arg(ctx, 1);
    const uint32_t kind = g.ld32(desc);
    const auto result = [&]() { return static_cast<uint32_t>(reg64(ctx, 2)); };
    switch (kind)
    {
    case 1:
    case 2:
        jal(rdram, ctx, runtime, kind == 1 ? 0x28B838u : 0x28DBA0u, {shape, desc});
        ret(ctx, result() != 0 ? shape : 0);
        return;
    case 3:
    case 4:
    {
        const uint32_t pair = frame.at(0);
        g.st32(pair + 4, 0);
        g.st32(pair, 0);
        jal(rdram, ctx, runtime, 0x24DAB8u, {3, 2, pair});
        const uint32_t first = result();
        jal(rdram, ctx, runtime, 0x2898F8u, {desc, first, 0});
        if (result() == 0)
            break;
        jal(rdram, ctx, runtime, 0x24D9A8u, {first, pair});
        jal(rdram, ctx, runtime, 0x24DAB8u, {3, 1, pair});
        const uint32_t second = result();
        jal(rdram, ctx, runtime, 0x2897A0u, {shape, second});
        jal(rdram, ctx, runtime, 0x289980u, {shape, second, 0});
        if (result() == 0)
            break;
        jal(rdram, ctx, runtime, 0x24D9A8u, {second, pair});
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u), {g.ld32(pair)});
        ret(ctx, shape);
        return;
    }
    default:
        break;
    }
    ret(ctx, 0);
}
} // namespace fn_00289298

// ===== 0x289410 IsWord1 (was 00289410_IsWord1.cpp) =====
// 0x289410 IsWord1(obj): 1 when *p is 1, else 0.
#include "ps2x_decomp.h"
namespace fn_00289410 {
PS2X_DECOMP(0x289410, IsWord1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj) == 1 ? 1u : 0u);
}
} // namespace fn_00289410

// ===== 0x289420 IsState2 (was 00289420_IsState2.cpp) =====
// 0x289420 IsState2(object): 1 when the object's first word is 2, else 0.
#include "ps2x_decomp.h"
namespace fn_00289420 {
PS2X_DECOMP(0x289420, IsState2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0)) == 2u ? 1u : 0u);
}
} // namespace fn_00289420

// ===== 0x289430 ReplaceTypedObject (was 00289430_ReplaceTypedObject.cpp) =====
// 0x289430 ReplaceTypedObject(old, new): new when it is old; otherwise lets old's type handler (type +0, jump table
// 0x6ACD80 in the game: 1 -> 0x28B770, 2 -> 0x28D2B0, 3 -> 0x289AD0, 4 -> 0x290E70; 0 and 5 up: none) see it, or when
// old is null makes one (0x2894F0), then returns 0x289298(old, new).
#include "ps2x_decomp.h"
namespace fn_00289430 {
PS2X_DECOMP(0x289430, ReplaceTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    uint32_t old = arg(ctx, 0);
    const uint32_t replacement = arg(ctx, 1);
    if (replacement == old)
        return ret(ctx, old);
    if (old == 0)
        old = call(rdram, ctx, runtime, 0x2894F0u);
    else
    {
        static const uint32_t kHandler[5] = {0, 0x28B770u, 0x28D2B0u, 0x289AD0u, 0x290E70u};
        const uint32_t type = g.ld32(old);
        if (type < 5u && kHandler[type] != 0)
        {
            setReg(ctx, 3, 0x6ACD80u + type * 4u);
            call(rdram, ctx, runtime, kHandler[type], {old});
        }
    }
    call(rdram, ctx, runtime, 0x289298u, {old, replacement});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00289430

// ===== 0x2894F0 AllocFromList7068DC (was 002894f0_AllocFromList7068DC.cpp) =====
// 0x2894F0 AllocFromList7068DC(): takes an entry from the free list at 0x7068DC (memoryFuncs rwmalloc-from-freelist,
// hint 0x301A3) and returns it.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_002894f0 {
PS2X_DECOMP(0x2894F0, AllocFromList7068DC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t fn = g.ld32(rw_engine::kFreeListAlloc);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x700000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(0x7068DCu), 0x301A3u});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002894f0

// ===== 0x289520 DestroyTypedObject (was 00289520_DestroyTypedObject.cpp) =====
// 0x289520 DestroyTypedObject(object): runs the type's destroy handler (type +0, jump table 0x6ACDA0 in the game:
// 1 -> 0x28B770, 2 -> 0x28D2B0, 3 -> 0x289AD0, 4 -> 0x290E70; 0 and 5 up: none, result 0) and gives the object back
// to the free list at 0x7068DC (RwEngineInstance + 0x11C, 0x7310E4); returns the handler's result (0 for no object).
#include "ps2x_decomp.h"
namespace fn_00289520 {
PS2X_DECOMP(0x289520, DestroyTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    if (object == 0)
        return ret(ctx, 0);
    static const uint32_t kHandler[5] = {0, 0x28B770u, 0x28D2B0u, 0x289AD0u, 0x290E70u};
    const uint32_t type = g.ld32(object);
    uint32_t result = 0;
    if (type < 5u && kHandler[type] != 0)
    {
        setReg(ctx, 3, 0x6ACDA0u + type * 4u);
        result = call(rdram, ctx, runtime, kHandler[type], {object});
    }
    call(rdram, ctx, runtime, g.ld32(0x7310E4u), {g.ld32(0x7068DCu), object});
    return ret(ctx, result);
}
} // namespace fn_00289520

// ===== 0x2895E0 DispatchByType2895E0 (was 002895e0_DispatchByType2895E0.cpp) =====
// 0x2895E0 DispatchByType2895E0(object): calls the type's handler (first of three such switches): switches on the object's type (+0, jump table 0x6ACDC0 in the game, read from the ELF):
// type 1 -> 0x28B770, 2 -> 0x28D2B0, 3 -> 0x289AD0, 4 -> 0x290E70 (each called with the object, its result returned); type 0 or
// 5 and up return 0. The game copies the object into argument register 5 first (left there for the callee).
#include "ps2x_decomp.h"
namespace fn_002895e0 {
PS2X_DECOMP(0x2895E0, DispatchByType2895E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    setReg64(ctx, 5, reg64(ctx, 4));
    const uint32_t type = g.ld32(object);
    uint32_t handler = 0;
    switch (type)
    {
    case 1: handler = 0x28B770u; break;
    case 2: handler = 0x28D2B0u; break;
    case 3: handler = 0x289AD0u; break;
    case 4: handler = 0x290E70u; break;
    default: break; // 0 and 5 and up
    }
    if (handler == 0)
        return ret(ctx, 0);
    setReg(ctx, 3, 0x6ACDC0u + type * 4u);
    call(rdram, ctx, runtime, handler, {object});
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_002895e0

// ===== 0x289668 CopyQwords17 (was 00289668_CopyQwords17.cpp) =====
// 0x289668 CopyQwords17(dst, src): copies 17 qwords (0x110 bytes) from src to dst with lq / sq (address low 4 bits
// ignored), two at a time and then the last. v0 = the last qword (all 128 bits).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00289668 {
PS2X_DECOMP(0x289668, CopyQwords17, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t end = src + 0x100;
    do
    {
        const __m128i a = READ128(src & ~0xFu), b = READ128((src + 0x10) & ~0xFu);
        WRITE128(dst & ~0xFu, a);
        WRITE128((dst + 0x10) & ~0xFu, b);
        src += 0x20;
        dst += 0x20;
    } while (src != end);
    const __m128i last = READ128(src & ~0xFu);
    WRITE128(dst & ~0xFu, last);
    ctx->r[2] = last;
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00289668

// ===== 0x289698 FreeToList7068DC (was 00289698_FreeToList7068DC.cpp) =====
// 0x289698 FreeToList7068DC(obj): gives obj back to the free list at 0x7068DC with RwFreeListFree (memoryFuncs).
// Returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"
namespace fn_00289698 {
PS2X_DECOMP(0x289698, FreeToList7068DC, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, g.ld32(0x7068DCu));
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 6, 0x700000u);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree);
    ctx->pc = reg(ctx, 31);
}
} // namespace fn_00289698
