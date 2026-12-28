// Hand-written game functions 0x184658 to 0x189160 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x184658 Construct_184658
//   0x1846F0 Destruct_1846F0
//   0x184778 Refresh_184778
//   0x184830 StaticConstructors_184830
//   0x184850 StaticDestructors_184850
//   0x184870 InitStreamReader_184870
//   0x184B60 Destruct_184B60
//   0x184CA0 StartStream_184CA0
//   0x184E50 StreamFetchUntil
//   0x185090 DrainRingRecords
//   0x185240 PumpStream_185240
//   0x185580 CloneStringRep_185580
//   0x185788 ReplaceString_185788
//   0x185B18 New_185B18
//   0x185B90 DoNothing_185B90
//   0x185B98 DeleteObject_185B98
//   0x185BE8 FadeFactor
//   0x185CB0 Construct_185CB0
//   0x185E70 Dtor_185E70
//   0x186000 HandleMessage_186000
//   0x1864A8 LoadEntries_1864A8
//   0x186A48 FreeEntries_186A48
//   0x186F58 Start_186F58
//   0x187038 Reset_187038
//   0x1870D8 FileStatics_1870D8
//   0x187168 ClearList_187168
//   0x187200 ClearList_187200
//   0x187298 ClearList_187298
//   0x187330 ClearList_187330
//   0x1873C8 CreateSingleton_1873C8
//   0x187410 GetPart24FieldC
//   0x187438 StaticConstructors_187438
//   0x187458 StaticDestructors_187458
//   0x187478 Construct_187478
//   0x187608 HandleMessage_187608
//   0x1879D8 ReadRecords_1879D8
//   0x187BD0 FileStatics_187BD0
//   0x187C50 Create_187C50
//   0x187C98 Destruct_187C98
//   0x187DF0 StaticConstructors_187DF0
//   0x187E10 StaticDestructors_187E10
//   0x187E30 FileStatics_187E30
//   0x187EE8 StaticConstructors_187EE8
//   0x187F08 StaticDestructors_187F08
//   0x187F28 ReadRecords_187F28
//   0x188060 FollowWithinRange
//   0x188288 FileStatics_188288
//   0x1882C0 Return0_1882C0
//   0x1882C8 Return0_1882C8
//   0x1882D0 Return0_1882D0
//   0x1882D8 Return0_1882D8
//   0x1882E0 Return1_1882E0
//   0x1882E8 Call1883B8Ex_1882E8
//   0x188320 Call1883B8Ex_188320
//   0x188358 Destroy_188358
//   0x1883B8 InitState1883B8
//   0x188410 Call188B10Ex_188410
//   0x188438 Call188B68Ex_188438
//   0x188460 Call188060Ex_188460
//   0x1884A8 StaticConstructors_1884A8
//   0x1884C8 CreateInstance_1884C8
//   0x1885F8 PickTargets_1885F8
//   0x188A60 DeleteList_188A60
//   0x188B10 AddUnless188BD8
//   0x188B68 RemoveAt188BD8
//   0x188BD8 FindWordIndex
//   0x188C30 NotifyListener_188C30
//   0x188C78 FindMatchingChild_188C78
//   0x188CF8 ReadRecords_188CF8
//   0x188ED0 Close_188ED0
//   0x188FD0 FileStatics_188FD0
//   0x189050 Create_189050
//   0x189098 Call189500_189098
//   0x1890B8 Construct_1890B8
//   0x189160 Construct_189160

// ===== 0x184658 Construct_184658 (was 00184658_Construct_184658.cpp) =====
// 0x184658 Construct_184658(obj): base constructor func_11F768 (0x11F768)(obj), +0x14C0 .. +0x14CC = 0, vtables
// +0x3C = 0x698290, +0x48 = 0x698170, +0x84 = 0x698130, +0x314 = 0x698118, +0x34 = 0x6982B0, +0x14D0 = 1, joins the
// per-frame list: func_1FF260 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000); returns obj
#include "ps2x_decomp.h"
namespace fn_00184658 {
PS2X_DECOMP(0x184658, Construct_184658, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x11F768u);
    for (uint32_t off = 0x14C0; off <= 0x14CC; off += 4)
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x698290u);
    g.st32(obj + 0x48, 0x698170u);
    g.st32(obj + 0x84, 0x698130u);
    g.st32(obj + 0x314, 0x698118u);
    g.st32(obj + 0x34, 0x6982B0u);
    g.st32(obj + 0x14D0, 1);
    setReg(ctx, 8, 0x698130u);
    setReg(ctx, 9, 0x698118u);
    setReg(ctx, 10, 0x6982B0u);
    setReg(ctx, 11, 1);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00184658

// ===== 0x1846F0 Destruct_1846F0 (was 001846f0_Destruct_1846F0.cpp) =====
// 0x1846F0 Destruct_1846F0(obj, flags): vtables +0x3C = 0x698290, +0x48 = 0x698170, +0x84 = 0x698130, +0x314 =
// 0x698118, +0x34 = 0x6982B0; func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880); then the base func_11FF30 (0x11FF30)(obj,
// flags)
#include "ps2x_decomp.h"
namespace fn_001846f0 {
PS2X_DECOMP(0x1846F0, Destruct_1846F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x698290u);
    g.st32(obj + 0x48, 0x698170u);
    g.st32(obj + 0x84, 0x698130u);
    g.st32(obj + 0x314, 0x698118u);
    g.st32(obj + 0x34, 0x6982B0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x11FF30u);
    retVoid(ctx);
}
} // namespace fn_001846f0

// ===== 0x184778 Refresh_184778 (was 00184778_Refresh_184778.cpp) =====
// 0x184778 Refresh_184778(obj): Reset_125690 (0x125690)(obj); then, depending on obj->+0x14C0:
// set: ForEachChild_13BBC0 (0x13BBC0)(obj, +0xC4, 1), obj's virtual method at vtable +0x34 slot 0xB0 (int16 delta
// at +0xB0, method at +0xB4) with +0x14C4, and SetField18AndNotify_1672B8 (0x1672B8)(+0xEAC, 1) when that is set;
// clear: ForEachChild_13BBC0(obj, +0xC4, 0), the same method with the word 0x338A1C, ClearFields1C8To208
// (0x1019F0)(obj) and SetField18AndNotify_1672B8(+0xEAC, 0)
#include "ps2x_decomp.h"
namespace fn_00184778 {
PS2X_DECOMP(0x184778, Refresh_184778, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x125690u);
    const bool on = g.ld32(obj + 0x14C0) != 0;
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    setReg(ctx, 6, on ? 1u : 0u);
    call(rdram, ctx, runtime, 0x13BBC0u);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 5, on ? g.ld32(obj + 0x14C4) : g.ld32(0x338A1Cu));
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    setReg(ctx, 4, obj + delta);
    call(rdram, ctx, runtime, method);
    if (!on)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x1019F0u);
    }
    if (const uint32_t target = g.ld32(obj + 0xEAC); target != 0)
        call(rdram, ctx, runtime, 0x1672B8u, {target, on ? 1u : 0u});
    retVoid(ctx);
}
} // namespace fn_00184778

// ===== 0x184830 StaticConstructors_184830 (was 00184830_StaticConstructors_184830.cpp) =====
// 0x184830 StaticConstructors_184830(): runs the static constructors of one source file: func_1844F8 (0x1844F8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00184830 {
PS2X_DECOMP(0x184830, StaticConstructors_184830, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1844F8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00184830

// ===== 0x184850 StaticDestructors_184850 (was 00184850_StaticDestructors_184850.cpp) =====
// 0x184850 StaticDestructors_184850(): runs the static destructors of one source file: func_1844F8 (0x1844F8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00184850 {
PS2X_DECOMP(0x184850, StaticDestructors_184850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1844F8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00184850

// ===== 0x184870 InitStreamReader_184870 (was 00184870_InitStreamReader_184870.cpp) =====
// 0x184870 InitStreamReader(reader, path, entries, size, rate f12): sets up a streamed file reader: state 1, the
// name at 0x6985B0, the path, the rate, a 0x40000-byte buffer (+8), an entry table of (entries + 1) * 16 bytes
// (+0x1C, count +0x24) and a 2 * size table (+0x2C, size +0x34), all from the allocator hook at [0x7310D0] and
// cleared, -1 at +0x50 and the rest 0. When the file opens (OpenFile 0x205110) its handle's position (+0x10, 64
// bits) gives the bytes left (+0x58) and the offset in its 0x800 sector (+0x5C) before it is registered
// (RegisterAndRefresh 0x205F98). The stream path is built in a string (copy of the empty one at 0x338A38, assigned
// 0x698580 then 0x698588 by ReplaceString 0x185788) and opened at that position (OpenStreamFile 0x182BB0; 0x698598
// for an empty string). The reader becomes [0x338A30] and gets the two handlers 0x6F8880 / 0x6F8898
// (Call1FECD8IfNot701A70 0x1FF260). The string is released. Returns the reader.
#include "ps2x_decomp.h"
namespace fn_00184870 {
PS2X_DECOMP(0x184870, InitStreamReader, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reader = arg(ctx, 0), path = arg(ctx, 1), entries = arg(ctx, 2);
    const uint32_t tableSize = arg(ctx, 3) << 1;
    const Frame frame(ctx, 0x80);
    const uint32_t name = frame.at(0); // the string's text
    const int saves[7][2] = {{20, 0x30}, {16, 0x70}, {17, 0x60}, {18, 0x50}, {19, 0x40}, {21, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, reader);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    const auto args = [&](std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    const auto put = [&](uint32_t off, uint32_t v) { g.st32(reader + off, v); };
    constexpr uint32_t kAllocHook = 0x730FC8u + 0x108u, kEmpty = 0x338A38u, kFreeLists = 0x338290u;

    g.stf(reader + 0x14u, ctx->f[12]);
    put(0, 1u);
    put(0x10u, path);
    put(4u, 0x6985B0u);
    put(0xCu, 0u);
    const auto alloc = [&](uint32_t bytes) {
        args({bytes, 0u});
        return callAt(g.ld32(kAllocHook));
    };
    put(8u, alloc(0x40000u));
    const uint32_t entryBytes = (entries + 1u) << 4;
    put(0x1Cu, alloc(entryBytes));
    put(0x24u, entries);
    put(0x20u, 0u);
    const uint32_t table = alloc(tableSize);
    put(0x34u, tableSize);
    for (uint32_t off : {0x30u, 0x28u, 0x38u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x54u, 0x18u, 0x4Cu, 0x68u, 0x64u})
        put(off, 0u);
    g.stf(reader + 0x50u, -1.0f);
    ctx->f[0] = -1.0f;
    put(0x2Cu, table);
    args({g.ld32(reader + 0x1Cu), 0u, entryBytes});
    callAt(0x3124F4u); // memset
    args({g.ld32(reader + 0x2Cu), 0u, g.ld32(reader + 0x34u)});
    callAt(0x3124F4u);
    put(0x60u, 0u);
    put(0x58u, 0u);
    put(0x5Cu, 0u);
    args({g.ld32(reader + 0x10u), 0u, 0u});
    const uint32_t file = callAt(0x205110u); // OpenFile_205110
    uint64_t position = 0;
    if (file != 0)
    {
        const uint32_t handle = g.ld32(file + 0xCu);
        if (handle != 0)
        {
            position = g.ldu64(handle + 0x10u);
            const uint64_t end = g.ldu64(handle);
            put(0x58u, static_cast<uint32_t>(end - position));
            put(0x5Cu, static_cast<uint32_t>(position - ((position >> 11) << 11)));
        }
        setReg(ctx, 4, file);
        callAt(0x205F98u); // RegisterAndRefresh
    }

    // the stream path, in a string
    uint32_t text;
    if (g.ld32(kEmpty + 0xCu) != 0)
    {
        setReg(ctx, 4, kEmpty);
        text = callAt(0x185580u); // CloneStringRep
    }
    else
    {
        g.st32(kEmpty + 8u, g.ld32(kEmpty + 8u) + 1u);
        text = kEmpty + 0x10u;
    }
    g.st32(name, text);
    for (uint32_t part : {0x698580u, 0x698588u})
    {
        setReg(ctx, 4, part);
        const uint32_t len = callAt(0x312AE0u); // strlen
        args({name, 0u});
        setReg64(ctx, 6, ~0ull);
        setReg(ctx, 7, part);
        setReg(ctx, 8, len);
        callAt(0x185788u); // ReplaceString
    }
    const uint32_t now = g.ld32(name), length = g.ld32(now - 0x10u);
    if (length != 0)
        g.st8(now + length, 0u);
    setReg(ctx, 4, length != 0 ? g.ld32(name) : 0x698598u);
    setReg64(ctx, 5, position);
    callAt(0x182BB0u); // OpenStreamFile

    g.st32(0x338A30u, reader);
    args({reader, 0x6F8880u, 0u, 0x8000u});
    callAt(0x1FF260u); // Call1FECD8IfNot701A70
    args({reader, 0x6F8898u, 0u, 0x8000u});
    callAt(0x1FF260u);

    // release the string
    const uint32_t held = g.ld32(name), rep = held - 0x10u;
    const uint32_t refs = g.ld32(rep + 8u) - 1u;
    g.st32(rep + 8u, refs);
    if (refs == 0)
    {
        const uint32_t capacity = g.ld32(rep + 4u);
        if (capacity + 0x10u > 0x80u)
        {
            setReg(ctx, 4, rep);
            callAt(0x315218u); // Free
        }
        else
        {
            const uint32_t list = kFreeLists + (((capacity + 0x17u) >> 3) - 1u) * 4u;
            g.st32(held - 0x10u, g.ld32(list));
            g.st32(list, rep);
        }
    }
    finish();
}
} // namespace fn_00184870

// ===== 0x184B60 Destruct_184B60 (was 00184b60_Destruct_184B60.cpp) =====
// 0x184B60 Destruct_184B60(obj, flags): vtable 0x6985B0 (+4). When obj->+0x68 is set it shuts the movie player down
// (func_181530 0x181530 with 0x6CBC40, Forward326798To326720 0x326798 on 0x338A2C and 0x338A28, Free 0x315218 of
// 0x338A20, the globals 0x338A20..0x338A2C cleared, Shutdown_182E80 0x182E80, Run2E8E00Mode46 0x2EB9A8 and
// ClearBit24AndNotify 0x2EBA88 with 1, Open_10E340 0x10E340 and SetFieldCOnce 0x10E398 on 0x3382F0). Then
// unregisters 0x6F8880 / 0x6F8898 (ReleaseRef 0x1FEC30), clears 0x338A30 when it is obj, destroys +0x2C, +0x1C and
// +8 through the RwEngineInstance function 0x7310D4 and ends with Dtor_6A35D0 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00184b60 {
PS2X_DECOMP(0x184B60, Destruct_184B60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int64_t obj64 = static_cast<int64_t>(reg64(ctx, 4));
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    g.st32(obj + 4, 0x6985B0u);
    setReg(ctx, 2, 0x6985B0u);
    if (g.ld32(obj + 0x68) != 0)
    {
        call(rdram, ctx, runtime, 0x181530u, {0x6CBC40u});
        call(rdram, ctx, runtime, 0x326798u, {g.ld32(0x338A2Cu)});
        call(rdram, ctx, runtime, 0x326798u, {g.ld32(0x338A28u)});
        g.st32(0x338A24u, 0);
        g.st32(0x338A2Cu, 0);
        call(rdram, ctx, runtime, 0x315218u, {0});
        call(rdram, ctx, runtime, 0x315218u, {g.ld32(0x338A20u)});
        g.st32(0x338A28u, 0);
        g.st32(0x338A20u, 0);
        call(rdram, ctx, runtime, 0x182E80u);
        call(rdram, ctx, runtime, 0x2EB9A8u, {1});
        call(rdram, ctx, runtime, 0x2EBA88u, {1});
        call(rdram, ctx, runtime, 0x10E340u, {g.ld32(0x3382F0u)});
        call(rdram, ctx, runtime, 0x10E398u, {g.ld32(0x3382F0u)});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6F8898u});
    setReg(ctx, 3, 0x340000u);
    if (static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x338A30u))) == obj64)
        g.st32(0x338A30u, 0);
    for (uint32_t off : {0x2Cu, 0x1Cu, 0x8u})
        call(rdram, ctx, runtime, g.ld32(0x7310D4u), {g.ld32(obj + off)});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_00184b60

// ===== 0x184CA0 StartStream_184CA0 (was 00184ca0_StartStream_184CA0.cpp) =====
// 0x184CA0 StartStream_184CA0(obj): v0 = 0 unless obj+0x3C is above 0x1FFFF or +0x48 is set; v0 = 1 when +0x40
// (started) is already set. Otherwise, unless +0x44 is set, it scans the buffer obj+8 (obj+0xC bytes left) for a
// chunk {tag half, size half, ...} with tag 0xFF10 while at least 5 bytes are left and the chunk (size + 4) fits,
// adding the found chunk's length to obj+0x38. With a chunk found it
// marks it (tag = 0xFFFF), sets +0x44, keeps its word +8 in +0x60, stops the sound (Clear_10E3B0 (0x10E3B0) and
// StopAll_10C278 (0x10C278) on the word 0x3382F0), opens the stream (Run2E8E00Mode44 (0x2EB958)(1), OpenStreamPort
// (0x2EB9F8)(1)), allocates two buffers (WithMallocLock31E2B0 (0x315168)(0x40, 0xC000 / 0x800) -> 0x338A20 /
// 0x338A24) and two more (Query324BB8Small (0x3266B0)(0x6000 / 0x800) -> 0x338A28 / 0x338A2C), starts InitStream_181320
// (0x181320)(0x6CBC40, buf0, 0xC000, buf2, 0x6000, buf1, buf3, 0x800) and sets +0x68. Ends by setting +0x40; v0 = 1.
#include "ps2x_decomp.h"
namespace fn_00184ca0 {
PS2X_DECOMP(0x184CA0, StartStream_184CA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    if (static_cast<int32_t>(g.ld32(obj + 0x3C)) <= 0x1FFFF && g.ld32(obj + 0x48) == 0)
        return ret(ctx, 0);
    if (g.ld32(obj + 0x40) != 0)
        return ret(ctx, 1);
    if (g.ld32(obj + 0x44) == 0)
    {
        int32_t left = static_cast<int32_t>(g.ld32(obj + 0xC));
        uint32_t at = g.ld32(obj + 8);
        uint32_t found = 0;
        while (left >= 5)
        {
            const int32_t length = static_cast<int32_t>(g.ld16(at + 2)) + 4;
            if (left < length)
                break;
            const uint16_t tag = g.ld16(at);
            left -= length;
            if (tag == 0xFF10)
            {
                g.st32(obj + 0x38, g.ld32(obj + 0x38) + static_cast<uint32_t>(length));
                found = at;
                break;
            }
            at += static_cast<uint32_t>(length);
        }
        if (found != 0)
        {
            g.st16(found, 0xFFFF);
            g.st32(obj + 0x44, 1);
            g.st32(obj + 0x60, g.ld32(found + 8));
            setReg(ctx, 5, static_cast<uint32_t>(left));
            setReg(ctx, 6, found);
            setReg(ctx, 7, 0xFF10);
            call(rdram, ctx, runtime, 0x10E3B0u, {g.ld32(0x3382F0u)});
            call(rdram, ctx, runtime, 0x10C278u, {g.ld32(0x3382F0u)});
            call(rdram, ctx, runtime, 0x2EB958u, {1});
            call(rdram, ctx, runtime, 0x2EB9F8u, {1});
            g.st32(0x338A20u, call(rdram, ctx, runtime, 0x315168u, {0x40, 0xC000}));
            g.st32(0x338A24u, call(rdram, ctx, runtime, 0x315168u, {0x40, 0x800}));
            g.st32(0x338A28u, call(rdram, ctx, runtime, 0x3266B0u, {0x6000}));
            const uint32_t small = call(rdram, ctx, runtime, 0x3266B0u, {0x800});
            g.st32(0x338A2Cu, small);
            call(rdram, ctx, runtime, 0x181320u,
                 {0x6CBC40u, g.ld32(0x338A20u), 0xC000, g.ld32(0x338A28u), 0x6000, g.ld32(0x338A24u), small, 0x800});
            g.st32(obj + 0x68, 1);
        }
    }
    g.st32(obj + 0x40, 1);
    ret(ctx, 1);
}
} // namespace fn_00184ca0

// ===== 0x184E50 StreamFetchUntil (was 00184e50_StreamFetchUntil.cpp) =====
// 0x184E50 StreamFetchUntil(q, id, size, minp, time f12, maxp in t0): the stream slot q->+0x1C[id] (0x10
// bytes: id, previous, current, size) gets its two buffers from q->+0x2C on first use (q->+0x30 grows by twice
// size); q->+0x50 = time, +0x54 = 1.0; while the current sample's time (+4) is not past time, takes the next record
// with this id from the queue at q->+8 (q->+0xC bytes; q->+0x38 grows by its size + 4): current goes to previous
// (0x1D7F70), the record's data to current, the record's id becomes 0xFFFF; then updates *minp / *maxp with the
// samples as the game does (its *maxp test stores to *minp unless time < current); q->+0x18 = 1 when the current
// sample is more than 0.5 behind; returns 1

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00184e50 {
PS2X_DECOMP(0x184E50, StreamFetchUntil, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0), id = arg(ctx, 1), size = arg(ctx, 2), minp = arg(ctx, 3), maxp = reg(ctx, 8);
    const float time = farg(ctx, 0);
    const uint32_t slot = g.ld32(q + 0x1C) + id * 16;
    auto stamp = [&](uint32_t sample) { return g.ldf(sample + 4); };
    if (g.ld32(slot + 4) == 0)
    {
        g.st32(slot + 0, id);
        g.st32(slot + 4, g.ld32(q + 0x2C) + g.ld32(q + 0x30));
        const uint32_t used = g.ld32(q + 0x30) + size;
        g.st32(q + 0x30, used);
        g.st32(slot + 8, g.ld32(q + 0x2C) + used);
        g.st32(slot + 0xC, size);
        g.st32(q + 0x30, g.ld32(q + 0x30) + size);
    }
    g.stf(q + 0x50, time);
    g.stf(q + 0x54, 1.0f);
    if (setCC(ctx, FPU_C_LE_S(stamp(g.ld32(slot + 8)), time)))
    {
        while (true)
        {
            int32_t left = static_cast<int32_t>(g.ld32(q + 0xC));
            const uint64_t want = static_cast<uint64_t>(sext(g.ld32(slot)));
            uint32_t rec = g.ld32(q + 8), found = 0;
            while (left >= 5)
            {
                const int32_t step = static_cast<int32_t>(g.ld16(rec + 2) + 4u);
                if (left < step)
                    break;
                left -= step;
                if (static_cast<uint64_t>(g.ld16(rec)) == want)
                {
                    g.st32(q + 0x38, g.ld32(q + 0x38) + static_cast<uint32_t>(step));
                    found = rec;
                    break;
                }
                rec += static_cast<uint32_t>(step);
            }
            if (found == 0)
                break;
            call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(slot + 4), g.ld32(slot + 8), g.ld32(slot + 0xC)});
            g.st32(g.ld32(slot + 8), g.ld32(slot + 4));
            call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(slot + 8) + 4, found + 4, g.ld16(found + 2)});
            g.st16(found, 0xFFFF);
            if (!setCC(ctx, FPU_C_LE_S(stamp(g.ld32(slot + 8)), time)))
                break;
        }
    }
    {
        const uint32_t prev = g.ld32(slot + 4);
        const float tp = stamp(prev);
        if (setCC(ctx, FPU_C_LT_S(stamp(g.ld32(minp)), tp)) && setCC(ctx, FPU_C_LT_S(tp, time)))
            g.st32(minp, prev);
    }
    const uint32_t cur = g.ld32(slot + 8);
    const float tc = stamp(cur), tmax = stamp(g.ld32(maxp));
    ctx->f[0] = tmax;
    if (setCC(ctx, FPU_C_LT_S(tc, tmax)))
    {
        if (!setCC(ctx, FPU_C_LT_S(time, tc)))
            g.st32(minp, cur);
        else
            g.st32(maxp, cur);
    }
    const float t = stamp(g.ld32(slot + 8));
    if (setCC(ctx, FPU_C_LT_S(t, time)))
    {
        ctx->f[0] = 0.5f;
        if (setCC(ctx, FPU_C_LT_S(0.5f, FPU_SUB_S(time, t))))
            g.st32(q + 0x18, 1);
    }
    ret(ctx, 1);
}
} // namespace fn_00184e50

// ===== 0x185090 DrainRingRecords (was 00185090_DrainRingRecords.cpp) =====
// 0x185090 DrainRingRecords(q): asks the ring at 0x6CBC40 for its free space (GetRingSpace (0x181618), up to
// two parts: pointer / length at sp+0 / +4 and sp+8 / +0xC), then walks the records at q->+8 (q->+0xC bytes: a
// 16-bit id, a 16-bit size, the data) and copies (0x1D7F70) each one whose id is q->+0x60 into that space while it
// fits, splitting it over the two parts when needed; a copied record gets the id 0xFFFF and q->+0x38 grows by its
// size + 4; finally 0x1816C8(ring, bytes copied) and returns what that returned
#include "ps2x_decomp.h"
namespace fn_00185090 {
PS2X_DECOMP(0x185090, DrainRingRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0);
    const uint32_t ring = 0x6CBC40u;
    const Frame frame(ctx, 0xB0);
    const uint32_t ptrA = frame.at(0), lenA = frame.at(4), ptrB = frame.at(8), lenB = frame.at(0xC);
    g.st32(lenA, 0);
    g.st32(lenB, 0);
    g.st32(ptrA, 0);
    g.st32(ptrB, 0);
    setReg(ctx, 8, lenB);
    call(rdram, ctx, runtime, 0x181618u, {ring, ptrA, lenA, ptrB});
    int32_t left = static_cast<int32_t>(g.ld32(q + 0xC));
    uint32_t rec = g.ld32(q + 8);
    uint32_t copied = 0;
    while (left >= 5)
    {
        const uint32_t size = g.ld16(rec + 2);
        const int32_t step = static_cast<int32_t>(size + 4);
        if (left < step)
            break;
        if (static_cast<uint64_t>(g.ld16(rec)) != static_cast<uint64_t>(sext(g.ld32(q + 0x60))))
        {
            left -= step;
            rec += static_cast<uint32_t>(step);
            continue;
        }
        if (!(static_cast<int32_t>(g.ld32(lenA) + g.ld32(lenB)) < static_cast<int32_t>(size)))
        {
            g.st16(rec, 0xFFFF);
            g.st32(q + 0x38, g.ld32(q + 0x38) + static_cast<uint32_t>(step));
            const uint32_t data = rec + 4;
            const uint32_t room = g.ld32(lenA);
            const uint32_t size2 = g.ld16(rec + 2);
            const int32_t over = static_cast<int32_t>(size2 - room);
            if (over > 0)
            {
                const uint32_t first = size2 - static_cast<uint32_t>(over);
                call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(ptrA), data, first});
                call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(ptrB), data + first, static_cast<uint32_t>(over)});
                g.st32(ptrA, g.ld32(ptrA) + first);
                g.st32(ptrB, g.ld32(ptrB) + static_cast<uint32_t>(over));
                g.st32(lenA, g.ld32(lenA) - first);
                g.st32(lenB, g.ld32(lenB) - static_cast<uint32_t>(over));
            }
            else
            {
                call(rdram, ctx, runtime, 0x1D7F70u, {g.ld32(ptrA), data, size2});
                g.st32(ptrA, g.ld32(ptrA) + g.ld16(rec + 2));
                g.st32(lenA, g.ld32(lenA) - g.ld16(rec + 2));
            }
            copied += g.ld16(rec + 2);
            left -= step;
            rec += static_cast<uint32_t>(step);
            continue;
        }
        break;
    }
    call(rdram, ctx, runtime, 0x1816C8u, {ring, copied});
    retVoid(ctx);
}
} // namespace fn_00185090

// ===== 0x185240 PumpStream_185240 (was 00185240_PumpStream_185240.cpp) =====
// 0x185240 PumpStream_185240(stream, msg): for the update messages (msg->+0 is the word at 0x6F8880 or 0x6F8898)
// keeps the stream's record buffer (+8 base, +0xC bytes held) fed. With no size (+0x58) it just sets +0x48 (done).
// While not done and 0x8000 bytes fit under 0x40000 it reads a block (ReadAsync_182ED0 0x182ED0 into 0x6C3C40),
// adds it to +0x3C (marking done at +0x58) and appends it (MemCopy1D7F70 0x1D7F70). With data read: drops +0x5C
// consumed bytes from the front, skips used records (type 0xFFFF; records are a u16 type, u16 length + 4) up to the
// first 0xFF01 one, which is marked used (its float goes to the stack). With +0x4C set the second message starts
// the stream 0x6CBC40 (StartStream_1813C8, +0x64 = 1) and the first stops it (Start_181450, +0x64 = 0); with +0x60
// set it drains records (DrainRingRecords 0x185090), updates the stream (func_181130) and, when +0x4C is clear and
// IsField5CAtLeast48 agrees, starts the read (StartRead_1814C0) and sets +0x4C. Past 0x2000 at +0x38 it packs the
// unused records to the front and clears +0x38. Returns the last value the game leaves in v0.
#include "ps2x_decomp.h"
namespace fn_00185240 {
PS2X_DECOMP(0x185240, PumpStream_185240, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t streamer = 0x6CBC40u, block = 0x6C3C40u;
    const uint32_t memCopy = 0x1D7F70u;

    const uint32_t kind = g.ld32(msg);
    if (kind != g.ld32(0x6F8880u) && kind != g.ld32(0x6F8898u))
        return ret(ctx, 0x700000u);
    if (g.ld32(stream + 0x58) == 0)
    {
        g.st32(stream + 0x48, 1);
        return ret(ctx, 1);
    }

    // read the next block
    uint32_t left = g.ld32(stream + 0xC); // what v0 holds when nothing was read
    if (g.ld32(stream + 0x48) == 0)
    {
        if (int32_t(0x40000u - g.ld32(stream + 0xC)) > 0x7FFF)
        {
            int32_t got = int32_t(call(rdram, ctx, runtime, 0x182ED0u, {block, 0x8000}));
            const int32_t size = int32_t(g.ld32(stream + 0x58));
            const int32_t total = int32_t(g.ld32(stream + 0x3C)) + got;
            g.st32(stream + 0x3C, uint32_t(total));
            if (!(total < size))
            {
                g.st32(stream + 0x48, 1);
                got -= total - size;
            }
            left = call(rdram, ctx, runtime, memCopy, {g.ld32(stream + 8) + g.ld32(stream + 0xC), block, uint32_t(got)});
            g.st32(stream + 0xC, g.ld32(stream + 0xC) + uint32_t(got));
        }
        else
            left = 0x6C0000u;
    }
    // PS2RECOMP-QUIRK: blez tests the low 32 bits.
    const int32_t read = int32_t(g.ld32(stream + 0x3C));
    if (read <= 0)
        return ret(ctx, left);

    // drop the consumed bytes from the front (the copy moves the whole held length)
    const uint32_t consumed = g.ld32(stream + 0x5C);
    if (consumed != 0 && int32_t(consumed) < int32_t(g.ld32(stream + 0xC)))
    {
        g.st32(stream + 0x3C, uint32_t(read) - consumed);
        const uint32_t base = g.ld32(stream + 8);
        call(rdram, ctx, runtime, memCopy, {base, base + consumed, g.ld32(stream + 0xC)});
        const uint32_t held = g.ld32(stream + 0xC);
        const uint32_t drop = g.ld32(stream + 0x5C);
        g.st32(stream + 0x5C, 0);
        g.st32(stream + 0xC, held - drop);
    }

    // skip used records up to the first 0xFF01 one, which is taken
    int32_t remain = int32_t(g.ld32(stream + 0xC));
    uint32_t at = g.ld32(stream + 8);
    setReg(ctx, 8, frame.at(0)); // t0 = the float's slot, seen by the calls below
    if (remain >= 5)
    {
        setReg(ctx, 7, 0xFF01);
        setReg(ctx, 6, 0xFFFF);
        while (true)
        {
            const int32_t length = int32_t(g.ld16(at + 2)) + 4;
            if (remain < length)
                break;
            const uint32_t type = g.ld16(at);
            if (type == 0xFF01)
            {
                ctx->f[0] = g.ldf(at + 4);
                g.stf(frame.at(0), ctx->f[0]);
                g.st16(at, 0xFFFF);
                break;
            }
            if (type != 0xFFFF)
                break;
            remain -= length;
            at += uint32_t(length);
            if (remain < 5)
                break;
        }
    }
    setReg(ctx, 4, uint32_t(remain));
    setReg(ctx, 5, at);

    if (g.ld32(stream + 0x4C) != 0)
    {
        if (g.ld32(msg) == g.ld32(0x6F8898u))
        {
            if (g.ld32(stream + 0x64) == 0)
            {
                g.st32(stream + 0x64, 1);
                call(rdram, ctx, runtime, 0x1813C8u, {streamer});
            }
        }
        else if (g.ld32(stream + 0x64) != 0)
        {
            g.st32(stream + 0x64, 0);
            call(rdram, ctx, runtime, 0x181450u, {streamer});
        }
    }
    if (g.ld32(stream + 0x60) != 0)
    {
        call(rdram, ctx, runtime, 0x185090u, {stream});
        call(rdram, ctx, runtime, 0x181130u, {streamer});
        if (g.ld32(stream + 0x4C) == 0 && call(rdram, ctx, runtime, 0x181748u, {streamer}) != 0)
        {
            call(rdram, ctx, runtime, 0x1814C0u, {streamer});
            g.st32(stream + 0x4C, 1);
        }
    }
    if (int32_t(g.ld32(stream + 0x38)) < 0x2001)
        return ret(ctx, 1);

    // pack the records still in use to the front
    int32_t size = int32_t(g.ld32(stream + 0xC));
    uint32_t from = g.ld32(stream + 8), to = from;
    g.st32(stream + 0xC, 0);
    while (size >= 5)
    {
        const int32_t length = int32_t(g.ld16(from + 2)) + 4;
        if (size < length)
        {
            // a partial record: keep the rest as it is
            if (from != to)
                call(rdram, ctx, runtime, memCopy, {to, from, uint32_t(size)});
            g.st32(stream + 0xC, g.ld32(stream + 0xC) + uint32_t(size));
            size = 0;
            break;
        }
        if (g.ld16(from) != 0xFFFF)
        {
            if (from != to)
                call(rdram, ctx, runtime, memCopy, {to, from, uint32_t(length)});
            g.st32(stream + 0xC, g.ld32(stream + 0xC) + uint32_t(length));
            to += uint32_t(length);
        }
        size -= length;
        from += uint32_t(length);
    }
    // PS2RECOMP-QUIRK: blez tests the low 32 bits.
    if (size <= 0)
    {
        g.st32(stream + 0x38, 0);
        return ret(ctx, 1);
    }
    if (from != to)
        call(rdram, ctx, runtime, memCopy, {to, from, uint32_t(size)});
    const uint32_t held = g.ld32(stream + 0xC) + uint32_t(size);
    g.st32(stream + 0xC, held);
    g.st32(stream + 0x38, 0);
    ret(ctx, held);
}
} // namespace fn_00185240

// ===== 0x185580 CloneStringRep_185580 (was 00185580_CloneStringRep_185580.cpp) =====
// 0x185580 CloneStringRep(rep): a new copy of a string's rep {length, capacity, refs, -, text at +0x10}. The
// capacity is the smallest power of two from 16 that holds length + 1. A block of capacity + 0x10 bytes over 0x80
// comes from Malloc (0x3151C8); when that fails, the out-of-memory handler at [0x33828C] runs and Malloc is tried
// again, or with no handler the message (0x681878 / 0x6985A0) goes out, the program exits (0x1F6980) and whatever
// that returns is called. Smaller blocks come from the free lists at 0x338290 (one per 8 bytes), refilled with 20
// blocks from the chunk allocator (0x1095F0, which may give fewer) when empty. The new rep has the capacity,
// refs 1, the text copied (MemCopy 0x1D7F70, when not empty) and the length. Returns its text.
#include "ps2x_decomp.h"
namespace fn_00185580 {
PS2X_DECOMP(0x185580, CloneStringRep, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rep = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t count = frame.at(0);
    const int saves[9][2] = {{17, 0x80}, {18, 0x70}, {16, 0x90}, {19, 0x60}, {20, 0x50},
                             {21, 0x40}, {22, 0x30}, {23, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    constexpr uint32_t kMalloc = 0x3151C8u, kOomHandler = 0x33828Cu, kFreeLists = 0x338290u;

    const uint32_t need = g.ld32(rep) + 1u;
    uint32_t capacity = 16;
    while (capacity < need)
        capacity <<= 1;
    const uint32_t bytes = capacity + 0x10u;
    uint32_t block;
    if (bytes > 0x80u) // from Malloc, retrying through the out-of-memory handler
    {
        setReg(ctx, 4, bytes);
        block = callAt(kMalloc);
        while (block == 0)
        {
            uint32_t handler = g.ld32(kOomHandler);
            setReg(ctx, 4, 0x681878u);
            if (handler == 0)
            {
                setReg(ctx, 5, 0x6985A0u);
                const uint32_t out = callAt(0x299248u); // OstreamPutCString
                setReg(ctx, 4, out);
                callAt(0x299850u);
                setReg(ctx, 4, 1u);
                handler = callAt(0x1F6980u); // Run1F6858Then1F63A0 (exit)
            }
            call(rdram, ctx, runtime, handler, {});
            setReg(ctx, 4, bytes);
            block = callAt(kMalloc);
        }
    }
    else // from a free list
    {
        const uint32_t size = (capacity + 0x17u) & ~7u;
        const uint32_t list = kFreeLists + ((size >> 3) - 1u) * 4u;
        block = g.ld32(list);
        if (block != 0)
            g.st32(list, g.ld32(block));
        else // refill: the first block is ours, the rest are linked into the list
        {
            g.st32(count, 20u);
            setReg(ctx, 4, size);
            setReg(ctx, 5, count);
            const uint32_t chunk = callAt(0x1095F0u);
            const uint32_t got = g.ld32(count);
            if (got != 1u)
            {
                uint32_t at = chunk + size;
                g.st32(list, at);
                for (uint32_t k = 1; k != got - 1u; ++k, at += size)
                    g.st32(at, at + size);
                g.st32(at, 0u);
            }
            block = chunk;
        }
    }

    g.st32(block + 4u, capacity);
    g.st32(block + 8u, 1u);
    g.st32(block + 0xCu, 0u);
    const uint32_t text = block + 0x10u;
    if (g.ld32(rep) != 0)
    {
        setReg(ctx, 4, text);
        setReg(ctx, 5, rep + 0x10u);
        setReg(ctx, 6, g.ld32(rep));
        callAt(0x1D7F70u); // MemCopy1D7F70
    }
    g.st32(block, g.ld32(rep));
    finish(text);
}
} // namespace fn_00185580

// ===== 0x185788 ReplaceString_185788 (was 00185788_ReplaceString_185788.cpp) =====
// 0x185788 ReplaceString(str, pos, n1, src, n2): std::string::replace on the game's string ({text}, with the rep
// {length, capacity, refs, flag} 0x10 bytes before the text). Replaces n = min(length - pos, n1) characters at pos
// with n2 from src and clears the flag. When the rep is shared, too small or more than twice as big as needed
// (capacity a power of two from 16 for the new length + 1), a new rep is made the way CloneStringRep (0x185580)
// makes one (Malloc with the out-of-memory retry, or the free lists at 0x338290 refilled through 0x1095F0), the
// three parts are copied in (MemCopy 0x1D7F70) and the old rep released (Free 0x315218 or back to its free list
// when no one else holds it). Else the tail moves in place (memmove 0x3123F8) and src is copied in. Returns str.
#include "ps2x_decomp.h"
namespace fn_00185788 {
PS2X_DECOMP(0x185788, ReplaceString, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t str = arg(ctx, 0), pos = arg(ctx, 1), n1 = arg(ctx, 2), src = arg(ctx, 3), n2 = arg(ctx, 4);
    const Frame frame(ctx, 0xC0);
    const uint32_t count = frame.at(0);
    const int saves[10][2] = {{17, 0xA0}, {19, 0x80}, {20, 0x70}, {30, 0x30}, {16, 0xB0},
                              {18, 0x90}, {21, 0x60}, {22, 0x50}, {23, 0x40}, {31, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, str);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    const auto args = [&](std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kMalloc = 0x3151C8u, kOomHandler = 0x33828Cu, kFreeLists = 0x338290u, kMemCopy = 0x1D7F70u;

    g.st32(frame.at(4), src);
    const uint32_t text = g.ld32(str);
    const uint32_t length = g.ld32(text - 0x10u);
    g.st32(text - 4u, 0u);
    const uint32_t n = length - pos < n1 ? length - pos : n1;
    const uint32_t newLength = length - n + n2;
    const uint32_t rep = g.ld32(str) - 0x10u;
    setReg(ctx, 7, 0u);
    setReg(ctx, 5, newLength + 1u);
    bool fresh = true;
    if (g.ld32(rep + 8u) < 2u) // not shared: keep it unless too small or too big
    {
        const uint32_t capacity = g.ld32(rep + 4u);
        if (!(capacity < newLength + 1u))
            fresh = ((newLength + 1u > 15u ? newLength + 1u : 16u) << 1) < capacity;
    }
    if (fresh)
        setReg(ctx, 7, 1u);
    else
    {
        // in place: the tail moves, then src goes in
        const uint32_t data = g.ld32(str);
        const uint32_t tail = length - (pos + n);
        if (tail != 0)
        {
            args({data + pos + n2, data + pos + n, tail});
            callAt(0x3123F8u); // memmove
        }
        if (n2 != 0)
        {
            args({g.ld32(str) + pos, src, n2});
            callAt(kMemCopy);
        }
        g.st32(g.ld32(str) - 0x10u, newLength);
        return finish();
    }

    uint32_t capacity = 16;
    while (capacity < newLength + 1u)
        capacity <<= 1;
    const uint32_t bytes = capacity + 0x10u;
    uint32_t block;
    if (bytes > 0x80u)
    {
        setReg(ctx, 4, bytes);
        block = callAt(kMalloc);
        while (block == 0)
        {
            uint32_t handler = g.ld32(kOomHandler);
            setReg(ctx, 4, 0x681878u);
            if (handler == 0)
            {
                setReg(ctx, 5, 0x6985A0u);
                const uint32_t out = callAt(0x299248u); // OstreamPutCString
                setReg(ctx, 4, out);
                callAt(0x299850u); // OstreamEndl
                setReg(ctx, 4, 1u);
                handler = callAt(0x1F6980u); // Run1F6858Then1F63A0 (exit)
            }
            call(rdram, ctx, runtime, handler, {});
            setReg(ctx, 4, bytes);
            block = callAt(kMalloc);
        }
    }
    else
    {
        const uint32_t size = (capacity + 0x17u) & ~7u;
        const uint32_t list = kFreeLists + ((size >> 3) - 1u) * 4u;
        setReg(ctx, 5, list);
        block = g.ld32(list);
        if (block != 0)
            g.st32(list, g.ld32(block));
        else
        {
            g.st32(count, 20u);
            setReg(ctx, 4, size);
            setReg(ctx, 5, count);
            const uint32_t chunk = callAt(0x1095F0u);
            const uint32_t got = g.ld32(count);
            if (got != 1u)
            {
                uint32_t at = chunk + size;
                g.st32(list, at);
                for (uint32_t k = 1; k != got - 1u; ++k, at += size)
                    g.st32(at, at + size);
                g.st32(at, 0u);
            }
            block = chunk;
        }
    }

    g.st32(block + 4u, capacity);
    g.st32(block + 8u, 1u);
    const uint32_t fresher = block + 0x10u;
    g.st32(block + 0xCu, 0u);
    if (pos != 0)
    {
        args({fresher, g.ld32(str), pos});
        callAt(kMemCopy);
    }
    const uint32_t tail = length - (pos + n);
    if (tail != 0)
    {
        args({fresher + pos + n2, g.ld32(str) + pos + n, tail});
        callAt(kMemCopy);
    }
    if (n2 != 0)
    {
        args({fresher + pos, src, n2});
        callAt(kMemCopy);
    }
    // the old rep: one holder less, freed when none is left
    const uint32_t old = g.ld32(str) - 0x10u;
    const uint32_t refs = g.ld32(old + 8u) - 1u;
    g.st32(old + 8u, refs);
    if (refs == 0)
    {
        const uint32_t oldCapacity = g.ld32(old + 4u);
        if (oldCapacity + 0x10u > 0x80u)
        {
            setReg(ctx, 4, old);
            callAt(0x315218u); // Free
        }
        else
        {
            const uint32_t list = kFreeLists + (((oldCapacity + 0x17u) >> 3) - 1u) * 4u;
            g.st32(old, g.ld32(list));
            g.st32(list, old);
        }
    }
    g.st32(str, fresher);
    g.st32(fresher - 0x10u, newLength);
    finish();
}
} // namespace fn_00185788

// ===== 0x185B18 New_185B18 (was 00185b18_New_185B18.cpp) =====
// 0x185B18 New_185B18(a, b, c, x f12): when a is set, allocates 0x6C bytes (func_202160 (0x202160)) and returns
// the constructor func_184870 (0x184870)(it, a, b, c, x); else 0
#include "ps2x_decomp.h"
namespace fn_00185b18 {
PS2X_DECOMP(0x185B18, New_185B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6);
    const float x = farg(ctx, 0);
    if (a == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x202160u, {0x6C});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    ctx->f[12] = x;
    call(rdram, ctx, runtime, 0x184870u);
    retVoid(ctx);
}
} // namespace fn_00185b18

// ===== 0x185B90 DoNothing_185B90 (was 00185b90_DoNothing_185B90.cpp) =====
// 0x185B90 DoNothing_185B90(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00185b90 {
PS2X_DECOMP(0x185B90, DoNothing_185B90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00185b90

// ===== 0x185B98 DeleteObject_185B98 (was 00185b98_DeleteObject_185B98.cpp) =====
// 0x185B98 DeleteObject_185B98(obj): when obj is set, the virtual call at slot +0x8 of its vtable
// (obj->+0x4) with flags 3 (the deleting destructor); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00185b98 {
PS2X_DECOMP(0x185B98, DeleteObject_185B98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 6, obj);
    if (obj != 0)
    {
        const uint32_t vtable = g.ld32(static_cast<uint32_t>(obj) + 4);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 8));
        const uint32_t method = g.ld32(vtable + 0xC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 5, 3);
        setReg(ctx, 4, static_cast<uint32_t>(obj) + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
} // namespace fn_00185b98

// ===== 0x185BE8 FadeFactor (was 00185be8_FadeFactor.cpp) =====
// 0x185BE8 FadeFactor(obj): 1.0 in f0 while obj->+0x50 < 0, obj->+0x54 == 0 or obj->+0x60 == 0 (when
// it gets to that check obj->+0x54 is cleared first); else t = 1 - 3 * (obj->+0x50 - (the int at 0x6CBC94) * 0.5 *
// 0.5 / 48000) clamped to 0.7 .. 3.0, in f0 (v0 = 0x6D0000, the upper half of that address, as the code leaves it)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00185be8 {
PS2X_DECOMP(0x185BE8, FadeFactor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float zero = 0.0f;
    const float level = g.ldf(obj + 0x50);
    if (setCC(ctx, FPU_C_LT_S(level, zero)))
    {
        fret(ctx, 1.0f);
        return;
    }
    const float cur = g.ldf(obj + 0x54);
    if (setCC(ctx, FPU_C_EQ_S(cur, zero)))
    {
        fret(ctx, 1.0f);
        return;
    }
    const uint32_t on = g.ld32(obj + 0x60);
    g.stf(obj + 0x54, zero);
    if (on == 0)
    {
        setReg(ctx, 2, 0);
        fret(ctx, 1.0f);
        return;
    }
    float t = FPU_CVT_S_W(g.ld32(0x6CBC94u));
    t = FPU_MUL_S(t, 0.5f);
    t = FPU_MUL_S(t, 0.5f);
    t = FPU_DIV_S(t, 48000.0f);
    t = FPU_SUB_S(level, t);
    t = FPU_MUL_S(t, 3.0f);
    t = FPU_SUB_S(1.0f, t);
    const float lo = asFloat(0x3F333333u);
    if (setCC(ctx, FPU_C_LT_S(t, lo)))
        t = lo;
    if (setCC(ctx, FPU_C_LT_S(3.0f, t)))
        t = 3.0f;
    setReg(ctx, 2, 0x6D0000u);
    fret(ctx, t);
}
} // namespace fn_00185be8

// ===== 0x185CB0 Construct_185CB0 (was 00185cb0_Construct_185CB0.cpp) =====
// 0x185CB0 Construct_185CB0(obj): clears obj+8 ... +0x30, sets obj+0 = 1 and the vtable +4 = 0x698700, runs
// func_1864A8 (0x1864A8), sets the five static names 0x6CBCC8 / 0x6CBCD0 / 0x6CBCD8 (text only) and 0x6CBCF0 /
// 0x6CBCF8 (with the group 0x6986E8) (func_1FE690 (0x1FE690)(name, text, group)) and takes the refs 0x6CBCC8,
// 0x6CBCD0, 0x6CBCD8, 0x6F86B8, 0x6F86C0 and (with the group) 0x6CBCF0, 0x6CBCF8 into obj
// (Call1FECD8IfNot701A70 (0x1FF260)(obj, name, group, 0x8000)). v0 = obj.
#include "ps2x_decomp.h"
namespace fn_00185cb0 {
PS2X_DECOMP(0x185CB0, Construct_185CB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t group = 0x6986E8u;
    for (const uint32_t off : {0x24u, 0x28u, 0x2Cu, 0x30u, 0x08u, 0x0Cu, 0x10u, 0x14u, 0x18u, 0x1Cu, 0x20u})
        g.st32(obj + off, 0);
    g.st32(obj + 0, 1);
    g.st32(obj + 4, 0x698700u);
    setReg(ctx, 2, 0x698700u);
    setReg(ctx, 3, 1);
    call(rdram, ctx, runtime, 0x1864A8u);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCC8u, 0x698690u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCD0u, 0x6986A8u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCD8u, 0x6986C0u, 0});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF0u, 0x6986D8u, group});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF8u, 0x6986F8u, group});
    for (const uint32_t name : {0x6CBCC8u, 0x6CBCD0u, 0x6CBCD8u, 0x6F86B8u, 0x6F86C0u})
        call(rdram, ctx, runtime, 0x1FF260u, {obj, name, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6CBCF0u, group, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6CBCF8u, group, 0x8000});
    ret(ctx, obj);
}
} // namespace fn_00185cb0

// ===== 0x185E70 Dtor_185E70 (was 00185e70_Dtor_185E70.cpp) =====
// 0x185E70 Dtor_185E70(obj, flags): sets the vtable obj+4 = 0x698700, calls func_186A48 (0x186A48)(obj, flags),
// releases 0x6F8880 / 0x6F8898 / 0x6F8918 from obj when it holds them (ListHasItem (0x1FF338), ReleaseRef
// (0x1FEC30)), releases 0x6CBCC8, 0x6CBCD0, 0x6CBCD8, 0x6F86B8, 0x6F86C0, 0x6CBCF0 and 0x6CBCF8, clears the five
// 0x6CBCxx refs (func_1FEB08 (0x1FEB08)) and ends in Dtor_6A35D0 (0x1FF188)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00185e70 {
PS2X_DECOMP(0x185E70, Dtor_185E70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    g.st32(obj + 4, 0x698700u);
    call(rdram, ctx, runtime, 0x186A48u);
    for (uint32_t ref : {0x6F8880u, 0x6F8898u, 0x6F8918u})
    {
        call(rdram, ctx, runtime, 0x1FF338u, {obj, ref});
        if (reg64(ctx, 2) != 0)
            call(rdram, ctx, runtime, 0x1FEC30u, {obj, ref});
    }
    for (uint32_t ref : {0x6CBCC8u, 0x6CBCD0u, 0x6CBCD8u, 0x6F86B8u, 0x6F86C0u, 0x6CBCF0u, 0x6CBCF8u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, ref});
    for (uint32_t ref : {0x6CBCC8u, 0x6CBCD0u, 0x6CBCD8u, 0x6CBCF0u, 0x6CBCF8u})
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_00185e70

// ===== 0x186000 HandleMessage_186000 (was 00186000_HandleMessage_186000.cpp) =====
// 0x186000 HandleMessage_186000(scene, msg): a cutscene player's message handler. By the id *msg:
//  - a tick (0x6F8880 or 0x6F8898, step at msg+4 ->+8): while playing (+0x10) and not paused (+0x18), advances the
//    time +0x14 (back to 0 when IsSet_180F90 but not IsReady_6BFA38) and runs the next due event of each of its four
//    timed lists (time at +8): +0x24 sets the camera part (+0x1C = GetPart24FieldC), +0x28 notifies the event's ref
//    (+0xC), +0x2C sends a position (x +0xC, z +0x10, y -1) to the ref 0x6CBDB8, +0x30 sends a value (+0xC, -1) to
//    0x6CBDC0. When all four lists are done the scene resets (Reset_187038);
//  - a draw (0x6F8918): when not paused, with a camera (+0x1C / +0x20), Global338984_17F628 set, the game state
//    (0x339168->+0x150) at 0x1A / 0x1B and 0x3385F4 clear, draws it (ApplyWithTag) with render states 6 / 8 off,
//    then "restores" them from the addresses of the saved values (as the game does);
//  - pause (0x6F86B8 / 0x6CBCC8) and resume (0x6F86C0 / 0x6CBCD0) set / clear +0x18;
//  - play by name (0x6CBCF0, name at msg+4 ->+0): starts the first entry (+0xC, 0x4C bytes, +8 of them) with that
//    name (Start_186F58); stop (0x6CBCF8 / 0x6CBCD8) resets; any other id starts the entry whose +4 is that id.
// Returns the value left in v0 (constants from lui in delay slots on several paths).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00186000 {
PS2X_DECOMP(0x186000, HandleMessage_186000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0), msg = arg(ctx, 1);
    setReg(ctx, 8, msg); // t0 keeps msg, seen by the first callee on some paths
    const Frame frame(ctx, 0x80);
    const uint32_t sent = frame.at(0), refPair = frame.at(0x10), savedState = frame.at(0x20);
    const uint32_t empty = 0x701A70u;
    const auto live = [&](uint32_t ref) { return ref != g.ld32(empty) && g.ld32(ref) != 0; };
    const auto reset = [&]() { return call(rdram, ctx, runtime, 0x187038u, {scene}); }; // Reset_187038
    const auto start = [&](uint32_t entry) { return call(rdram, ctx, runtime, 0x186F58u, {scene, entry}); }; // Start_186F58
    const uint32_t id = g.ld32(msg);

    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        const uint32_t step = g.ld32(msg + 4);
        if (step == 0)
            return ret(ctx, id == g.ld32(0x6F8880u) ? id : 0x700000u);
        if (g.ld32(scene + 0x10) == 0)
            return ret(ctx, 0);
        if (const uint32_t paused = g.ld32(scene + 0x18); paused != 0)
            return ret(ctx, paused);
        // PS2RECOMP-QUIRK: add.s / c.le.s go through the recompiler's FPU helpers.
        ctx->f[0] = add_s(g.ldf(scene + 0x14), g.ldf(step + 8));
        g.stf(scene + 0x14, ctx->f[0]);
        if (call(rdram, ctx, runtime, 0x180F90u, {}) != 0 && call(rdram, ctx, runtime, 0x180FF0u, {}) == 0) // IsSet / IsReady
            g.st32(scene + 0x14, 0);
        // the list's first event when it is due; f0 is left holding the time (first list) or the event's time
        const auto due = [&](uint32_t list) {
            const uint32_t event = g.ld32(scene + list);
            if (event == 0)
                return 0u;
            const float when = g.ldf(event + 8), now = g.ldf(scene + 0x14);
            ctx->f[0] = list == 0x24 ? now : when;
            return le_s(when, now) ? event : 0u;
        };
        const auto next = [&](uint32_t list) { g.st32(scene + list, g.ld32(g.ld32(scene + list))); };
        if (due(0x24) != 0)
        {
            g.st32(scene + 0x1C, call(rdram, ctx, runtime, 0x187410u, {scene})); // GetPart24FieldC
            next(0x24);
        }
        if (const uint32_t event = due(0x28); event != 0)
        {
            const uint32_t ref = g.ld32(event + 0xC);
            if (live(ref))
            {
                g.st32(sent, ref);
                g.st32(sent + 4, 0);
                call(rdram, ctx, runtime, 0x1FF460u, {sent}); // NotifyAndRelease
            }
            next(0x28);
        }
        const float down = fbits(0xBF800000u);
        if (const uint32_t event = due(0x2C); event != 0)
        {
            const float z = g.ldf(event + 0x10), x = ctx->f[0] = g.ldf(event + 0xC);
            const uint32_t ref = g.ld32(0x6CBDB8u);
            g.stf(sent + 4, x);
            g.stf(sent + 8, down);
            g.stf(sent + 0xC, z);
            g.st32(sent, 0);
            if (live(ref))
            {
                g.st32(refPair, ref);
                g.st32(refPair + 4, sent);
                call(rdram, ctx, runtime, 0x1FF460u, {refPair}); // NotifyAndRelease
            }
            next(0x2C);
        }
        if (const uint32_t event = due(0x30); event != 0)
        {
            const float value = g.ldf(event + 0xC);
            ctx->f[0] = down;
            const uint32_t ref = g.ld32(0x6CBDC0u);
            g.stf(sent + 4, value);
            g.stf(sent + 8, down);
            g.st32(sent, 0);
            g.st32(sent + 0xC, 0);
            if (live(ref))
            {
                g.st32(refPair, ref);
                g.st32(refPair + 4, sent);
                call(rdram, ctx, runtime, 0x1FF460u, {refPair}); // NotifyAndRelease
            }
            next(0x30);
        }
        for (uint32_t list : {0x24u, 0x28u, 0x2Cu, 0x30u})
            if (const uint32_t left = g.ld32(scene + list); left != 0)
                return ret(ctx, left);
        return ret(ctx, reset());
    }

    if (id == g.ld32(0x6F8918u))
    {
        const uint32_t state = g.ld32(g.ld32(0x339168u) + 0x150) - 0x1A;
        if (g.ld32(scene + 0x18) != 0)
            return ret(ctx, state);
        if (g.ld32(scene + 0x1C) == 0 || g.ld32(scene + 0x20) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x17F628u, {}) == 0) // Global338984_17F628
            return ret(ctx, 0);
        if (state >= 2 || g.ld32(0x3385F4u) != 0)
            return ret(ctx, 0x340000u);
        const uint32_t engine = 0x730FD8u;
        const auto getState = [&](uint32_t s, uint32_t to) { call(rdram, ctx, runtime, g.ld32(engine + 0x14), {s, to}); };
        const auto setState = [&](uint32_t s, uint32_t v) { return call(rdram, ctx, runtime, g.ld32(engine + 0x10), {s, v}); };
        getState(6, savedState);
        getState(8, savedState + 4);
        setState(6, 0);
        setState(8, 0);
        ctx->f[12] = g.ldf(0x338AA8u);
        call(rdram, ctx, runtime, 0x2173B0u, {g.ld32(scene + 0x20), g.ld32(scene + 0x1C), 0x338A98u, 0x338AB0u, g.ld32(0x338AB4u)}); // ApplyWithTag
        setState(6, savedState); // the address, not the saved value
        return ret(ctx, setState(8, savedState + 4));
    }

    if (id == g.ld32(0x6F86B8u) || id == g.ld32(0x6CBCC8u))
    {
        g.st32(scene + 0x18, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(0x6F86C0u) || id == g.ld32(0x6CBCD0u))
    {
        g.st32(scene + 0x18, 0);
        return ret(ctx, 0x6D0000u);
    }
    if (id == g.ld32(0x6CBCF0u))
    {
        const uint32_t name = g.ld32(msg + 4);
        if (name == 0)
            return ret(ctx, 0x6D0000u);
        if (g.ld32(name) == 0)
            return ret(ctx, 0);
        for (int32_t k = 0; k < int32_t(g.ld32(scene + 8)); ++k)
        {
            const uint32_t entryName = g.ld32(g.ld32(scene + 0xC) + 0x4C * uint32_t(k));
            if (entryName != 0 && call(rdram, ctx, runtime, 0x197160u, {entryName, g.ld32(name)}) != 0) // StrEqual
                return ret(ctx, start(uint32_t(k)));
        }
        return ret(ctx, 0);
    }
    if (id == g.ld32(0x6CBCF8u) || id == g.ld32(0x6CBCD8u))
        return ret(ctx, reset());
    const int32_t count = int32_t(g.ld32(scene + 8));
    for (int32_t k = 0; k < count; ++k)
    {
        const int64_t offset = int64_t(k) * 0x4C;
        ctx->lo = sext(uint32_t(offset));
        ctx->hi = sext(uint32_t(uint64_t(offset) >> 32));
        if (g.ld32(uint32_t(offset) + g.ld32(scene + 0xC) + 4) == g.ld32(msg))
        {
            setReg(ctx, 7, uint32_t(count)); // a3 = the count, seen by Start
            return ret(ctx, start(uint32_t(k)));
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00186000

// ===== 0x1864A8 LoadEntries_1864A8 (was 001864a8_LoadEntries_1864A8.cpp) =====
// 0x1864A8 LoadEntries_1864A8(scene): reads a cutscene player's entries from the tagged text file named at
// 0x338A60 (LoadFileToBuffer, then a NUL at its end and a parser on the stack, Call197808Ex_1977A8). Tag by tag
// (ParseTagStep): the count tag (0x338A64) sizes the entry array (count to +8, CountMatchesInside of the entry tag;
// 0x4C-byte entries after a 16-byte header holding the count, each with an empty ref +4 and four empty lists
// +0xC / +0x1C / +0x2C / +0x3C of types 0x698768 / 0x698750 / 0x698738 / 0x698720; the array to +0xC). An entry
// tag (0x338A68) selects the next entry: its name (+0, DuplicateString of the 0x338A7C text) and its ref (+4,
// AssignRef1FECD8 with the 0x338A80 text when not empty); its end moves to the next entry and drops the selection.
// Inside a selected entry, the tags 0x338A6C .. 0x338A78 append nodes to its four lists: {time, hash of the
// 0x338A84 text}, {time, ref set from the 0x338A88 text}, {time, x, y} and {time, x}, the floats read with
// ReadQuotedFloat_197BA0 (names at 0x338A8C / 0x338A90 / 0x338A94). Frees the file and deletes the parser
// (Delete_1977E0(.., 2)); returns what that leaves (0 when the file isn't there).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001864a8 {
PS2X_DECOMP(0x1864A8, LoadEntries_1864A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    const Frame frame(ctx, 0xF00);
    const uint32_t text = frame.at(0), parser = frame.at(0x40), sizeAt = frame.at(0xE30);
    const auto tag = [&](uint32_t nameAt) { return g.ld32(nameAt); };
    const auto nameMatches = [&](uint32_t nameAt) { return call(rdram, ctx, runtime, 0x1979A8u, {parser, tag(nameAt)}) != 0; };
    const auto pathMatches = [&](uint32_t nameAt) { return call(rdram, ctx, runtime, 0x197A10u, {parser, tag(nameAt)}) != 0; };
    const auto readText = [&](uint32_t nameAt) { return call(rdram, ctx, runtime, 0x197CB0u, {parser, tag(nameAt), text, 0x40}) != 0; };
    const auto readFloat = [&](uint32_t nameAt, uint32_t to) { call(rdram, ctx, runtime, 0x197BA0u, {parser, tag(nameAt), to}); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };
    // a new node of `size` bytes (cleared) at the tail of the list at `list` {count, head +4, tail +8}
    const auto append = [&](uint32_t list, uint32_t node) {
        g.st32(node, 0);
        g.st32(node + 4, g.ld32(list + 8));
        if (const uint32_t tail = g.ld32(list + 8); tail != 0)
            g.st32(tail, node);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, node);
        g.st32(list + 8, node);
        g.st32(list, g.ld32(list) + 1);
    };
    const auto newNode = [&](uint32_t size) {
        const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {size, 2});
        for (uint32_t k = 0; k < size; k += 4)
            g.st32(node + k, 0);
        return node;
    };

    g.st32(sizeAt, 0);
    const uint32_t file = call(rdram, ctx, runtime, 0x2053E8u, {g.ld32(0x338A60u), sizeAt, 1}); // LoadFileToBuffer
    if (file == 0)
        return ret(ctx, 0);
    g.st8(file + g.ld32(sizeAt), 0);
    call(rdram, ctx, runtime, 0x1977A8u, {parser, file, 1, 1}); // Call197808Ex_1977A8
    uint32_t index = 0, entry = 0;
    do
    {
        if (nameMatches(0x338A64u))
        {
            const uint32_t count = call(rdram, ctx, runtime, 0x197858u, {parser, tag(0x338A68u)}); // CountMatchesInside
            g.st32(scene + 8, count);
            // PS2RECOMP-QUIRK: blez tests the low 32 bits.
            if (int32_t(count) > 0)
            {
                const uint32_t block = call(rdram, ctx, runtime, 0x202490u, {mult(count, 0x4C) + 0x10, 2});
                const uint32_t entries = block + 0x10;
                g.st32(block, count);
                for (uint32_t k = 0, e = entries; k < count; ++k, e += 0x4C)
                {
                    call(rdram, ctx, runtime, 0x1FEF98u, {e + 4}); // ClearRef
                    g.st32(e + 0xC, 0);
                    g.st32(e + 0x18, 0x698768u);
                    g.st32(e + 0x10, 0);
                    g.st32(e + 0x14, 0);
                    g.st32(e + 0x1C, 0);
                    g.st32(e + 0x28, 0x698750u);
                    g.st32(e + 0x20, 0);
                    g.st32(e + 0x24, 0);
                    g.st32(e + 0x38, 0x698738u);
                    g.st32(e + 0x2C, 0);
                    g.st32(e + 0x30, 0);
                    g.st32(e + 0x34, 0);
                    g.st32(e + 0x48, 0x698720u);
                    g.st32(e + 0x3C, 0);
                    g.st32(e + 0x40, 0);
                    g.st32(e + 0x44, 0);
                    g.st32(e, 0);
                }
                g.st32(scene + 0xC, entries);
            }
        }
        if (nameMatches(0x338A68u))
        {
            entry = g.ld32(scene + 0xC) + mult(index, 0x4C);
            if (readText(0x338A7Cu))
                g.st32(entry, call(rdram, ctx, runtime, 0x206D58u, {text, 0})); // DuplicateString
            if (readText(0x338A80u) && int8_t(g.ld8(text)) != 0)
                call(rdram, ctx, runtime, 0x1FF3D0u, {scene, entry + 4, text, 0}); // AssignRef1FECD8
        }
        if (pathMatches(0x338A68u))
        {
            entry = 0;
            ++index;
        }

        if (nameMatches(0x338A6Cu) && entry != 0)
        {
            const uint32_t node = newNode(0x10);
            append(entry + 0xC, node);
            readFloat(0x338A8Cu, node + 8);
            if (readText(0x338A84u))
                g.st32(node + 0xC, call(rdram, ctx, runtime, 0x1F3648u, {text, 1})); // HashNameNoCase_1F36B8
        }
        pathMatches(0x338A6Cu);
        if (nameMatches(0x338A70u) && entry != 0)
        {
            const uint32_t node = call(rdram, ctx, runtime, 0x2023C0u, {0x14, 2});
            g.st32(node, 0);
            g.st32(node + 4, 0);
            call(rdram, ctx, runtime, 0x1FEF98u, {node + 0xC}); // ClearRef
            g.st32(node + 8, 0);
            append(entry + 0x1C, node);
            readFloat(0x338A8Cu, node + 8);
            if (readText(0x338A88u))
                call(rdram, ctx, runtime, 0x1FF380u, {node + 0xC, text, 0}); // Call1FEB08Then1FE690
        }
        pathMatches(0x338A70u);
        if (nameMatches(0x338A74u) && entry != 0)
        {
            const uint32_t node = newNode(0x14);
            append(entry + 0x2C, node);
            readFloat(0x338A8Cu, node + 8);
            readFloat(0x338A90u, node + 0xC);
            readFloat(0x338A94u, node + 0x10);
        }
        pathMatches(0x338A74u);
        if (nameMatches(0x338A78u) && entry != 0)
        {
            const uint32_t node = newNode(0x10);
            append(entry + 0x3C, node);
            readFloat(0x338A8Cu, node + 8);
            readFloat(0x338A90u, node + 0xC);
        }
        pathMatches(0x338A78u);
    } while (call(rdram, ctx, runtime, 0x1972E8u, {parser}) == 0); // ParseTagStep (nonzero at the end)

    if (file != 0)
        call(rdram, ctx, runtime, 0x202350u, {file}); // OperatorDeleteArray
    (static_cast<void>(call(rdram, ctx, runtime, 0x1977E0u, {parser, 2})), retVoid(ctx)); // Delete_1977E0
}
} // namespace fn_001864a8

// ===== 0x186A48 FreeEntries_186A48 (was 00186a48_FreeEntries_186A48.cpp) =====
// 0x186A48 FreeEntries_186A48(scene): frees a cutscene player's entries. Each of the +8 entries (+0xC, 0x4C bytes)
// first has its ref (+4) released from the scene's ref list (ReleaseRef) and cleared (func_1FEB08). Then the array
// (count at its -0x10) is destroyed from the last entry down: its name (+0) is freed, the nodes of its four lists
// (+0xC, +0x1C, +0x2C, +0x3C: count, head, tail, type; nodes next +0 / prev +4) are freed (the +0x1C nodes hold a
// ref at +0xC that is cleared and destroyed first) and then unlinked one by one as the inlined list destructors do,
// each list gets its type (0x698768 / 0x698750 / 0x698738 / 0x698720) and is emptied again, and the entry's ref is
// destroyed (DeletingDtor_1FEFB0(.., 2)). The array is freed and +0xC..+0x14 and +0x24..+0x30 cleared. Returns what
// the last free leaves in v0.
#include "ps2x_decomp.h"
namespace fn_00186a48 {
PS2X_DECOMP(0x186A48, FreeEntries_186A48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const auto unlinkAll = [&](uint32_t list) {
        for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(list + 4))
        {
            const uint32_t prev = g.ld32(node + 4), next = g.ld32(node);
            g.st32(prev == 0 ? list + 4 : prev, next);
            const uint32_t after = g.ld32(node), before = g.ld32(node + 4);
            g.st32(after == 0 ? list + 8 : after + 4, before);
            g.st32(list, g.ld32(list) - 1);
        }
    };
    const auto freeNodes = [&](uint32_t list, bool holdsRef) {
        for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node))
        {
            if (holdsRef)
            {
                call(rdram, ctx, runtime, 0x1FEB08u, {node + 0xC});
                call(rdram, ctx, runtime, 0x1FEFB0u, {node + 0xC, 2}); // DeletingDtor_1FEFB0
            }
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
        }
        unlinkAll(list);
    };

    uint32_t v0 = g.ld32(scene + 8);
    for (int32_t k = 0; k < int32_t(g.ld32(scene + 8)); ++k)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {scene, g.ld32(scene + 0xC) + 0x4C * uint32_t(k) + 4}); // ReleaseRef
        call(rdram, ctx, runtime, 0x1FEB08u, {g.ld32(scene + 0xC) + 0x4C * uint32_t(k) + 4});
        v0 = 0;
    }
    const uint32_t entries = g.ld32(scene + 0xC);
    g.st32(scene + 8, 0);
    if (entries != 0)
    {
        const int64_t size = int64_t(int32_t(g.ld32(entries - 0x10))) * 0x4C;
        ctx->lo = sext(uint32_t(size));
        ctx->hi = sext(uint32_t(uint64_t(size) >> 32));
        uint32_t entry = uint32_t(size) + entries;
        while (entry != g.ld32(scene + 0xC))
        {
            entry -= 0x4C;
            if (const uint32_t name = g.ld32(entry); name != 0)
                call(rdram, ctx, runtime, 0x202350u, {name}); // OperatorDeleteArray
            freeNodes(entry + 0xC, false);
            freeNodes(entry + 0x1C, true);
            freeNodes(entry + 0x2C, false);
            freeNodes(entry + 0x3C, false);
            static constexpr uint32_t kTypes[4][2] = {{0x3C, 0x698720u}, {0x2C, 0x698738u}, {0x1C, 0x698750u}, {0xC, 0x698768u}};
            for (const auto &t : kTypes)
            {
                g.st32(entry + t[0] + 0xC, t[1]);
                unlinkAll(entry + t[0]);
            }
            call(rdram, ctx, runtime, 0x1FEFB0u, {entry + 4, 2}); // DeletingDtor_1FEFB0
        }
        v0 = call(rdram, ctx, runtime, 0x202350u, {g.ld32(scene + 0xC) - 0x10}); // OperatorDeleteArray
    }
    for (uint32_t f : {0x14u, 0xCu, 0x10u, 0x24u, 0x28u, 0x2Cu, 0x30u})
        g.st32(scene + f, 0);
    ret(ctx, v0);
}
} // namespace fn_00186a48

// ===== 0x186F58 Start_186F58 (was 00186f58_Start_186F58.cpp) =====
// 0x186F58 Start_186F58(obj, index): Reset_187038 (0x187038)(obj, index); when the entry index (0x4C bytes each) of
// the table obj->+0xC has a positive +0xC or +0x1C, it becomes the current one: +0x10 = entry, +0x24/+0x28/+0x2C/+0x30
// = its +0x10/+0x20/+0x30/+0x40, +0x14 = +0x1C = 0, and obj joins the lists 0x6F8880, 0x6F8898 (priority 0x8000) and
// 0x6F8918 (0) through Call1FECD8IfNot701A70 (0x1FF260). Either way +0x20 = GetCurrent702D34 (0x216EA0)(0).
#include "ps2x_decomp.h"
namespace fn_00186f58 {
PS2X_DECOMP(0x186F58, Start_186F58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), index = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x187038u);
    const uint32_t entry = g.ld32(obj + 0xC) + index * 0x4C;
    setReg(ctx, 8, entry); // the game works it out in t0, which the next call still sees
    if (static_cast<int32_t>(g.ld32(entry + 0xC)) > 0 || static_cast<int32_t>(g.ld32(entry + 0x1C)) > 0)
    {
        g.st32(obj + 0x10, entry);
        g.st32(obj + 0x24, g.ld32(entry + 0x10));
        g.st32(obj + 0x28, g.ld32(entry + 0x20));
        g.st32(obj + 0x2C, g.ld32(entry + 0x30));
        const uint32_t last = g.ld32(entry + 0x40);
        g.st32(obj + 0x14, 0);
        g.st32(obj + 0x1C, 0);
        g.st32(obj + 0x30, last);
        const struct { uint32_t list, priority; } joins[] = {{0x6F8880u, 0x8000}, {0x6F8898u, 0x8000}, {0x6F8918u, 0}};
        for (const auto &join : joins)
        {
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, join.list);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, join.priority);
            call(rdram, ctx, runtime, 0x1FF260u);
        }
    }
    g.st32(obj + 0x20, call(rdram, ctx, runtime, 0x216EA0u, {0}));
    retVoid(ctx);
}
} // namespace fn_00186f58

// ===== 0x187038 Reset_187038 (was 00187038_Reset_187038.cpp) =====
// 0x187038 Reset_187038(obj): when obj->+0x10 is set: stops the sound handle at the word 0x6CBDD8 (func_1FF460
// (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or when handle->+0 is 0), clears +0x24, +0x28, +0x2C,
// +0x30, +0x10, +0x1C and leaves the lists 0x6F8880, 0x6F8898 and 0x6F8918 (func_1FEC30 (0x1FEC30)(obj, list))
#include "ps2x_decomp.h"
namespace fn_00187038 {
PS2X_DECOMP(0x187038, Reset_187038, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    if (g.ld32(obj + 0x10) == 0)
        return ret(ctx, 0x6D0000u);
    const uint32_t handle = g.ld32(0x6CBDD8u);
    setReg(ctx, 4, 0x700000u);
    setReg(ctx, 5, handle);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(frame.at(0), handle);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    }
    for (const uint32_t off : {0x24u, 0x28u, 0x2Cu, 0x30u, 0x10u, 0x1Cu})
        g.st32(obj + off, 0);
    for (const uint32_t list : {0x6F8880u, 0x6F8898u, 0x6F8918u})
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, list);
        call(rdram, ctx, runtime, 0x1FEC30u);
    }
    retVoid(ctx);
}
} // namespace fn_00187038

// ===== 0x1870D8 FileStatics_1870D8 (was 001870d8_FileStatics_1870D8.cpp) =====
// 0x1870D8 FileStatics_1870D8(initialize, priority): the file's static objects. Only for priority 0xFFFF:
// initialize != 0 sets the word 0x6CBCC0 = func_1FC9A8 (0x1FC9A8)(0x698780) and clears the refs 0x6CBCC8, 0x6CBCD0,
// 0x6CBCD8 (ClearRef (0x1FEF98)); initialize == 0 destroys them in reverse order (DeletingDtor (0x1FEFB0)(ref, 2)).
#include "ps2x_decomp.h"
namespace fn_001870d8 {
PS2X_DECOMP(0x1870D8, FileStatics_1870D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x698780u});
        g.st32(0x6CBCC0u, reg(ctx, 2));
        for (const uint32_t ref : {0x6CBCC8u, 0x6CBCD0u, 0x6CBCD8u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (const uint32_t ref : {0x6CBCD8u, 0x6CBCD0u, 0x6CBCC8u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
} // namespace fn_001870d8

// ===== 0x187168 ClearList_187168 (was 00187168_ClearList_187168.cpp) =====
// 0x187168 ClearList_187168(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable} that does not own its nodes: sets the vtable to 0x698768, then takes each node off the front (node +0
// next,
// +4 previous) and counts it off; when flags bit 0 is set the list itself is freed (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_00187168 {
PS2X_DECOMP(0x187168, ClearList_187168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x698768u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        // unlink it
        const uint32_t next = g.ld32(node), prev = g.ld32(node + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev, next);
        if (next == 0)
            g.st32(list + 8, prev);
        else
            g.st32(next + 4, prev);
        g.st32(list, g.ld32(list) - 1);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00187168

// ===== 0x187200 ClearList_187200 (was 00187200_ClearList_187200.cpp) =====
// 0x187200 ClearList_187200(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable} that does not own its nodes: sets the vtable to 0x698750, then takes each node off the front (node +0
// next,
// +4 previous) and counts it off; when flags bit 0 is set the list itself is freed (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_00187200 {
PS2X_DECOMP(0x187200, ClearList_187200, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x698750u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        // unlink it
        const uint32_t next = g.ld32(node), prev = g.ld32(node + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev, next);
        if (next == 0)
            g.st32(list + 8, prev);
        else
            g.st32(next + 4, prev);
        g.st32(list, g.ld32(list) - 1);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00187200

// ===== 0x187298 ClearList_187298 (was 00187298_ClearList_187298.cpp) =====
// 0x187298 ClearList_187298(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable} that does not own its nodes: sets the vtable to 0x698738, then takes each node off the front (node +0
// next,
// +4 previous) and counts it off; when flags bit 0 is set the list itself is freed (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_00187298 {
PS2X_DECOMP(0x187298, ClearList_187298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x698738u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        // unlink it
        const uint32_t next = g.ld32(node), prev = g.ld32(node + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev, next);
        if (next == 0)
            g.st32(list + 8, prev);
        else
            g.st32(next + 4, prev);
        g.st32(list, g.ld32(list) - 1);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00187298

// ===== 0x187330 ClearList_187330 (was 00187330_ClearList_187330.cpp) =====
// 0x187330 ClearList_187330(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable} that does not own its nodes: sets the vtable to 0x698720, then takes each node off the front (node +0
// next,
// +4 previous) and counts it off; when flags bit 0 is set the list itself is freed (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_00187330 {
PS2X_DECOMP(0x187330, ClearList_187330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x698720u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        // unlink it
        const uint32_t next = g.ld32(node), prev = g.ld32(node + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev, next);
        if (next == 0)
            g.st32(list + 8, prev);
        else
            g.st32(next + 4, prev);
        g.st32(list, g.ld32(list) - 1);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_00187330

// ===== 0x1873C8 CreateSingleton_1873C8 (was 001873c8_CreateSingleton_1873C8.cpp) =====
// 0x1873C8 CreateSingleton_1873C8(): allocates 0x34 bytes (func_202160 (0x202160)(0x34)),
// constructs it (func_185CB0 (0x185CB0)) and keeps it in the word at 0x338AB8; returns it
#include "ps2x_decomp.h"
namespace fn_001873c8 {
PS2X_DECOMP(0x1873C8, CreateSingleton_1873C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x202160u, {0x34});
    const uint32_t made = call(rdram, ctx, runtime, 0x185CB0u, {memory});
    g.st32(0x338AB8u, made);
    retVoid(ctx);
}
} // namespace fn_001873c8

// ===== 0x187410 GetPart24FieldC (was 00187410_GetPart24FieldC.cpp) =====
// 0x187410 GetPart24FieldC(obj): (obj->+0x24)->+0xC when obj+0x10 and +0x24 are set, else 0.
#include "ps2x_decomp.h"
namespace fn_00187410 {
PS2X_DECOMP(0x187410, GetPart24FieldC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x10) == 0)
        return ret(ctx, 0);
    const uint32_t p = g.ld32(obj + 0x24);
    ret(ctx, p == 0 ? 0 : g.ld32(p + 0xC));
}
} // namespace fn_00187410

// ===== 0x187438 StaticConstructors_187438 (was 00187438_StaticConstructors_187438.cpp) =====
// 0x187438 StaticConstructors_187438(): runs the static constructors of one source file: func_1870D8 (0x1870D8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00187438 {
PS2X_DECOMP(0x187438, StaticConstructors_187438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1870D8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00187438

// ===== 0x187458 StaticDestructors_187458 (was 00187458_StaticDestructors_187458.cpp) =====
// 0x187458 StaticDestructors_187458(): runs the static destructors of one source file: func_1870D8 (0x1870D8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00187458 {
PS2X_DECOMP(0x187458, StaticDestructors_187458, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1870D8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00187458

// ===== 0x187478 Construct_187478 (was 00187478_Construct_187478.cpp) =====
// 0x187478 Construct_187478(obj): Construct_13C168 (0x13C168)(obj), the vtables +0x3C / +0x34 = 0x698978 / 0x698930,
// ClearRef (0x1FEF98) on obj+0x44 / +0x4C, clears +0x64..+0x70, sets up the static refs 0x6CBCF0 / 0x6CBCF8 /
// 0x6CBD08 / 0x6CBD00 / 0x6CBD10 (func_1FE690 (0x1FE690)(ref, name, group)), registers 0x6CBCF8 / 0x6CBD08 /
// 0x6CBD10 with the holder obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)) and sets the state words +0x54..+0x94.
// v0 = obj.
#include "ps2x_decomp.h"
namespace fn_00187478 {
PS2X_DECOMP(0x187478, Construct_187478, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const uint32_t holder = obj + 0x38;
    constexpr uint32_t kGroup = 0x6987B0u;
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3C, 0x698978u);
    g.st32(obj + 0x34, 0x698930u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C});
    for (uint32_t off : {0x64u, 0x68u, 0x6Cu, 0x70u})
        g.st32(obj + off, 0);
    struct StaticRef { uint32_t ref, name, group; };
    constexpr StaticRef kRefs[] = {{0x6CBCF0u, 0x6987A0u, kGroup},     {0x6CBCF8u, 0x6987C0u, kGroup},
                                   {0x6CBD08u, 0x6987C8u, 0x6987D8u}, {0x6CBD00u, 0x6987E0u, kGroup},
                                   {0x6CBD10u, 0x6987E8u, 0x6987F8u}};
    for (const StaticRef &r : kRefs)
        call(rdram, ctx, runtime, 0x1FE690u, {r.ref, r.name, r.group});
    call(rdram, ctx, runtime, 0x1FF260u, {holder, 0x6CBCF8u, kGroup, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {holder, 0x6CBD08u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {holder, 0x6CBD10u, 0, 0x8000});
    g.st32(obj + 0x60, 1);
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x58, 1);
    for (uint32_t off : {0x5Cu, 0x74u, 0x78u, 0x7Cu, 0x94u, 0x88u, 0x8Cu, 0x90u})
        g.st32(obj + off, 0);
    ret(ctx, obj);
}
} // namespace fn_00187478

// ===== 0x187608 HandleMessage_187608 (was 00187608_HandleMessage_187608.cpp) =====
// 0x187608 HandleMessage_187608(player, msg): the message handler of a streamed-sound player. By the id *msg:
//  - obj+0x44 (play): logs it, marks the player starting (+0x68), replaces its stream (+0x94, New_185B18 from
//    +0x78 / +0x8C / +0x90 / the float +0x7C) and listens for the stream id (0x6F8878) on its ref list (+0x38);
//  - the stream id: while starting, clears 0x3386B8 and starts the stream; when that worked and the sound bank
//    (0x3382F0) is idle (or there is no stream) it notifies the "started" ref (0x6CBCF0) with the name (+0x54), marks
//    it playing (+0x64), tells the game state (0x33870C->+0xC) when +0x74 asks, and stops listening; else logs a
//    failure. When not starting but +0x6C is set (stopping), notifies the "stopped" ref (0x6CBD00), marks it done
//    (+0x70) and stops listening;
//  - 0x6CBCF8 (stop by name): while playing and the names match, logs it, drops the stream, sets 0x3386B8, notifies
//    its own ref (+0x4C), clears playing / done, tells the game state (0) when +0x74 asks and resets the bank;
//  - 0x6CBD08 (fade out): while playing, marks it stopping and listens again; 0x6CBD10 (query): while playing,
//    answers 1 at msg+4, and when neither stopping nor done and the scene (0x338A30->+0x18) is up, does the same.
// Returns the value left in v0 (0x6A0000 / 0x6D0000 from a lui in a delay slot on two paths).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00187608 {
PS2X_DECOMP(0x187608, HandleMessage_187608, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t refPair = frame.at(0);
    const uint32_t refs = player + 0x38, streamId = 0x6F8878u, empty = 0x701A70u;
    const auto log = [&](uint32_t level, uint32_t text) { return call(rdram, ctx, runtime, 0x1691F0u, {level, text, 0}); };
    const auto nameOf = [&](uint32_t ref) { return ref != 0 ? g.ld32(ref + 0x14) : 0u; };
    // NotifyAndRelease (0x1FF460) on a live ref, with `data` behind it
    const auto notify = [&](uint32_t ref, uint32_t data) {
        if (ref == g.ld32(empty) || g.ld32(ref) == 0)
            return;
        g.st32(refPair, ref);
        g.st32(refPair + 4, data);
        call(rdram, ctx, runtime, 0x1FF460u, {refPair});
    };
    const auto listen = [&]() { return call(rdram, ctx, runtime, 0x1FF260u, {refs, streamId, 0, 0xFFFF}); }; // Call1FECD8IfNot701A70

    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(player + 0x44))
    {
        call(rdram, ctx, runtime, 0x1691F0u, {2, 0x698800u, 0, nameOf(id)});
        g.st32(player + 0x68, 1);
        if (const uint32_t stream = g.ld32(player + 0x94); stream != 0)
            call(rdram, ctx, runtime, 0x185B98u, {stream}); // DeleteObject_185B98
        ctx->f[12] = g.ldf(player + 0x7C);
        g.st32(player + 0x94, call(rdram, ctx, runtime, 0x185B18u, {g.ld32(player + 0x78), g.ld32(player + 0x8C), g.ld32(player + 0x90)}));
        return ret(ctx, listen());
    }
    if (id == g.ld32(streamId))
    {
        if (g.ld32(player + 0x68) != 0)
        {
            g.st32(0x3386B8u, 0);
            bool ready = true;
            if (const uint32_t stream = g.ld32(player + 0x94); stream != 0)
            {
                ready = false;
                if (call(rdram, ctx, runtime, 0x184CA0u, {stream}) != 0) // StartStream_184CA0
                    ready = call(rdram, ctx, runtime, 0x10E8E0u, {g.ld32(0x3382F0u)}) == 0; // IsIdle13E8
            }
            if (!ready)
                return ret(ctx, log(5, 0x698848u));
            log(5, 0x698828u);
            notify(g.ld32(0x6CBCF0u), player + 0x54);
            g.st32(player + 0x64, 1);
            g.st32(player + 0x68, 0);
            if (g.ld32(player + 0x74) != 0)
                call(rdram, ctx, runtime, 0x1789E0u, {g.ld32(g.ld32(0x33870Cu) + 0xC), 1}); // SetGlobal3384B0
            return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {refs, streamId})), retVoid(ctx)); // ReleaseRef
        }
        if (g.ld32(player + 0x6C) == 0)
            return ret(ctx, 0);
        log(4, 0x698898u);
        notify(g.ld32(0x6CBD00u), player + 0x54);
        g.st32(player + 0x6C, 0);
        g.st32(player + 0x70, 1);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {refs, streamId})), retVoid(ctx)); // ReleaseRef
    }
    if (id == g.ld32(0x6CBCF8u))
    {
        if (g.ld32(player + 0x64) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x197160u, {g.ld32(player + 0x54), g.ld32(g.ld32(msg + 4))}) == 0) // StrEqual
            return ret(ctx, 0x6A0000u);
        call(rdram, ctx, runtime, 0x1691F0u, {4, 0x6988B8u, 0, nameOf(g.ld32(player + 0x4C))});
        if (const uint32_t stream = g.ld32(player + 0x94); stream != 0)
        {
            call(rdram, ctx, runtime, 0x185B98u, {stream}); // DeleteObject_185B98
            g.st32(player + 0x94, 0);
        }
        g.st32(0x3386B8u, 1);
        notify(g.ld32(player + 0x4C), 0);
        g.st32(player + 0x64, 0);
        g.st32(player + 0x70, 0);
        if (g.ld32(player + 0x74) != 0)
            call(rdram, ctx, runtime, 0x1789E0u, {g.ld32(g.ld32(0x33870Cu) + 0xC), 0}); // SetGlobal3384B0
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10E398u, {g.ld32(0x3382F0u)})), retVoid(ctx)); // SetFieldCOnce
    }
    // fade out, and a query that may start one
    const auto fadeOut = [&](uint32_t text) {
        log(2, text);
        g.st32(player + 0x6C, 1);
        uint32_t v0 = listen();
        if (const uint32_t stream = g.ld32(player + 0x94); stream != 0)
            v0 = call(rdram, ctx, runtime, 0x185B90u, {stream}); // DoNothing_185B90
        return v0;
    };
    if (id == g.ld32(0x6CBD08u))
    {
        if (g.ld32(player + 0x64) == 0)
            return ret(ctx, 0);
        return ret(ctx, fadeOut(0x6988E0u));
    }
    if (id != g.ld32(0x6CBD10u))
        return ret(ctx, 0x6D0000u);
    if (g.ld32(player + 0x64) == 0)
        return ret(ctx, 0);
    g.st32(msg + 4, 1);
    if (const uint32_t stopping = g.ld32(player + 0x6C); stopping != 0)
        return ret(ctx, stopping);
    if (const uint32_t done = g.ld32(player + 0x70); done != 0)
        return ret(ctx, done);
    const uint32_t scene = g.ld32(0x338A30u);
    if ((scene != 0 ? g.ld32(scene + 0x18) : 0u) == 0)
        return ret(ctx, scene);
    ret(ctx, fadeOut(0x698908u));
}
} // namespace fn_00187608

// ===== 0x1879D8 ReadRecords_1879D8 (was 001879d8_ReadRecords_1879D8.cpp) =====
// 0x1879D8 ReadRecords_1879D8(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBCE0)) and walks its records {size, type, data...} until a
// size of 0: type 0 assigns the ref obj+0x44 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x44, data, 0)), 1 sets the
// name obj+0x4C (Call1FEB08Then1FE690 (0x1FF380)(obj+0x4C, data, 0)), 2 / 1000 keep the data's address in +0x54 /
// +0x78, 5 / 6 / 7 / 8 keep "data word set" in +0x58 / +0x5C / +0x60 / +0x74, 1001 the data float in +0x7C, 1002 /
// 1003 / 1004 the data word in +0x88 / +0x8C / +0x90. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_001879d8 {
PS2X_DECOMP(0x1879D8, ReadRecords_1879D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBCE0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t data = record + 8;
        const auto flag = [&](uint32_t off) { g.st32(obj + off, g.ld32(data) != 0 ? 1u : 0u); };
        switch (g.ld32(record + 4))
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, data, 0});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, data, 0});
            break;
        case 2:
            g.st32(obj + 0x54, data);
            break;
        case 5:
            flag(0x58);
            break;
        case 6:
            flag(0x5C);
            break;
        case 7:
            flag(0x60);
            break;
        case 8:
            flag(0x74);
            break;
        case 1000:
            g.st32(obj + 0x78, data);
            break;
        case 1001:
            ctx->f[0] = g.ldf(data);
            g.stf(obj + 0x7C, ctx->f[0]);
            break;
        case 1002:
            g.st32(obj + 0x88, g.ld32(data));
            break;
        case 1003:
            g.st32(obj + 0x8C, g.ld32(data));
            break;
        case 1004:
            g.st32(obj + 0x90, g.ld32(data));
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001879d8

// ===== 0x187BD0 FileStatics_187BD0 (was 00187bd0_FileStatics_187BD0.cpp) =====
// 0x187BD0 FileStatics_187BD0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBCE0 = func_1FC9A8 (0x1FC9A8)(0x698998) and the
// pool
// at 0x6CBCE8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x698998, func_187C50 (0x187C50), 0x98));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00187bd0 {
PS2X_DECOMP(0x187BD0, FileStatics_187BD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBCE0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x698998u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBCE8u, 0x698998u, 0x187C50u, 0x98});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBCE8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00187bd0

// ===== 0x187C50 Create_187C50 (was 00187c50_Create_187C50.cpp) =====
// 0x187C50 Create_187C50(arg): factory: allocates 0x98 bytes (0x2023C0(0x98, 2)), builds the object in them
// (Construct_187478(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_00187c50 {
PS2X_DECOMP(0x187C50, Create_187C50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0x98u);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x98 bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x187478u, {}); // Construct_187478(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_00187c50

// ===== 0x187C98 Destruct_187C98 (was 00187c98_Destruct_187C98.cpp) =====
// 0x187C98 Destruct_187C98(obj, flags): sets the vtables obj+0x3C = 0x698978 and obj+0x34 = 0x698930, releases the
// refs obj+0x44, 0x6CBD10, 0x6CBD08, 0x6CBCF8 and 0x6F8878 from the holder obj+0x38 (ReleaseRef (0x1FEC30)), clears
// the refs obj+0x44, obj+0x4C, 0x6CBD10, 0x6CBD08, 0x6CBD00, 0x6CBCF0 and 0x6CBCF8 (func_1FEB08 (0x1FEB08)), deletes
// the object obj+0x94 (DeleteObject_185B98 (0x185B98), then clears it), destroys the refs obj+0x4C / +0x44
// (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)) and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00187c98 {
PS2X_DECOMP(0x187C98, Destruct_187C98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x90);
    const uint32_t holder = obj + 0x38, refA = obj + 0x44, refB = obj + 0x4C;
    g.st32(obj + 0x3C, 0x698978u);
    g.st32(obj + 0x34, 0x698930u);
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, refA});
    call(rdram, ctx, runtime, 0x1FEB08u, {refA});
    call(rdram, ctx, runtime, 0x1FEB08u, {refB});
    for (uint32_t ref : {0x6CBD10u, 0x6CBD08u, 0x6CBCF8u})
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, ref});
    for (uint32_t ref : {0x6CBD10u, 0x6CBD08u, 0x6CBD00u, 0x6CBCF0u, 0x6CBCF8u})
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8878u});
    if (g.ld32(obj + 0x94) != 0)
    {
        call(rdram, ctx, runtime, 0x185B98u, {g.ld32(obj + 0x94)});
        g.st32(obj + 0x94, 0);
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {refB, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {refA, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00187c98

// ===== 0x187DF0 StaticConstructors_187DF0 (was 00187df0_StaticConstructors_187DF0.cpp) =====
// 0x187DF0 StaticConstructors_187DF0(): runs the static constructors of one source file: func_187BD0 (0x187BD0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00187df0 {
PS2X_DECOMP(0x187DF0, StaticConstructors_187DF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x187BD0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00187df0

// ===== 0x187E10 StaticDestructors_187E10 (was 00187e10_StaticDestructors_187E10.cpp) =====
// 0x187E10 StaticDestructors_187E10(): runs the static destructors of one source file: func_187BD0 (0x187BD0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00187e10 {
PS2X_DECOMP(0x187E10, StaticDestructors_187E10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x187BD0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00187e10

// ===== 0x187E30 FileStatics_187E30 (was 00187e30_FileStatics_187E30.cpp) =====
// 0x187E30 FileStatics_187E30(initialize, priority): only for priority 0xFFFF: initialize != 0 clears the five refs
// 0x6CBCF0 .. 0x6CBD10 (ClearRef (0x1FEF98)); initialize == 0 destroys them in reverse order (DeletingDtor
// (0x1FEFB0)(ref, 2))
#include "ps2x_decomp.h"
namespace fn_00187e30 {
PS2X_DECOMP(0x187E30, FileStatics_187E30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        for (uint32_t ref = 0x6CBCF0u; ref <= 0x6CBD10u; ref += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (uint32_t ref = 0x6CBD10u; ref >= 0x6CBCF0u; ref -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
} // namespace fn_00187e30

// ===== 0x187EE8 StaticConstructors_187EE8 (was 00187ee8_StaticConstructors_187EE8.cpp) =====
// 0x187EE8 StaticConstructors_187EE8(): runs the static constructors of one source file: func_187E30 (0x187E30)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00187ee8 {
PS2X_DECOMP(0x187EE8, StaticConstructors_187EE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x187E30u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00187ee8

// ===== 0x187F08 StaticDestructors_187F08 (was 00187f08_StaticDestructors_187F08.cpp) =====
// 0x187F08 StaticDestructors_187F08(): runs the static destructors of one source file: func_187E30 (0x187E30)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00187f08 {
PS2X_DECOMP(0x187F08, StaticDestructors_187F08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x187E30u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00187f08

// ===== 0x187F28 ReadRecords_187F28 (was 00187f28_ReadRecords_187F28.cpp) =====
// 0x187F28 ReadRecords_187F28(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src,
// the word 0x6CBD18)) and walks its records {size, type, data...} until a size of 0 (jump table 0x698A10): type 0
// keeps the data address in obj+4, 1 / 5 / 6 copy the float to obj+8 / +0x28 / +0x2C, 2 copies a 12-byte vector to
// obj+0x10, 3 / 4 set obj+0x20 / +0x24 = (first data word != 0). Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00187f28 {
PS2X_DECOMP(0x187F28, ReadRecords_187F28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6CBD18u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x6A0000u);
        switch (type)
        {
        case 0: g.st32(obj + 4, record + 8); break;
        case 1:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 8, ctx->f[0]);
            break;
        case 2:
        {
            const uint64_t xy = g.ldu64(record + 8);
            const uint32_t z = g.ld32(record + 0x10);
            g.stu64(obj + 0x10, xy);
            g.st32(obj + 0x18, z);
            break;
        }
        case 3: g.st32(obj + 0x20, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 4: g.st32(obj + 0x24, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 5:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x28, ctx->f[0]);
            break;
        case 6:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x2C, ctx->f[0]);
            break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00187f28

// ===== 0x188060 FollowWithinRange (was 00188060_FollowWithinRange.cpp) =====
// 0x188060 FollowWithinRange(obj, out): out = obj->+0x10 + (obj->+0)->+0x30; with a range obj->+0x2C over 0, a
// 0x1D8030 result whose +0x14 is set: the offset from out to GetPart40 (0x13C330)(that) is projected on the axis
// at obj->+0 (dot product, held to -range .. range) and out moves along the axis by it; returns the last word the
// game copied (f0 = the new out.x)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00188060 {
PS2X_DECOMP(0x188060, FollowWithinRange, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    const uint32_t axis = g.ld32(obj);
    const uint32_t base = axis + 0x30;
    const float px = FPU_ADD_S(g.ldf(obj + 0x10), g.ldf(axis + 0x30));
    const float py = FPU_ADD_S(g.ldf(obj + 0x14), g.ldf(base + 4));
    const float pz = FPU_ADD_S(g.ldf(obj + 0x18), g.ldf(base + 8));
    g.stf(out + 0, px);
    g.stf(out + 4, py);
    g.stf(out + 8, pz);
    const float range = g.ldf(obj + 0x2C);
    ctx->f[0] = range;
    if (!setCC(ctx, FPU_C_LT_S(0.0f, range)))
    {
        setReg64(ctx, 2, static_cast<uint64_t>(asBits(px)) | (static_cast<uint64_t>(asBits(py)) << 32));
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, base);
    const uint32_t found = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t who = g.ld32(found + 0x14);
    if (who == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {who});
    const uint32_t ax = g.ld32(obj);
    const float tx = g.ldf(part + 0), ty = g.ldf(part + 4), tz = g.ldf(part + 8);
    const float axx = g.ldf(ax + 0), axy = g.ldf(ax + 4), axz = g.ldf(ax + 8);
    const float dx = FPU_SUB_S(tx, g.ldf(out + 0)), dy = FPU_SUB_S(ty, g.ldf(out + 4)), dz = FPU_SUB_S(tz, g.ldf(out + 8));
    const float dot = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, axx), FPU_MUL_S(dy, axy)), FPU_MUL_S(dz, axz));
    const float lim = g.ldf(obj + 0x2C);
    float t = dot;
    if (setCC(ctx, FPU_C_LT_S(lim, dot)))
        t = lim;
    else if (setCC(ctx, FPU_C_LT_S(dot, FPU_NEG_S(lim))))
        t = FPU_NEG_S(lim);
    const float sx = FPU_MUL_S(axx, t), sy = FPU_MUL_S(axy, t), sz = FPU_MUL_S(axz, t);
    const float nx = FPU_ADD_S(g.ldf(out + 0), sx);
    const float oy = g.ldf(out + 4), oz = g.ldf(out + 8);
    g.stf(out + 0, nx);
    g.stf(out + 4, FPU_ADD_S(oy, sy));
    g.stf(out + 8, FPU_ADD_S(oz, sz));
    ctx->f[0] = nx;
    setReg(ctx, 2, asBits(dz)); // the game's last copy of the offset leaves its z in v0
    retVoid(ctx);
}
} // namespace fn_00188060

// ===== 0x188288 FileStatics_188288 (was 00188288_FileStatics_188288.cpp) =====
// 0x188288 FileStatics_188288(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6CBD18 = func_1FC9A8 (0x1FC9A8)(0x698A80); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_00188288 {
PS2X_DECOMP(0x188288, FileStatics_188288, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x698A80u});
        g.st32(0x6CBD18u, made);
    }
    retVoid(ctx);
}
} // namespace fn_00188288

// ===== 0x1882C0 Return0_1882C0 (was 001882c0_Return0_1882C0.cpp) =====
// 0x1882C0 Return0_1882C0(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001882c0 {
PS2X_DECOMP(0x1882C0, Return0_1882C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001882c0

// ===== 0x1882C8 Return0_1882C8 (was 001882c8_Return0_1882C8.cpp) =====
// 0x1882C8 Return0_1882C8(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001882c8 {
PS2X_DECOMP(0x1882C8, Return0_1882C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001882c8

// ===== 0x1882D0 Return0_1882D0 (was 001882d0_Return0_1882D0.cpp) =====
// 0x1882D0 Return0_1882D0(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001882d0 {
PS2X_DECOMP(0x1882D0, Return0_1882D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001882d0

// ===== 0x1882D8 Return0_1882D8 (was 001882d8_Return0_1882D8.cpp) =====
// 0x1882D8 Return0_1882D8(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001882d8 {
PS2X_DECOMP(0x1882D8, Return0_1882D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001882d8

// ===== 0x1882E0 Return1_1882E0 (was 001882e0_Return1_1882E0.cpp) =====
// 0x1882E0 Return1_1882E0(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_001882e0 {
PS2X_DECOMP(0x1882E0, Return1_1882E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_001882e0

// ===== 0x1882E8 Call1883B8Ex_1882E8 (was 001882e8_Call1883B8Ex_1882E8.cpp) =====
// 0x1882E8 Call1883B8Ex_1882E8(obj): obj->+0x30 = 0x698A30, then 0x1883B8(a0 as it came, a1 as it came, 1), then
// returns obj (64-bit)
#include "ps2x_decomp.h"
namespace fn_001882e8 {
PS2X_DECOMP(0x1882E8, Call1883B8Ex_1882E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj + 0x30, 0x698A30u);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1883B8u);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_001882e8

// ===== 0x188320 Call1883B8Ex_188320 (was 00188320_Call1883B8Ex_188320.cpp) =====
// 0x188320 Call1883B8Ex_188320(obj): obj->+0x30 = 0x698A30, then 0x1883B8(a0 as it came, a1 as it came, a2 as it
// came), then returns obj (64-bit)
#include "ps2x_decomp.h"
namespace fn_00188320 {
PS2X_DECOMP(0x188320, Call1883B8Ex_188320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    g.st32(obj + 0x30, 0x698A30u);
    call(rdram, ctx, runtime, 0x1883B8u);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00188320

// ===== 0x188358 Destroy_188358 (was 00188358_Destroy_188358.cpp) =====
// 0x188358 Destroy_188358(obj, flags): a destructor: vtable +0x30 = 0x698A30, func_188B68 (0x188B68)(the object
// at 0x338AC0, obj); when flags bit 0 is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_00188358 {
PS2X_DECOMP(0x188358, Destroy_188358, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x30, 0x698A30u);
    call(rdram, ctx, runtime, 0x188B68u, {g.ld32(0x338AC0u), obj});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00188358

// ===== 0x1883B8 InitState1883B8 (was 001883b8_InitState1883B8.cpp) =====
// 0x1883B8 InitState1883B8(obj, x, more): obj's +0 +4 +0x10 +0x14 +0x18 +0x24 +0x28 +0x2C = 0, +8 = 2.0,
// +0x20 = 1; more (all 64 bits) is 0: returns obj + 0x10 (f0 = 2.0); else returns 0x188410(the arguments as they
// came)
#include "ps2x_decomp.h"
namespace fn_001883b8 {
PS2X_DECOMP(0x1883B8, InitState1883B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.stf(obj + 8, 2.0f);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x20, 1);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x2C, 0);
    if (reg64(ctx, 6) == 0)
    {
        ctx->f[0] = 2.0f;
        ret(ctx, obj + 0x10);
        return;
    }
    call(rdram, ctx, runtime, 0x188410u);
    retVoid(ctx);
}
} // namespace fn_001883b8

// ===== 0x188410 Call188B10Ex_188410 (was 00188410_Call188B10Ex_188410.cpp) =====
// 0x188410 Call188B10Ex_188410(): 0x188B10(*0x338AC0, value); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00188410 {
PS2X_DECOMP(0x188410, Call188B10Ex_188410, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t valueWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg64(ctx, 5, valueWhole);
    call(rdram, ctx, runtime, 0x188B10u, {g.ld32(0x338AC0u)});
    retVoid(ctx);
}
} // namespace fn_00188410

// ===== 0x188438 Call188B68Ex_188438 (was 00188438_Call188B68Ex_188438.cpp) =====
// 0x188438 Call188B68Ex_188438(): 0x188B68(*0x338AC0, value); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00188438 {
PS2X_DECOMP(0x188438, Call188B68Ex_188438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t valueWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg64(ctx, 5, valueWhole);
    call(rdram, ctx, runtime, 0x188B68u, {g.ld32(0x338AC0u)});
    retVoid(ctx);
}
} // namespace fn_00188438

// ===== 0x188460 Call188060Ex_188460 (was 00188460_Call188060Ex_188460.cpp) =====
// 0x188460 Call188060Ex_188460(obj): 0x188060(value, buf, a2 as it came), then *obj (64-bit) = buf->+0 (8 bytes),
// then obj->+8 = buf->+8, then returns obj (64-bit)
#include "ps2x_decomp.h"
namespace fn_00188460 {
PS2X_DECOMP(0x188460, Call188060Ex_188460, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4); // a0, all 64 bits
    const uint64_t valueWhole = reg64(ctx, 5); // a1, all 64 bits
    const Frame frame(ctx, 0x30); // its stack frame (buffers the callees fill)
    setReg64(ctx, 4, valueWhole);
    setReg(ctx, 5, frame.at(0));
    call(rdram, ctx, runtime, 0x188060u);
    const uint64_t t1 = g.ldu64(frame.at(0));
    const uint32_t t2 = g.ld32(frame.at(8));
    g.stu64(obj, t1);
    g.st32(obj + 8, t2);
    setReg64(ctx, 2, objWhole); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00188460

// ===== 0x1884A8 StaticConstructors_1884A8 (was 001884a8_StaticConstructors_1884A8.cpp) =====
// 0x1884A8 StaticConstructors_1884A8(): runs the static constructors of one source file: func_188288 (0x188288)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001884a8 {
PS2X_DECOMP(0x1884A8, StaticConstructors_1884A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x188288u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001884a8

// ===== 0x1884C8 CreateInstance_1884C8 (was 001884c8_CreateInstance_1884C8.cpp) =====
// 0x1884C8 CreateInstance_1884C8(): makes the 0x134-byte object kept in 0x338AC0 (Alloc 0x2023C0 with 2): the first
// 0x100 bytes cleared (memset 0x3124F4), +0x100..+0x10C = 0, an empty list at +0x110 {count, head, tail; +0xC =
// 0x698AA8}, and the floats +0x120 = 3.0, +0x124 = -0.5, +0x128 = 1.0, +0x12C = 0.5, +0x130 = 0x3E841893. The list is
// then emptied as the game does (each node {.., next +4, prev +8} unlinked and freed, OperatorDelete 0x2022E0).
#include "ps2x_decomp.h"
namespace fn_001884c8 {
PS2X_DECOMP(0x1884C8, CreateInstance_1884C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x134, 2});
    const uint32_t list = obj + 0x110;
    for (uint32_t off = 0x100; off <= 0x10C; off += 4)
        g.st32(obj + off, 0);
    g.st32(list + 0xC, 0x698AA8u);
    g.st32(list, 0);
    g.st32(list + 4, 0);
    g.st32(list + 8, 0);
    ctx->f[0] = 3.0f;
    ctx->f[1] = -0.5f;
    ctx->f[2] = 1.0f;
    ctx->f[3] = 0.5f;
    ctx->f[4] = std::bit_cast<float>(0x3E841893u);
    g.stf(obj + 0x120, ctx->f[0]);
    g.stf(obj + 0x124, ctx->f[1]);
    g.stf(obj + 0x128, ctx->f[2]);
    g.stf(obj + 0x12C, ctx->f[3]);
    g.stf(obj + 0x130, ctx->f[4]);
    call(rdram, ctx, runtime, 0x3124F4u, {obj, 0, 0x100});
    while (const uint32_t node = g.ld32(list + 4))
    {
        const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
        g.st32(prev != 0 ? prev + 4 : list + 4, next);
        const uint32_t next2 = g.ld32(node + 4), prev2 = g.ld32(node + 8);
        g.st32(next2 != 0 ? next2 + 8 : list + 8, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
        setReg(ctx, 2, 0);
    }
    g.st32(0x338AC0u, obj);
    retVoid(ctx);
}
} // namespace fn_001884c8

// ===== 0x1885F8 PickTargets_1885F8 (was 001885f8_PickTargets_1885F8.cpp) =====
// 0x1885F8 PickTargets_1885F8(sel, pos, dir): picks targets for the player at pos facing dir from the sel's list of
// sel+0x100 objects (pointers at sel+0). The "in view" list sel+0x110 (count, head, tail; 12-byte nodes) is emptied
// first. Each object that is active (vtable entry at +0x30: +0x40 offset, +0x44 function) and whose height above
// pos (Call188060Ex_188460 gives its position) is within sel+0x124..sel+0x120 is measured: flat distance d and the
// cosine c between dir and the flat direction to it. Lockable objects (+0x20) within their own range (+0x8) that are
// in front (c > sel+0x130) or always lockable (+0x24) compete for the largest range (-> +0x104 fallback). Objects
// within sel+0x128 + their radius (+0x28) and in view (c > sel+0x12C) are added to the view list when the +0x38
// entry says so and compete for the nearest (-> +0x108). Objects whose +0x10 entry answers 1, low (height < 0.25) or
// in view, compete for the nearest (-> +0x10C). +0x104 is the nearest-in-view one when it is lockable, else the
// fallback. Returns what is left in v0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001885f8 {
PS2X_DECOMP(0x1885F8, PickTargets_1885F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sel = arg(ctx, 0), pos = arg(ctx, 1), dir = arg(ctx, 2);
    const Frame frame(ctx, 0x110);
    const uint32_t from = frame.at(0), toward = frame.at(0x10);
    const uint32_t view = sel + 0x110; // count, head, tail
    // a vtable entry of the object (offset at +off, function at +off + 4)
    const auto entry = [&](uint32_t object, uint32_t off) {
        const uint32_t vtable = g.ld32(object + 0x30);
        return call(rdram, ctx, runtime, g.ld32(vtable + off + 4), {object + uint32_t(int32_t(int16_t(g.ld16(vtable + off))))});
    };

    // PS2RECOMP-QUIRK: sub.s / mul.s / add.s / div.s / sqrt.s / c.lt.s / c.le.s go through the recompiler's FPU
    // helpers.
    const float far = g.ldf(0x698AA0u);
    float nearestInView = far, nearestUsable = far, widest = 0.0f;
    int32_t inViewIndex = -1, usableIndex = -1, lockIndex = -1;
    while (g.ld32(view + 4) != 0)
    {
        const uint32_t node = g.ld32(view + 4);
        const uint32_t next = g.ld32(node + 4), prev = g.ld32(node + 8);
        g.st32(prev == 0 ? view + 4 : prev + 4, next);
        const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
        g.st32(after == 0 ? view + 8 : after + 8, before);
        call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
        g.st32(view, g.ld32(view) - 1);
    }

    for (int32_t k = 0; k < int32_t(g.ld32(sel + 0x100)); ++k)
    {
        const uint32_t object = g.ld32(sel + 4 * uint32_t(k));
        if (entry(object, 0x40) == 0)
            continue;
        g.stu64(from, g.ldu64(pos));
        g.st32(from + 8, g.ld32(pos + 8));
        call(rdram, ctx, runtime, 0x188460u, {toward, object, g.ld32(pos + 8)}); // Call188060Ex_188460
        ctx->f[0] = g.ldf(toward + 4);
        const float height = sub_s(ctx->f[0], g.ldf(from + 4));
        if (!le_s(g.ldf(sel + 0x124), height))
            continue;
        ctx->f[0] = g.ldf(sel + 0x120);
        if (!le_s(height, ctx->f[0]))
            continue;
        // the flat direction to it, its length and the cosine with dir
        g.st32(from + 4, 0);
        const float dx = sub_s(g.ldf(toward), g.ldf(from)), dz = sub_s(g.ldf(toward + 8), g.ldf(from + 8));
        g.stf(toward + 4, 0.0f);
        g.stf(toward, dx);
        g.stf(toward + 8, dz);
        const float distance = sqrt_s(add_s(add_s(mul_s(dx, dx), mul_s(0.0f, 0.0f)), mul_s(dz, dz)));
        call(rdram, ctx, runtime, 0x1190B0u, {toward, toward}); // Dot3
        const float length = sqrt_s(ctx->f[0]);
        float scale = length;
        if (lt_s(0.0f, length))
            scale = div_s(ctx->f[0] = fbits(0x3F800000u), length);
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(toward + 4 * c, mul_s(g.ldf(toward + 4 * c), scale));
        ctx->f[0] = add_s(mul_s(g.ldf(toward), g.ldf(dir)), mul_s(g.ldf(toward + 4), g.ldf(dir + 4)));
        const float facing = add_s(ctx->f[0], mul_s(g.ldf(toward + 8), g.ldf(dir + 8)));

        if (g.ld32(object + 0x20) != 0)
        {
            const float range = g.ldf(object + 8);
            if (le_s(distance, range))
            {
                bool lockable = true;
                ctx->f[0] = g.ldf(sel + 0x130);
                if (!lt_s(ctx->f[0], facing))
                    lockable = g.ld32(object + 0x24) != 0;
                if (lockable && lt_s(widest, range))
                {
                    widest = range;
                    lockIndex = k;
                }
            }
        }
        ctx->f[0] = add_s(g.ldf(sel + 0x128), g.ldf(object + 0x28));
        if (!lt_s(distance, ctx->f[0]))
            continue;
        ctx->f[0] = g.ldf(sel + 0x12C);
        if (lt_s(ctx->f[0], facing))
        {
            if (entry(object, 0x38) != 0)
            {
                const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
                g.st32(node, object);
                g.st32(node + 4, 0);
                g.st32(node + 8, g.ld32(view + 8));
                if (const uint32_t tail = g.ld32(view + 8); tail != 0)
                    g.st32(tail + 4, node);
                if (g.ld32(view + 4) == 0)
                    g.st32(view + 4, node);
                g.st32(view + 8, node);
                g.st32(sel + 0x110, g.ld32(sel + 0x110) + 1);
            }
            if (lt_s(distance, nearestInView))
            {
                nearestInView = distance;
                inViewIndex = k;
            }
        }
        if (entry(object, 0x10) != 1)
            continue;
        ctx->f[0] = fbits(0x3E800000u);
        if (!lt_s(height, ctx->f[0]))
        {
            ctx->f[0] = g.ldf(sel + 0x12C);
            if (!lt_s(ctx->f[0], facing))
                continue;
        }
        if (lt_s(distance, nearestUsable))
        {
            nearestUsable = distance;
            usableIndex = k;
        }
    }

    g.st32(sel + 0x108, inViewIndex >= 0 ? g.ld32(sel + 4 * uint32_t(inViewIndex)) : 0u);
    g.st32(sel + 0x10C, usableIndex >= 0 ? g.ld32(sel + 4 * uint32_t(usableIndex)) : 0u);
    const uint32_t nearest = g.ld32(sel + 0x108);
    if (nearest != 0)
    {
        if (const uint32_t lockFlag = g.ld32(nearest + 0x20); lockFlag != 0)
        {
            g.st32(sel + 0x104, nearest);
            return ret(ctx, lockFlag);
        }
    }
    if (lockIndex >= 0)
    {
        const uint32_t at = sel + 4 * uint32_t(lockIndex);
        g.st32(sel + 0x104, g.ld32(at));
        return ret(ctx, at);
    }
    g.st32(sel + 0x104, 0);
    ret(ctx, uint32_t(lockIndex) << 2);
}
} // namespace fn_001885f8

// ===== 0x188A60 DeleteList_188A60 (was 00188a60_DeleteList_188A60.cpp) =====
// 0x188A60 DeleteList_188A60(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable}: sets the vtable to 0x698AA8, then takes each node off the front (node +4 next, +8 previous), frees it
// (func_2022E0 (0x2022E0)) and counts it off; when flags bit 0 is set the list itself is freed too
#include "ps2x_decomp.h"
namespace fn_00188a60 {
PS2X_DECOMP(0x188A60, DeleteList_188A60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x698AA8u);
    while (const uint32_t node = g.ld32(list + 4))
    {
        // unlink it
    const uint32_t next = g.ld32(node + 0x4), prev = g.ld32(node + 0x8);
        if (prev == 0)
        g.st32(list + 4, next);
        else
            g.st32(prev + 0x4, next);
        if (next == 0)
        g.st32(list + 8, prev);
        else
            g.st32(next + 0x8, prev);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
        if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {list});
    retVoid(ctx);
}
} // namespace fn_00188a60

// ===== 0x188B10 AddUnless188BD8 (was 00188b10_AddUnless188BD8.cpp) =====
// 0x188B10 AddUnless188BD8(obj, x): r = 0x188BD8(obj, x): r >= 0 (all 64 bits, signed): returns r; else
// appends x to the word array at obj (count at obj->+0x100) and returns its slot
#include "ps2x_decomp.h"
namespace fn_00188b10 {
PS2X_DECOMP(0x188B10, AddUnless188BD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x188BD8u); // obj and x as they came
    if (static_cast<int64_t>(reg64(ctx, 2)) >= 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t slot = obj + (g.ld32(obj + 0x100) << 2);
    g.st32(slot, x);
    g.st32(obj + 0x100, g.ld32(obj + 0x100) + 1);
    ret(ctx, slot);
}
} // namespace fn_00188b10

// ===== 0x188B68 RemoveAt188BD8 (was 00188b68_RemoveAt188BD8.cpp) =====
// 0x188B68 RemoveAt188BD8(obj, x): i = 0x188BD8(obj, x): i < 0 (all 64 bits, signed): returns i; else
// the last word of the array at obj (count at obj->+0x100) moves to slot i, the last slot = 0, the count goes down
// by one; returns the last slot
#include "ps2x_decomp.h"
namespace fn_00188b68 {
PS2X_DECOMP(0x188B68, RemoveAt188BD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x188BD8u); // obj and x as they came
    const uint64_t i = reg64(ctx, 2);
    if (static_cast<int64_t>(i) < 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t last = g.ld32(obj + 0x100) - 1;
    if (sext(last) != i)
        g.st32(obj + (static_cast<uint32_t>(i) << 2), g.ld32(obj + (last << 2)));
    const uint32_t slot = obj + (last << 2);
    g.st32(slot, 0);
    g.st32(obj + 0x100, g.ld32(obj + 0x100) - 1);
    ret(ctx, slot);
}
} // namespace fn_00188b68

// ===== 0x188BD8 FindWordIndex (was 00188bd8_FindWordIndex.cpp) =====
// 0x188BD8 FindWordIndex(arr, key): the index of key among the words at arr (count at arr->+0x100), or -1.
#include "ps2x_decomp.h"
namespace fn_00188bd8 {
PS2X_DECOMP(0x188BD8, FindWordIndex, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arr = arg(ctx, 0), key = arg(ctx, 1);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(arr + 0x100)); ++i)
        if (g.ld32(arr + static_cast<uint32_t>(i) * 4) == key)
            return ret(ctx, static_cast<uint32_t>(i));
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00188bd8

// ===== 0x188C30 NotifyListener_188C30 (was 00188c30_NotifyListener_188C30.cpp) =====
// 0x188C30 NotifyListener_188C30(obj, unused, second): listener = obj->+0x10C when second is set, else
// obj->+0x108; when there is one, the virtual call at slot +0x20 of its vtable (listener->+0x30) and returns 1; else
// returns 0
#include "ps2x_decomp.h"
namespace fn_00188c30 {
PS2X_DECOMP(0x188C30, NotifyListener_188C30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t listener = g.ld32(obj + (reg64(ctx, 6) != 0 ? 0x10Cu : 0x108u));
    setReg(ctx, 6, listener);
    if (listener == 0)
    {
        ret(ctx, 0);
        return;
    }
    {
        const uint32_t vtable = g.ld32(listener + 0x30);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x20));
        const uint32_t method = g.ld32(vtable + 0x24);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, listener + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    ret(ctx, 1);
}
} // namespace fn_00188c30

// ===== 0x188C78 FindMatchingChild_188C78 (was 00188c78_FindMatchingChild_188C78.cpp) =====
// 0x188C78 FindMatchingChild_188C78(obj, key, out): walks the list obj->+0x114 (node +0 item, +4 next) and asks each
// item's virtual method (vtable +0x30, int16 delta at +0x28, method at +0x2C)(item + delta, key, item); the first
// that says yes goes to *out and 1 is returned; else *out = 0 and 0
#include "ps2x_decomp.h"
namespace fn_00188c78 {
PS2X_DECOMP(0x188C78, FindMatchingChild_188C78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    const uint64_t key = reg64(ctx, 5);
    for (uint32_t node = g.ld32(obj + 0x114); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t item = g.ld32(node);
        const uint32_t vtable = g.ld32(item + 0x30);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x28));
        const uint32_t method = g.ld32(vtable + 0x2C);
        setReg(ctx, 3, vtable);
        setReg(ctx, 4, item + delta);
        setReg64(ctx, 5, key);
        setReg(ctx, 6, item);
        if (call(rdram, ctx, runtime, method) != 0)
        {
            const uint32_t found = g.ld32(node);
            setReg(ctx, 3, found);
            g.st32(out, found);
            ret(ctx, 1);
            return;
        }
    }
    g.st32(out, 0);
    ret(ctx, 0);
}
} // namespace fn_00188c78

// ===== 0x188CF8 ReadRecords_188CF8 (was 00188cf8_ReadRecords_188CF8.cpp) =====
// 0x188CF8 ReadRecords_188CF8(obj, src): func_13BF68 (0x13BF68)(obj+0x40, src) and ReadRecords_187F28 (0x187F28)(obj,
// src), then opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD20)) and
// walks its records {size, type, data...} until a size of 0 (jump table 0x698B20): types 0-2 set the names
// obj+0x84 / +0x8C / +0x94 (Call1FEB08Then1FE690 (0x1FF380)(name, data, 0)), types 3 / 5 / 8 keep DuplicateString
// (0x206D58)(data, 0) in +0xB0 / +0x9C / +0xA8, types 4 / 6 / 7 / 9 / 10 keep "data word set" in +0xB4 / +0xA0 /
// +0xA4 / +0xAC / +0xB8. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1).
// v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00188cf8 {
PS2X_DECOMP(0x188CF8, ReadRecords_188CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    enum Kind { kName, kString, kFlag };
    static const struct { Kind kind; uint32_t field; } kRecord[11] = {
        {kName, 0x84},   {kName, 0x8C}, {kName, 0x94}, {kString, 0xB0}, {kFlag, 0xB4}, {kString, 0x9C},
        {kFlag, 0xA0},   {kFlag, 0xA4}, {kString, 0xA8}, {kFlag, 0xAC}, {kFlag, 0xB8}};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj + 0x40});
    setReg64(ctx, 5, src);
    call(rdram, ctx, runtime, 0x187F28u, {obj});
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD20u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x6A0000u);
        if (type < 11)
        {
            const uint32_t field = obj + kRecord[type].field;
            if (kRecord[type].kind == kName)
                call(rdram, ctx, runtime, 0x1FF380u, {field, record + 8, 0});
            else if (kRecord[type].kind == kString)
                g.st32(field, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
            else
                g.st32(field, g.ld32(record + 8) != 0 ? 1u : 0u);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00188cf8

// ===== 0x188ED0 Close_188ED0 (was 00188ed0_Close_188ED0.cpp) =====
// 0x188ED0 Close_188ED0(obj): when MatchesLookup_189500 (0x189500)(obj) and IsDifferent_1894A0 (0x1894A0)(obj): logs
// (VarArgsStub1691F0 (0x1691F0)(4, 0x698B50, 0, +0x84 ? +0x84->+0x14 : 0, +0x8C ? +0x8C->+0x14 : 0)), stops the
// sound handles +0x84 and +0x8C ({handle, 0} to NotifyAndRelease 0x1FF460, unless null or empty) and, when the name
// +0x9C is not empty and +0xA4 is set, removes it from the list at 0x338B2C (RemoveByName_190758 0x190758).
#include "ps2x_decomp.h"
namespace fn_00188ed0 {
PS2X_DECOMP(0x188ED0, Close_188ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t pair = frame.at(0);
    if (call(rdram, ctx, runtime, 0x189500u) == 0)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x1894A0u, {obj}) == 0)
        return ret(ctx, 0x6A0000u);
    const uint32_t first = g.ld32(obj + 0x84);
    const uint32_t a3 = first != 0 ? g.ld32(first + 0x14) : 0;
    const uint32_t second = g.ld32(obj + 0x8C);
    const uint32_t t0 = second != 0 ? g.ld32(second + 0x14) : 0;
    setReg(ctx, 3, second);
    setReg(ctx, 2, 0x6A0000u);
    call(rdram, ctx, runtime, 0x1691F0u, {4, 0x698B50u, 0, a3, t0});
    for (const uint32_t off : {0x84u, 0x8Cu})
    {
        const uint32_t handle = g.ld32(obj + off);
        setReg(ctx, 2, g.ld32(0x701A70u));
        if (handle == g.ld32(0x701A70u))
            continue;
        const uint32_t live = g.ld32(handle);
        setReg(ctx, 2, live);
        if (live == 0)
            continue;
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    const uint32_t name = g.ld32(obj + 0x9C);
    if (name == 0)
        return retVoid(ctx);
    const int32_t c = static_cast<int8_t>(g.ld8(name));
    setReg(ctx, 2, static_cast<uint32_t>(c));
    if (c == 0)
        return retVoid(ctx);
    if (g.ld32(obj + 0xA4) == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x190758u, {g.ld32(0x338B2Cu), name});
    retVoid(ctx);
}
} // namespace fn_00188ed0

// ===== 0x188FD0 FileStatics_188FD0 (was 00188fd0_FileStatics_188FD0.cpp) =====
// 0x188FD0 FileStatics_188FD0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6CBD20 = func_1FC9A8 (0x1FC9A8)(0x698C58) and the
// pool
// at 0x6CBD28 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x698C58, func_189050 (0x189050), 0xC0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00188fd0 {
PS2X_DECOMP(0x188FD0, FileStatics_188FD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6CBD20u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x698C58u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6CBD28u, 0x698C58u, 0x189050u, 0xC0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6CBD28u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00188fd0

// ===== 0x189050 Create_189050 (was 00189050_Create_189050.cpp) =====
// 0x189050 Create_189050(arg): factory: allocates 0xC0 bytes (0x2023C0(0xC0, 2)), builds the object in them
// (Construct_1890B8(obj, arg)) and returns its interface at obj+0x44, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_00189050 {
PS2X_DECOMP(0x189050, Create_189050, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0xC0u);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0xC0 bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1890B8u, {}); // Construct_1890B8(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x44u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_00189050

// ===== 0x189098 Call189500_189098 (was 00189098_Call189500_189098.cpp) =====
// 0x189098 Call189500_189098(a0, a1, a2, a3): func_189500 (0x189500) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00189098 {
PS2X_DECOMP(0x189098, Call189500_189098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x189500u);
    retVoid(ctx);
}
} // namespace fn_00189098

// ===== 0x1890B8 Construct_1890B8 (was 001890b8_Construct_1890B8.cpp) =====
// 0x1890B8 Construct_1890B8(obj): base Call1883B8Ex_1882E8 (0x1882E8)(obj), the member at +0x40 constructed
// (func_13C168 (0x13C168)), vtables +0x7C = 0x698BA0, +0x30 = 0x698C08, +0x74 = 0x698BC0, the refs +0x84, +0x8C,
// +0x94 cleared (ClearRef (0x1FEF98)), +0xA4 = +0xAC = +0xB4 = 1, +0x9C = +0xA0 = +0xA8 = +0xB0 = +0xB8 = 0, and +0 =
// obj->+0x80 + 0x10; returns obj
#include "ps2x_decomp.h"
namespace fn_001890b8 {
PS2X_DECOMP(0x1890B8, Construct_1890B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x1882E8u);
    call(rdram, ctx, runtime, 0x13C168u, {obj + 0x40});
    g.st32(obj + 0x7C, 0x698BA0u);
    g.st32(obj + 0x30, 0x698C08u);
    g.st32(obj + 0x74, 0x698BC0u);
    for (const uint32_t ref : {0x84u, 0x8Cu, 0x94u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + ref});
    for (const uint32_t zero : {0x9Cu, 0xA0u, 0xA8u, 0xB0u, 0xB8u})
        g.st32(obj + zero, 0);
    for (const uint32_t one : {0xA4u, 0xACu, 0xB4u})
        g.st32(obj + one, 1);
    g.st32(obj, g.ld32(obj + 0x80) + 0x10);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_001890b8

// ===== 0x189160 Construct_189160 (was 00189160_Construct_189160.cpp) =====
// 0x189160 Construct_189160(obj): the same as Construct_1890B8 (0x1890B8) on the other base Call1883B8Ex_188320
// (0x188320): member +0x40 (func_13C168 (0x13C168)), vtables +0x7C = 0x698BA0, +0x30 = 0x698C08, +0x74 = 0x698BC0,
// refs +0x84 / +0x8C / +0x94 cleared, the flags and +0 = obj->+0x80 + 0x10; returns obj
#include "ps2x_decomp.h"
namespace fn_00189160 {
PS2X_DECOMP(0x189160, Construct_189160, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x188320u);
    call(rdram, ctx, runtime, 0x13C168u, {obj + 0x40});
    g.st32(obj + 0x7C, 0x698BA0u);
    g.st32(obj + 0x30, 0x698C08u);
    g.st32(obj + 0x74, 0x698BC0u);
    for (const uint32_t ref : {0x84u, 0x8Cu, 0x94u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + ref});
    for (const uint32_t zero : {0x9Cu, 0xA0u, 0xA8u, 0xB0u, 0xB8u})
        g.st32(obj + zero, 0);
    for (const uint32_t one : {0xA4u, 0xACu, 0xB4u})
        g.st32(obj + one, 1);
    g.st32(obj, g.ld32(obj + 0x80) + 0x10);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00189160
