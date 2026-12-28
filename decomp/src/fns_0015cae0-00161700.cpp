// Hand-written game functions 0x15CAE0 to 0x161700 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x15CAE0 CallTargetHook_15CAE0
//   0x15CB08 SetIfEmpty
//   0x15CB28 Destroy_15CB28
//   0x15CC18 TickRingTimes
//   0x15CCE8 PushRingSample
//   0x15CDD8 SetFlag34
//   0x15CDE8 FindUnhookedPlugin_15CDE8
//   0x15CEB8 BuildClumpWrapper_15CEB8
//   0x15CF80 ClearWord4
//   0x15CF88 Copy40From10
//   0x15D010 SetIdentity15D010
//   0x15D068 SetOne_15D068
//   0x15D078 SetWordNonZero
//   0x15D088 StartList_15D088
//   0x15D170 ReleaseField4_15D170
//   0x15D1B0 ReadRecords_15D1B0
//   0x15D3F8 FileStatics_15D3F8
//   0x15D470 New15D4E0_15D470
//   0x15D4E0 Construct_15D4E0
//   0x15D5C8 Destruct_15D5C8
//   0x15D688 CallDoNothing_15D688
//   0x15D6C0 DestroyStatics_15D6C0
//   0x15D6E0 StaticDestructors_15D6E0
//   0x15D700 ReadRecords_15D700
//   0x15D980 UpdatePickups_15D980
//   0x15DC60 SpawnDrop_15DC60
//   0x15DFB8 FileStatics_15DFB8
//   0x15E068 New15E268_15E068
//   0x15E0D0 ClearIfOwner_15E0D0
//   0x15E0F8 Copy64Bytes_15E0F8
//   0x15E180 Copy64BytesAndWord_15E180
//   0x15E210 SetIdentity_15E210
//   0x15E268 Construct_15E268
//   0x15E3A0 Destruct_15E3A0
//   0x15E488 HandleMessage_15E488
//   0x15E520 OpenListEntry_15E520
//   0x15E600 StartList_15E600
//   0x15E6B0 StaticConstructors_15E6B0
//   0x15E6D0 StaticDestructors_15E6D0
//   0x15E6F0 ReadRecords_15E6F0
//   0x15E9A8 UpdateFade_15E9A8
//   0x15ED90 FileStatics_15ED90
//   0x15EE08 New15EE50_15EE08
//   0x15EE50 Construct_15EE50
//   0x15EF50 Destruct_15EF50
//   0x15F030 HandleMessage_15F030
//   0x15F138 StaticConstructors_15F138
//   0x15F158 StaticDestructors_15F158
//   0x15F178 Construct_15F178
//   0x15F2E0 ReadRecords_15F2E0
//   0x15F4E0 ScatterPoints_15F4E0
//   0x15F750 DriftPoints_15F750
//   0x15FA68 DrawBillboards_15FA68
//   0x15FEB8 DrawLitBillboards_15FEB8
//   0x160468 DrawAll_160468
//   0x1605E0 DrawChain_1605E0
//   0x160728 FileStatics_160728
//   0x1607A0 New15F178_1607A0
//   0x1607E8 Destruct_1607E8
//   0x1608B0 HandleMessage_1608B0
//   0x160900 LookUpByField48_160900
//   0x160938 StaticConstructors_160938
//   0x160958 StaticDestructors_160958
//   0x160978 Construct_160978
//   0x160AB8 ReadRecords_160AB8
//   0x160D98 ReadLightSettings_160D98
//   0x160ED0 Fade_160ED0
//   0x161010 DrawFade_161010
//   0x161368 FileStatics_161368
//   0x161420 New160978_161420
//   0x161468 New161700_161468
//   0x1614C0 DestroyObject6936C8_1614C0
//   0x1615B8 OnEvent1615B8
//   0x161660 SortList338648
//   0x161700 Construct_161700

// ===== 0x15CAE0 CallTargetHook_15CAE0 (was 0015cae0_CallTargetHook_15CAE0.cpp) =====
// 0x15CAE0 CallTargetHook_15CAE0(obj): target = obj->+0x8; target->+0x3C(obj + 0xC, target + 0x4C) (a
// function pointer); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0015cae0 {
PS2X_DECOMP(0x15CAE0, CallTargetHook_15CAE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t target = g.ld32(obj + 8);
    const uint32_t hook = g.ld32(target + 0x3C);
    setReg(ctx, 2, hook);
    setReg(ctx, 4, obj + 0xC);
    setReg(ctx, 5, target + 0x4C);
    call(rdram, ctx, runtime, hook);
    retVoid(ctx);
}
} // namespace fn_0015cae0

// ===== 0x15CB08 SetIfEmpty (was 0015cb08_SetIfEmpty.cpp) =====
// 0x15CB08 SetIfEmpty(x, slot): *slot = x if *slot is 0; returns x (all 64 bits) either way
#include "ps2x_decomp.h"
namespace fn_0015cb08 {
PS2X_DECOMP(0x15CB08, SetIfEmpty, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0), slot = arg(ctx, 1);
    const uint64_t x64 = reg64(ctx, 4);
    if (g.ld32(slot) == 0)
        g.st32(slot, x);
    setReg64(ctx, 2, x64);
    retVoid(ctx);
}
} // namespace fn_0015cb08

// ===== 0x15CB28 Destroy_15CB28 (was 0015cb28_Destroy_15CB28.cpp) =====
// 0x15CB28 Destroy_15CB28(obj, flags): frees its two buffers +0x1C and +0x20 (each with its arrays +0x10 and +0
// (OperatorDeleteArray (0x202350)), then itself (OperatorDelete (0x2022E0))), lets the list at 0x33870C drop its
// clump +0x24 (FindThenApply_17BA68 (0x17BA68)(list, clump)) and destroys it (func_2557E0 (0x2557E0)), frees the
// holder +0x28 (RwFreeWrapper276428 (0x276428) on its +8, then OperatorDelete), and with flags bit 0 frees obj.
#include "ps2x_decomp.h"
namespace fn_0015cb28 {
PS2X_DECOMP(0x15CB28, Destroy_15CB28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    for (const uint32_t off : {0x1Cu, 0x20u})
    {
        const uint32_t buffer = g.ld32(obj + off);
        if (buffer == 0)
            continue;
        if (const uint32_t a = g.ld32(buffer + 0x10); a != 0)
            call(rdram, ctx, runtime, 0x202350u, {a});
        if (const uint32_t a = g.ld32(buffer); a != 0)
            call(rdram, ctx, runtime, 0x202350u, {a});
        call(rdram, ctx, runtime, 0x2022E0u, {buffer});
    }
    call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0x24)});
    call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0x24)});
    if (const uint32_t holder = g.ld32(obj + 0x28); holder != 0)
    {
        call(rdram, ctx, runtime, 0x276428u, {g.ld32(holder + 8)});
        call(rdram, ctx, runtime, 0x2022E0u, {holder});
    }
    if ((flags & 1) == 0)
        return ret(ctx, 0u);
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0015cb28

// ===== 0x15CC18 TickRingTimes (was 0015cc18_TickRingTimes.cpp) =====
// 0x15CC18 TickRingTimes(obj): r = obj->+0x20, a ring {entries +0 (0x14 bytes, a float time at +4),
// +8 filled, +0xC next slot, +0x18 size}: for i = 0 .. filled - 1 (newest first: slot next - 1 - i, wrapping) the
// time goes down by obj->+0x44 and stops at 0; obj->+0x38 = 1 when none is still above 0; returns 1

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0015cc18 {
PS2X_DECOMP(0x15CC18, TickRingTimes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(g.ld32(g.ld32(obj + 0x20) + 8));
    bool anyLeft = false;
    float f0 = ctx->f[0];
    for (int32_t i = 0; i < n; ++i)
    {
        const uint32_t r = g.ld32(obj + 0x20);
        const int32_t filled = static_cast<int32_t>(g.ld32(r + 8)), next = static_cast<int32_t>(g.ld32(r + 0xC));
        int32_t k = i < filled ? i : filled - 1;
        if (next < k + 1)
            k = (next - 1) - (k - static_cast<int32_t>(g.ld32(r + 0x18)));
        else
            k = (next - 1) - k;
        const uint32_t base = g.ld32(r);
        if (!(k < static_cast<int32_t>(g.ld32(r + 8))))
            k = 0;
        const float step = g.ldf(obj + 0x44);
        const uint32_t e = base + static_cast<uint32_t>(k) * 0x14u;
        f0 = FPU_SUB_S(g.ldf(e + 4), step);
        g.stf(e + 4, f0);
        if (setCC(ctx, FPU_C_LT_S(0.0f, f0)))
            anyLeft = true;
        else if (setCC(ctx, FPU_C_LT_S(f0, 0.0f)))
            g.stf(e + 4, 0.0f);
    }
    if (!anyLeft)
        g.st32(obj + 0x38, 1);
    ctx->f[0] = f0;
    ret(ctx, 1);
}
} // namespace fn_0015cc18

// ===== 0x15CCE8 PushRingSample (was 0015cce8_PushRingSample.cpp) =====
// 0x15CCE8 PushRingSample(obj, src): r = obj->+0x20, a ring {entries +0 (0x14 bytes: +0 a vector array,
// +4 and +8 floats), +4 vectors per entry, +8 filled, +0xC next slot, +0x18 size}: copies the r->+4 vectors (12
// bytes each) of src->+0 into slot next's array, then its +4 = src->+4 clamped to 0 .. 1 and +8 = src->+8; next
// goes up by one (back to 0 at the size) and filled up to the size; returns the slot

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0015cce8 {
PS2X_DECOMP(0x15CCE8, PushRingSample, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t r = g.ld32(obj + 0x20);
    const float w = g.ldf(src + 4);
    const uint32_t pos = g.ld32(r + 0xC);
    const uint32_t base = g.ld32(r);
    const float z = g.ldf(src + 8);
    const int32_t nv = static_cast<int32_t>(g.ld32(r + 4));
    uint32_t from = g.ld32(src);
    const uint32_t slot = base + pos * 0x14u;
    if (nv > 0)
    {
        uint32_t off = 0;
        for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(r + 4)); from += 0xC)
        {
            const uint32_t to = g.ld32(slot) + off;
            ++k;
            const uint64_t xy = g.ldu64(from);
            const uint32_t zz = g.ld32(from + 8);
            g.stu64(to, xy);
            off += 0xC;
            g.st32(to + 8, zz);
        }
    }
    float v = w;
    if (setCC(ctx, FPU_C_LT_S(w, 0.0f)))
    {
        v = 0.0f;
        ctx->f[0] = 0.0f;
    }
    else
    {
        ctx->f[0] = 1.0f;
        if (setCC(ctx, FPU_C_LT_S(1.0f, w)))
            v = 1.0f;
    }
    g.stf(slot + 4, v);
    g.stf(slot + 8, z);
    const uint32_t nextPos = g.ld32(r + 0xC) + 1;
    const int32_t filled = static_cast<int32_t>(g.ld32(r + 8)), size = static_cast<int32_t>(g.ld32(r + 0x18));
    g.st32(r + 0xC, nextPos);
    if (filled < size)
        g.st32(r + 8, static_cast<uint32_t>(filled + 1));
    if (g.ld32(r + 0xC) == g.ld32(r + 0x18))
        g.st32(r + 0xC, 0);
    ret(ctx, slot);
}
} // namespace fn_0015cce8

// ===== 0x15CDD8 SetFlag34 (was 0015cdd8_SetFlag34.cpp) =====
// 0x15CDD8 SetFlag34(obj): obj+0x34 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_0015cdd8 {
PS2X_DECOMP(0x15CDD8, SetFlag34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x34, 1);
    ret(ctx, 1);
}
} // namespace fn_0015cdd8

// ===== 0x15CDE8 FindUnhookedPlugin_15CDE8 (was 0015cde8_FindUnhookedPlugin_15CDE8.cpp) =====
// 0x15CDE8 FindUnhookedPlugin_15CDE8(obj, out): when *out is still 0, goes through the used plugin entries of
// obj+0x18 (CountUsedPluginEntries_286D88 / GetTableEntry16_286D58, each entry's GetField0_287080) and asks the
// hook at 0x7310B0 about each (hook(0x6930A8, field)); at the first one it says no to, *out = obj. Returns obj.

// PS2RECOMP-QUIRK: the count test (blez on the callee's 64-bit result) looks at the low 32 bits only in PS2Recomp;
// the real EE tests all 64 bits (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
namespace fn_0015cde8 {
PS2X_DECOMP(0x15CDE8, FindUnhookedPlugin_15CDE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    static const struct { int reg; uint32_t at; } saves[] = {{18, 0x50}, {20, 0x30}, {16, 0x70}, {17, 0x60}, {19, 0x40}, {21, 0x20}, {22, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), outReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    setReg64(ctx, 20, outReg);
    setReg64(ctx, 18, objReg);
    const auto finish = [&]() {
        setReg64(ctx, 2, objReg);
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg(ctx, 2, g.ld32(out));
    if (g.ld32(out) != 0)
        return finish();
    const uint32_t table = g.ld32(obj + 0x18u);
    setReg(ctx, 19, table);
    setReg(ctx, 16, 0u);
    setReg(ctx, 4, table);
    call(rdram, ctx, runtime, 0x286D88u, {}); // CountUsedPluginEntries_286D88(table)
    const uint64_t count = reg64(ctx, 2);
    setReg64(ctx, 17, count);
    setReg(ctx, 2, 0x730000u);
    if (static_cast<int32_t>(count) <= 0) // PS2RECOMP-QUIRK: low 32 bits only
        return finish();
    setReg(ctx, 22, 0x690000u);
    setReg(ctx, 21, 0x73108Cu);
    for (uint64_t i = 0;;)
    {
        setReg64(ctx, 5, i);
        setReg(ctx, 4, table);
        call(rdram, ctx, runtime, 0x286D58u, {}); // GetTableEntry16_286D58(table, i)
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x287080u, {}); // GetField0_287080(entry)
        const uint32_t hook = g.ld32(0x7310B0u);
        setReg(ctx, 3, hook);
        setReg64(ctx, 5, reg64(ctx, 2));
        setReg(ctx, 4, 0x6930A8u);
        call(rdram, ctx, runtime, hook, {}); // hook(0x6930A8, field)
        ++i;
        setReg64(ctx, 16, i);
        if (reg64(ctx, 2) == 0)
        {
            g.st32(out, obj);
            return finish();
        }
        const bool more = static_cast<int64_t>(i) < static_cast<int64_t>(count);
        setReg(ctx, 2, more ? 1u : 0u);
        setReg64(ctx, 5, i);
        if (!more)
            break;
    }
    finish();
}
} // namespace fn_0015cde8

// ===== 0x15CEB8 BuildClumpWrapper_15CEB8 (was 0015ceb8_BuildClumpWrapper_15CEB8.cpp) =====
// 0x15CEB8 BuildClumpWrapper(owner, -, clump): finds the clump's first atomic (RpClumpForAllAtomics with the
// callback 0x15CDE8 into a stack word) and follows its geometry's material chain (+0x18, +0x20, +0) to a texture
// whose first word, when set, points at the word stored at owner+0x40. Then makes a new clump (NewWorldSectorLists 0x255728) with a
// fresh frame (NewImageObject 0x226248) at +4, and a new atomic (NewObject2552E0) on another fresh frame
// (RpAtomicSetFrame), picks its draw function (PickDrawFn33E664), adds it to the clump (LinkNode40) and its frame
// under the clump's (RwFrameAddChild). Answers the new clump.
#include "ps2x_decomp.h"
namespace fn_0015ceb8 {
PS2X_DECOMP(0x15CEB8, BuildClumpWrapper, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t first = frame.at(0);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto call0 = [&](uint32_t fn) {
        call(rdram, ctx, runtime, fn, {});
        return reg64(ctx, 2);
    };
    const auto call2 = [&](uint32_t fn, uint64_t a0, uint64_t a1) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        return call0(fn);
    };

    const uint64_t clump = reg64(ctx, 6);
    setReg64(ctx, 6, sext(first));
    g.st32(first, 0u);
    call2(0x255168u, clump, 0x15CDE8u); // RpClumpForAllAtomics
    if (const uint32_t atomic = g.ld32(first); atomic != 0)
    {
        const uint32_t texture = g.ld32(g.ld32(g.ld32(atomic + 0x18u) + 0x20u));
        if (g.ld32(texture) != 0)
            g.st32(owner + 0x40u, g.ld32(g.ld32(texture)));
    }
    const uint64_t made = call0(0x255728u); // NewWorldSectorLists
    const uint32_t wrapper = static_cast<uint32_t>(made);
    const uint64_t frameA = call0(0x226248u); // NewImageObject
    g.st32(wrapper + 4u, static_cast<uint32_t>(frameA));
    const uint64_t atomic = call0(0x2552E0u); // NewObject2552E0
    const uint64_t frameB = call0(0x226248u);
    call2(0x255FC0u, atomic, frameB); // RpAtomicSetFrame
    setReg64(ctx, 4, atomic);
    call0(0x1DC028u); // PickDrawFn33E664
    call2(0x255888u, made, atomic); // LinkNode40
    call2(0x2265D0u, sext(g.ld32(wrapper + 4u)), frameB); // RwFrameAddChild
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    setReg64(ctx, 2, made);
    retVoid(ctx);
}
} // namespace fn_0015ceb8

// ===== 0x15CF80 ClearWord4 (was 0015cf80_ClearWord4.cpp) =====
// 0x15CF80 ClearWord4(unused, p): p->+4 = 0
#include "ps2x_decomp.h"
namespace fn_0015cf80 {
PS2X_DECOMP(0x15CF80, ClearWord4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 1) + 4, 0);
    retVoid(ctx);
}
} // namespace fn_0015cf80

// ===== 0x15CF88 Copy40From10 (was 0015cf88_Copy40From10.cpp) =====
// 0x15CF88 Copy40From10(dst, src): copies the 0x40 bytes at src + 0x10 to dst (any alignment), 0x20
// bytes at a time as the game does; leaves the last two 64-bit words read in v0 / v1
#include "ps2x_decomp.h"
namespace fn_0015cf88 {
PS2X_DECOMP(0x15CF88, Copy40From10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    uint64_t w[4] = {};
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ldu64(src + 0x10 + half + i * 8);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + half + i * 8, w[i]);
    }
    setReg64(ctx, 3, w[1]);
    setReg64(ctx, 2, w[0]);
    retVoid(ctx);
}
} // namespace fn_0015cf88

// ===== 0x15D010 SetIdentity15D010 (was 0015d010_SetIdentity15D010.cpp) =====
// 0x15D010 SetIdentity15D010(unused, m): m (4x4 floats) = the identity, and the flags word at m->+0xC gets bits
// 0x20003
// (it is the 4th float of the first row); leaves 0x20003 in v0 and 0.0 in f0
#include "ps2x_decomp.h"
namespace fn_0015d010 {
PS2X_DECOMP(0x15D010, SetIdentity15D010, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 1);
    const float one = 1.0f, zero = 0.0f;
    g.stf(m + 0x00, one);
    g.stf(m + 0x30, zero);
    g.st32(m + 0x0C, g.ld32(m + 0x0C) | 0x20003u);
    g.stf(m + 0x28, one);
    g.stf(m + 0x14, one);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + off, zero);
    ctx->f[0] = zero;
    ret(ctx, 0x20003u);
}
} // namespace fn_0015d010

// ===== 0x15D068 SetOne_15D068 (was 0015d068_SetOne_15D068.cpp) =====
// 0x15D068 SetOne_15D068(p): *p = 1.0f
#include "ps2x_decomp.h"
namespace fn_0015d068 {
PS2X_DECOMP(0x15D068, SetOne_15D068, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = 1.0f;
    g.st32(arg(ctx, 0), 0x3F800000u); // 1.0f
    retVoid(ctx);
}
} // namespace fn_0015d068

// ===== 0x15D078 SetWordNonZero (was 0015d078_SetWordNonZero.cpp) =====
// 0x15D078 SetWordNonZero(obj, value): *p = value; returns 1 when value (the whole register) is not 0, else 0.
#include "ps2x_decomp.h"
namespace fn_0015d078 {
PS2X_DECOMP(0x15D078, SetWordNonZero, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj, value);
    ret(ctx, reg64(ctx, 5) != 0 ? 1u : 0u);
}
} // namespace fn_0015d078

// ===== 0x15D088 StartList_15D088 (was 0015d088_StartList_15D088.cpp) =====
// 0x15D088 StartList_15D088(obj, name, flag, extra): for an obj with a first word and no list yet (+4), fills a
// 0x20-byte descriptor on the stack (zeroed by memset (0x3124F4); hooks 0x15CF88 (+0), 0x15D010 (+4), 0x15D068 (+8)
// and 0x15CF80 (+0xC); obj at +0x1C) and starts the list StartOrGetList_165AB8 (0x165AB8)(the manager at 0x338668,
// obj->+0, name, &desc, mode, 0), mode = (flag != 0) | (extra ? 0x10 : 0). When the list is set up (+0x20) obj+4 =
// list->+0 and it returns 1; otherwise 0.
#include "ps2x_decomp.h"
namespace fn_0015d088 {
PS2X_DECOMP(0x15D088, StartList_15D088, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5), flag = reg64(ctx, 6), extra = reg64(ctx, 7);
    const Frame frame(ctx, 0x60);
    if (name == 0 || g.ld32(obj) == 0 || g.ld32(obj + 4) != 0)
        return ret(ctx, 0u);
    uint32_t mode = flag != 0 ? 1 : 0;
    if (extra != 0)
        mode = (mode | 0x10) & 0xFFFF;
    const uint32_t desc = frame.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {desc, 0, 0x20});
    g.st32(desc + 4, 0x15D010u);
    g.st32(desc + 0xC, 0x15CF80u);
    g.st32(desc + 0, 0x15CF88u);
    g.st32(desc + 8, 0x15D068u);
    g.st32(desc + 0x1C, obj);
    setReg(ctx, 4, g.ld32(0x338668u));
    setReg(ctx, 5, g.ld32(obj));
    setReg64(ctx, 6, name);
    setReg(ctx, 7, desc);
    setReg(ctx, 8, mode);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x165AB8u);
    const uint32_t list = reg(ctx, 2);
    if (g.ld32(list + 0x20) == 0)
        return ret(ctx, 0u);
    g.st32(obj + 4, g.ld32(list));
    ret(ctx, 1u);
}
} // namespace fn_0015d088

// ===== 0x15D170 ReleaseField4_15D170 (was 0015d170_ReleaseField4_15D170.cpp) =====
// 0x15D170 ReleaseField4_15D170(obj): when obj->+0x4 is set, func_164248 (0x164248)(the object at 0x338668,
// it), obj->+0x4 = 0 and returns 1; else returns 0
#include "ps2x_decomp.h"
namespace fn_0015d170 {
PS2X_DECOMP(0x15D170, ReleaseField4_15D170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 4);
    setReg(ctx, 5, held);
    setReg64(ctx, 2, 0);
    if (held != 0)
    {
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u)});
        g.st32(obj + 4, 0);
        setReg(ctx, 2, 1);
    }
    retVoid(ctx);
}
} // namespace fn_0015d170

// ===== 0x15D1B0 ReadRecords_15D1B0 (was 0015d1b0_ReadRecords_15D1B0.cpp) =====
// 0x15D1B0 ReadRecords_15D1B0(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x701A68): a type 0 record names an
// object (func_163568 (0x163568)(the word 0x338668, data, 0x693138, 0, 1)); a found one with +0x660 set and its name
// +0x664 "spawn" / "death" / "penance_death" (strcmp (0x31287C)) stores its +0x40 in obj+0x22C / +0x230 / +0x234. Pass 2
// (tag = the word 0x6BF098; jump table 0x693160): types 0-4 store the data float in the globals 0x338624..0x338634.
// Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor of
// pass 2 (0 without records).
#include "ps2x_decomp.h"
namespace fn_0015d1b0 {
PS2X_DECOMP(0x15D1B0, ReadRecords_15D1B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    call(rdram, ctx, runtime, 0x13BF68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };

    // pass 1: the linked spawn / death / penance objects
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            if (g.ld32(record + 4) == 0)
            {
                const uint32_t found = call(rdram, ctx, runtime, 0x163568u, {g.ld32(0x338668u), record + 8, 0x693138u, 0, 1});
                if (found != 0 && g.ld32(found + 0x660) != 0)
                {
                    uint32_t slot;
                    if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(found + 0x664), 0x693140u}) == 0) // "death"
                        slot = 1;
                    else if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(found + 0x664), 0x693148u}) == 0) // "spawn"
                        slot = 0;
                    else
                        slot = call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(found + 0x664), 0x693150u}) == 0 ? 2 : 3;
                    if (slot != 3)
                        g.st32(obj + 0x22C + 4 * slot, g.ld32(found + 0x40));
                }
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: five global floats
    const uint32_t reader2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x6BF098u)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type < 5)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(0x338624u + 4 * type, ctx->f[0]);
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0015d1b0

// ===== 0x15D3F8 FileStatics_15D3F8 (was 0015d3f8_FileStatics_15D3F8.cpp) =====
// 0x15D3F8 FileStatics_15D3F8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF098 = func_1FC9A8 (0x1FC9A8)(0x6931E0) and the
// pool
// at 0x6BF0A0 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6931E0, New15D4E0_15D470 (0x15D470), 0x238));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0015d3f8 {
PS2X_DECOMP(0x15D3F8, FileStatics_15D3F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF098u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6931E0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF0A0u, 0x6931E0u, 0x15D470u, 0x238});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF0A0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0015d3f8

// ===== 0x15D470 New15D4E0_15D470 (was 0015d470_New15D4E0_15D470.cpp) =====
// 0x15D470 New15D4E0_15D470(owner): allocates 0x238 bytes (func_2023C0 (0x2023C0)(0x238, 2)),
// constructs it with func_15D4E0 (0x15D4E0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0015d470 {
PS2X_DECOMP(0x15D470, New15D4E0_15D470, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x238, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x15D4E0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0015d470

// ===== 0x15D4E0 Construct_15D4E0 (was 0015d4e0_Construct_15D4E0.cpp) =====
// 0x15D4E0 Construct_15D4E0(obj): the base Construct_13C168 (0x13C168)(obj), the vtables 0x693178 (+0x3C) and 0x693198
// (+0x34), the global 0x338638 = obj, obj's list +0x38 joins 0x6F8880 (Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38,
// 0x6F8880, 0, 0x8000)); the three words +0x22C..+0x234 are zeroed (memset (0x3124F4) and a store each); then the 20
// 0x18-byte slots from +0x44 are zeroed and pushed on the free list +0x224 (+0x228 = 0). Returns obj.
#include "ps2x_decomp.h"
namespace fn_0015d4e0 {
PS2X_DECOMP(0x15D4E0, Construct_15D4E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x693178u);
    g.st32(obj + 0x34, 0x693198u);
    g.st32(0x338638u, obj);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    for (uint32_t word = obj + 0x22C; word != obj + 0x238; word += 4)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {word, 0, 4});
        g.st32(word, 0);
    }
    g.st32(obj + 0x224, 0);
    g.st32(obj + 0x228, 0);
    for (uint32_t i = 0, slot = obj + 0x44; i < 20; ++i, slot += 0x18)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {slot, 0, 0x18});
        g.st32(slot, g.ld32(obj + 0x224));
        g.st32(obj + 0x224, slot);
    }
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0015d4e0

// ===== 0x15D5C8 Destruct_15D5C8 (was 0015d5c8_Destruct_15D5C8.cpp) =====
// 0x15D5C8 Destruct_15D5C8(obj, flags): vtables +0x34 = 0x693198 and +0x3C = 0x693178; clears the word 0x338638 when
// it is obj; leaves the per-frame list (func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880)); moves every node of the list
// +0x228 (next at +0) to the free list +0x224, releasing each one's item +8 (func_164248 (0x164248)(the word
// 0x338668, item)); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0015d5c8 {
PS2X_DECOMP(0x15D5C8, Destruct_15D5C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x34, 0x693198u);
    g.st32(obj + 0x3C, 0x693178u);
    if (sext(g.ld32(0x338638u)) == objWhole)
        g.st32(0x338638u, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    while (g.ld32(obj + 0x228) != 0)
    {
        const uint32_t node = g.ld32(obj + 0x228);
        g.st32(obj + 0x228, g.ld32(node));
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), g.ld32(node + 8)});
        g.st32(node, g.ld32(obj + 0x224));
        g.st32(obj + 0x224, node);
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0015d5c8

// ===== 0x15D688 CallDoNothing_15D688 (was 0015d688_CallDoNothing_15D688.cpp) =====
// 0x15D688 CallDoNothing_15D688(): DoNothing_13C2F0 (0x13C2F0)(); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0015d688 {
PS2X_DECOMP(0x15D688, CallDoNothing_15D688, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13C2F0u);
    retVoid(ctx);
}
} // namespace fn_0015d688

// ===== 0x15D6C0 DestroyStatics_15D6C0 (was 0015d6c0_DestroyStatics_15D6C0.cpp) =====
// 0x15D6C0 DestroyStatics_15D6C0(): the file's static destructor (called from the .dtors list): FileStatics_15D3F8(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"
namespace fn_0015d6c0 {
PS2X_DECOMP(0x15D6C0, DestroyStatics_15D6C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x15D3F8u, {}); // FileStatics_15D3F8(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0015d6c0

// ===== 0x15D6E0 StaticDestructors_15D6E0 (was 0015d6e0_StaticDestructors_15D6E0.cpp) =====
// 0x15D6E0 StaticDestructors_15D6E0(): runs the static destructors of one source file: func_15D3F8 (0x15D3F8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0015d6e0 {
PS2X_DECOMP(0x15D6E0, StaticDestructors_15D6E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x15D3F8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0015d6e0

// ===== 0x15D700 ReadRecords_15D700 (was 0015d700_ReadRecords_15D700.cpp) =====
// 0x15D700 ReadRecords_15D700(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x6BF0D0; jump table 0x6932A0):
// types 0-3 / 5 / 6 store the data float in obj+0x7E0 / +0x7E4 / +0x7E8 / +0x7EC / +0x7F0 / +0x7F4, type 4 in the
// global 0x33863C. Then the bytes obj+0x44..+0x47 are cleared. Pass 2 (tag = the word 0x701A68): a type 0 record
// names a resource (FindByKey16 (0x2018F0)(data, &kind, 0, &label)); when the hook in 0x7310B0 ("rwID_RWS", kind)
// answers 0 and the label is set, each of the four effect names in 0x693390 ("FX_FL_Projectile", ...) that equals the
// label (StrEqualNoCase (0x1971A0)) looks the object up (func_163568 (0x163568)(the word 0x338668, data, 0x693290, 0,
// 1)) and a found one with +0x660 set stores its +0x40 in obj+0x48 + 4 * index. Each step moves the cursor by the
// size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor of pass 2 (0x730000 without records).
#include "ps2x_decomp.h"
namespace fn_0015d700 {
PS2X_DECOMP(0x15D700, ReadRecords_15D700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    call(rdram, ctx, runtime, 0x13BF68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };

    // pass 1: the floats
    static const uint32_t kFloat[7] = {0x7E0, 0x7E4, 0x7E8, 0x7EC, 0, 0x7F0, 0x7F4};
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF0D0u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            setReg(ctx, 2, 0x690000u);
            if (type < 7)
            {
                ctx->f[0] = g.ldf(record + 8);
                g.stf(type == 4 ? 0x33863Cu : obj + kFloat[type], ctx->f[0]);
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }
    g.st8(obj + 0x44, 0);
    g.st8(obj + 0x47, 0);
    g.st8(obj + 0x46, 0);
    g.st8(obj + 0x45, 0);

    // pass 2: the four effect objects
    const uint32_t reader2 = frame.at(0x10), kind = frame.at(0x20), label = frame.at(0x24);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0x730000u); // the lui left in v0
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t data = record + 8;
            if (call(rdram, ctx, runtime, 0x2018F0u, {data, kind, 0, label}) != 0 &&
                call(rdram, ctx, runtime, g.ld32(0x7310B0u), {0x693280u, g.ld32(kind)}) == 0 && g.ld32(label) != 0)
            {
                for (uint32_t i = 0; i < 4; ++i)
                {
                    if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(0x693390u + 4 * i), g.ld32(label)}) == 0)
                        continue;
                    const uint32_t found =
                        call(rdram, ctx, runtime, 0x163568u, {g.ld32(0x338668u), data, 0x693290u, 0, 1});
                    if (found != 0 && g.ld32(found + 0x660) != 0)
                        g.st32(obj + 0x48 + 4 * i, g.ld32(found + 0x40));
                }
            }
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0015d700

// ===== 0x15D980 UpdatePickups_15D980 (was 0015d980_UpdatePickups_15D980.cpp) =====
// 0x15D980 UpdatePickups_15D980(mgr, dt in f12): reads the player from the ref 0x6B45E0 (NotifyAndRelease into a
// {ref, answer} pair on the stack) and its position (GetPart40Vec40 0x13C308) raised by 1. Then for each of mgr's 20
// 0x60-byte slots (from mgr+0x60) that is in use (+0x50): state 1 counts its timer +0x34 down by dt times the rate
// 0x33863C, switching to state 3 at the floor +0x40; still in state 1 and within 1.6 of the player (the position
// +0x30) it tells the player (vtable +0xD0/+0xD4 of player+0x34: (0, &pos, &{0, 0x10 | flag}), f12 = mgr+0x7F0),
// removes its two entries +0x48 / +0x44 from the manager 0x338668 (Remove_164248), sets +0x48 = 1 and makes a new
// entry (func_15E520 (0x15E520)(mgr, mgr+0x54, slot, 0)) in +0x44, state 4; in state 3 it removes the two entries
// and makes one from mgr+0x50 instead, state 4. Returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015d980 {
PS2X_DECOMP(0x15D980, UpdatePickups_15D980, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x100);
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(product));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
        return static_cast<uint32_t>(product);
    };

    // the player, from the ref 0x6B45E0
    const uint32_t pair = frame.at(0);
    const uint32_t ref = g.ld32(0x6B45E0u);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {pair, ref});
    const uint32_t player = g.ld32(pair + 4);
    const uint32_t playerPos = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13C308u, {player, playerPos});
    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s / sqrt.s go through the recompiler's FPU helpers.
    ctx->f[1] = fbits(0x3F800000u);
    ctx->f[0] = add_s(g.ldf(playerPos + 4), ctx->f[1]);
    g.stf(playerPos + 4, ctx->f[0]);

    // takes a slot's two entries out of the manager (+0x48 = 1 between) and makes a new one from the source, state 4
    const auto renew = [&](uint32_t slot, uint32_t source) {
        const uint32_t entries = g.ld32(0x338668u);
        call(rdram, ctx, runtime, 0x164248u, {entries, g.ld32(slot + 0x48)});
        const uint32_t second = g.ld32(slot + 0x44);
        g.st32(slot + 0x48, 1);
        call(rdram, ctx, runtime, 0x164248u, {entries, second});
        g.st32(slot + 0x44, call(rdram, ctx, runtime, 0x15E520u, {mgr, g.ld32(source), slot, 0}));
        g.st32(slot + 0x4C, 4);
    };

    for (uint32_t i = 0; i < 20; ++i)
    {
        const uint32_t slot = mgr + 0x60 + i * 0x60;
        if (g.ld32(slot + 0x50) == 0)
            continue;
        if (g.ld32(slot + 0x4C) == 1)
        {
            ctx->f[1] = g.ldf(slot + 0x34);
            ctx->f[0] = mul_s(g.ldf(0x33863Cu), dt);
            ctx->f[2] = g.ldf(slot + 0x40);
            ctx->f[1] = sub_s(ctx->f[1], ctx->f[0]);
            g.stf(slot + 0x34, ctx->f[1]);
            if (lt_s(ctx->f[1], ctx->f[2]))
            {
                g.stf(slot + 0x34, ctx->f[2]);
                g.st32(slot + 0x4C, 3);
            }
        }
        mult(i, 0x60);
        if (g.ld32(slot + 0x4C) == 1)
        {
            // the distance to the player
            const uint32_t delta = frame.at(0x20);
            g.st64(delta, g.ldu64(slot + 0x30));
            g.st32(delta + 8, g.ld32(slot + 0x38));
            const float dx = sub_s(g.ldf(delta), g.ldf(playerPos));
            const float dy = sub_s(g.ldf(delta + 4), g.ldf(playerPos + 4));
            const float dz = sub_s(g.ldf(delta + 8), g.ldf(playerPos + 8));
            g.stf(delta, dx);
            g.stf(delta + 4, dy);
            g.stf(delta + 8, dz);
            ctx->f[2] = mul_s(dz, dz);
            ctx->f[0] = sqrt_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), ctx->f[2]));
            ctx->f[1] = fbits(0x3FCCCCCDu); // 1.6
            setReg(ctx, 8, 0);
            if (lt_s(ctx->f[0], ctx->f[1]))
            {
                const uint32_t pos = frame.at(0x30), info = frame.at(0x40);
                g.st64(pos, g.ldu64(slot + 0x30));
                g.st32(pos + 8, g.ld32(slot + 0x38));
                g.st32(info, 0);
                g.st32(info + 4, 0x10);
                g.st32(info + 4, g.ld32(info + 4) | 0x10);
                ctx->f[12] = g.ldf(mgr + 0x7F0);
                const uint32_t vtable = g.ld32(player + 0x34);
                const int16_t adjust = int16_t(g.ld16(vtable + 0xD0));
                call(rdram, ctx, runtime, g.ld32(vtable + 0xD4), {player + uint32_t(int32_t(adjust)), 0, pos, info, 0});
                renew(slot, mgr + 0x54);
            }
        }
        mult(i, 0x60);
        if (g.ld32(slot + 0x4C) == 3)
        {
            const uint32_t entries = g.ld32(0x338668u);
            call(rdram, ctx, runtime, 0x164248u, {entries, g.ld32(slot + 0x48)});
            mult(i, 0x60);
            call(rdram, ctx, runtime, 0x164248u, {entries, g.ld32(slot + 0x44)});
            mult(i, 0x60);
            g.st32(slot + 0x44, call(rdram, ctx, runtime, 0x15E520u, {mgr, g.ld32(mgr + 0x50), slot, 0}));
            g.st32(slot + 0x4C, 4);
        }
    }
    ret(ctx, 0);
}
} // namespace fn_0015d980

// ===== 0x15DC60 SpawnDrop_15DC60 (was 0015dc60_SpawnDrop_15DC60.cpp) =====
// 0x15DC60 SpawnDrop_15DC60(spawner; f12 = time): counts the spawn timer 0x338640 down by the time; when it runs
// out it restarts it at 1 / +0x7EC and spawns one: the position of the part the ref 0x6B45E0 names
// (NotifyAndRelease 0x1FF460 for a live ref, GetPart40Vec40 0x13C308) moved by a random distance between +0x7E0 and
// +0x7E4 (rand 0x316030 / 2^31; none when func_281910 % 100 is below +0x7F4) in a random direction (func_281910 %
// 360 degrees about the up axis: func_24B8C8, ModuleHook10 0x24EC28 on (0, 0, 1)), at the height +0x7E8. In the first
// free one of 20 0x60-byte slots (+0x60, in use at +0x50) it drops the point onto the ground (func_218558 on the
// field GetField80_178E58 (0x33870C->+0xC), 10 below); a miss clears the timer. A hit places the slot
// (func_24BCD0), marks it in use, starts its two lists (func_15E520 with +0x48, StartList_15E600 with +0x4C) and
// keeps the ground height at +0xA0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015dc60 {
PS2X_DECOMP(0x15DC60, SpawnDrop_15DC60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t spawner = arg(ctx, 0);
    const float time = ctx->f[12];
    const Frame frame(ctx, 0x150);
    const uint32_t ref = frame.at(0), pos = frame.at(0x10), ahead = frame.at(0x20), turn = frame.at(0x30);
    const uint32_t axis = frame.at(0x70), offset = frame.at(0x80), hit = frame.at(0x90), from = frame.at(0xC0);
    const uint32_t timer = 0x338640u;
    const float one = fbits(0x3F800000u);
    const auto divu = [ctx](uint32_t a, uint32_t b) {
        ctx->lo = sext(a / b);
        ctx->hi = sext(a % b);
        return a % b;
    };
    // cvt.s.w of an unsigned value, as the game converts one (halved, then doubled, past 2^31)
    const auto unsignedToFloat = [](uint32_t v) {
        if (int32_t(v) >= 0)
            return cvtsw(int32_t(v));
        const float half = cvtsw(int32_t((v >> 1) | (v & 1)));
        return add_s(half, half);
    };

    // PS2RECOMP-QUIRK: sub.s / div.s / mul.s / add.s / cvt.s.w / c.lt.s go through the recompiler's FPU helpers.
    const float left = sub_s(g.ldf(timer), time);
    g.stf(timer, left);
    if (lt_s(0.0f, left))
    {
        ctx->f[0] = left;
        return ret(ctx, 0x340000u);
    }
    g.stf(timer, div_s(one, g.ldf(spawner + 0x7EC)));

    // where: the named part's position
    const uint32_t named = g.ld32(0x6B45E0u);
    g.st32(ref, named);
    g.st32(ref + 4, 0);
    if (named != g.ld32(0x701A70u) && g.ld32(named) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {ref, pos});
    call(rdram, ctx, runtime, 0x13C308u, {g.ld32(ref + 4), pos});

    // how far: a random distance in the range, or none
    const uint32_t chance = divu(call(rdram, ctx, runtime, 0x281910u, {}), 100);
    float distance = g.ldf(spawner + 0x7E0);
    const float farthest = g.ldf(spawner + 0x7E4);
    const uint32_t random = call(rdram, ctx, runtime, 0x316030u, {}); // rand
    distance = add_s(distance, mul_s(mul_s(cvtsw(int32_t(random)), fbits(0x30000000u)), sub_s(farthest, distance)));
    if (lt_s(unsignedToFloat(chance), g.ldf(spawner + 0x7F4)))
        distance = 0.0f;

    // which way: a random turn of (0, 0, 1) about the up axis
    const uint32_t degrees = divu(call(rdram, ctx, runtime, 0x281910u, {}), 360);
    g.st32(ahead, 0);
    g.st32(ahead + 4, 0);
    g.stf(ahead + 8, one);
    g.st32(axis, 0);
    g.stf(axis + 4, one);
    g.st32(axis + 8, 0);
    ctx->f[12] = unsignedToFloat(degrees);
    call(rdram, ctx, runtime, 0x24B8C8u, {turn, axis, 0});
    call(rdram, ctx, runtime, 0x24EC28u, {offset, ahead, turn});
    g.stf(offset, mul_s(g.ldf(offset), distance));
    g.stf(offset + 4, mul_s(g.ldf(offset + 4), distance));
    g.stf(offset + 8, mul_s(g.ldf(offset + 8), distance));
    g.stf(pos, add_s(g.ldf(pos), g.ldf(offset)));
    g.stf(pos + 8, add_s(g.ldf(pos + 8), g.ldf(offset + 8)));
    ctx->f[0] = g.ldf(spawner + 0x7E8);
    g.stf(pos + 4, ctx->f[0]);

    // the first free slot
    uint32_t slot = 0;
    while (slot < 20 && g.ld32(spawner + 0x60 + 0x60 * slot + 0x50) != 0)
        ++slot;
    if (slot >= 20)
        return ret(ctx, 0);

    // drop it onto the ground
    const uint32_t field = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xC)});
    g.stu64(from, g.ldu64(pos));
    g.st32(from + 8, g.ld32(pos + 8));
    g.stf(from + 4, fbits(0xC1200000u)); // -10
    if (call(rdram, ctx, runtime, 0x218558u, {field, pos, from, hit}) != 1)
    {
        g.st32(timer, 0);
        return ret(ctx, 1);
    }
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };
    const uint32_t at = spawner + 0x60 + mult(slot, 0x60);
    call(rdram, ctx, runtime, 0x24BCD0u, {at, pos, 0});
    mult(slot, 0x60);
    g.st32(at + 0x4C, 1);
    g.st32(at + 0x50, 1);
    g.st32(at + 0x48, 0);
    g.st32(at + 0x44, 0);
    const uint32_t row = spawner + 0x60 * slot;
    g.st32(row + 0xA4, call(rdram, ctx, runtime, 0x15E520u, {spawner, g.ld32(spawner + 0x48), at, 0}));
    g.stf(row + 0xA0, g.ldf(hit + 4));
    const uint32_t list = call(rdram, ctx, runtime, 0x15E600u, {spawner, g.ld32(spawner + 0x4C), at});
    g.st32(row + 0xA8, list);
    ret(ctx, list);
}
} // namespace fn_0015dc60

// ===== 0x15DFB8 FileStatics_15DFB8 (was 0015dfb8_FileStatics_15DFB8.cpp) =====
// 0x15DFB8 FileStatics_15DFB8(initialize, priority): only for priority 0xFFFF: initialize != 0 clears the refs
// 0x6BF0C0 and 0x6BF0C8 (ClearRef (0x1FEF98)), sets the word 0x6BF0D0 = func_1FC9A8 (0x1FC9A8)(0x693328) and makes
// the pool 0x6BF0D8 (func_1FE1A8 (0x1FE1A8)(0x6BF0D8, 0x693328, 0x15E068, 0x800)); initialize == 0 destroys them in
// reverse order (func_1FD730 (0x1FD730)(pool, 2), DeletingDtor (0x1FEFB0)(ref, 2))
#include "ps2x_decomp.h"
namespace fn_0015dfb8 {
PS2X_DECOMP(0x15DFB8, FileStatics_15DFB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF0C0u});
        call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF0C8u});
        call(rdram, ctx, runtime, 0x1FC9A8u, {0x693328u});
        g.st32(0x6BF0D0u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF0D8u, 0x693328u, 0x15E068u, 0x800});
    }
    else
    {
        call(rdram, ctx, runtime, 0x1FD730u, {0x6BF0D8u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF0C8u, 2});
        call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF0C0u, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0015dfb8

// ===== 0x15E068 New15E268_15E068 (was 0015e068_New15E268_15E068.cpp) =====
// 0x15E068 New15E268_15E068(owner): allocates 0x800 bytes (func_2023C0 (0x2023C0)(0x800, 2)),
// constructs it with func_15E268 (0x15E268)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0015e068 {
PS2X_DECOMP(0x15E068, New15E268_15E068, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x800, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x15E268u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0015e068

// ===== 0x15E0D0 ClearIfOwner_15E0D0 (was 0015e0d0_ClearIfOwner_15E0D0.cpp) =====
// 0x15E0D0 ClearIfOwner_15E0D0(owner, slot): when slot+0x44 is owner, clears slot+0x48, +0x50, +0x4C and +0x44.
#include "ps2x_decomp.h"
namespace fn_0015e0d0 {
PS2X_DECOMP(0x15E0D0, ClearIfOwner_15E0D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), slot = arg(ctx, 1);
    setReg(ctx, 2, g.ld32(slot + 0x44u));
    if (reg64(ctx, 2) == reg64(ctx, 4))
    {
        g.st32(slot + 0x48u, 0u);
        g.st32(slot + 0x50u, 0u);
        g.st32(slot + 0x4Cu, 0u);
        g.st32(slot + 0x44u, 0u);
    }
    (void)owner;
    retVoid(ctx);
}
} // namespace fn_0015e0d0

// ===== 0x15E0F8 Copy64Bytes_15E0F8 (was 0015e0f8_Copy64Bytes_15E0F8.cpp) =====
// 0x15E0F8 Copy64Bytes_15E0F8(unused, dst, src): copies 64 bytes (a 4x4 matrix) from src to dst, any alignment, as
// two runs of four doublewords (each run read in full, then written)
#include "ps2x_decomp.h"
namespace fn_0015e0f8 {
PS2X_DECOMP(0x15E0F8, Copy64Bytes_15E0F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 1), src = arg(ctx, 2);
    uint64_t words[4] = {};
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        for (uint32_t i = 0; i < 4; ++i)
            words[i] = g.ldu64(src + half + i * 8); // ldl / ldr
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + half + i * 8, words[i]); // sdl / sdr
    }
    setReg64(ctx, 2, words[0]);
    setReg64(ctx, 3, words[1]);
    setReg64(ctx, 4, words[2]);
    setReg64(ctx, 7, words[3]);
    retVoid(ctx);
}
} // namespace fn_0015e0f8

// ===== 0x15E180 Copy64BytesAndWord_15E180 (was 0015e180_Copy64BytesAndWord_15E180.cpp) =====
// 0x15E180 Copy64BytesAndWord_15E180(unused, dst, src): copies 64 bytes from src to dst like Copy64Bytes_15E0F8, then
// dst->+0x34 = src->+0x40 (a float; f0 = it)
#include "ps2x_decomp.h"
namespace fn_0015e180 {
PS2X_DECOMP(0x15E180, Copy64BytesAndWord_15E180, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 1), src = arg(ctx, 2);
    uint64_t words[4] = {};
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        for (uint32_t i = 0; i < 4; ++i)
            words[i] = g.ldu64(src + half + i * 8); // ldl / ldr
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + half + i * 8, words[i]); // sdl / sdr
    }
    setReg64(ctx, 2, words[0]);
    setReg64(ctx, 3, words[1]);
    setReg64(ctx, 4, words[2]);
    setReg64(ctx, 7, words[3]);
    ctx->f[0] = g.ldf(src + 0x40);
    g.stf(dst + 0x34, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_0015e180

// ===== 0x15E210 SetIdentity_15E210 (was 0015e210_SetIdentity_15E210.cpp) =====
// 0x15E210 SetIdentity_15E210(m): makes the 4x4 float matrix m the identity on its upper 3x4
// (1.0 on the diagonal at +0, +0x14, +0x28; 0 at +4, +8, +0x10, +0x18, +0x20, +0x24, +0x30, +0x34, +0x38) and sets
// bits
// 0x20003 in its flags word at +0xC
#include "ps2x_decomp.h"
namespace fn_0015e210 {
PS2X_DECOMP(0x15E210, SetIdentity_15E210, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    const uint32_t one = 0x3F800000u; // 1.0f
    for (uint32_t at : {0x0u, 0x14u, 0x28u})
        g.st32(m + at, one);
    for (uint32_t at : {0x4u, 0x8u, 0x10u, 0x18u, 0x20u, 0x24u, 0x30u, 0x34u, 0x38u})
        g.st32(m + at, 0);
    const uint32_t flags = g.ld32(m + 0xC) | 0x20003u;
    g.st32(m + 0xC, flags);
    setReg(ctx, 2, 0x20003u);
    setReg(ctx, 3, flags);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    retVoid(ctx);
}
} // namespace fn_0015e210

// ===== 0x15E268 Construct_15E268 (was 0015e268_Construct_15E268.cpp) =====
// 0x15E268 Construct_15E268(obj): base constructor Construct_13C168 (0x13C168), vtables 0x6932C0 (+0x3C) / 0x6932E0
// (+0x34), clears +0x50 of the 20 0x60-byte entries from +0x60, the floats +0x7E0 = 2, +0x7E4 = 10, +0x7E8 = 6, +0x7EC
// = 2, +0x7F0 = 5, registers the names 0x6F8880, "StartFireRain" 0x6BF0C0 and "StopFireRain" 0x6BF0C8 on the list +0x38
// (func_1FE690 0x1FE690 makes the two names; Call1FECD8IfNot701A70 0x1FF260 with 0, 0x8000) and clears +0x7F8.
// Returns obj.
#include "ps2x_decomp.h"
namespace fn_0015e268 {
PS2X_DECOMP(0x15E268, Construct_15E268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x6932C0u);
    g.st32(obj + 0x34, 0x6932E0u);
    for (uint32_t k = 0; k < 20; ++k)
        g.st32(obj + 0x60 + k * 0x60 + 0x50, 0);
    ctx->f[3] = 2.0f;
    ctx->f[1] = 10.0f;
    ctx->f[0] = 6.0f;
    ctx->f[2] = 5.0f;
    g.stf(obj + 0x7E4, 10.0f);
    g.stf(obj + 0x7E8, 6.0f);
    g.stf(obj + 0x7EC, 2.0f);
    g.stf(obj + 0x7F0, 5.0f);
    g.stf(obj + 0x7E0, 2.0f);
    setReg(ctx, 2, obj + 0x7E0);
    setReg(ctx, 3, 0xFFFFFFFFu);
    const uint32_t list = obj + 0x38;
    constexpr uint32_t kStart = 0x6BF0C0u, kStop = 0x6BF0C8u;
    call(rdram, ctx, runtime, 0x1FF260u, {list, 0x6F8880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FE690u, {kStart, 0x693260u, 0}); // "StartFireRain"
    call(rdram, ctx, runtime, 0x1FE690u, {kStop, 0x693270u, 0});  // "StopFireRain"
    call(rdram, ctx, runtime, 0x1FF260u, {list, kStart, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {list, kStop, 0, 0x8000u});
    g.st32(obj + 0x7F8, 0);
    ret(ctx, obj);
}
} // namespace fn_0015e268

// ===== 0x15E3A0 Destruct_15E3A0 (was 0015e3a0_Destruct_15E3A0.cpp) =====
// 0x15E3A0 Destruct_15E3A0(obj, flags): puts back the vtables 0x6932E0 (+0x34) and 0x6932C0 (+0x3C), the list +0x38
// leaves 0x6F8880, 0x6BF0C0 and 0x6BF0C8 (ReleaseRef (0x1FEC30)), the links 0x6BF0C0 and 0x6BF0C8 are unlinked
// (func_1FEB08 (0x1FEB08)); the game then walks its 20 members of 0x60 bytes (+0x60..+0x7E0) backwards without doing
// anything to them, and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0015e3a0 {
PS2X_DECOMP(0x15E3A0, Destruct_15E3A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole), links = obj + 0x38;
    const Frame frame(ctx, 0x60);
    g.st32(obj + 0x34, 0x6932E0u);
    g.st32(obj + 0x3C, 0x6932C0u);
    for (const uint32_t list : {0x6F8880u, 0x6BF0C0u, 0x6BF0C8u})
        call(rdram, ctx, runtime, 0x1FEC30u, {links, list});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF0C0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF0C8u});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0015e3a0

// ===== 0x15E488 HandleMessage_15E488 (was 0015e488_HandleMessage_15E488.cpp) =====
// 0x15E488 HandleMessage_15E488(obj, msg): after the base handler func_13C2F0 (0x13C2F0): for the id at the word
// 0x6F8880 (the per-frame update, msg->+4 -> its time at +8) runs func_15DC60 (0x15DC60)(obj, time) when
// obj->+0x7F8 is set, then func_15D980 (0x15D980)(obj, time); the id at 0x6BF0C0 sets obj->+0x7F8 = 1 and the one at
// 0x6BF0C8 clears it
#include "ps2x_decomp.h"
namespace fn_0015e488 {
PS2X_DECOMP(0x15E488, HandleMessage_15E488, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t update = g.ld32(msg + 4);
        if (g.ld32(obj + 0x7F8) != 0)
        {
            ctx->f[12] = g.ldf(update + 8);
            setReg64(ctx, 4, objWhole);
            call(rdram, ctx, runtime, 0x15DC60u);
        }
        ctx->f[12] = g.ldf(update + 8);
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x15D980u);
        return retVoid(ctx);
    }
    setReg(ctx, 4, id);
    if (id == g.ld32(0x6BF0C0u))
    {
        g.st32(obj + 0x7F8, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(0x6BF0C8u))
        g.st32(obj + 0x7F8, 0);
    ret(ctx, 0x6C0000u);
}
} // namespace fn_0015e488

// ===== 0x15E520 OpenListEntry_15E520 (was 0015e520_OpenListEntry_15E520.cpp) =====
// 0x15E520 OpenListEntry(owner, key, user, reset): starts or finds the list entry of key in the current list set
// ([0x338668], StartOrGetList_165AB8) with a 0x20-byte description on the stack (callbacks 0x15E210, 0x15E0F8 and
// 0x15E0D0, user data at +0x1C) and owner+0xC. If the entry is live (+0x20) its slot byte is cleared (SetSlotByte
// 0x165718) and, with reset set, its node reset (ResetNode_165AF8). Answers the entry's first word.
#include "ps2x_decomp.h"
namespace fn_0015e520 {
PS2X_DECOMP(0x15E520, OpenListEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), user = arg(ctx, 2);
    const uint64_t key = reg64(ctx, 5), reset = reg64(ctx, 7); // whole registers, as the game keeps them
    const Frame frame(ctx, 0x80);
    const uint32_t desc = frame.at(0);
    const int saves[6][2] = {{16, 0x70}, {17, 0x60}, {18, 0x50}, {20, 0x30}, {19, 0x40}, {31, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };

    setReg(ctx, 4, desc);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x20u);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset
    const uint32_t lists = g.ld32(0x338668u);
    setReg64(ctx, 6, sext(g.ld32(owner + 0xCu)));
    g.st32(desc + 4u, 0x15E0F8u);
    setReg64(ctx, 5, key);
    g.st32(desc, 0x15E210u);
    setReg64(ctx, 4, sext(lists));
    setReg(ctx, 7, desc);
    g.st32(desc + 0xCu, 0x15E0D0u);
    setReg(ctx, 8, 0u);
    g.st32(desc + 0x1Cu, user);
    setReg(ctx, 9, 0u);
    call(rdram, ctx, runtime, 0x165AB8u, {}); // StartOrGetList_165AB8
    const uint32_t entry = static_cast<uint32_t>(reg64(ctx, 2));
    if (g.ld32(entry + 0x20u) == 0)
        return finish(g.ld32(entry));
    setReg64(ctx, 5, sext(g.ld32(entry)));
    setReg64(ctx, 4, sext(lists));
    setReg(ctx, 6, 0u);
    call(rdram, ctx, runtime, 0x165718u, {}); // SetSlotByte
    if (reset == 0)
        return finish(g.ld32(entry));
    setReg64(ctx, 5, sext(g.ld32(entry)));
    setReg64(ctx, 4, sext(lists));
    call(rdram, ctx, runtime, 0x165AF8u, {}); // ResetNode_165AF8
    finish(g.ld32(entry));
}
} // namespace fn_0015e520

// ===== 0x15E600 StartList_15E600 (was 0015e600_StartList_15E600.cpp) =====
// 0x15E600 StartList_15E600(obj, a, b): a zeroed 0x20-byte setup on the stack (memset (0x3124F4)) with the
// callbacks 0x15E210 / 0x15E180 at +0 / +4 and b at +0x1C; list = StartOrGetList_165AB8 (0x165AB8)(the word
// 0x338668, a, obj->+0xC, &setup, 0, 0); when list->+0x20 is set, SetSlotByte (0x165718)(the word 0x338668,
// list->+0, 0); returns list->+0
#include "ps2x_decomp.h"
namespace fn_0015e600 {
PS2X_DECOMP(0x15E600, StartList_15E600, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5), b = reg64(ctx, 6);
    const Frame frame(ctx, 0x70);
    const uint32_t setup = frame.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {setup, 0, 0x20});
    const uint32_t owner = g.ld32(0x338668u);
    g.st32(setup, 0x15E210u);
    g.st32(setup + 4, 0x15E180u);
    g.st32(setup + 0x1C, static_cast<uint32_t>(b));
    setReg(ctx, 4, owner);
    setReg64(ctx, 5, a);
    setReg(ctx, 6, g.ld32(obj + 0xC));
    setReg(ctx, 7, setup);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x165AB8u);
    const uint32_t list = reg(ctx, 2);
    setReg(ctx, 4, owner);
    if (g.ld32(list + 0x20) != 0)
        call(rdram, ctx, runtime, 0x165718u, {owner, g.ld32(list), 0});
    ret(ctx, g.ld32(list));
}
} // namespace fn_0015e600

// ===== 0x15E6B0 StaticConstructors_15E6B0 (was 0015e6b0_StaticConstructors_15E6B0.cpp) =====
// 0x15E6B0 StaticConstructors_15E6B0(): runs the static constructors of one source file: func_15DFB8 (0x15DFB8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0015e6b0 {
PS2X_DECOMP(0x15E6B0, StaticConstructors_15E6B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x15DFB8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0015e6b0

// ===== 0x15E6D0 StaticDestructors_15E6D0 (was 0015e6d0_StaticDestructors_15E6D0.cpp) =====
// 0x15E6D0 StaticDestructors_15E6D0(): runs the static destructors of one source file: func_15DFB8 (0x15DFB8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0015e6d0 {
PS2X_DECOMP(0x15E6D0, StaticDestructors_15E6D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x15DFB8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0015e6d0

// ===== 0x15E6F0 ReadRecords_15E6F0 (was 0015e6f0_ReadRecords_15E6F0.cpp) =====
// 0x15E6F0 ReadRecords_15E6F0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF100)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6933A0): types 0-4 / 6 / 8 / 10 copy the data float to obj+0x50 / +0x54 / +0x5C / +0x60 /
// +0x64 / +0x78 / +0x84 / +0x8C, types 7 / 9 the data word to obj+0x80 / +0x88, type 5 turns the data colour bytes
// (r, g, b, a) into floats / 255 at obj+0x68 / +0x6C / +0x70 / +0x74, type 11 stores 3 (data word set) or 2 in obj+0x4C
// and types 12 / 13 assign the refs obj+0x90 / +0x98 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)). Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). Then sets obj+0x7C and returns 1.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015e6f0 {
PS2X_DECOMP(0x15E6F0, ReadRecords_15E6F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF100u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        // the float field per type (0 = not a float record)
        static const uint32_t kFloat[11] = {0x50, 0x54, 0x5C, 0x60, 0x64, 0, 0x78, 0, 0x84, 0, 0x8C};
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            const uint32_t data = record + 8;
            setReg(ctx, 2, 0x690000u);
            switch (type)
            {
            case 5:
            {
                // the colour, copied through the stack byte by byte, then each byte / 255
                const uint32_t colour = g.ldu32(data);
                g.st32(frame.at(0x20), colour);
                g.st32(frame.at(0x10), colour);
                const float k = fbits(0x3B808081u); // 1 / 255
                // PS2RECOMP-QUIRK: cvt.s.w / mul.s go through the recompiler's FPU helpers.
                const float r = mul_s(cvtsw(int32_t(colour & 0xFF)), k);
                const float gr = mul_s(cvtsw(int32_t(colour >> 8 & 0xFF)), k);
                const float a = mul_s(cvtsw(int32_t(colour >> 24)), k);
                const float b = mul_s(cvtsw(int32_t(colour >> 16 & 0xFF)), k);
                g.stf(obj + 0x68, r);
                g.stf(obj + 0x6C, gr);
                g.stf(obj + 0x74, a);
                g.stf(obj + 0x70, b);
                break;
            }
            case 7: g.st32(obj + 0x80, g.ld32(data)); break;
            case 9: g.st32(obj + 0x88, g.ld32(data)); break;
            case 11: g.st32(obj + 0x4C, g.ld32(data) != 0 ? 3 : 2); break;
            case 12: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x90, data, 0}); break;
            case 13: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x98, data, 0}); break;
            default:
                if (type < 11 && kFloat[type] != 0)
                {
                    ctx->f[0] = g.ldf(data);
                    g.stf(obj + kFloat[type], ctx->f[0]);
                }
                break;
            }
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        } while (g.ld32(g.ld32(reader)) != 0);
    }
    g.st32(obj + 0x7C, 1);
    ret(ctx, 1);
}
} // namespace fn_0015e6f0

// ===== 0x15E9A8 UpdateFade_15E9A8 (was 0015e9a8_UpdateFade_15E9A8.cpp) =====
// 0x15E9A8 UpdateFade_15E9A8(fade, dt): steps the screen-tint fade by its state (+0x4C, jump table 0x6933E0):
//  2 = turn off (tint table off, back to 0), 3 = full on (level +0x58 = 1, state 1), 4 / 6 = fade in / out linearly
//  at +0x84 per unit of dt (ending in 3 / 2), 5 / 7 = fade in / out eased (level raised to +0x78, then a cosine ease),
//  0 / 1 / others = no change. Every active state points the tint (SetGlobal33E72C) at the table at 0x6BF180 and marks
//  it dirty (+0x7C). A dirty fade rebuilds the 256-entry RGBA table: entry k is
//  max(0, ((k * +0x50 / 255) ^ +0x54) * +0x5C + +0x60), times the colour +0x68 / +0x6C / +0x70, plus the ease offset,
//  times 255 (capped at 255), with alpha 255 * the level. Returns what the last entry leaves in v0 (blue < 256) or
//  0x6C0000 when clean.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015e9a8 {
PS2X_DECOMP(0x15E9A8, UpdateFade_15E9A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fade = arg(ctx, 0);
    const float dt = farg(ctx, 0);
    const uint32_t table = 0x6BF180u;
    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / c.lt.s / c.le.s / cvt.s.w / cvt.w.s go through the
    // recompiler's FPU helpers.
    const float one = fbits(0x3F800000u), half = fbits(0x3F000000u), pi = fbits(0x40490FDBu);
    const auto tintOn = [&]() { call(rdram, ctx, runtime, 0x1E48B8u, {table}); }; // SetGlobal33E72C
    const auto nothing = [&](uint32_t a) { call(rdram, ctx, runtime, 0x1E4918u, {a}); }; // Nothing_1E4918
    const auto power = [&](float x, float y) {
        ctx->f[12] = x;
        ctx->f[13] = y;
        call(rdram, ctx, runtime, 0x26CFB0u, {}); // powf
        return ctx->f[0];
    };
    // (cos((x - 0.5) * 2 * pi) + 1) * 0.5
    const auto ease = [&](float x) {
        ctx->f[12] = mul_s(add_s(sub_s(x, half), sub_s(x, half)), pi);
        call(rdram, ctx, runtime, 0x26C3A0u, {}); // Cosf26C3A0
        return mul_s(add_s(ctx->f[0], one), half);
    };
    const auto step = [&]() { return mul_s(dt, g.ldf(fade + 0x84)); };

    float level = one, offset = 0.0f;
    switch (g.ld32(fade + 0x4C))
    {
    case 2:
        call(rdram, ctx, runtime, 0x1E48B8u, {0});
        nothing(0);
        g.st32(fade + 0x4C, 0);
        g.st32(fade + 0x58, 0);
        break;
    case 3:
        tintOn();
        nothing(1);
        ctx->f[0] = one;
        g.st32(fade + 0x4C, 1);
        g.stf(fade + 0x58, one);
        g.st32(fade + 0x7C, 1);
        break;
    case 4:
    {
        tintOn();
        ctx->f[0] = step();
        g.st32(fade + 0x7C, 1);
        const float now = add_s(g.ldf(fade + 0x58), ctx->f[0]);
        g.stf(fade + 0x58, now);
        if (lt_s(one, now))
        {
            g.stf(fade + 0x58, one);
            g.st32(fade + 0x4C, 3);
        }
        level = g.ldf(fade + 0x58);
        break;
    }
    case 6:
    {
        tintOn();
        ctx->f[0] = step();
        g.st32(fade + 0x7C, 1);
        const float now = sub_s(g.ldf(fade + 0x58), ctx->f[0]);
        g.stf(fade + 0x58, now);
        if (le_s(now, 0.0f))
        {
            g.stf(fade + 0x58, 0.0f);
            g.st32(fade + 0x4C, 2);
        }
        level = g.ldf(fade + 0x58);
        break;
    }
    case 5:
    {
        tintOn();
        const float now = add_s(g.ldf(fade + 0x58), step());
        g.st32(fade + 0x7C, 1);
        g.stf(fade + 0x58, now);
        if (lt_s(one, now))
        {
            g.stf(fade + 0x58, one);
            g.st32(fade + 0x4C, 3);
        }
        const float shaped = power(g.ldf(fade + 0x58), g.ldf(fade + 0x78));
        const float eased = ease(shaped);
        if (lt_s(shaped, half))
        {
            offset = one;
            level = eased;
        }
        else
        {
            offset = eased;
            nothing(1);
            level = one;
        }
        break;
    }
    case 7:
    {
        tintOn();
        const float now = sub_s(g.ldf(fade + 0x58), step());
        g.st32(fade + 0x7C, 1);
        g.stf(fade + 0x58, now);
        if (le_s(now, 0.0f))
        {
            g.stf(fade + 0x58, 0.0f);
            g.st32(fade + 0x4C, 2);
        }
        const float shaped = power(sub_s(one, g.ldf(fade + 0x58)), g.ldf(fade + 0x78));
        const float eased = ease(shaped);
        if (lt_s(half, shaped))
        {
            nothing(0);
            offset = one;
            level = eased;
        }
        else
        {
            offset = eased;
            level = one;
        }
        break;
    }
    default: // 0, 1 and anything past the table
        break;
    }

    if (g.ld32(fade + 0x7C) == 0)
        return ret(ctx, 0x6C0000u);
    const float full = fbits(0x437F0000u); // 255
    const float scale = div_s(g.ldf(fade + 0x50), full);
    uint32_t lastBlue = 0;
    for (int32_t k = 0; k < 0x100; ++k)
    {
        float tone = add_s(mul_s(power(mul_s(cvtsw(k), scale), g.ldf(fade + 0x54)), g.ldf(fade + 0x5C)), g.ldf(fade + 0x60));
        if (lt_s(tone, 0.0f))
            tone = 0.0f;
        const float alpha = mul_s(level, full);
        const int32_t red = cvtws(mul_s(add_s(mul_s(tone, g.ldf(fade + 0x68)), offset), full));
        const int32_t green = cvtws(mul_s(add_s(mul_s(tone, g.ldf(fade + 0x6C)), offset), full));
        const int32_t blue = cvtws(mul_s(add_s(mul_s(tone, g.ldf(fade + 0x70)), offset), full));
        const int32_t a = cvtws(alpha);
        const uint32_t at = table + 4 * uint32_t(k);
        g.st8(at, uint8_t(red < 0x100 ? red : 0xFF));
        lastBlue = blue < 0x100 ? 1u : 0u;
        g.st8(at + 1, uint8_t(green < 0x100 ? green : 0xFF));
        g.st8(at + 2, uint8_t(blue < 0x100 ? blue : 0xFF));
        g.st8(at + 3, uint8_t(a));
        ctx->f[0] = std::bit_cast<float>(a); // cvt.w.s leaves the alpha's integer in f0
    }
    g.st32(fade + 0x7C, 0);
    ret(ctx, lastBlue);
}
} // namespace fn_0015e9a8

// ===== 0x15ED90 FileStatics_15ED90 (was 0015ed90_FileStatics_15ED90.cpp) =====
// 0x15ED90 FileStatics_15ED90(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF100 = func_1FC9A8 (0x1FC9A8)(0x693468) and the
// pool
// at 0x6BF108 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x693468, New15EE50_15EE08 (0x15EE08), 0xA0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0015ed90 {
PS2X_DECOMP(0x15ED90, FileStatics_15ED90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF100u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693468u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF108u, 0x693468u, 0x15EE08u, 0xA0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF108u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0015ed90

// ===== 0x15EE08 New15EE50_15EE08 (was 0015ee08_New15EE50_15EE08.cpp) =====
// 0x15EE08 New15EE50_15EE08(owner): allocates 0xA0 bytes (func_2023C0 (0x2023C0)(0xA0, 2)),
// constructs it with func_15EE50 (0x15EE50)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0015ee08 {
PS2X_DECOMP(0x15EE08, New15EE50_15EE08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xA0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x15EE50u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0015ee08

// ===== 0x15EE50 Construct_15EE50 (was 0015ee50_Construct_15EE50.cpp) =====
// 0x15EE50 Construct_15EE50(obj): base constructor Construct_13C168 (0x13C168), ReturnArg0_1E4928 (0x1E4928)(obj +
// 0x44), vtables 0x693400 (+0x3C) and 0x693420 (+0x34), clears the refs +0x90 / +0x98 (ClearRef 0x1FEF98, SetWord
// 0x1FEFE0 with 0), sets the defaults (+0x78 = 0.3, many 1.0s, +0x80 = +0x88 = 1, +0x4C/+0x58/+0x60 = 0), calls
// Nothing_1E4918 (0x1E4918)(0) and Call1FECD8IfNot701A70 (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000). Returns obj.
#include "ps2x_decomp.h"
namespace fn_0015ee50 {
PS2X_DECOMP(0x15EE50, Construct_15EE50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 0x44});
    g.st32(obj + 0x3C, 0x693400u);
    setReg(ctx, 3, 0x693400u);
    setReg(ctx, 2, 0x693420u);
    g.st32(obj + 0x34, 0x693420u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x90});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x98});
    g.st32(obj + 0x4C, 0);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x58, 0);
    g.st32(obj + 0x78, 0x3E99999Au);
    for (uint32_t off : {0x8Cu, 0x50u, 0x54u, 0x5Cu, 0x64u, 0x68u, 0x6Cu, 0x70u, 0x84u})
        g.stf(obj + off, 1.0f);
    g.st32(obj + 0x88, 1);
    g.st32(obj + 0x80, 1);
    ctx->f[0] = 1.0f;
    ctx->f[1] = 0.3f; // 0x3E99999A
    setReg(ctx, 2, 1);
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x90, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x98, 0});
    call(rdram, ctx, runtime, 0x1E4918u, {0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000u});
    ret(ctx, obj);
}
} // namespace fn_0015ee50

// ===== 0x15EF50 Destruct_15EF50 (was 0015ef50_Destruct_15EF50.cpp) =====
// 0x15EF50 Destruct_15EF50(obj, flags): puts back the vtables 0x693400 (+0x3C) and 0x693420 (+0x34), leaves 0x6F8880
// and releases the links +0x90 and +0x98 from the list +0x38 (ReleaseRef (0x1FEC30), func_1FEB08 (0x1FEB08)), calls
// Nothing_1E4918 (0x1E4918)(0) and SetGlobal33E72C (0x1E48B8)(0), destroys the links (DeletingDtor_1FEFB0 (0x1FEFB0)
// (ref, 2), +0x98 first) and the member +0x44 (DeletingDtor_1E4930 (0x1E4930)(member, 0)), and ends in Destroy_13C210
// (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0015ef50 {
PS2X_DECOMP(0x15EF50, Destruct_15EF50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    const uint32_t links = obj + 0x38, first = obj + 0x90, second = obj + 0x98;
    g.st32(obj + 0x3C, 0x693400u);
    g.st32(obj + 0x34, 0x693420u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    call(rdram, ctx, runtime, 0x1E4918u, {0});
    call(rdram, ctx, runtime, 0x1E48B8u, {0});
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    call(rdram, ctx, runtime, 0x1E4930u, {obj + 0x44, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0015ef50

// ===== 0x15F030 HandleMessage_15F030 (was 0015f030_HandleMessage_15F030.cpp) =====
// 0x15F030 HandleMessage_15F030(obj, msg): msg = {id, data}. After DoNothing_13C2F0 (0x13C2F0): the id +0x90 sets
// the state +0x4C from the mode +0x80 (0 -> 3, 1 -> 4, 2 -> 5), the id +0x98 from the mode +0x88 (0 -> 2, 1 -> 6,
// 2 -> 7), and the id at 0x6F8880 steps it (func_15E9A8 (0x15E9A8)(obj) with data->+8 as
// f12).
#include "ps2x_decomp.h"
namespace fn_0015f030 {
PS2X_DECOMP(0x15F030, HandleMessage_15F030, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(msg) == g.ld32(obj + 0x90))
    {
        switch (static_cast<int32_t>(g.ld32(obj + 0x80)))
        {
        case 0: g.st32(obj + 0x4C, 3); break;
        case 1: g.st32(obj + 0x4C, 4); break;
        case 2: g.st32(obj + 0x4C, 5); break;
        default: break;
        }
    }
    if (g.ld32(msg) == g.ld32(obj + 0x98))
    {
        switch (static_cast<int32_t>(g.ld32(obj + 0x88)))
        {
        case 0: g.st32(obj + 0x4C, 2); break;
        case 1: g.st32(obj + 0x4C, 6); break;
        case 2: g.st32(obj + 0x4C, 7); break;
        default: break;
        }
    }
    if (g.ld32(msg) != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    const uint32_t data = g.ld32(msg + 4);
    setReg(ctx, 2, data);
    ctx->f[12] = g.ldf(data + 8);
    setReg(ctx, 4, obj);
    // a1 is left as DoNothing_13C2F0 left it
    call(rdram, ctx, runtime, 0x15E9A8u);
    retVoid(ctx);
}
} // namespace fn_0015f030

// ===== 0x15F138 StaticConstructors_15F138 (was 0015f138_StaticConstructors_15F138.cpp) =====
// 0x15F138 StaticConstructors_15F138(): runs the static constructors of one source file: func_15ED90 (0x15ED90)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0015f138 {
PS2X_DECOMP(0x15F138, StaticConstructors_15F138, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x15ED90u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0015f138

// ===== 0x15F158 StaticDestructors_15F158 (was 0015f158_StaticDestructors_15F158.cpp) =====
// 0x15F158 StaticDestructors_15F158(): runs the static destructors of one source file: func_15ED90 (0x15ED90)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0015f158 {
PS2X_DECOMP(0x15F158, StaticDestructors_15F158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x15ED90u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0015f158

// ===== 0x15F178 Construct_15F178 (was 0015f178_Construct_15F178.cpp) =====
// 0x15F178 Construct_15F178(obj): Construct_13C168 (0x13C168)(obj), the vtables +0x3C / +0x34 = 0x693530 /
// 0x693550, clears the state words, sets the tuning values (+0x54 = 1500, floats +0x58..+0xAC and +0x90),
// Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, 0x6F8880, 0, 0x8000) and pushes obj on the list 0x338644 (obj+0x44 =
// the old head). v0 = obj.
#include "ps2x_decomp.h"
namespace fn_0015f178 {
PS2X_DECOMP(0x15F178, Construct_15F178, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    for (uint32_t off : {0x50u, 0xB4u, 0x88u, 0x8Cu, 0x94u, 0x98u, 0x6Cu, 0x70u, 0x4Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x693530u);
    g.st32(obj + 0x34, 0x693550u);
    g.st32(obj + 0x54, 1500);
    // the float registers the game loads the constants into (they are still there at the call)
    struct Tuning { uint32_t off; int reg; uint32_t bits; };
    constexpr Tuning kTuning[] = {
        {0x58, 12, 0x41500000u}, {0x5C, 13, 0x40400000u}, {0x64, 11, 0x3E99999Au}, {0x60, 10, 0x41C80000u},
        {0x9C, 8, 0x3F266666u},  {0xA0, 14, 0x3F800000u}, {0xA4, 9, 0x3F333333u},  {0xA8, 7, 0x3E6B851Fu},
        {0xAC, 6, 0x3EBD70A4u},  {0x68, 5, 0x3F400000u},  {0x74, 0, 0x40800000u},  {0x78, 1, 0x400CCCCDu},
        {0x7C, 2, 0x41A00000u},  {0x80, 3, 0x3E4CCCCDu},  {0x84, 4, 0x3F000000u},  {0x90, 14, 0x3F800000u},
    };
    for (const Tuning &t : kTuning)
    {
        g.st32(obj + t.off, t.bits);
        std::memcpy(&ctx->f[t.reg], &t.bits, 4);
    }
    setReg(ctx, 8, 1500);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    constexpr uint32_t kList = 0x338644u;
    g.st32(obj + 0x44, g.ld32(kList));
    g.st32(kList, obj);
    ret(ctx, obj);
}
} // namespace fn_0015f178

// ===== 0x15F2E0 ReadRecords_15F2E0 (was 0015f2e0_ReadRecords_15F2E0.cpp) =====
// 0x15F2E0 ReadRecords_15F2E0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF580)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6934E0): type 0 keeps the data's address in obj+0x48, types 1 / 13 keep the data word in
// +0x54 / +0x70 and free the array built from the old value (+0x50 / +0x6C, OperatorDeleteArray (0x202350), then
// 0), type 7 the data word in +0xB4, and the rest copy the data float: 2-6 to +0x58 / +0x60 / +0x5C / +0x64 /
// +0x68, 8-12 to +0xA4 / +0xAC / +0x9C / +0xA0 / +0x98, 14-18 to +0x74 / +0x7C / +0x78 / +0x80 / +0x84. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
namespace fn_0015f2e0 {
PS2X_DECOMP(0x15F2E0, ReadRecords_15F2E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    // the float field per type (0 = not a float record)
    static const uint32_t kFloat[19] = {0,    0,    0x58, 0x60, 0x5C, 0x64, 0x68, 0,    0xA4, 0xAC,
                                        0x9C, 0xA0, 0x98, 0,    0x74, 0x7C, 0x78, 0x80, 0x84};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF580u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 0)
            g.st32(obj + 0x48, record + 8);
        else if (type == 1 || type == 13)
        {
            // the count word and the array built for the old count
            const uint32_t array = obj + (type == 1 ? 0x50 : 0x6C);
            const uint32_t old = g.ld32(array);
            g.st32(array + 4, g.ld32(record + 8));
            if (old != 0)
            {
                call(rdram, ctx, runtime, 0x202350u, {old});
                g.st32(array, 0);
            }
        }
        else if (type == 7)
            g.st32(obj + 0xB4, g.ld32(record + 8));
        else if (type < 19)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloat[type], ctx->f[0]);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0015f2e0

// ===== 0x15F4E0 ScatterPoints_15F4E0 (was 0015f4e0_ScatterPoints_15F4E0.cpp) =====
// 0x15F4E0 ScatterPoints_15F4E0(obj, owner): makes two sets of random points once, while owner+0x14 is set: set 1 has
// obj+0x54 points at obj+0x50, set 2 obj+0x70 points at obj+0x6C (16 bytes each, func_202490 (0x202490)(count * 16,
// 2), cleared with memset (0x3124F4)). Each point is (x, y, z) = ((2r - 1) * w, r * h, (2r - 1) * w) with r = rand
// (0x316030) / 2^31 and (w, h) = (obj+0x58, obj+0x5C) for set 1, (obj+0x74, obj+0x5C) for set 2. With owner+0x14 set
// it then places both sets with func_15F750 (0x15F750)(obj, owner, points, count) (f12 / f13 = obj+0x58 / +0x5C and
// obj+0x74 / +0x78), and obj+0xB0 takes the float at ((owner+0x14)+0x40)+0x44 after each set 1 build and at the end.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015f4e0 {
PS2X_DECOMP(0x15F4E0, ScatterPoints_15F4E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t owner = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const float kInvRandMax = fbits(0x30000000u); // 2^-31
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / add.s / sub.s go through the recompiler's FPU helpers.
    const auto randomUnit = [&]() {
        return mul_s(cvtsw(int32_t(call(rdram, ctx, runtime, 0x316030u))), kInvRandMax);
    };
    const auto build = [&](uint32_t pointsAt, uint32_t countAt, uint32_t widthAt) {
        const uint32_t points = call(rdram, ctx, runtime, 0x202490u, {g.ld32(countAt) << 4, 2});
        g.st32(pointsAt, points);
        call(rdram, ctx, runtime, 0x3124F4u, {points, 0, g.ld32(countAt) << 4});
        if (int32_t(g.ld32(countAt)) <= 0)
            return;
        uint32_t p = g.ld32(pointsAt);
        int32_t i = 0;
        do
        {
            i++;
            float r = randomUnit();
            ctx->f[0] = mul_s(sub_s(add_s(r, r), 1.0f), g.ldf(widthAt));
            g.stf(p, ctx->f[0]);
            ctx->f[0] = mul_s(randomUnit(), g.ldf(obj + 0x5C));
            g.stf(p + 4, ctx->f[0]);
            r = randomUnit();
            ctx->f[0] = mul_s(sub_s(add_s(r, r), 1.0f), g.ldf(widthAt));
            g.stf(p + 8, ctx->f[0]);
            p += 0x10;
        } while (i < int32_t(g.ld32(countAt)));
    };
    const auto takeScale = [&]() {
        ctx->f[0] = g.ldf(g.ld32(g.ld32(owner + 0x14) + 0x40) + 0x44);
        g.stf(obj + 0xB0, ctx->f[0]);
    };

    if (g.ld32(obj + 0x50) == 0 && g.ld32(owner + 0x14) != 0)
    {
        build(obj + 0x50, obj + 0x54, obj + 0x58);
        takeScale();
    }
    if (int32_t(g.ld32(obj + 0x70)) > 0 && g.ld32(obj + 0x6C) == 0)
    {
        if (g.ld32(owner + 0x14) == 0)
            return ret(ctx, 0);
        build(obj + 0x6C, obj + 0x70, obj + 0x74);
    }
    const uint32_t ready = g.ld32(owner + 0x14);
    if (ready == 0)
        return ret(ctx, 0);
    ctx->f[12] = g.ldf(obj + 0x58);
    ctx->f[13] = g.ldf(obj + 0x5C);
    call(rdram, ctx, runtime, 0x15F750u, {obj, owner, g.ld32(obj + 0x50), g.ld32(obj + 0x54)});
    ctx->f[12] = g.ldf(obj + 0x74);
    ctx->f[13] = g.ldf(obj + 0x78);
    call(rdram, ctx, runtime, 0x15F750u, {obj, owner, g.ld32(obj + 0x6C), g.ld32(obj + 0x70)});
    const uint32_t again = g.ld32(owner + 0x14);
    takeScale();
    ret(ctx, again);
}
} // namespace fn_0015f4e0

// ===== 0x15F750 DriftPoints_15F750 (was 0015f750_DriftPoints_15F750.cpp) =====
// 0x15F750 DriftPoints_15F750(fx, owner, points, count, half-width f12, height f13): moves a cloud of points (16
// bytes each) around the owner's position ((owner+0x14)+0x40)+0x40. The drift offset fx+0x88 / +0x8C moves by
// sin / cos of the heading fx+0x90 (Sinf26C590 / Cosf26C3A0) times dt (owner+8) times the speed fx+0x9C; the heading
// turns by dt * fx+0xA8, the tilt fx+0x94 by -dt * fx+0xAC. Each point moves by (sin, cos)(tilt) * dt * fx+0xA4 in
// x / z and in y by dt * fx+0x98, the noise Bilinear64_33A640 (0x1DA5B8)(x + offset x, z + offset z) * dt * fx+0xA0
// and, with fx+0xB4 set, by the owner's height change since fx+0xB0 (whose new height also goes to fx+0x40 -> +0x44).
// Points leaving the box (position +- half-width in x / z, 0..height in y) wrap to the other side.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015f750 {
PS2X_DECOMP(0x15F750, DriftPoints_15F750, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0);
    const uint32_t owner = arg(ctx, 1);
    uint32_t point = arg(ctx, 2);
    const uint32_t count = arg(ctx, 3);
    const float half = ctx->f[12], height = ctx->f[13];
    if (point == 0)
        return retVoid(ctx); // v0 / f0 as the caller left them
    const Frame frame(ctx, 0xD0);
    call(rdram, ctx, runtime, 0x3124F4u, {frame.at(0), 0, 0xC}); // memset

    // PS2RECOMP-QUIRK: add.s / sub.s / mul.s and c.lt.s go through the recompiler's FPU helpers.
    const float width = add_s(half, half);
    // the box around the owner's position: min corner at sp+0x20, max corner at sp+0x30 (y kept)
    const uint32_t ownerFrame = g.ld32(g.ld32(owner + 0x14) + 0x40);
    const uint64_t posLow = g.ldu64(ownerFrame + 0x40);
    const uint32_t posZ = g.ld32(ownerFrame + 0x48);
    const uint32_t lo = frame.at(0x20), hi = frame.at(0x30);
    g.st64(frame.at(0x10), posLow);
    g.st32(frame.at(0x18), posZ);
    g.st64(hi, posLow);
    g.st32(hi + 8, posZ);
    g.st64(lo, posLow);
    g.st32(lo + 8, posZ);
    g.stf(lo, sub_s(g.ldf(lo), half));
    g.stf(lo + 8, sub_s(g.ldf(lo + 8), half));
    g.stf(hi, add_s(g.ldf(hi), half));
    g.stf(hi + 8, add_s(g.ldf(hi + 8), half));
    setReg(ctx, 4, posZ); // the copies' registers, which the sine still sees
    setReg64(ctx, 6, posLow);

    const auto sine = [&](uint32_t at) {
        ctx->f[12] = g.ldf(at);
        call(rdram, ctx, runtime, 0x26C590u);
        return ctx->f[0];
    };
    const auto cosine = [&](uint32_t at) {
        ctx->f[12] = g.ldf(at);
        call(rdram, ctx, runtime, 0x26C3A0u);
        return ctx->f[0];
    };
    const auto dt = [&]() { return g.ldf(owner + 8); };
    // the drift offset and the two angles
    float s = sine(fx + 0x90);
    g.stf(fx + 0x88, add_s(g.ldf(fx + 0x88), mul_s(mul_s(s, dt()), g.ldf(fx + 0x9C))));
    float c = cosine(fx + 0x90);
    g.stf(fx + 0x8C, add_s(g.ldf(fx + 0x8C), mul_s(mul_s(c, dt()), g.ldf(fx + 0x9C))));
    g.stf(fx + 0x90, add_s(g.ldf(fx + 0x90), mul_s(dt(), g.ldf(fx + 0xA8))));
    g.stf(fx + 0x94, sub_s(g.ldf(fx + 0x94), mul_s(dt(), g.ldf(fx + 0xAC))));
    s = sine(fx + 0x94);
    const float rise = mul_s(g.ldf(fx + 0x98), dt());
    const float stepX = mul_s(mul_s(s, dt()), g.ldf(fx + 0xA4));
    c = cosine(fx + 0x94);
    ctx->f[0] = mul_s(c, dt());
    const float noiseScale = mul_s(dt(), g.ldf(fx + 0xA0));
    const float stepZ = mul_s(ctx->f[0], g.ldf(fx + 0xA4));
    float lift = 0.0f;
    if (g.ld32(fx + 0xB4) != 0)
    {
        const uint32_t ownerObj = g.ld32(owner + 0x14);
        setReg(ctx, 2, ownerObj);
        ctx->f[0] = g.ldf(g.ld32(ownerObj + 0x40) + 0x44);
        lift = sub_s(ctx->f[0], g.ldf(fx + 0xB0));
        setReg(ctx, 4, g.ld32(fx + 0x40));
        g.stf(g.ld32(fx + 0x40) + 0x44, ctx->f[0]);
    }
    else
        setReg(ctx, 2, 0); // v0 = fx+0xB4

    for (int32_t left = int32_t(count); left > 0; --left, point += 0x10)
    {
        ctx->f[12] = add_s(g.ldf(point), g.ldf(fx + 0x88));
        ctx->f[13] = add_s(g.ldf(point + 8), g.ldf(fx + 0x8C));
        call(rdram, ctx, runtime, 0x1DA5B8u);
        const float noise = mul_s(ctx->f[0], noiseScale);
        const float x = add_s(g.ldf(point), stepX);
        const float z = add_s(g.ldf(point + 8), stepZ);
        const float y = add_s(add_s(g.ldf(point + 4), noise), add_s(lift, rise));
        g.stf(point, x);
        g.stf(point + 8, z);
        g.stf(point + 4, y);
        if (lt_s(x, g.ldf(lo)))
            g.stf(point, add_s(x, width));
        if (lt_s(g.ldf(point + 8), g.ldf(lo + 8)))
            g.stf(point + 8, add_s(g.ldf(point + 8), width));
        if (lt_s(g.ldf(hi), g.ldf(point)))
            g.stf(point, sub_s(g.ldf(point), width));
        if (lt_s(g.ldf(hi + 8), g.ldf(point + 8)))
            g.stf(point + 8, sub_s(g.ldf(point + 8), width));
        if (lt_s(g.ldf(point + 4), 0.0f))
            g.stf(point + 4, add_s(g.ldf(point + 4), height));
        ctx->f[0] = g.ldf(point + 4);
        if (lt_s(height, ctx->f[0]))
        {
            ctx->f[0] = sub_s(ctx->f[0], height);
            g.stf(point + 4, ctx->f[0]);
        }
    }
    retVoid(ctx); // v0 / f0 as left above
}
} // namespace fn_0015f750

// ===== 0x15FA68 DrawBillboards_15FA68 (was 0015fa68_DrawBillboards_15FA68.cpp) =====
// 0x15FA68 DrawBillboards_15FA68(cloud, scene, r, g, b): draws the cloud's points (+0x50, 16 bytes each, count
// +0x54) as camera-facing quads in GS packets on the stack. The camera (0x730FC8->+4) gives its right / up / at
// rows; each point is raised by +0x40->+0x44 and kept when its depth along `at` is past the near distance
// (camera+0x80). Its alpha (r, g, b colour bytes, alpha = factor * +0x60 as an integer) fades in over the first 0.5
// past the near distance and over the height bands +0x64 at the bottom and up to +0x5C at the top. Each quad is two
// 0x24-byte vertices at the point minus / plus (right + up) * +0x68. Every 0x300 quads the packet is sent
// (SendPacketToGs 0x247FA8(packet, 0x600, 0, 0x19), func_248250(7) and ClearCurrentRecord48 when it took it), and
// once more for the rest. Returns the last value left in v0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015fa68 {
PS2X_DECOMP(0x15FA68, DrawBillboards_15FA68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cloud = arg(ctx, 0), scene = arg(ctx, 1);
    const uint8_t red = uint8_t(arg(ctx, 2)), green = uint8_t(arg(ctx, 3)), blue = uint8_t(arg(ctx, 4));
    const Frame frame(ctx, 0xD960);
    const uint32_t right = frame.at(0), up = frame.at(0x10), at = frame.at(0x20), side = frame.at(0x30);
    const uint32_t rise = frame.at(0x40), corner = frame.at(0x50), hit = frame.at(0x60), packet = frame.at(0x70);
    const uint32_t point = frame.at(0xD870), work = frame.at(0xD880);
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    // sends `quads` quads, as the game does after a full packet and at the end
    const auto send = [&](uint32_t quads) {
        const uint32_t took = call(rdram, ctx, runtime, 0x247FA8u, {packet, quads * 2, 0, 0x19}); // SendPacketToGs
        if (took == 0)
            return took;
        call(rdram, ctx, runtime, 0x248250u, {7, 0});
        return call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    };

    if (g.ld32(cloud + 0x50) == 0)
        return ret(ctx, 0);
    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / neg.s / cvt.w.s / c.lt.s go through the recompiler's FPU
    // helpers.
    const float half = fbits(0x3F000000u), one = fbits(0x3F800000u);
    const uint32_t camera = g.ld32(0x730FC8u);
    const uint32_t cameraMatrix = g.ld32(camera + 4);
    copy3(right, cameraMatrix + 0x10);
    copy3(up, cameraMatrix + 0x20);
    copy3(at, cameraMatrix + 0x30);
    const float facing = add_s(add_s(mul_s(g.ldf(cameraMatrix + 0x40), g.ldf(at)), mul_s(g.ldf(cameraMatrix + 0x44), g.ldf(at + 4))),
                               mul_s(g.ldf(cameraMatrix + 0x48), g.ldf(at + 8)));
    const float nearest = g.ldf(camera + 0x80);
    const float fadeEnd = add_s(nearest, half);
    const float offset = neg_s(facing);
    call(rdram, ctx, runtime, 0x3124F4u, {hit, 0, 0xC}); // memset
    const float size = g.ldf(cloud + 0x68);
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(side + 4 * c, mul_s(g.ldf(right + 4 * c), size));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(rise + 4 * c, mul_s(g.ldf(up + 4 * c), size));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(corner + 4 * c, add_s(g.ldf(rise + 4 * c), g.ldf(side + 4 * c)));
    const float raise = g.ldf(g.ld32(cloud + 0x40) + 0x44);
    if (const uint32_t other = g.ld32(scene + 0x14); other != 0)
    {
        const uint32_t from = g.ld32(other + 0x40) + 0x40;
        setReg64(ctx, 11, g.ldu64(from)); // t3, seen by the sends
        copy3(hit, from);
    }
    const float top = g.ldf(cloud + 0x5C), band = g.ldf(cloud + 0x64);
    const float upper = sub_s(top, band);
    ctx->f[0] = top;
    const int32_t count = int32_t(g.ld32(cloud + 0x54));
    if (count <= 0)
        return ret(ctx, uint32_t(count));

    uint32_t quads = 0, vertex = packet;
    for (int32_t k = 0; k < int32_t(g.ld32(cloud + 0x54)); ++k)
    {
        const uint32_t source = g.ld32(cloud + 0x50) + 0x10 * uint32_t(k);
        copy3(point, source);
        const float height = g.ldf(point + 4);
        g.stf(point + 4, add_s(height, raise));
        const float depth = add_s(add_s(add_s(mul_s(g.ldf(point), g.ldf(at)), mul_s(g.ldf(point + 4), g.ldf(at + 4))),
                                        mul_s(g.ldf(point + 8), g.ldf(at + 8))),
                                  offset);
        ctx->f[0] = depth;
        if (!lt_s(nearest, depth))
            continue;
        float fade = one;
        const float low = g.ldf(cloud + 0x64);
        if (lt_s(depth, fadeEnd))
            fade = div_s(sub_s(depth, nearest), half);
        if (lt_s(height, low))
            fade = mul_s(fade, div_s(height, low));
        else if (lt_s(upper, height))
            fade = mul_s(fade, div_s(sub_s(g.ldf(cloud + 0x5C), height), low));
        // the two vertices: point - corner, point + corner
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(work + 4 * c, sub_s(g.ldf(point + 4 * c), g.ldf(corner + 4 * c)));
        setReg64(ctx, 11, g.ldu64(work));
        copy3(vertex, work);
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(work + 4 * c, add_s(g.ldf(point + 4 * c), g.ldf(corner + 4 * c)));
        copy3(vertex + 0x24, work);
        g.st32(vertex + 0x1C, 0);
        g.st32(vertex + 0x20, 0);
        g.stf(vertex + 0x40, one);
        g.stf(vertex + 0x44, one);
        ctx->f[0] = mul_s(fade, g.ldf(cloud + 0x60));
        const uint8_t alpha = uint8_t(cvtws(ctx->f[0]));
        for (uint32_t v : {vertex + 0xC, vertex + 0x30})
        {
            g.st8(v, red);
            g.st8(v + 3, alpha);
            g.st8(v + 1, green);
            g.st8(v + 2, blue);
        }
        ++quads;
        vertex += 0x48;
        if (quads == 0x300)
        {
            send(0x300);
            quads = 0;
            vertex = packet;
        }
    }
    if (int32_t(quads) <= 0)
        return ret(ctx, 0);
    ret(ctx, send(quads));
}
} // namespace fn_0015fa68

// ===== 0x15FEB8 DrawLitBillboards_15FEB8 (was 0015feb8_DrawLitBillboards_15FEB8.cpp) =====
// 0x15FEB8 DrawLitBillboards_15FEB8(cloud, scene): draws the cloud's points (+0x6C, 16 bytes each, count +0x70) as
// camera-facing quads lit by the first light of the list at 0x33847C (linked by +0xEC) whose +0x100 is set; without
// points or such a light nothing is drawn. Like DrawBillboards_15FA68, each point is raised by +0x40->+0x44, kept
// past the camera's near distance and faded in over the first 0.5 past it and over the height bands (+0x80 at the
// bottom, up to +0x78 at the top). The light's matrix (light+0x40 -> +0x10) adds a spot: the point's offset from
// the light is projected on its rows; behind the light the quad is dark, else its brightness falls off with the
// distance along the light (1 - d / +0x74) and with the projected spread (d + 0.03 in the divide; out past a squared
// radius of 0.5 it is dark). Quads with some brightness get a grey level of brightness * +0x7C (SoftFloatToUInt) and
// are two 0x24-byte vertices at the point minus / plus (right + up) * +0x84. Every 0x300 quads the packet is sent
// (SendPacketToGs(packet, 0x600, 0, 0x19), func_248250(7) and ClearCurrentRecord48 when it took it), and once more
// for the rest. Returns the last value left in v0 (0x730000 without a light).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0015feb8 {
PS2X_DECOMP(0x15FEB8, DrawLitBillboards_15FEB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cloud = arg(ctx, 0), scene = arg(ctx, 1);
    const Frame frame(ctx, 0xD970);
    const uint32_t right = frame.at(0), up = frame.at(0x10), at = frame.at(0x20), side = frame.at(0x30);
    const uint32_t rise = frame.at(0x40), corner = frame.at(0x50), hit = frame.at(0x60), packet = frame.at(0x70);
    const uint32_t point = frame.at(0xD870), offset = frame.at(0xD880), work = frame.at(0xD890);
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    const auto send = [&](uint32_t quads) {
        const uint32_t took = call(rdram, ctx, runtime, 0x247FA8u, {packet, quads * 2, 0, 0x19}); // SendPacketToGs
        if (took == 0)
            return took;
        call(rdram, ctx, runtime, 0x248250u, {7});
        return call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    };

    if (g.ld32(cloud + 0x6C) == 0)
        return ret(ctx, 0);
    uint32_t light = 0;
    for (uint32_t l = g.ld32(0x33847Cu); l != 0; l = g.ld32(l + 0xEC))
        if (g.ld32(l + 0x100) != 0)
        {
            light = l;
            break;
        }
    if (light == 0)
        return ret(ctx, 0x730000u);

    // PS2RECOMP-QUIRK: mul.s / add.s / sub.s / div.s / neg.s / c.lt.s go through the recompiler's FPU helpers.
    const float half = fbits(0x3F000000u), one = fbits(0x3F800000u), zero = 0.0f;
    const uint32_t camera = g.ld32(0x730FC8u);
    const uint32_t cameraMatrix = g.ld32(camera + 4);
    copy3(right, cameraMatrix + 0x10);
    copy3(up, cameraMatrix + 0x20);
    copy3(at, cameraMatrix + 0x30);
    const float facing = add_s(add_s(mul_s(g.ldf(cameraMatrix + 0x40), g.ldf(at)), mul_s(g.ldf(cameraMatrix + 0x44), g.ldf(at + 4))),
                               mul_s(g.ldf(cameraMatrix + 0x48), g.ldf(at + 8)));
    const float nearest = g.ldf(camera + 0x80);
    const float fadeEnd = add_s(nearest, half);
    const uint32_t lamp = g.ld32(light + 0x40) + 0x10;
    const float shift = neg_s(facing);
    call(rdram, ctx, runtime, 0x3124F4u, {hit, 0, 0xC}); // memset
    const float size = g.ldf(cloud + 0x84);
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(side + 4 * c, mul_s(g.ldf(right + 4 * c), size));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(rise + 4 * c, mul_s(g.ldf(up + 4 * c), size));
    for (uint32_t c = 0; c < 3; ++c)
        g.stf(corner + 4 * c, add_s(g.ldf(rise + 4 * c), g.ldf(side + 4 * c)));
    const float raise = g.ldf(g.ld32(cloud + 0x40) + 0x44);
    if (const uint32_t other = g.ld32(scene + 0x14); other != 0)
        copy3(hit, g.ld32(other + 0x40) + 0x40);
    const float upper = sub_s(g.ldf(cloud + 0x78), g.ldf(cloud + 0x80));
    ctx->f[0] = g.ldf(cloud + 0x78);
    const int32_t count = int32_t(g.ld32(cloud + 0x70));
    if (count <= 0)
        return ret(ctx, uint32_t(count));

    uint32_t quads = 0, vertex = packet, v0 = 0;
    for (int32_t k = 0; k < int32_t(g.ld32(cloud + 0x70)); ++k)
    {
        copy3(point, g.ld32(cloud + 0x6C) + 0x10 * uint32_t(k));
        const float height = g.ldf(point + 4), x = g.ldf(point), z = g.ldf(point + 8);
        const float y = add_s(height, raise);
        g.stf(point + 4, y);
        const float dot = add_s(add_s(mul_s(x, g.ldf(at)), mul_s(y, g.ldf(at + 4))), mul_s(z, g.ldf(at + 8)));
        const float depth = add_s(dot, shift);
        ctx->f[12] = height; // left in f12 / f13, seen by the last send
        ctx->f[13] = depth;
        ctx->f[0] = dot;
        if (!lt_s(nearest, depth))
            continue;

        const float rx = sub_s(x, g.ldf(lamp + 0x30)), ry = sub_s(y, g.ldf(lamp + 0x34)), rz = sub_s(z, g.ldf(lamp + 0x38));
        g.stf(offset, rx);
        g.stf(offset + 4, ry);
        g.stf(offset + 8, rz);
        const float along = add_s(add_s(mul_s(rx, g.ldf(lamp + 0x20)), mul_s(ry, g.ldf(lamp + 0x24))), mul_s(rz, g.ldf(lamp + 0x28)));
        const float yTerm = mul_s(ry, g.ldf(lamp + 0x14));
        const float v = add_s(add_s(mul_s(rx, g.ldf(lamp + 0x10)), yTerm), mul_s(rz, g.ldf(lamp + 0x18)));
        const float u = add_s(add_s(mul_s(rx, g.ldf(lamp)), mul_s(ry, g.ldf(lamp + 4))), mul_s(rz, g.ldf(lamp + 8)));
        float bright = one;
        ctx->f[0] = yTerm;
        if (lt_s(along, zero))
            bright = zero;
        else
        {
            const float fall = div_s(along, g.ldf(cloud + 0x74));
            const float scale = div_s(one, add_s(along, fbits(0x3CF5C28Fu))); // 0.03
            bright = sub_s(one, fall);
            const float pv = mul_s(v, scale), pu = mul_s(u, scale);
            const float spread = add_s(mul_s(pu, pu), mul_s(pv, pv));
            ctx->f[0] = spread;
            if (lt_s(half, spread))
                bright = zero;
            else
            {
                ctx->f[0] = sub_s(one, div_s(spread, half));
                bright = mul_s(bright, ctx->f[0]);
            }
        }
        if (lt_s(depth, fadeEnd))
        {
            ctx->f[0] = div_s(sub_s(depth, nearest), half);
            bright = mul_s(bright, ctx->f[0]);
        }
        const float band = g.ldf(cloud + 0x80);
        if (lt_s(height, band))
        {
            ctx->f[0] = div_s(height, band);
            bright = mul_s(bright, ctx->f[0]);
        }
        else if (lt_s(upper, height))
        {
            ctx->f[0] = div_s(sub_s(g.ldf(cloud + 0x78), height), band);
            bright = mul_s(bright, ctx->f[0]);
        }
        ctx->f[0] = g.ldf(corner);
        if (!lt_s(zero, bright))
            continue;

        // the two vertices: point - corner, point + corner
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(work + 4 * c, sub_s(g.ldf(point + 4 * c), g.ldf(corner + 4 * c)));
        copy3(vertex, work);
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(work + 4 * c, add_s(g.ldf(point + 4 * c), g.ldf(corner + 4 * c)));
        copy3(vertex + 0x24, work);
        g.st32(vertex + 0x1C, 0);
        g.st32(vertex + 0x20, 0);
        g.stf(vertex + 0x40, one);
        g.stf(vertex + 0x44, one);
        ctx->f[12] = mul_s(bright, g.ldf(cloud + 0x7C));
        const uint8_t grey = uint8_t(call(rdram, ctx, runtime, 0x1F8088u)); // SoftFloatToUInt
        for (uint32_t c : {vertex + 0xC, vertex + 0x30})
        {
            g.st8(c, grey);
            g.st8(c + 3, grey);
            g.st8(c + 1, grey);
            g.st8(c + 2, grey);
        }
        ++quads;
        vertex += 0x48;
        if (quads == 0x300)
        {
            send(0x300);
            quads = 0;
            vertex = packet;
        }
    }
    if (int32_t(quads) <= 0)
        return ret(ctx, v0);
    ret(ctx, send(quads));
}
} // namespace fn_0015feb8

// ===== 0x160468 DrawAll_160468 (was 00160468_DrawAll_160468.cpp) =====
// 0x160468 DrawAll_160468(a, b, c, d): with objects in the list 0x338644 (linked by +0x44), saves render states 10 /
// 11 (the getter 0x730FD8+0x14), sets states (8,0) (6,1) (12,1) (10,2) (11,6) (the setter +0x10), calls
// SetWord6B3564 (0x2315D8)(0), and for each object with +0x50 set sets state 1 to its +0x4C and calls func_15FA68
// (0x15FA68)(obj, a, b, c, d); then SetWord6B3564(1), restores states 10 / 11 and sets (8,1).
#include "ps2x_decomp.h"
namespace fn_00160468 {
PS2X_DECOMP(0x160468, DrawAll_160468, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6), d = reg64(ctx, 7);
    const Frame frame(ctx, 0x90);
    constexpr uint32_t kList = 0x338644u, kRender = 0x730FD8u;
    if (g.ld32(kList) == 0)
        return ret(ctx, 0u);
    const uint32_t saved = frame.at(0);
    call(rdram, ctx, runtime, g.ld32(kRender + 0x14), {0xA, saved});
    call(rdram, ctx, runtime, g.ld32(kRender + 0x14), {0xB, saved + 4});
    constexpr uint32_t kStates[5][2] = {{8, 0}, {6, 1}, {12, 1}, {10, 2}, {11, 6}};
    for (const auto &state : kStates)
        call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {state[0], state[1]});
    call(rdram, ctx, runtime, 0x2315D8u, {0});
    for (uint32_t obj = g.ld32(kList); obj != 0; obj = g.ld32(obj + 0x44))
    {
        if (g.ld32(obj + 0x50) == 0)
            continue;
        call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {1, g.ld32(obj + 0x4C)});
        setReg(ctx, 4, obj);
        setReg64(ctx, 5, a);
        setReg64(ctx, 6, b);
        setReg64(ctx, 7, c);
        setReg64(ctx, 8, d);
        call(rdram, ctx, runtime, 0x15FA68u);
    }
    call(rdram, ctx, runtime, 0x2315D8u, {1});
    call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {0xA, g.ld32(saved)});
    call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {0xB, g.ld32(saved + 4)});
    call(rdram, ctx, runtime, g.ld32(kRender + 0x10), {8, 1});
    retVoid(ctx);
}
} // namespace fn_00160468

// ===== 0x1605E0 DrawChain_1605E0 (was 001605e0_DrawChain_1605E0.cpp) =====
// 0x1605E0 DrawChain_1605E0(camera): with a chain at 0x338644 draws each entry whose +0x6C is set (next +0x44): sets
// its texture (+0x4C) as render state 1 and calls DrawEntry_15FEB8 (0x15FEB8)(entry, camera). Around the loop it keeps
// the render states 0xA / 0xB (RwEngineInstance get 0x730FEC into the stack, set 0x730FE8), sets 8 = 0, 6 = 1,
// 0xC = 1, 0xA = 0xB = 2 and calls SetWord6B3564 (0x2315D8) with 0 before / 1 after; then restores 0xA / 0xB and
// sets 8 = 1.
#include "ps2x_decomp.h"
namespace fn_001605e0 {
PS2X_DECOMP(0x1605E0, DrawChain_1605E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t camera = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    constexpr uint32_t kChain = 0x338644u, kGetState = 0x730FECu, kSetState = 0x730FE8u;
    const uint32_t saved = frame.at(0);
    if (g.ld32(kChain) == 0)
        return ret(ctx, 0u);
    const auto set = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(kSetState), {state, value});
    };
    call(rdram, ctx, runtime, g.ld32(kGetState), {0xA, saved});
    call(rdram, ctx, runtime, g.ld32(kGetState), {0xB, saved + 4});
    set(8, 0);
    set(6, 1);
    set(0xC, 1);
    set(0xA, 2);
    set(0xB, 2);
    call(rdram, ctx, runtime, 0x2315D8u, {0});
    for (uint32_t entry = g.ld32(kChain); entry != 0; entry = g.ld32(entry + 0x44))
    {
        if (g.ld32(entry + 0x6C) == 0)
            continue;
        set(1, g.ld32(entry + 0x4C));
        call(rdram, ctx, runtime, 0x15FEB8u, {entry, camera});
    }
    call(rdram, ctx, runtime, 0x2315D8u, {1});
    set(0xA, g.ld32(saved));
    set(0xB, g.ld32(saved + 4));
    set(8, 1);
    retVoid(ctx);
}
} // namespace fn_001605e0

// ===== 0x160728 FileStatics_160728 (was 00160728_FileStatics_160728.cpp) =====
// 0x160728 FileStatics_160728(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF580 = func_1FC9A8 (0x1FC9A8)(0x693598) and the
// pool
// at 0x6BF588 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x693598, New15F178_1607A0 (0x1607A0), 0xB8));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00160728 {
PS2X_DECOMP(0x160728, FileStatics_160728, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF580u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693598u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF588u, 0x693598u, 0x1607A0u, 0xB8});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF588u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00160728

// ===== 0x1607A0 New15F178_1607A0 (was 001607a0_New15F178_1607A0.cpp) =====
// 0x1607A0 New15F178_1607A0(owner): allocates 0xB8 bytes (func_2023C0 (0x2023C0)(0xB8, 2)),
// constructs it with func_15F178 (0x15F178)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001607a0 {
PS2X_DECOMP(0x1607A0, New15F178_1607A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xB8, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x15F178u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001607a0

// ===== 0x1607E8 Destruct_1607E8 (was 001607e8_Destruct_1607E8.cpp) =====
// 0x1607E8 Destruct_1607E8(obj, flags): vtables +0x3C = 0x693530 and +0x34 = 0x693550; rebuilds the list at the word
// 0x338644 (next at +0x44) without obj (the others end up in reverse order); leaves the per-frame list
// (func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6F8880)); frees the arrays +0x50 and +0x6C (OperatorDeleteArray (0x202350))
// where set and clears them; then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_001607e8 {
PS2X_DECOMP(0x1607E8, Destruct_1607E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t kHead = 0x338644u;
    g.st32(obj + 0x3C, 0x693530u);
    g.st32(obj + 0x34, 0x693550u);
    uint32_t node = g.ld32(kHead);
    g.st32(kHead, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0x44);
        if (sext(node) != objWhole)
        {
            g.st32(node + 0x44, g.ld32(kHead));
            g.st32(kHead, node);
        }
        node = next;
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    for (const uint32_t off : {0x50u, 0x6Cu})
    {
        if (const uint32_t array = g.ld32(obj + off); array != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {array});
            g.st32(obj + off, 0);
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_001607e8

// ===== 0x1608B0 HandleMessage_1608B0 (was 001608b0_HandleMessage_1608B0.cpp) =====
// 0x1608B0 HandleMessage_1608B0(obj, msg): the base class (func_13C2F0 (0x13C2F0)(obj, msg)); then when msg->+0
// is the word at 0x6F8880, func_15F4E0 (0x15F4E0)(obj, msg->+4)
#include "ps2x_decomp.h"
namespace fn_001608b0 {
PS2X_DECOMP(0x1608B0, HandleMessage_1608B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        setReg64(ctx, 4, obj);
        call(rdram, ctx, runtime, 0x15F4E0u, {static_cast<uint32_t>(obj), g.ld32(msg + 4)});
    }
    retVoid(ctx);
}
} // namespace fn_001608b0

// ===== 0x160900 LookUpByField48_160900 (was 00160900_LookUpByField48_160900.cpp) =====
// 0x160900 LookUpByField48_160900(obj): when obj->+0x48 is set, obj->+0x4C =
// func_1FC8A0 (0x1FC8A0)(obj + 4, obj->+0x48); returns what that returns, else 0
#include "ps2x_decomp.h"
namespace fn_00160900 {
PS2X_DECOMP(0x160900, LookUpByField48_160900, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t key = g.ld32(obj + 0x48);
    setReg(ctx, 5, key);
    if (key != 0)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x1FC8A0u, {obj + 4});
        g.st32(obj + 0x4C, found);
    }
    retVoid(ctx);
}
} // namespace fn_00160900

// ===== 0x160938 StaticConstructors_160938 (was 00160938_StaticConstructors_160938.cpp) =====
// 0x160938 StaticConstructors_160938(): runs the static constructors of one source file: func_160728 (0x160728)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00160938 {
PS2X_DECOMP(0x160938, StaticConstructors_160938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x160728u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00160938

// ===== 0x160958 StaticDestructors_160958 (was 00160958_StaticDestructors_160958.cpp) =====
// 0x160958 StaticDestructors_160958(): runs the static destructors of one source file: func_160728 (0x160728)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00160958 {
PS2X_DECOMP(0x160958, StaticDestructors_160958, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x160728u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00160958

// ===== 0x160978 Construct_160978 (was 00160978_Construct_160978.cpp) =====
// 0x160978 Construct_160978(obj): base constructor Construct_13C168 (0x13C168), vtables 0x6936E8 (+0x34) / 0x6936C8
// (+0x3C), clears the refs +0x94 / +0x9C (ClearRef 0x1FEF98, then SetWord 0x1FEFE0 with 0), sets the fade defaults
// (+0x44 = 50, +0x4C = +0x50 = 0.4, +0x58 = 6.0, +0x60 = 1.5, +0x80 = 2, +0x84 = 4, +0x90 = 40, +0xA8 and six more
// 1.0s, zeros, +0xAC = 2) and pushes obj onto the chain 0x338648 (next +0xB4). Returns obj.
#include "ps2x_decomp.h"
namespace fn_00160978 {
PS2X_DECOMP(0x160978, Construct_160978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x34, 0x6936E8u);
    g.st32(obj + 0x3C, 0x6936C8u);
    setReg(ctx, 2, 0x6936C8u);
    setReg(ctx, 3, 0x6936E8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x94});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x9C});
    const float point4 = std::bit_cast<float>(0x3ECCCCCDu);
    ctx->f[0] = point4;
    ctx->f[1] = 50.0f;
    ctx->f[2] = 6.0f;
    ctx->f[3] = 1.5f;
    ctx->f[4] = 2.0f;
    ctx->f[5] = 4.0f;
    ctx->f[6] = 40.0f;
    for (uint32_t off : {0x5Cu, 0x6Cu, 0x70u, 0x74u, 0x78u, 0x88u})
        g.stf(obj + off, 1.0f);
    for (uint32_t off : {0x48u, 0x54u, 0x64u, 0x68u, 0x7Cu, 0x8Cu})
        g.st32(obj + off, 0);
    g.stf(obj + 0x44, 50.0f);
    g.stf(obj + 0x50, point4);
    g.stf(obj + 0x58, 6.0f);
    g.stf(obj + 0x60, 1.5f);
    g.stf(obj + 0x80, 2.0f);
    g.stf(obj + 0x84, 4.0f);
    g.stf(obj + 0x90, 40.0f);
    g.stf(obj + 0x4C, point4);
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x94, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x9C, 0});
    g.stf(obj + 0xA8, 1.0f);
    g.st32(obj + 0xAC, 2);
    g.st32(obj + 0xA4, 0);
    const uint32_t next = g.ld32(0x338648u);
    g.st32(obj + 0xB4, next);
    g.st32(0x338648u, obj);
    setReg(ctx, 3, next);
    setReg(ctx, 4, 0x340000u);
    ret(ctx, obj);
}
} // namespace fn_00160978

// ===== 0x160AB8 ReadRecords_160AB8 (was 00160ab8_ReadRecords_160AB8.cpp) =====
// 0x160AB8 ReadRecords_160AB8(obj, src): func_13BF68 (0x13BF68)(obj, src), then reads src's records (InitPair_1FC320
// (0x1FC700)(&reader, src, the word 0x6BF590); jump table 0x6935C0, 22 types) into obj's settings: types 0-9 and 11-16,
// 20, 21 copy their data word to obj+0x44 ... (type 0 also sets the flag 0x33864C; type 13 stores the value at +0x80
// and its square at +0x84), type 10 unpacks a colour word into r / g / b over 255 at +0x6C / +0x70 / +0x74, type 17
// stores 2 or 0 at +0xAC, types 18 / 19 assign the refs +0x94 / +0x9C (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref,
// data, 0)). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). Then the value
// at +0x80 is raised to +0x88 + 0.01 when below +0x88; f0 is left holding it. v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00160ab8 {
PS2X_DECOMP(0x160AB8, ReadRecords_160AB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13BF68u);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF590u)});

    // the plain copies: type -> field (floats and words alike, moved as bits)
    static const uint32_t kField[22] = {0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0,
                                        0x78, 0x7C, 0x80, 0x88, 0x8C, 0x90, 0,    0,    0,    0xA4, 0xA8};
    uint32_t cursor = g.ld32(reader);
    if (g.ld32(cursor) != 0)
    {
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            const uint32_t data = record + 8;
            setReg(ctx, 2, 0x690000u);
            switch (type)
            {
            case 10:
            {
                // PS2RECOMP-QUIRK: cvt.s.w / div.s go through the recompiler's FPU helpers.
                const uint32_t colour = g.ld32(data);
                const float scale = fbits(0x437F0000u); // 255
                const float green = div_s(cvtsw(int32_t(colour) >> 8 & 0xFF), scale);
                const float red = div_s(cvtsw(colour & 0xFF), scale);
                const float blue = div_s(cvtsw(int32_t(colour) >> 16 & 0xFF), scale);
                g.stf(obj + 0x70, green);
                g.stf(obj + 0x6C, red);
                g.stf(obj + 0x74, blue);
                break;
            }
            case 13:
            {
                const float value = g.ldf(data);
                g.stf(obj + 0x80, value);
                g.stf(obj + 0x84, mul_s(value, value)); // PS2RECOMP-QUIRK: mul.s
                break;
            }
            case 17:
                g.st32(obj + 0xAC, g.ld32(data) != 0 ? 2 : 0);
                break;
            case 18:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x94, data, 0});
                break;
            case 19:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x9C, data, 0});
                break;
            default:
                if (type < 22)
                {
                    g.st32(obj + kField[type], g.ld32(data));
                    if (type == 0)
                        g.st32(0x33864Cu, 1);
                }
                break;
            }
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
            cursor = g.ld32(reader);
        } while (g.ld32(cursor) != 0);
    }
    else
        cursor = 0;

    ctx->f[0] = g.ldf(obj + 0x80);
    ctx->f[1] = g.ldf(obj + 0x88);
    if (lt_s(ctx->f[0], ctx->f[1]))
    {
        ctx->f[0] = add_s(ctx->f[1], fbits(0x3C23D70Au)); // + 0.01; PS2RECOMP-QUIRK: add.s
        g.stf(obj + 0x80, ctx->f[0]);
    }
    ret(ctx, cursor);
}
} // namespace fn_00160ab8

// ===== 0x160D98 ReadLightSettings_160D98 (was 00160d98_ReadLightSettings_160D98.cpp) =====
// 0x160D98 ReadLightSettings_160D98(obj, stream): reads obj's base records (ReadRecords_13BF68), then walks the
// setting chunks of the stream (InitPair_1FC320 with [0x6BF59C], SkipToNextChunk; chunk +0 size, +4 kind, +8
// value) until the end word: kind 0 sets +0x44 (float), 1 sets +0x64 to 2 or 0, 2 and 4 assign the named
// references +0x48 / +0x50 (AssignRef1FECD8 from +0x38), 3 sets +0x5C (float), 5 sets +0x60 (float), 6 sets
// +0x58; other kinds are skipped.
#include "ps2x_decomp.h"
namespace fn_00160d98 {
PS2X_DECOMP(0x160D98, ReadLightSettings_160D98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint32_t sp = frame.at(0u);
    const uint64_t objReg = reg64(ctx, 4), streamReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 16, streamReg);
    setReg64(ctx, 17, objReg);
    call(rdram, ctx, runtime, 0x13BF68u, {}); // ReadRecords_13BF68(obj, stream)
    setReg(ctx, 2, 0x6C0000u);
    setReg64(ctx, 5, streamReg);
    setReg(ctx, 6, g.ld32(0x6BF59Cu));
    setReg(ctx, 4, sp);
    call(rdram, ctx, runtime, 0x1FC700u, {}); // InitPair_1FC320(&cursor, stream, [0x6BF59C])
    setReg(ctx, 3, g.ld32(sp));
    setReg(ctx, 2, g.ld32(g.ld32(sp)));
    if (g.ld32(g.ld32(sp)) != 0)
    {
        setReg(ctx, 2, g.ld32(sp));
        uint32_t kind = g.ld32(g.ld32(sp) + 4u);
        setReg(ctx, 4, kind);
        for (;;)
        {
            setReg(ctx, 3, kind < 7u ? 1u : 0u);
            setReg(ctx, 2, 0x690000u);
            bool loaded = false; // v1 already holds the cursor (the reference kinds)
            if (kind < 7u)
            {
                setReg(ctx, 3, kind << 2);
                setReg(ctx, 2, 0x693620u);
                setReg(ctx, 3, (kind << 2) + 0x693620u);
                setReg(ctx, 4, g.ld32((kind << 2) + 0x693620u));
                const uint32_t chunk = g.ld32(sp);
                switch (kind)
                {
                case 0:
                    setReg(ctx, 2, chunk);
                    ctx->f[0] = g.ldf(chunk + 8u);
                    g.stf(obj + 0x44u, ctx->f[0]);
                    break;
                case 1:
                    setReg(ctx, 2, chunk);
                    setReg(ctx, 3, g.ld32(chunk + 8u));
                    setReg(ctx, 2, 2u);
                    g.st32(obj + 0x64u, g.ld32(chunk + 8u) != 0 ? 2u : 0u);
                    break;
                case 2:
                case 4:
                    setReg(ctx, 4, obj + 0x38u);
                    setReg(ctx, 5, obj + (kind == 2 ? 0x48u : 0x50u));
                    setReg(ctx, 7, 0u);
                    setReg(ctx, 6, chunk + 8u);
                    call(rdram, ctx, runtime, 0x1FF3D0u, {}); // AssignRef1FECD8(obj+0x38, ref, name, 0)
                    setReg(ctx, 3, g.ld32(sp));
                    loaded = true;
                    break;
                case 6:
                    setReg(ctx, 2, chunk);
                    setReg(ctx, 3, g.ld32(chunk + 8u));
                    g.st32(obj + 0x58u, g.ld32(chunk + 8u));
                    break;
                case 3:
                    setReg(ctx, 2, chunk);
                    ctx->f[0] = g.ldf(chunk + 8u);
                    g.stf(obj + 0x5Cu, ctx->f[0]);
                    break;
                default: // 5
                    setReg(ctx, 2, chunk);
                    ctx->f[0] = g.ldf(chunk + 8u);
                    g.stf(obj + 0x60u, ctx->f[0]);
                    break;
                }
            }
            if (!loaded)
                setReg(ctx, 3, g.ld32(sp));
            const uint32_t cur = static_cast<uint32_t>(reg64(ctx, 3));
            setReg(ctx, 4, sp);
            setReg(ctx, 5, 1u);
            setReg(ctx, 2, g.ld32(cur));
            setReg(ctx, 3, cur + g.ld32(cur));
            g.st32(sp, cur + g.ld32(cur));
            call(rdram, ctx, runtime, 0x1FC320u, {}); // SkipToNextChunk(&cursor, 1)
            setReg(ctx, 2, g.ld32(sp));
            setReg(ctx, 3, g.ld32(g.ld32(sp)));
            if (g.ld32(g.ld32(sp)) == 0)
                break;
            kind = g.ld32(g.ld32(sp) + 4u);
            setReg(ctx, 4, kind);
        }
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx);
}
} // namespace fn_00160d98

// ===== 0x160ED0 Fade_160ED0 (was 00160ed0_Fade_160ED0.cpp) =====
// 0x160ED0 Fade_160ED0(obj, dt in f12): steps the fade state +0x64 (0 off: returns 0; 1 rising: level +0x68 +=
// dt * +0x5C up to 1, then state 2; 2 full: with +0x58 set goes to 3; 3 falling: level -= dt * +0x60 down to 0, then
// state 0; a speed of 0 jumps at once) and returns in f0 +0x44 * sin(level * pi / 2) for the moving states, else
// +0x44 (states 2 and others) or 0 (state 0). The sine is Sinf (0x26C590).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.le.s / c.eq.s compares follow IEEE rules (NaN, Inf,
// denormals) where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00160ed0 {
PS2X_DECOMP(0x160ED0, Fade_160ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x20);
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x64));
    ctx->f[3] = 1.0f;
    const auto flat = [&] { // f0 = 1.0 * amplitude
        ctx->f[0] = mul_s(ctx->f[3], g.ldf(obj + 0x44));
        retVoid(ctx);
    };
    switch (state)
    {
    case 0:
        ctx->f[0] = 0.0f;
        setReg(ctx, 2, 1);
        return retVoid(ctx);
    case 1:
    {
        const float speed = g.ldf(obj + 0x5C);
        ctx->f[2] = speed;
        ctx->f[1] = mul_s(dt, speed);
        const float level = add_s(g.ldf(obj + 0x68), ctx->f[1]);
        ctx->f[0] = level;
        g.stf(obj + 0x68, level);
        setReg(ctx, 2, 1);
        bool full = le_s(1.0f, level);
        if (!full)
        {
            ctx->f[0] = 0.0f;
            full = eq_s(speed, 0.0f);
        }
        if (full)
        {
            g.stf(obj + 0x68, 1.0f);
            g.st32(obj + 0x64, 2);
            setReg(ctx, 2, 2);
        }
        break;
    }
    case 2:
        if (g.ld32(obj + 0x58) == 0)
        {
            setReg(ctx, 2, 3);
            return flat();
        }
        g.stf(obj + 0x68, 1.0f);
        g.st32(obj + 0x64, 3);
        setReg(ctx, 2, 3);
        return flat();
    case 3:
    {
        const float speed = g.ldf(obj + 0x60);
        ctx->f[3] = speed;
        ctx->f[1] = mul_s(dt, speed);
        ctx->f[2] = 0.0f;
        const float level = sub_s(g.ldf(obj + 0x68), ctx->f[1]);
        ctx->f[0] = level;
        g.stf(obj + 0x68, level);
        setReg(ctx, 2, 3);
        if (le_s(level, 0.0f) || eq_s(speed, 0.0f))
        {
            g.stf(obj + 0x68, 0.0f);
            g.st32(obj + 0x64, 0);
        }
        break;
    }
    default:
        setReg(ctx, 2, state < 2 ? 1u : 3u);
        return flat();
    }
    ctx->f[0] = std::bit_cast<float>(0x40490FD0u); // pi as the game has it
    ctx->f[1] = 0.5f;
    ctx->f[12] = mul_s(mul_s(g.ldf(obj + 0x68), ctx->f[0]), 0.5f);
    call(rdram, ctx, runtime, 0x26C590u);
    ctx->f[3] = ctx->f[0];
    ctx->f[0] = mul_s(ctx->f[3], g.ldf(obj + 0x44));
    retVoid(ctx);
}
} // namespace fn_00160ed0

// ===== 0x161010 DrawFade_161010 (was 00161010_DrawFade_161010.cpp) =====
// 0x161010 DrawFade_161010(fade): when the colour's alpha (byte +0x17) is set, saves render states 0xA, 0xB, 0x14,
// 0xC, 8, 6, 0xE (get hook 0x730FEC), sets them to 5, 6, 1, 1, 0, 0, 0 and state 1 to 0 (set hook 0x730FE8),
// draws a quad of four 0x40-byte vertices (position, 1, colour bytes +0x14..+0x17 as floats) over (0, 0) to
// (+0x1C, +0x20) (integers) with the draw hook 0x730FF8 (4, quad, 4), and puts the saved states back. Returns the
// last hook's answer (0 with no alpha).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00161010 {
PS2X_DECOMP(0x161010, DrawFade_161010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fade = arg(ctx, 0);
    const Frame frame(ctx, 0x150);
    const uint32_t quad = frame.at(0), saved = frame.at(0x100);
    const uint32_t getState = 0x730FECu, setState = 0x730FE8u, draw = 0x730FF8u;
    static const uint32_t kStates[7] = {0xA, 0xB, 0x14, 0xC, 8, 6, 0xE};
    static const uint32_t kValues[7] = {5, 6, 1, 1, 0, 0, 0};

    if (g.ld8(fade + 0x17) == 0)
        return ret(ctx, 0);
    for (uint32_t k = 0; k < 7; ++k)
        g.st32(saved + 4 * k, 0);
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(getState), {kStates[k], saved + 4 * k});
    for (uint32_t k = 0; k < 7; ++k)
        call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], kValues[k]});
    call(rdram, ctx, runtime, g.ld32(setState), {1, 0});

    // PS2RECOMP-QUIRK: cvt.s.w goes through the recompiler's FPU helper.
    const float one = fbits(0x3F800000u);
    const float width = cvtsw(int32_t(g.ld32(fade + 0x1C))), height = cvtsw(int32_t(g.ld32(fade + 0x20)));
    const auto vertex = [&](uint32_t at, float x, float y) {
        g.stf(at, x);
        g.stf(at + 4, y);
        g.stf(at + 8, one);
        for (uint32_t c = 0; c < 4; ++c)
            g.stf(at + 0x20 + 4 * c, cvtsw(int32_t(g.ld8(fade + 0x14 + c))));
    };
    vertex(quad, 0.0f, 0.0f);
    vertex(quad + 0x40, 0.0f, height);
    vertex(quad + 0x80, width, 0.0f);
    vertex(quad + 0xC0, width, height);
    call(rdram, ctx, runtime, g.ld32(draw), {4, quad, 4});

    uint32_t answer = 0;
    for (uint32_t k = 0; k < 7; ++k)
        answer = call(rdram, ctx, runtime, g.ld32(setState), {kStates[k], g.ld32(saved + 4 * k)});
    ret(ctx, answer);
}
} // namespace fn_00161010

// ===== 0x161368 FileStatics_161368 (was 00161368_FileStatics_161368.cpp) =====
// 0x161368 FileStatics_161368(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file with two types, at priority 0xFFFF: on initialize, for each type the word = func_1FC9A8
// (0x1FC9A8)(type)
// and its pool is set up (func_1FE1A8 (0x1FE1A8)(pool, type, constructor, size)): 0x693730 -> 0x6BF590, pool
// 0x6BF598,
// New160978_161420 (0x161420), 0xB8; 0x693740 -> 0x6BF59C, pool 0x6BF5A0, New161700_161468 (0x161468), 0x70; else
// both
// pools are destroyed, the second first (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00161368 {
PS2X_DECOMP(0x161368, FileStatics_161368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF590u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693730u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF598u, 0x693730u, 0x161420u, 0xB8});
            g.st32(0x6BF59Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693740u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF5A0u, 0x693740u, 0x161468u, 0x70});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF5A0u, 2});
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF598u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00161368

// ===== 0x161420 New160978_161420 (was 00161420_New160978_161420.cpp) =====
// 0x161420 New160978_161420(owner): allocates 0xB8 bytes (func_2023C0 (0x2023C0)(0xB8, 2)),
// constructs it with func_160978 (0x160978)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00161420 {
PS2X_DECOMP(0x161420, New160978_161420, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xB8, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x160978u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00161420

// ===== 0x161468 New161700_161468 (was 00161468_New161700_161468.cpp) =====
// 0x161468 New161700_161468(owner): allocates 0x70 bytes (func_2023C0 (0x2023C0)(0x70, 2)),
// constructs it with func_161700 (0x161700)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00161468 {
PS2X_DECOMP(0x161468, New161700_161468, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x70, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x161700u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00161468

// ===== 0x1614C0 DestroyObject6936C8_1614C0 (was 001614c0_DestroyObject6936C8_1614C0.cpp) =====
// 0x1614C0 DestroyObject6936C8_1614C0(obj, flags): destructor: sets its vtables (+0x3C = 0x6936C8, +0x34 =
// 0x6936E8), lets go of its two references +0x94 and +0x9C (ReleaseRef from +0x38, ClearRef), takes obj out of
// the list at [0x338648] (linked by +0xB4; the list is rebuilt from the others, in reverse order), sets
// [0x33864C] = 1, deletes the two reference objects (DeletingDtor_1FEFB0(ref, 2)) and runs Destroy_13C210(obj,
// flags).
#include "ps2x_decomp.h"
namespace fn_001614c0 {
PS2X_DECOMP(0x1614C0, DestroyObject6936C8_1614C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    static const struct { int reg; uint32_t at; } saves[] = {{19, 0x20}, {17, 0x40}, {18, 0x30}, {20, 0x10}, {16, 0x50}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    constexpr uint32_t kList = 0x338648u;
    setReg64(ctx, 19, objReg);
    setReg(ctx, 2, 0x6936C8u);
    setReg(ctx, 3, 0x6936E8u);
    setReg(ctx, 18, obj + 0x38u);
    setReg(ctx, 17, obj + 0x94u);
    setReg64(ctx, 20, flagsReg);
    g.st32(obj + 0x3Cu, 0x6936C8u);
    g.st32(obj + 0x34u, 0x6936E8u);
    setReg(ctx, 16, obj + 0x9Cu);
    for (uint32_t ref : {obj + 0x94u, obj + 0x9Cu})
    {
        setReg(ctx, 5, ref);
        setReg(ctx, 4, obj + 0x38u);
        call(rdram, ctx, runtime, 0x1FEC30u, {}); // ReleaseRef(obj+0x38, ref)
        setReg(ctx, 4, ref);
        call(rdram, ctx, runtime, 0x1FEB08u, {}); // ClearRef_1FEB08(ref)
    }
    setReg(ctx, 2, 0x340000u);
    uint32_t node = g.ld32(kList);
    setReg(ctx, 4, node);
    g.st32(kList, 0u);
    if (node != 0)
    {
        setReg(ctx, 5, 0x340000u);
        for (;;)
        {
            setReg(ctx, 3, node);
            const uint32_t next = g.ld32(node + 0xB4u);
            setReg(ctx, 4, next);
            if (node != obj)
            {
                setReg(ctx, 2, g.ld32(kList));
                g.st32(node + 0xB4u, g.ld32(kList));
                g.st32(kList, node);
            }
            if (next == 0)
                break;
            node = next;
        }
        setReg(ctx, 3, 0u);
    }
    setReg(ctx, 3, 1u);
    setReg(ctx, 2, 0x340000u);
    g.st32(0x33864Cu, 1u);
    for (uint32_t ref : {obj + 0x9Cu, obj + 0x94u})
    {
        setReg(ctx, 4, ref);
        setReg(ctx, 5, 2u);
        call(rdram, ctx, runtime, 0x1FEFB0u, {}); // DeletingDtor_1FEFB0(ref, 2)
    }
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x13C210u, {}); // Destroy_13C210(obj, flags)
    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_001614c0

// ===== 0x1615B8 OnEvent1615B8 (was 001615b8_OnEvent1615B8.cpp) =====
// 0x1615B8 OnEvent1615B8(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; *p ==
// obj->+0x94 with state obj->+0xAC 0: state 1, +0xB0 = 0; then *p != obj->+0x9C: returns obj->+0x9C; state 2:
// state 3, +0xB0 = 1.0 (f0 = 1.0), returns 1; state 1: state 3, returns 3; else returns 1
#include "ps2x_decomp.h"
namespace fn_001615b8 {
PS2X_DECOMP(0x1615B8, OnEvent1615B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(p) == g.ld32(obj + 0x94) && g.ld32(obj + 0xAC) == 0)
    {
        g.st32(obj + 0xB0, 0);
        g.st32(obj + 0xAC, 1);
    }
    const uint32_t key = g.ld32(p), k2 = g.ld32(obj + 0x9C);
    if (key != k2)
    {
        ret(ctx, k2);
        return;
    }
    const uint32_t state = g.ld32(obj + 0xAC);
    if (state == 2)
    {
        g.st32(obj + 0xAC, 3);
        g.stf(obj + 0xB0, 1.0f);
        ctx->f[0] = 1.0f;
        ret(ctx, 1);
        return;
    }
    if (state != 1)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(obj + 0xAC, 3);
    ret(ctx, 3);
}
} // namespace fn_001615b8

// ===== 0x161660 SortList338648 (was 00161660_SortList338648.cpp) =====
// 0x161660 SortList338648(): when the word at 0x33864C is set, re-sorts the list at 0x338648 (next at +0xB4) by the
// float +0x44, smallest first (insertion sort, equal ones after the ones already in), then clears 0x33864C. Returns 0
// when it was clear, else what the last step left in v0 (0x340000 for an empty list).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00161660 {
PS2X_DECOMP(0x161660, SortList338648, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x33864Cu) == 0)
        return ret(ctx, 0);
    uint32_t next = g.ld32(0x338648u);
    g.st32(0x338648u, 0);
    if (next == 0)
    {
        g.st32(0x33864Cu, 0);
        return ret(ctx, 0x340000u);
    }
    uint32_t v0 = 0;
    for (uint32_t cur = next;; cur = next)
    {
        const uint32_t head = g.ld32(0x338648u);
        next = g.ld32(cur + 0xB4);
        if (head == 0)
        {
            g.st32(cur + 0xB4, 0);
            g.st32(0x338648u, cur);
            v0 = 0;
        }
        else
        {
            ctx->f[0] = g.ldf(head + 0x44);
            ctx->f[1] = g.ldf(cur + 0x44);
            if (setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
            {
                g.st32(cur + 0xB4, head);
                g.st32(0x338648u, cur);
                v0 = head;
            }
            else
                for (uint32_t at = head;;)
                {
                    const uint32_t after = g.ld32(at + 0xB4);
                    if (after == 0)
                    {
                        g.st32(cur + 0xB4, 0);
                        g.st32(at + 0xB4, cur);
                        v0 = 0;
                        break;
                    }
                    ctx->f[0] = g.ldf(after + 0x44);
                    if (setCC(ctx, FPU_C_LT_S(ctx->f[0], ctx->f[1])))
                    {
                        at = after;
                        continue;
                    }
                    v0 = g.ld32(at + 0xB4);
                    g.st32(cur + 0xB4, v0);
                    g.st32(at + 0xB4, cur);
                    break;
                }
        }
        if (next == 0)
            break;
    }
    g.st32(0x33864Cu, 0);
    ret(ctx, v0);
}
} // namespace fn_00161660

// ===== 0x161700 Construct_161700 (was 00161700_Construct_161700.cpp) =====
// 0x161700 Construct_161700(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x34 = 0x693680 and +0x3C =
// 0x693660, the refs +0x48 and +0x50 cleared (ClearRef (0x1FEF98)) and set to 0 (SetWord (0x1FEFE0)), the floats
// +0x44 = 1.0 and +0x60 = 2.5, +0x64 = 2, +0x58 = +0x5C = 0, and pushed in front of the list at the word 0x338650
// (next at +0x6C); returns obj
#include "ps2x_decomp.h"
namespace fn_00161700 {
PS2X_DECOMP(0x161700, Construct_161700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x34, 0x693680u);
    g.st32(obj + 0x3C, 0x693660u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    g.stf(obj + 0x44, 1.0f);
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x48, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x50, 0});
    ctx->f[0] = 2.5f;
    g.st32(obj + 0x64, 2);
    g.stf(obj + 0x60, 2.5f);
    g.st32(obj + 0x58, 0);
    g.st32(obj + 0x5C, 0);
    g.st32(obj + 0x6C, g.ld32(0x338650u));
    g.st32(0x338650u, obj);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00161700
