// Hand-written game functions 0x106930 to 0x10AE40 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x106930 StartTrack_106930
//   0x1069B8 StopEntry_1069B8
//   0x106AC0 SetState4B8To3
//   0x106AD0 SetFloat4C0_106AD0
//   0x106AD8 SetState4B8To3If1or2
//   0x106AF8 ReadRecords_106AF8
//   0x106C50 FileStatics_106C50
//   0x106CC8 New106D10_106CC8
//   0x106D10 Construct_106D10
//   0x106D88 Destroy_106D88
//   0x106E90 Visit_106E90
//   0x106EF8 HandleMessage_106EF8
//   0x106F80 DeleteList_106F80
//   0x107030 StaticConstructors_107030
//   0x107050 StaticDestructors_107050
//   0x107070 LoadModel_107070
//   0x107270 ReadChunkSettings
//   0x107380 ResetModel_107380
//   0x1074A0 SetTime_1074A0
//   0x1077C8 StepEffect_1077C8
//   0x1079E0 FileStatics_1079E0
//   0x107A18 VarArgsStub107A18
//   0x107A50 DoNothing_107A50
//   0x107A58 DoNothing_107A58
//   0x107A60 DoNothing_107A60
//   0x107A68 InitObject689BB0
//   0x107AB8 Destroy_107AB8
//   0x107B18 ApplyIfSameKind_107B18
//   0x107B60 GetField20
//   0x107B68 GetFloat28_107B68
//   0x107B70 SetLevel_107B70
//   0x107C30 SetField14
//   0x107C38 GetField18_107C38
//   0x107C40 Reset_107C40
//   0x107D20 Update_107D20
//   0x107D78 TakeSlotMark
//   0x107DC0 InitFileStatics_107DC0
//   0x107DE0 AddSkin_107DE0
//   0x107F58 UpdateBounds_107F58
//   0x1081F0 Destroy_1081F0
//   0x108268 CallSwappedReturnFirst_108268
//   0x108298 NewRecord_108298
//   0x108328 StepLevel_108328
//   0x1084D0 StepLight_1084D0
//   0x108670 InitLimits6B4238
//   0x1086E0 Ratio28Over40
//   0x108720 Update_108720
//   0x108798 StepFloat28
//   0x1087C8 SelectSide
//   0x108850 Start_108850
//   0x1088F8 SetField18ClearField28
//   0x108908 SetField1CAndNotify_108908
//   0x108950 SetField1CAndNotify_108950
//   0x108980 SetField18_108980
//   0x108988 SetPositionAndNotify_108988
//   0x1089B8 ClearAndNotify_1089B8
//   0x108A00 CallInitLimits6B4238_108A00
//   0x108A20 CallInitLimits6B4238_108A20
//   0x108A40 AllocSpan_108A40
//   0x108EB8 FreeSpan_108EB8
//   0x1094B0 FindSpanAtLeast
//   0x1095F0 ChunkAlloc_1095F0
//   0x109808 InsertAux_109808
//   0x109B60 MakeHeapPairs
//   0x109CE8 SortHeapPairs
//   0x109E78 PartialSortPairs
//   0x10A050 IntroSortPairs
//   0x10A208 SortPairsByKey
//   0x10A308 FindById8
//   0x10A3D8 FindByValue8
//   0x10A4A8 StaticInitMemoryRanges_10A4A8
//   0x10ADB8 SetGlobal338288_10ADB8
//   0x10ADC8 SumOfTwoSpans_10ADC8
//   0x10ADF8 Call2ED828Ex_10ADF8
//   0x10AE40 SortPairsInsertion

// ===== 0x106930 StartTrack_106930 (was 00106930_StartTrack_106930.cpp) =====
// 0x106930 StartTrack_106930(obj): unless the track index obj->+0x4BC is -1 or obj->+0x4B8 is already set:
// with t = obj + 4 + index * 0x78: func_27EBF0 (0x27EBF0)(t->+0x6C, t->+0x70), func_27F0A8 (0x27F0A8)(t->+0x6C),
// func_27F1C0 (0x27F1C0)(t->+0x6C, the callback 0x1062F0, obj), then obj->+0x4B8 = 1
#include "ps2x_decomp.h"
namespace fn_00106930 {
PS2X_DECOMP(0x106930, StartTrack_106930, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t index = g.ld32(obj + 0x4BC);
    if (index == 0xFFFFFFFFu)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(obj + 0x4B8) != 0)
    {
        ret(ctx, g.ld32(obj + 0x4B8));
        return;
    }
    const uint32_t t = obj + index * 0x78 + 4;
    call(rdram, ctx, runtime, 0x27EBF0u, {g.ld32(t + 0x6C), g.ld32(t + 0x70)});
    call(rdram, ctx, runtime, 0x27F0A8u, {g.ld32(t + 0x6C)});
    call(rdram, ctx, runtime, 0x27F1C0u, {g.ld32(t + 0x6C), 0x1062F0u, obj});
    setReg(ctx, 3, 1);
    g.st32(obj + 0x4B8, 1);
    retVoid(ctx);
}
} // namespace fn_00106930

// ===== 0x1069B8 StopEntry_1069B8 (was 001069b8_StopEntry_1069B8.cpp) =====
// 0x1069B8 StopEntry_1069B8(obj): stops the running entry +0x4BC (when not -1 and +0x4B8 is set): its
// player p = entry->+0x6C (entry i at obj + 4 + i * 0x78) gets func_27F1C0 (0x27F1C0)(p, 0, 0), func_27EBF0
// (0x27EBF0)(p, 0), p->+0x48 = the word +8 of p's plugin block (offset *0x6B386C) which is cleared; when p->+0x18 is
// set: the func_27E428 (0x27E428)(it) words at func_27F108 (0x27F108)(p) cleared, and its +0x58 released
// (func_24CD58 (0x24CD58)) and cleared; func_105B48 (0x105B48)(p); +0x4B8 = 0
#include "ps2x_decomp.h"
namespace fn_001069b8 {
PS2X_DECOMP(0x1069B8, StopEntry_1069B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t index = g.ld32(obj + 0x4BC);
    setReg(ctx, 2, 0xFFFFFFFFu);
    if (index == 0xFFFFFFFFu)
    {
        g.st32(obj + 0x4B8, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x78);
    if (g.ld32(obj + 0x4B8) == 0)
    {
        g.st32(obj + 0x4B8, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t entry = obj + index * 0x78 + 4;
    const uint32_t p = g.ld32(entry + 0x6C);
    setReg(ctx, 2, entry);
    if (p == 0)
    {
        g.st32(obj + 0x4B8, 0);
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x27F1C0u, {p, 0, 0});
    call(rdram, ctx, runtime, 0x27EBF0u, {p, 0});
    const uint32_t block = p + g.ld32(0x6B386Cu);
    g.st32(p + 0x48, g.ld32(block + 8));
    g.st32(block + 8, 0);
    const uint32_t s = g.ld32(p + 0x18);
    if (s != 0)
    {
        const uint32_t count = call(rdram, ctx, runtime, 0x27E428u, {s});
        const uint32_t words = call(rdram, ctx, runtime, 0x27F108u, {p});
        for (uint32_t i = 0; i < count; ++i)
            g.st32(words + i * 4, 0);
        if (g.ld32(s + 0x58) != 0)
        {
            call(rdram, ctx, runtime, 0x24CD58u, {g.ld32(s + 0x58)});
            g.st32(s + 0x58, 0);
        }
    }
    call(rdram, ctx, runtime, 0x105B48u, {p});
    g.st32(obj + 0x4B8, 0);
    retVoid(ctx);
}
} // namespace fn_001069b8

// ===== 0x106AC0 SetState4B8To3 (was 00106ac0_SetState4B8To3.cpp) =====
// 0x106AC0 SetState4B8To3(obj): obj+0x4B8 = 3; returns 3.
#include "ps2x_decomp.h"
namespace fn_00106ac0 {
PS2X_DECOMP(0x106AC0, SetState4B8To3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x4B8, 3);
    ret(ctx, 3);
}
} // namespace fn_00106ac0

// ===== 0x106AD0 SetFloat4C0_106AD0 (was 00106ad0_SetFloat4C0_106AD0.cpp) =====
// 0x106AD0 SetFloat4C0_106AD0(obj, f12): the float at +0x4C0 of the object = the float argument (f12).
#include "ps2x_decomp.h"
namespace fn_00106ad0 {
PS2X_DECOMP(0x106AD0, SetFloat4C0_106AD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x4C0, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_00106ad0

// ===== 0x106AD8 SetState4B8To3If1or2 (was 00106ad8_SetState4B8To3If1or2.cpp) =====
// 0x106AD8 SetState4B8To3If1or2(obj): obj+0x4B8 = 3 when it is 1 or 2; returns 3.
#include "ps2x_decomp.h"
namespace fn_00106ad8 {
PS2X_DECOMP(0x106AD8, SetState4B8To3If1or2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x4B8) - 1u < 2u)
        g.st32(obj + 0x4B8, 3);
    ret(ctx, 3);
}
} // namespace fn_00106ad8

// ===== 0x106AF8 ReadRecords_106AF8 (was 00106af8_ReadRecords_106AF8.cpp) =====
// 0x106AF8 ReadRecords_106AF8(obj, x): the base reader func_13BF68 (0x13BF68)(obj, x); the first time (+0x54 = 0):
// each record r of x found by func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) with kind r->+4 = 0 is appended to the
// list
// at +0x44 (count, +0x48 head, +0x4C tail) as a 12 byte node {r + 8, next 0, prev = the old tail} from func_202160
// (0x202160)(12); then the
// sound *0x6B45E0 is asked (func_1FF460 (0x1FF460)(&{handle, 0}) while live) and an answer goes to func_106E90
// (0x106E90)
// (obj, it), func_1FF260 (0x1FF260)(obj + 0x38, 0x6B46A0, 0, 0x8000) and +0x54 = 1
#include "ps2x_decomp.h"
namespace fn_00106af8 {
PS2X_DECOMP(0x106AF8, ReadRecords_106AF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t cursor = frame.at(0), ask = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    if (g.ld32(obj + 0x54) != 0)
    {
        ret(ctx, g.ld32(obj + 0x54));
        return;
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 0)
        {
            const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
            g.st32(node + 0, r + 8);
            g.st32(node + 4, 0);
            g.st32(node + 8, g.ld32(obj + 0x4C));
            if (g.ld32(obj + 0x4C) != 0)
                g.st32(g.ld32(obj + 0x4C) + 4, node);
            if (g.ld32(obj + 0x48) == 0)
                g.st32(obj + 0x48, node);
            g.st32(obj + 0x4C, node);
            g.st32(obj + 0x44, g.ld32(obj + 0x44) + 1);
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    const uint32_t handle = g.ld32(0x6B45E0u);
    g.st32(ask, handle);
    g.st32(ask + 4, 0);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {ask});
    const uint32_t answer = g.ld32(ask + 4);
    if (answer != 0)
        call(rdram, ctx, runtime, 0x106E90u, {obj, answer});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6B46A0u, 0, 0x8000});
    g.st32(obj + 0x54, 1);
    ret(ctx, 1);
}
} // namespace fn_00106af8

// ===== 0x106C50 FileStatics_106C50 (was 00106c50_FileStatics_106C50.cpp) =====
// 0x106C50 FileStatics_106C50(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4220 = func_1FC9A8 (0x1FC9A8)(0x6899A0) and the
// pool
// at 0x6B4228 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6899A0, New106D10_106CC8 (0x106CC8), 0x58));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00106c50 {
PS2X_DECOMP(0x106C50, FileStatics_106C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4220u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6899A0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4228u, 0x6899A0u, 0x106CC8u, 0x58});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4228u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00106c50

// ===== 0x106CC8 New106D10_106CC8 (was 00106cc8_New106D10_106CC8.cpp) =====
// 0x106CC8 New106D10_106CC8(owner): allocates 0x58 bytes (func_2023C0 (0x2023C0)(0x58, 2)),
// constructs it with func_106D10 (0x106D10)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00106cc8 {
PS2X_DECOMP(0x106CC8, New106D10_106CC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x58, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x106D10u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00106cc8

// ===== 0x106D10 Construct_106D10 (was 00106d10_Construct_106D10.cpp) =====
// 0x106D10 Construct_106D10(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x34 = 0x689958 and +0x3C = 0x689938, the member list at +0x44 (vtable +0x50 = 0x6899C0, +0x44, +0x48,
// +0x4C = 0), +0x54 = 0, then func_1FE690 (0x1FE690)(0x6B46A0, 0x689928, 0); returns obj
#include "ps2x_decomp.h"
namespace fn_00106d10 {
PS2X_DECOMP(0x106D10, Construct_106D10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x689958u);
    g.st32(o + 0x3C, 0x689938u);
    g.st32(o + 0x50, 0x6899C0u);
    g.st32(o + 0x44, 0);
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x48, 0);
    g.st32(o + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B46A0u, 0x689928u, 0});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00106d10

// ===== 0x106D88 Destroy_106D88 (was 00106d88_Destroy_106D88.cpp) =====
// 0x106D88 Destroy_106D88(obj, flags): a destructor: vtables +0x3C = 0x689938 and +0x34 = 0x689958, the
// message 0x6B46A0 unregistered from obj + 0x38 (func_1FEC30 (0x1FEC30)) when func_1FF338 (0x1FF338) finds it,
// func_1FEB08 (0x1FEB08)(0x6B46A0), +0x50 = 0x6899C0, every node of the list at +0x44 {count, head +0x48, tail +0x4C;
// node next +4, prev +8} unlinked from the front and freed (func_2022E0 (0x2022E0)), then the base destructor
// func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00106d88 {
PS2X_DECOMP(0x106D88, Destroy_106D88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x689938u);
    g.st32(obj + 0x34, 0x689958u);
    if (call(rdram, ctx, runtime, 0x1FF338u, {obj + 0x38, 0x6B46A0u}) != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6B46A0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B46A0u});
    const uint32_t list = obj + 0x44;
    g.st32(list + 0xC, 0x6899C0u);
    while (g.ld32(list + 4) != 0)
    {
        const uint32_t node = g.ld32(list + 4);
        const uint32_t next = g.ld32(node + 4), prev = g.ld32(node + 8);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev + 4, next);
        if (g.ld32(node + 4) == 0)
            g.st32(list + 8, g.ld32(node + 8));
        else
            g.st32(g.ld32(node + 4) + 8, g.ld32(node + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00106d88

// ===== 0x106E90 Visit_106E90 (was 00106e90_Visit_106E90.cpp) =====
// 0x106E90 Visit_106E90(list, obj): calls obj's virtual method at vtable (+0x34) +0x80 with each item of the
// list at list->+0x48 (node +0 item, +4 next), then its method at +0x90
#include "ps2x_decomp.h"
namespace fn_00106e90 {
PS2X_DECOMP(0x106E90, Visit_106E90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0x48); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t item = g.ld32(node);
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x80));
        const uint32_t method = g.ld32(vtable + 0x84);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, item});
    }
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x90));
        const uint32_t method = g.ld32(vtable + 0x94);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, obj + delta);
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
} // namespace fn_00106e90

// ===== 0x106EF8 HandleMessage_106EF8 (was 00106ef8_HandleMessage_106EF8.cpp) =====
// 0x106EF8 HandleMessage_106EF8(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg); for the
// message at *0x6B46A0, with target = msg->+4: method 0x80 of target (vtable at +0x34) with (each item's word +0) for
// the items of the list at obj->+0x48 (next at +4), then method 0x90 of target
#include "ps2x_decomp.h"
namespace fn_00106ef8 {
PS2X_DECOMP(0x106EF8, HandleMessage_106EF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    setReg(ctx, 2, 0x6B0000u);
    if (g.ld32(msg) != g.ld32(0x6B46A0u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t target = g.ld32(msg + 4);
    for (uint32_t item = g.ld32(obj + 0x48); item != 0; item = g.ld32(item + 4))
    {
        const uint32_t vtable = g.ld32(target + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x80));
        const uint32_t method = g.ld32(vtable + 0x84);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {target + delta, g.ld32(item)});
    }
    const uint32_t vtable2 = g.ld32(target + 0x34);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x90));
    const uint32_t method2 = g.ld32(vtable2 + 0x94);
    setReg(ctx, 2, vtable2);
    setReg(ctx, 3, method2);
    call(rdram, ctx, runtime, method2, {target + delta2});
    retVoid(ctx);
}
} // namespace fn_00106ef8

// ===== 0x106F80 DeleteList_106F80 (was 00106f80_DeleteList_106F80.cpp) =====
// 0x106F80 DeleteList_106F80(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable}: sets the vtable to 0x6899C0, then takes each node off the front (node +4 next, +8 previous), frees it
// (func_2022E0 (0x2022E0)) and counts it off; when flags bit 0 is set the list itself is freed too
#include "ps2x_decomp.h"
namespace fn_00106f80 {
PS2X_DECOMP(0x106F80, DeleteList_106F80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x6899C0u);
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
} // namespace fn_00106f80

// ===== 0x107030 StaticConstructors_107030 (was 00107030_StaticConstructors_107030.cpp) =====
// 0x107030 StaticConstructors_107030(): runs the static constructors of one source file: func_106C50 (0x106C50)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00107030 {
PS2X_DECOMP(0x107030, StaticConstructors_107030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x106C50u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00107030

// ===== 0x107050 StaticDestructors_107050 (was 00107050_StaticDestructors_107050.cpp) =====
// 0x107050 StaticDestructors_107050(): runs the static destructors of one source file: func_106C50 (0x106C50)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00107050 {
PS2X_DECOMP(0x107050, StaticDestructors_107050, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x106C50u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00107050

// ===== 0x107070 LoadModel_107070 (was 00107070_LoadModel_107070.cpp) =====
// 0x107070 LoadModel_107070(obj, x): the setup block func_1FE338 (0x1FE338)(x, 0x689B28) is searched for the
// entries 0x689AB8, 0x689AC0, 0x689AC8, 0x689A08 and 0x6899F8 (func_196B88 (0x196B88)); the last one's file (+0x18)
// gives the model +0x20 = func_255658 (0x255658), with +0x24 = its +0x10; the model gets a skin +0x1C = func_206F90
// (0x206F90) (bound by func_206FE8 (0x206FE8), flag 0x1000, func_250638 (0x250638)) when the 0x689A08 entry exists,
// or
// func_107A18 (0x107A18)(0x689B70) and +0x1C = 0 when it does not; +0x10 = func_1DF728 (0x1DF728)(model->+4),
// func_1DB878 (0x1DB878)(model, 0, second, first) with the +0x18 values of the first two entries, an old +0x30 goes
// (func_1ED508 (0x1ED508)(it, 3)) and +0x30 = func_1ECE68 (0x1ECE68)(model, third), started by func_1ED5C0
// (0x1ED5C0); last, with a skin and a 0x689A08 value, func_275570 (0x275570)(skin->+0x20, value) and func_250BC8
// (0x250BC8)(skin)
#include "ps2x_decomp.h"
namespace fn_00107070 {
PS2X_DECOMP(0x107070, LoadModel_107070, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t block = call(rdram, ctx, runtime, 0x1FE338u, {x, 0x689B28u});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t first = call(rdram, ctx, runtime, 0x196B88u, {block, 0x689AB8u});
    const uint32_t second = call(rdram, ctx, runtime, 0x196B88u, {block, 0x689AC0u});
    const uint32_t third = call(rdram, ctx, runtime, 0x196B88u, {block, 0x689AC8u});
    const uint32_t skinEntry = call(rdram, ctx, runtime, 0x196B88u, {block, 0x689A08u});
    const uint32_t file = call(rdram, ctx, runtime, 0x196B88u, {block, 0x6899F8u});
    uint32_t v0 = file;
    const uint32_t a = first != 0 ? g.ld32(first + 0x18) : 0u;
    const uint32_t b = second != 0 ? g.ld32(second + 0x18) : 0u;
    const uint32_t c = third != 0 ? g.ld32(third + 0x18) : 0u;
    if (file != 0)
    {
        const uint32_t model = call(rdram, ctx, runtime, 0x255658u, {g.ld32(file + 0x18)});
        g.st32(obj + 0x20, model);
        v0 = g.ld32(file + 0x10);
        g.st32(obj + 0x24, v0);
        if (model != 0)
        {
            const uint32_t skin = call(rdram, ctx, runtime, 0x206F90u, {model});
            g.st32(obj + 0x1C, skin);
            if (skin != 0)
            {
                if (skinEntry != 0)
                {
                    call(rdram, ctx, runtime, 0x206FE8u, {g.ld32(obj + 0x20), skin});
                    g.st32(g.ld32(obj + 0x1C), g.ld32(g.ld32(obj + 0x1C)) | 0x1000);
                    call(rdram, ctx, runtime, 0x250638u, {g.ld32(obj + 0x1C)});
                }
                else
                {
                    call(rdram, ctx, runtime, 0x107A18u, {0x689B70u});
                    g.st32(obj + 0x1C, 0);
                }
            }
            g.st32(obj + 0x10, call(rdram, ctx, runtime, 0x1DF728u, {g.ld32(g.ld32(obj + 0x20) + 4)}));
            call(rdram, ctx, runtime, 0x1DB878u, {g.ld32(obj + 0x20), 0, b, a});
            if (g.ld32(obj + 0x30) != 0)
                call(rdram, ctx, runtime, 0x1ED508u, {g.ld32(obj + 0x30), 3});
            v0 = call(rdram, ctx, runtime, 0x1ECE68u, {g.ld32(obj + 0x20), c});
            g.st32(obj + 0x30, v0);
            if (v0 != 0)
                v0 = call(rdram, ctx, runtime, 0x1ED5C0u, {v0});
        }
    }
    if (skinEntry != 0 && g.ld32(skinEntry + 0x18) != 0 && g.ld32(obj + 0x1C) != 0)
    {
        call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0x1C) + 0x20), g.ld32(skinEntry + 0x18)});
        v0 = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0x1C)});
    }
    ret(ctx, v0);
}
} // namespace fn_00107070

// ===== 0x107270 ReadChunkSettings (was 00107270_ReadChunkSettings.cpp) =====
// 0x107270 ReadChunkSettings(obj, ...): a cursor on its stack is set up by InitPair_1FC320 (0x1FC700)(&cursor, a1 as
// it
// came, the word at 0x6B4234); then for each record {size +0, tag +4, value +8} until one with size 0: tag 0: obj->+0
// = value; 1: obj->+4 = value; 2 / 3: obj->+0xC / obj->+8 = value, and when that is not 0 and obj->+0x30 is set,
// MarkAllTrees (0x1ED558)(obj->+0x30); the cursor moves on by the size and 0x1FC320(&cursor, 1) is called; returns
// the last cursor (0 when there was no record)
#include "ps2x_decomp.h"
namespace fn_00107270 {
PS2X_DECOMP(0x107270, ReadChunkSettings, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t cur = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {cur, arg(ctx, 1), g.ld32(0x6B4234u)});
    uint32_t rec = g.ld32(cur);
    if (g.ld32(rec) == 0)
    {
        ret(ctx, 0);
        return;
    }
    do
    {
        rec = g.ld32(cur);
        const uint32_t tag = g.ld32(rec + 4);
        if (tag == 1)
            g.st32(obj + 4, g.ld32(rec + 8));
        else if (tag == 0)
            g.st32(obj + 0, g.ld32(rec + 8));
        else if (tag == 2 || tag == 3)
        {
            const uint32_t value = g.ld32(rec + 8);
            g.st32(obj + (tag == 2 ? 0xCu : 8u), value);
            if (value != 0)
            {
                const uint32_t trees = g.ld32(obj + 0x30);
                if (trees != 0)
                    call(rdram, ctx, runtime, 0x1ED558u, {trees});
            }
            rec = g.ld32(cur);
        }
        g.st32(cur, rec + g.ld32(rec));
        call(rdram, ctx, runtime, 0x1FC320u, {cur, 1});
    } while (g.ld32(g.ld32(cur)) != 0);
    ret(ctx, g.ld32(cur));
}
} // namespace fn_00107270

// ===== 0x107380 ResetModel_107380 (was 00107380_ResetModel_107380.cpp) =====
// 0x107380 ResetModel_107380(obj): +0x14 = 2, +0 = +4 = +0xC = +0x18 = 0, func_1ED5C0 (0x1ED5C0)(+0x30) when set;
// the start time t = the skin's first key time (+0x1C -> +0x20 -> +0 -> +0xC, 0 when missing) minus 0.01 goes to
// +0x28;
// with a model +0x20: the skin is posed at t (func_276498 (0x276498), func_250BC8 (0x250BC8)), the clump is bound
// (func_1DEDE0 (0x1DEDE0)(model->+4, func_1D8030 (0x1D8030)->+0xC->+4)), func_1DB920 (0x1DB920) unless +4,
// func_1DBA18 (0x1DBA18) unless +0, func_1ED958 (0x1ED958)(+0x30) when set (all at t); returns func_1DE5A0
// (0x1DE5A0)(+0x20).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00107380 {
PS2X_DECOMP(0x107380, ResetModel_107380, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x14, 2);
    g.st32(obj + 0x4, 0);
    g.st32(obj + 0x0, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x18, 0);
    if (g.ld32(obj + 0x30) != 0)
        call(rdram, ctx, runtime, 0x1ED5C0u, {g.ld32(obj + 0x30)});
    ctx->f[12] = 0.0f;
    const uint32_t skin = g.ld32(obj + 0x1C);
    if (skin != 0 && g.ld32(skin + 0x20) != 0 && g.ld32(g.ld32(skin + 0x20)) != 0)
        ctx->f[12] = g.ldf(g.ld32(g.ld32(skin + 0x20)) + 0xC);
    ctx->f[0] = asFloat(0x3C23D70Au); // 0.01
    const float t = FPU_SUB_S(ctx->f[12], ctx->f[0]);
    g.stf(obj + 0x28, t);
    if (g.ld32(obj + 0x20) != 0)
    {
        if (g.ld32(obj + 0x1C) != 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0x1C) + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0x1C)});
        }
        const uint32_t clump = call(rdram, ctx, runtime, 0x1D8030u);
        const uint32_t bind = g.ld32(g.ld32(clump + 0xC) + 4);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(obj + 0x20) + 4), bind});
        if (g.ld32(obj + 0x4) == 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1DB920u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj + 0x0) == 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1DBA18u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj + 0x30) != 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1ED958u, {g.ld32(obj + 0x30)});
        }
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x1DE5A0u, {g.ld32(obj + 0x20)})), retVoid(ctx));
}
} // namespace fn_00107380

// ===== 0x1074A0 SetTime_1074A0 (was 001074a0_SetTime_1074A0.cpp) =====
// 0x1074A0 SetTime_1074A0(level, t): moves the animated level to time t (+0x28 = t) as its mode +0x14 says.
// With a clump +0x20 the time goes everywhere: the camera animation +0x1C (StepTowards_276498 (0x276498) on its
// +0x20,
// func_250BC8 (0x250BC8)), the player's light (func_1DEDE0 (0x1DEDE0)(clump +4, func_1D8030 (0x1D8030) +0xC +4)), the
// materials and the morphs unless +4 / +0 hold them (Call255168Float_1DB8F0 (0x1DB920), Call255168Float_1DB9E8
// (0x1DBA18)) and the tree +0x30 (SetBlendTime_1ED958 (0x1ED958)). Mode 0 and 1 then mark it shown (+0x18 = 1; mode 1
// clears the tree, ClearAllTreesFull_1ED628 (0x1ED628)); 2 and 3 mark it hidden (+0x18 = 0, ClearAllTrees_1ED5C0
// (0x1ED5C0); 3 also func_1DE5A0 (0x1DE5A0)(clump)). Last, method 0x28 of the vtable +0x38 runs (its answer
// returned).
#include "ps2x_decomp.h"
namespace fn_001074a0 {
PS2X_DECOMP(0x1074A0, SetTime_1074A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t level = arg(ctx, 0);
    const float t = ctx->f[12];
    const Frame frame(ctx, 0x30);
    const uint32_t mode = g.ld32(level + 0x14);
    auto apply = [&]() {
        const uint32_t anim = g.ld32(level + 0x1C);
        if (anim != 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x276498u, {g.ld32(anim + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(level + 0x1C)});
        }
        const uint32_t player = call(rdram, ctx, runtime, 0x1D8030u);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(level + 0x20) + 4), g.ld32(g.ld32(player + 0xC) + 4)});
        if (g.ld32(level + 4) == 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1DB920u, {g.ld32(level + 0x20)});
        }
        if (g.ld32(level + 0) == 0)
        {
            ctx->f[12] = t;
            call(rdram, ctx, runtime, 0x1DBA18u, {g.ld32(level + 0x20)});
        }
    };
    auto blend = [&]() {
        const uint32_t tree = g.ld32(level + 0x30);
        setReg(ctx, 4, tree);
        if (tree == 0)
            return false;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x1ED958u, {tree});
        return true;
    };
    auto clearTree = [&](uint32_t fn) {
        const uint32_t tree = g.ld32(level + 0x30);
        setReg(ctx, 4, tree);
        if (tree != 0)
            call(rdram, ctx, runtime, fn, {tree});
    };
    if (mode <= 3)
    {
        const bool clump = g.ld32(level + 0x20) != 0;
        g.stf(level + 0x28, t);
        switch (mode)
        {
        case 0:
            if (clump)
            {
                apply();
                blend();
            }
            g.st32(level + 0x18, 1);
            break;
        case 1:
            if (clump)
            {
                apply();
                blend();
                if (g.ld32(level + 0x20) != 0)
                    clearTree(0x1ED628u);
            }
            g.st32(level + 0x18, 1);
            break;
        case 2:
            if (clump)
            {
                apply();
                if (!blend())
                {
                    g.st32(level + 0x18, 0);
                    break;
                }
            }
            clearTree(0x1ED5C0u);
            g.st32(level + 0x18, 0);
            break;
        default:
            if (clump)
            {
                apply();
                blend();
            }
            clearTree(0x1ED5C0u);
            {
                const uint32_t c = g.ld32(level + 0x20);
                setReg(ctx, 4, c);
                if (c != 0)
                    call(rdram, ctx, runtime, 0x1DE5A0u, {c});
            }
            g.st32(level + 0x18, 0);
            break;
        }
    }
    const uint32_t vtable = g.ld32(level + 0x38);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x28));
    const uint32_t method = g.ld32(vtable + 0x2C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {level + delta});
    ret(ctx, reg(ctx, 2));
}
} // namespace fn_001074a0

// ===== 0x1077C8 StepEffect_1077C8 (was 001077c8_StepEffect_1077C8.cpp) =====
// 0x1077C8 StepEffect_1077C8(effect, motion): with a motion speed (+0x18) and func_203480 (0x203480) allowing
// it, the effect (when not yet started, +0x34, and its model +0x20 has the part found with func_255168 (0x255168)(..,
// 0x107D78, &found)) steps by step = motion +8 * +0x24: its method +0x38/+0x30 runs, then for model +0x20: in mode 1
// (+0x18) the motion +0x1C advances (func_275930 (0x275930), func_250BC8 (0x250BC8)), the model follows the player's
// view (func_1DEDE0 (0x1DEDE0)) and steps (func_1DBEA8 (0x1DBEA8), func_1DBDD8 (0x1DBDD8)), the trail +0x30 too
// (func_1ED700
// (0x1ED700)) when +0x2C, and the time +0x28 grows; once time + step reaches the motion's length ((+0x1C)->+0x20->+0
// ->+0xC) it ends with func_1074A0 (0x1074A0)(effect, the length for kinds 2 and 3, else 0). In mode 0 only the steps
// flagged by +0 / +4 and the trail (with 0) run. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001077c8 {
PS2X_DECOMP(0x1077C8, StepEffect_1077C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t effect = arg(ctx, 0), motion = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t found = frame.at(4);
    if (g.ld32(motion + 0x18) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x203480u, {effect});
    if (v0 == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(effect + 0x34) == 0)
    {
        const uint32_t model = g.ld32(effect + 0x20);
        if (model != 0)
        {
            g.st32(found, 0);
            v0 = call(rdram, ctx, runtime, 0x255168u, {model, 0x107D78u, found});
            if (g.ld32(found) == 0)
            {
                ret(ctx, v0);
                return;
            }
        }
        else
            setReg(ctx, 5, 0x100000u); // a1: set in the branch's delay slot
    }
    ctx->f[1] = g.ldf(motion + 0x24);
    ctx->f[0] = g.ldf(motion + 8);
    const float step = FPU_MUL_S(ctx->f[0], ctx->f[1]);
    const uint32_t vtable2 = g.ld32(effect + 0x38);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x30));
    const uint32_t method2 = g.ld32(vtable2 + 0x34);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {effect + delta2});
    v0 = reg(ctx, 2);
    const uint32_t model = g.ld32(effect + 0x20);
    setReg(ctx, 4, model);
    if (model == 0)
    {
        ret(ctx, v0);
        return;
    }
    const uint32_t mode = g.ld32(effect + 0x18);
    if (mode == 1)
    {
        const uint32_t anim = g.ld32(effect + 0x1C);
        if (anim != 0)
        {
            ctx->f[12] = step;
            call(rdram, ctx, runtime, 0x275930u, {g.ld32(anim + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(effect + 0x1C)});
        }
        const uint32_t player = call(rdram, ctx, runtime, 0x1D8030u);
        const uint32_t view = g.ld32(g.ld32(player + 0xC) + 4);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(effect + 0x20) + 4), view});
        ctx->f[12] = step;
        call(rdram, ctx, runtime, 0x1DBEA8u, {g.ld32(effect + 0x20)});
        ctx->f[12] = step;
        call(rdram, ctx, runtime, 0x1DBDD8u, {g.ld32(effect + 0x20)});
        const uint32_t trail = g.ld32(effect + 0x30);
        if (trail != 0)
        {
            ctx->f[12] = step;
            if (g.ld32(effect + 0x2C) != 0)
            {
                ctx->f[13] = step;
                call(rdram, ctx, runtime, 0x1ED700u, {trail});
            }
        }
        ctx->f[0] = FPU_ADD_S(g.ldf(effect + 0x28), step);
        ctx->f[1] = 0.0f;
        ctx->f[12] = FPU_ADD_S(ctx->f[0], step);
        g.stf(effect + 0x28, ctx->f[0]);
        // the motion's length, when there is one
        auto length = [&]() {
            uint32_t at = g.ld32(effect + 0x1C);
            v0 = at;
            if (at == 0)
                return false;
            at = g.ld32(at + 0x20);
            v0 = at;
            if (at == 0)
                return false;
            at = g.ld32(at);
            v0 = at;
            return at != 0;
        };
        if (length())
            ctx->f[1] = g.ldf(v0 + 0xC);
        if (!setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[12])))
        {
            ret(ctx, v0);
            return;
        }
        ctx->f[12] = 0.0f;
        if (g.ld32(effect + 0x14) - 2 < 2 && length())
            ctx->f[12] = g.ldf(v0 + 0xC);
        (static_cast<void>(call(rdram, ctx, runtime, 0x1074A0u, {effect})), retVoid(ctx));
        return;
    }
    if (mode != 0)
    {
        ret(ctx, 1);
        return;
    }
    if (g.ld32(effect + 0) != 0)
    {
        ctx->f[12] = step;
        v0 = call(rdram, ctx, runtime, 0x1DBEA8u, {model});
    }
    v0 = g.ld32(effect + 4);
    if (v0 != 0)
    {
        ctx->f[12] = step;
        v0 = call(rdram, ctx, runtime, 0x1DBDD8u, {g.ld32(effect + 0x20)});
    }
    const uint32_t trail = g.ld32(effect + 0x30);
    setReg(ctx, 4, trail);
    if (trail == 0)
    {
        ret(ctx, v0);
        return;
    }
    v0 = g.ld32(effect + 0x2C);
    if (v0 == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[12] = 0.0f;
    ctx->f[13] = step;
    (static_cast<void>(call(rdram, ctx, runtime, 0x1ED700u, {trail})), retVoid(ctx));
}
} // namespace fn_001077c8

// ===== 0x1079E0 FileStatics_1079E0 (was 001079e0_FileStatics_1079E0.cpp) =====
// 0x1079E0 FileStatics_1079E0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6B4234 = func_1FC9A8 (0x1FC9A8)(0x689C00); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_001079e0 {
PS2X_DECOMP(0x1079E0, FileStatics_1079E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x689C00u});
        g.st32(0x6B4234u, made);
    }
    retVoid(ctx);
}
} // namespace fn_001079e0

// ===== 0x107A18 VarArgsStub107A18 (was 00107a18_VarArgsStub107A18.cpp) =====
// 0x107A18 VarArgsStub107A18(a, ...): an empty varargs function: stores a1-t3 and f12/f14/f16/f18 to its frame as gcc
// does, and returns.
#include "ps2x_decomp.h"
namespace fn_00107a18 {
PS2X_DECOMP(0x107A18, VarArgsStub107A18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x80;
    for (int r = 5; r <= 11; ++r)
        g.st64(sp + 0x48 + (r - 5) * 8, reg64(ctx, r));
    for (int i = 0; i < 4; ++i)
        g.stf(sp + 0x38 + i * 4, ctx->f[12 + 2 * i]);
    setReg(ctx, 29, sp + 0x80);
    retVoid(ctx);
}
} // namespace fn_00107a18

// ===== 0x107A50 DoNothing_107A50 (was 00107a50_DoNothing_107A50.cpp) =====
// 0x107A50 DoNothing_107A50(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00107a50 {
PS2X_DECOMP(0x107A50, DoNothing_107A50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00107a50

// ===== 0x107A58 DoNothing_107A58 (was 00107a58_DoNothing_107A58.cpp) =====
// 0x107A58 DoNothing_107A58(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00107a58 {
PS2X_DECOMP(0x107A58, DoNothing_107A58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00107a58

// ===== 0x107A60 DoNothing_107A60 (was 00107a60_DoNothing_107A60.cpp) =====
// 0x107A60 DoNothing_107A60(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00107a60 {
PS2X_DECOMP(0x107A60, DoNothing_107A60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00107a60

// ===== 0x107A68 InitObject689BB0 (was 00107a68_InitObject689BB0.cpp) =====
// 0x107A68 InitObject689BB0(obj): zeroes obj+0 to +0x34 except +0x2C = 1 and +0x38 = 0x689BB0 (a table of methods);
// returns obj.
#include "ps2x_decomp.h"
namespace fn_00107a68 {
PS2X_DECOMP(0x107A68, InitObject689BB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x2C, 1);
    g.st32(obj + 0x38, 0x689BB0u);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x20, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x30, 0);
    g.st32(obj + 0x34, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
} // namespace fn_00107a68

// ===== 0x107AB8 Destroy_107AB8 (was 00107ab8_Destroy_107AB8.cpp) =====
// 0x107AB8 Destroy_107AB8(obj, flags): a destructor: vtable +0x38 = 0x689BB0; when obj->+0x30 is set,
// func_1ED508 (0x1ED508)(it, 3); when flags bit 0 is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_00107ab8 {
PS2X_DECOMP(0x107AB8, Destroy_107AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x38, 0x689BB0u);
    if (g.ld32(obj + 0x30) != 0)
        call(rdram, ctx, runtime, 0x1ED508u, {g.ld32(obj + 0x30), 3});
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00107ab8

// ===== 0x107B18 ApplyIfSameKind_107B18 (was 00107b18_ApplyIfSameKind_107B18.cpp) =====
// 0x107B18 ApplyIfSameKind_107B18(obj, item): when item->+0 is the kind at 0x6F8880 and obj->+0x20 and
// obj->+0x1C are both set, func_1077C8 (0x1077C8)(obj, item->+0x4) and returns what that returns; else returns the
// value that failed the test
#include "ps2x_decomp.h"
namespace fn_00107b18 {
PS2X_DECOMP(0x107B18, ApplyIfSameKind_107B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t kind = g.ld32(0x6F8880u);
    setReg(ctx, 3, kind);
    setReg(ctx, 2, g.ld32(item));
    if (g.ld32(item) == kind)
    {
        setReg(ctx, 2, g.ld32(obj + 0x20));
        if (g.ld32(obj + 0x20) != 0)
        {
            setReg(ctx, 2, g.ld32(obj + 0x1C));
            if (g.ld32(obj + 0x1C) != 0)
            {
                setReg(ctx, 5, g.ld32(item + 4));
                call(rdram, ctx, runtime, 0x1077C8u);
            }
        }
    }
    retVoid(ctx);
}
} // namespace fn_00107b18

// ===== 0x107B60 GetField20 (was 00107b60_GetField20.cpp) =====
// 0x107B60 GetField20(obj): the word at +0x20.
#include "ps2x_decomp.h"
namespace fn_00107b60 {
PS2X_DECOMP(0x107B60, GetField20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x20));
}
} // namespace fn_00107b60

// ===== 0x107B68 GetFloat28_107B68 (was 00107b68_GetFloat28_107B68.cpp) =====
// 0x107B68 GetFloat28_107B68(obj): the float at +0x28 of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_00107b68 {
PS2X_DECOMP(0x107B68, GetFloat28_107B68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x28);
    retVoid(ctx);
}
} // namespace fn_00107b68

// ===== 0x107B70 SetLevel_107B70 (was 00107b70_SetLevel_107B70.cpp) =====
// 0x107B70 SetLevel_107B70(obj, f): obj->+0x28 = f; when obj->+0x20 is set: func_276498 (0x276498)(obj->+0x1C->
// +0x20) with f and func_250BC8 (0x250BC8)(obj->+0x1C) when +0x1C is set, func_1DEDE0 (0x1DEDE0)(obj->+0x20->+4,
// func_1D8030 (0x1D8030)()->+0xC->+4), func_1DB920 (0x1DB920)(obj->+0x20) with f unless +4 is set, func_1DBA18
// (0x1DBA18)(obj->+0x20) with f unless +0 is set, func_1ED958 (0x1ED958)(obj->+0x30) with f when that is set; returns
// the float at +0x28
#include "ps2x_decomp.h"
namespace fn_00107b70 {
PS2X_DECOMP(0x107B70, SetLevel_107B70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float f = ctx->f[12];
    g.stf(obj + 0x28, f);
    setReg(ctx, 2, g.ld32(obj + 0x20));
    if (g.ld32(obj + 0x20) != 0)
    {
        if (g.ld32(obj + 0x1C) != 0)
        {
            ctx->f[12] = f;
            call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0x1C) + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0x1C)});
        }
        const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(obj + 0x20) + 4), g.ld32(g.ld32(r + 0xC) + 4)});
        if (g.ld32(obj + 4) == 0)
        {
            ctx->f[12] = f;
            call(rdram, ctx, runtime, 0x1DB920u, {g.ld32(obj + 0x20)});
        }
        setReg(ctx, 2, g.ld32(obj));
        if (g.ld32(obj) == 0)
        {
            ctx->f[12] = f;
            call(rdram, ctx, runtime, 0x1DBA18u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj + 0x30) != 0)
        {
            ctx->f[12] = f;
            call(rdram, ctx, runtime, 0x1ED958u, {g.ld32(obj + 0x30)});
        }
    }
    ctx->f[0] = g.ldf(obj + 0x28);
    retVoid(ctx);
}
} // namespace fn_00107b70

// ===== 0x107C30 SetField14 (was 00107c30_SetField14.cpp) =====
// 0x107C30 SetField14(obj, value): the word at +0x14 = value.
#include "ps2x_decomp.h"
namespace fn_00107c30 {
PS2X_DECOMP(0x107C30, SetField14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x14, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_00107c30

// ===== 0x107C38 GetField18_107C38 (was 00107c38_GetField18_107C38.cpp) =====
// 0x107C38 GetField18_107C38(obj): the word at +0x18 of the object.
#include "ps2x_decomp.h"
namespace fn_00107c38 {
PS2X_DECOMP(0x107C38, GetField18_107C38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x18));
}
} // namespace fn_00107c38

// ===== 0x107C40 Reset_107C40 (was 00107c40_Reset_107C40.cpp) =====
// 0x107C40 Reset_107C40(obj): +0x18 = 1, +0x28 = 0; when +0x20 is set the same steps as SetLevel_107B70
// with 0.0f (func_276498 (0x276498) with the float +0x28 and func_250BC8 (0x250BC8) when +0x1C is set, func_1DEDE0
// (0x1DEDE0), func_1DB920 (0x1DB920) unless +4, func_1DBA18 (0x1DBA18) unless +0, func_1ED958 (0x1ED958)(obj->+0x30)
// when set); then method 0x20 of the vtable at +0x38 and func_1ED558 (0x1ED558)(obj->+0x30) when that is set
#include "ps2x_decomp.h"
namespace fn_00107c40 {
PS2X_DECOMP(0x107C40, Reset_107C40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x18, 1);
    g.st32(obj + 0x28, 0);
    setReg(ctx, 3, g.ld32(obj + 0x20));
    if (g.ld32(obj + 0x20) != 0)
    {
        if (g.ld32(obj + 0x1C) != 0)
        {
            ctx->f[12] = g.ldf(obj + 0x28);
            call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0x1C) + 0x20)});
            call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0x1C)});
        }
        const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
        call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(obj + 0x20) + 4), g.ld32(g.ld32(r + 0xC) + 4)});
        if (g.ld32(obj + 4) == 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x1DB920u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj) == 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x1DBA18u, {g.ld32(obj + 0x20)});
        }
        if (g.ld32(obj + 0x30) != 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x1ED958u, {g.ld32(obj + 0x30)});
        }
    }
    const uint32_t vtable = g.ld32(obj + 0x38);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x20));
    const uint32_t method = g.ld32(vtable + 0x24);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta});
    if (g.ld32(obj + 0x30) != 0)
        call(rdram, ctx, runtime, 0x1ED558u, {g.ld32(obj + 0x30)});
    retVoid(ctx);
}
} // namespace fn_00107c40

// ===== 0x107D20 Update_107D20 (was 00107d20_Update_107D20.cpp) =====
// 0x107D20 Update_107D20(obj): func_1074A0 (0x1074A0)(obj, x) where x is the float at
// obj->+0x1C->+0x20->+0->+0xC when obj->+0x14 is 2 or 3 and that chain is all set, else 0
#include "ps2x_decomp.h"
namespace fn_00107d20 {
PS2X_DECOMP(0x107D20, Update_107D20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[12] = 0.0f;
    if (g.ld32(obj + 0x14) - 2 < 2)
    {
        uint32_t p = g.ld32(obj + 0x1C);
        if (p != 0 && (p = g.ld32(p + 0x20)) != 0 && (p = g.ld32(p)) != 0)
            ctx->f[12] = g.ldf(p + 0xC);
        setReg(ctx, 2, p);
    }
    call(rdram, ctx, runtime, 0x1074A0u);
    retVoid(ctx);
}
} // namespace fn_00107d20

// ===== 0x107D78 TakeSlotMark (was 00107d78_TakeSlotMark.cpp) =====
// 0x107D78 TakeSlotMark(obj, out): if TakeSlotField1C (0x1DCC58) (the arguments as they came) returns
// non-zero (all 64 bits), *out = 1; returns obj (the whole register)
#include "ps2x_decomp.h"
namespace fn_00107d78 {
PS2X_DECOMP(0x107D78, TakeSlotMark, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t out = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x1DCC58u);
    if (reg64(ctx, 2) != 0)
    {
        g.st32(out, 1);
    }
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00107d78

// ===== 0x107DC0 InitFileStatics_107DC0 (was 00107dc0_InitFileStatics_107DC0.cpp) =====
// 0x107DC0 InitFileStatics_107DC0(): a static initializer (in the list at 0x688C18; funcs2 starts it 2 words early, a
// dead tail): FileStatics_1079E0(1, 0xFFFF).
#include "ps2x_decomp.h"
namespace fn_00107dc0 {
PS2X_DECOMP(0x107DC0, InitFileStatics_107DC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1079E0u, {1, 0xFFFF});
    retVoid(ctx);
}
} // namespace fn_00107dc0

// ===== 0x107DE0 AddSkin_107DE0 (was 00107de0_AddSkin_107DE0.cpp) =====
// 0x107DE0 AddSkin_107DE0(obj, part): for a part with a model m = func_282DD0 (0x282DD0)(part) whose base
// b = func_2506A0 (0x2506A0)(m), a frame part->+0x18 with a skin s = func_282E70 (0x282E70)(frame) and its info
// i = func_21B3A8 (0x21B3A8)(frame): a zeroed 20 byte entry e from func_2023C0 (0x2023C0)(20, 2) goes on the front of
// the
// list +8 = {next, part, m, joints, count = i->+0x2C} and gets count zeroed 16 byte joints from func_202490
// (0x202490):
// each joint k = {b + n * 64, t + n * 64, ?, i->+0x30[k].f} for n = i->+0x30[k].index and t = func_282F10
// (0x282F10)(s)
#include "ps2x_decomp.h"
namespace fn_00107de0 {
PS2X_DECOMP(0x107DE0, AddSkin_107DE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), part = arg(ctx, 1);
    const uint32_t model = call(rdram, ctx, runtime, 0x282DD0u, {part});
    if (model == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t base = call(rdram, ctx, runtime, 0x2506A0u, {model});
    const uint32_t frame = g.ld32(part + 0x18);
    if (frame == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t skin = call(rdram, ctx, runtime, 0x282E70u, {frame});
    if (skin == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t info = call(rdram, ctx, runtime, 0x21B3A8u, {frame});
    if (info == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t e = call(rdram, ctx, runtime, 0x2023C0u, {0x14, 2});
    if (e == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x3124F4u, {e, 0, 0x14});
    const uint32_t next = g.ld32(obj + 8);
    g.st32(obj + 8, e);
    g.st32(e + 0, next);
    g.st32(e + 4, part);
    g.st32(e + 8, model);
    const uint32_t count = g.ld32(info + 0x2C);
    g.st32(e + 0x10, count);
    const uint32_t joints = call(rdram, ctx, runtime, 0x202490u, {count << 4, 2});
    g.st32(e + 0xC, joints);
    call(rdram, ctx, runtime, 0x3124F4u, {joints, 0, g.ld32(e + 0x10) << 4});
    const uint32_t target = call(rdram, ctx, runtime, 0x282F10u, {skin});
    setReg(ctx, 7, 0);
    if (static_cast<int32_t>(g.ld32(e + 0x10)) <= 0)
    {
        ret(ctx, g.ld32(e + 0x10));
        return;
    }
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(e + 0x10)); ++k)
    {
        const uint32_t src = g.ld32(info + 0x30) + k * 8;
        ctx->f[0] = g.ldf(src + 4);
        g.stf(g.ld32(e + 0xC) + k * 16 + 0xC, ctx->f[0]);
        const uint32_t at = g.ld32(src) << 6;
        g.st32(g.ld32(e + 0xC) + k * 16 + 4, target + at);
        g.st32(g.ld32(e + 0xC) + k * 16 + 0, base + at);
    }
    ret(ctx, 0);
}
} // namespace fn_00107de0

// ===== 0x107F58 UpdateBounds_107F58 (was 00107f58_UpdateBounds_107F58.cpp) =====
// 0x107F58 UpdateBounds_107F58(obj): for each part in the list +8 (linked by +0), the bounding sphere (its atomic
// +4, +0x1C..+0x28) is rebuilt: the box around its +0x10 points (each item +0xC: a matrix whose position +0x30 is the
// point, and a radius +0xC) gives the centre (the middle of the box) and the radius (half the box's diagonal,
// Vec3Length_24EAA0 (0x24EAA0)) times obj +4. Unless the part's flags (+8 -> +0) have 0x4000 the centre is turned by
// the
// frame's matrix (RwFrameGetLTM_226528 (0x226528), copied by CopyMatrixFast_24B9F0 (0x24B9F0), func_24EBA8
// (0x24EBA8)).
// An atomic whose +0x4C has bit 2 is brought up to date first (func_254B80 (0x254B80)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00107f58 {
PS2X_DECOMP(0x107F58, UpdateBounds_107F58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x110);
    const uint32_t lo = frame.at(0), hi = frame.at(0x10), centre = frame.at(0x20), half = frame.at(0x30);
    const uint32_t matrix = frame.at(0x40);
    const float halfOf = 0.5f;
    for (uint32_t part = g.ld32(obj + 8); part != 0; part = g.ld32(part))
    {
        const uint32_t m = call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(part + 4) + 4)});
        const uint32_t atomic = g.ld32(part + 4);
        if ((g.ld32(atomic + 0x4C) & 2) != 0)
            call(rdram, ctx, runtime, 0x254B80u, {atomic});
        uint32_t item = g.ld32(part + 0xC);
        const uint32_t flags = g.ld32(g.ld32(part + 8));
        const uint32_t sphere = g.ld32(part + 4) + 0x1C;
        const uint32_t first = g.ld32(item);
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(hi + i, g.ld32(first + 0x30 + i));
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(lo + i, g.ld32(hi + i));
        setReg(ctx, 8, g.ld32(hi + 8)); // t0: left by the copy
        int32_t k = 0;
        for (; k < static_cast<int32_t>(g.ld32(part + 0x10)); ++k, item += 0x10)
        {
            const uint32_t point = g.ld32(item);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(centre + i, g.ld32(point + 0x30 + i));
            // t1 / t2: left by the copy
            setReg64(ctx, 9, static_cast<uint64_t>(g.ld32(centre + 4)) << 32 | g.ld32(centre));
            setReg(ctx, 10, g.ld32(centre + 8));
            const float r = g.ldf(item + 0xC);
            for (uint32_t i = 0; i < 0xC; i += 4)
            {
                ctx->f[0] = FPU_SUB_S(g.ldf(centre + i), r);
                if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], g.ldf(lo + i))))
                    g.stf(lo + i, ctx->f[0]);
            }
            for (uint32_t i = 0; i < 0xC; i += 4)
            {
                ctx->f[0] = FPU_ADD_S(g.ldf(centre + i), r);
                if (setCC(ctx, FPU_C_OLT_S(g.ldf(hi + i), ctx->f[0])))
                    g.stf(hi + i, ctx->f[0]);
            }
        }
        for (uint32_t i = 0; i < 0xC; i += 4)
        {
            const float mid = FPU_MUL_S(FPU_ADD_S(g.ldf(lo + i), g.ldf(hi + i)), halfOf);
            g.stf(centre + i, mid);
            g.stf(half + i, FPU_SUB_S(g.ldf(hi + i), mid));
        }
        // a1 / a2 / a3: the item cursor, the count and the vector, as the loop left them
        setReg(ctx, 5, item);
        setReg(ctx, 6, static_cast<uint32_t>(k));
        setReg(ctx, 7, half);
        call(rdram, ctx, runtime, 0x24EAA0u, {half});
        const float radius = ctx->f[0];
        setReg(ctx, 2, flags & 0x4000); // v0: the flag test
        if ((flags & 0x4000) == 0)
        {
            call(rdram, ctx, runtime, 0x24B9F0u, {matrix, m});
            call(rdram, ctx, runtime, 0x24EBA8u, {centre, centre, matrix});
        }
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(sphere + i, g.ld32(centre + i));
        // a1 / t0: left by the copy
        setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(centre + 4)) << 32 | g.ld32(centre));
        setReg(ctx, 8, g.ld32(centre + 8));
        ctx->f[0] = FPU_MUL_S(radius, g.ldf(obj + 4));
        g.stf(sphere + 0xC, ctx->f[0]);
    }
    retVoid(ctx);
}
} // namespace fn_00107f58

// ===== 0x1081F0 Destroy_1081F0 (was 001081f0_Destroy_1081F0.cpp) =====
// 0x1081F0 Destroy_1081F0(obj, flags): frees every node of the list at obj->+8 (next at +0) and each
// node's buffer +0xC (func_2022E0 (0x2022E0)), then obj when flags & 1
#include "ps2x_decomp.h"
namespace fn_001081f0 {
PS2X_DECOMP(0x1081F0, Destroy_1081F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    while (g.ld32(obj + 8) != 0)
    {
        const uint32_t node = g.ld32(obj + 8);
        g.st32(obj + 8, g.ld32(node));
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node + 0xC)});
        call(rdram, ctx, runtime, 0x2022E0u, {node});
    }
    setReg(ctx, 2, flags & 1);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_001081f0

// ===== 0x108268 CallSwappedReturnFirst_108268 (was 00108268_CallSwappedReturnFirst_108268.cpp) =====
// 0x108268 CallSwappedReturnFirst_108268(a, b): func_107DE0 (0x107DE0)(b, a); returns a
#include "ps2x_decomp.h"
namespace fn_00108268 {
PS2X_DECOMP(0x108268, CallSwappedReturnFirst_108268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 4, b);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x107DE0u);
    setReg64(ctx, 2, a);
    retVoid(ctx);
}
} // namespace fn_00108268

// ===== 0x108298 NewRecord_108298 (was 00108298_NewRecord_108298.cpp) =====
// 0x108298 NewRecord_108298(x): 0 when x is 0; otherwise a new 12-byte record r (func_202160 (0x202160)(12))
// with r->+0 = x, +4 = 1.0f, +8 = 0, filled by func_255168 (0x255168)(x, the callback 0x108268, r); returns r when
// that set r->+8, else frees r (func_2022E0 (0x2022E0)) and returns 0
#include "ps2x_decomp.h"
namespace fn_00108298 {
PS2X_DECOMP(0x108298, NewRecord_108298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    if (x == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x202160u, {12});
    ctx->f[0] = 1.0f;
    g.stf(r + 4, 1.0f);
    g.st32(r + 8, 0);
    g.st32(r, x);
    call(rdram, ctx, runtime, 0x255168u, {x, 0x108268u, r});
    if (g.ld32(r + 8) != 0)
    {
        ret(ctx, r);
        return;
    }
    if (r != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {r});
    ret(ctx, 0);
}
} // namespace fn_00108298

// ===== 0x108328 StepLevel_108328 (was 00108328_StepLevel_108328.cpp) =====
// 0x108328 StepLevel_108328(fader, f12 dt): the level +0x28 drops by the rate +0x2C * dt; below the mark +0x38
// the weight +0x20 is 1 - 0.5 * (level - +0x3C) / (+0x38 - +0x3C), above it 1 + 0.5 * (level - +0x38) / (+0x40 -
// +0x38),
// else 1; both models (+0x18, +0x1C) get it at +0x1C0, and the second gets func_102020 (0x102020)(.., func_102530
// (0x102530)(first)). At or past +0x40 their method +0x34/+0x1B0 runs and func_1B2A78 (0x1B2A78)(*0x339168, 1); at or
// below +0x3C their method +0x34/+0x1B8 and func_1B2A78(.., 0). Returns 1 then, else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00108328 {
PS2X_DECOMP(0x108328, StepLevel_108328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fader = arg(ctx, 0);
    const float dt = ctx->f[12];
    auto divide = [&](float a, float b) {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    ctx->f[0] = FPU_MUL_S(g.ldf(fader + 0x2C), dt);
    ctx->f[1] = g.ldf(fader + 0x28);
    ctx->f[4] = g.ldf(fader + 0x38);
    ctx->f[0] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
    g.stf(fader + 0x28, ctx->f[0]);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[4])))
    {
        ctx->f[1] = g.ldf(fader + 0x3C);
        ctx->f[3] = 0.5f;
        ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
        ctx->f[2] = 1.0f;
        ctx->f[1] = FPU_SUB_S(ctx->f[4], ctx->f[1]);
        ctx->f[0] = divide(ctx->f[0], ctx->f[1]);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[3]);
        ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
        g.stf(fader + 0x20, ctx->f[2]);
    }
    else
    {
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[4], ctx->f[0])))
        {
            ctx->f[1] = g.ldf(fader + 0x40);
            ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[4]);
            ctx->f[3] = 0.5f;
            ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[4]);
            ctx->f[2] = 1.0f;
            ctx->f[0] = divide(ctx->f[0], ctx->f[1]);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[3]);
            ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
        }
        else
            ctx->f[0] = 1.0f;
        g.stf(fader + 0x20, ctx->f[0]);
    }
    g.stf(g.ld32(fader + 0x18) + 0x1C0, g.ldf(fader + 0x20));
    g.stf(g.ld32(fader + 0x1C) + 0x1C0, g.ldf(fader + 0x20));
    call(rdram, ctx, runtime, 0x102530u, {g.ld32(fader + 0x18)});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x102020u, {g.ld32(fader + 0x1C)});
    ctx->f[1] = g.ldf(fader + 0x28);
    ctx->f[0] = g.ldf(fader + 0x40);
    uint32_t mode;
    if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], ctx->f[1])))
        mode = 1;
    else
    {
        ctx->f[0] = g.ldf(fader + 0x3C);
        if (!setCC(ctx, FPU_C_OLE_S(ctx->f[1], ctx->f[0])))
        {
            ret(ctx, 0);
            return;
        }
        mode = 0;
    }
    const uint32_t slot = mode ? 0x1B0u : 0x1B8u;
    for (const uint32_t at : {0x18u, 0x1Cu})
    {
        const uint32_t model = g.ld32(fader + at);
        const uint32_t vtable = g.ld32(model + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t method = g.ld32(vtable + slot + 4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {model + delta, model});
    }
    call(rdram, ctx, runtime, 0x1B2A78u, {g.ld32(0x339168u), mode});
    ret(ctx, 1);
}
} // namespace fn_00108328

// ===== 0x1084D0 StepLight_1084D0 (was 001084d0_StepLight_1084D0.cpp) =====
// 0x1084D0 StepLight_1084D0(obj, f12): the float clock +0x24 += f12; a countdown +8 runs out to +0x14 = 1
// (with +0xC = 0) unless +0x10 / +0x14 are set; with +0xC set the countdown restarts at 3 once the clock passes the
// float +0; with +0x10 set the light +0x1C is checked (its method +0x34/+0x1C8 against its +0xBDC): when lit both
// +0x1C and
// +0x18 get the method +0x1B0 and func_1B29C8 (0x1B29C8)(*0x339168, 0, 0), else +0x1B8 and func_1B2A98 (0x1B2A98);
// a set +0x14 then also gets the +0x1B8 pair; +0x10 = +0x14 = 0 and returns 1 (else 0).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001084d0 {
PS2X_DECOMP(0x1084D0, StepLight_1084D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x24);
    ctx->f[1] = FPU_ADD_S(ctx->f[0], ctx->f[12]);
    g.stf(obj + 0x24, ctx->f[1]);
    if (g.ld32(obj + 0x8) != 0)
    {
        const uint32_t left = g.ld32(obj + 0x8) - 1;
        g.st32(obj + 0x8, left);
        if (left == 0 && g.ld32(obj + 0x10) == 0 && g.ld32(obj + 0x14) == 0)
        {
            g.st32(obj + 0xC, 0);
            g.st32(obj + 0x14, 1);
        }
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0xC) != 0)
    {
        ctx->f[0] = g.ldf(obj + 0x0);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
        {
            g.st32(obj + 0xC, 0);
            g.st32(obj + 0x8, 3);
        }
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0x10) != 0)
    {
        {
            const uint32_t who = g.ld32(obj + 0x1C);
            const uint32_t vtable = g.ld32(who + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1C8));
            const uint32_t method = g.ld32(vtable + 0x1CC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {who + delta, who});
        }
        ctx->f[1] = g.ldf(g.ld32(obj + 0x1C) + 0xBDC);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
        {
            {
                const uint32_t who = g.ld32(obj + 0x1C);
                const uint32_t vtable = g.ld32(who + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B0));
                const uint32_t method = g.ld32(vtable + 0x1B4);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {who + delta, who});
            }
            {
                const uint32_t who = g.ld32(obj + 0x18);
                const uint32_t vtable = g.ld32(who + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B0));
                const uint32_t method = g.ld32(vtable + 0x1B4);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {who + delta, who});
            }
            call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 0, 0});
        }
        else
        {
            {
                const uint32_t who = g.ld32(obj + 0x1C);
                const uint32_t vtable = g.ld32(who + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B8));
                const uint32_t method = g.ld32(vtable + 0x1BC);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {who + delta, who});
            }
            {
                const uint32_t who = g.ld32(obj + 0x18);
                const uint32_t vtable = g.ld32(who + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B8));
                const uint32_t method = g.ld32(vtable + 0x1BC);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {who + delta, who});
            }
            call(rdram, ctx, runtime, 0x1B2A98u, {g.ld32(0x339168u)});
        }
    }
    if (g.ld32(obj + 0x14) != 0)
    {
        {
            const uint32_t who = g.ld32(obj + 0x1C);
            const uint32_t vtable = g.ld32(who + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B8));
            const uint32_t method = g.ld32(vtable + 0x1BC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {who + delta, who});
        }
        {
            const uint32_t who = g.ld32(obj + 0x18);
            const uint32_t vtable = g.ld32(who + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1B8));
            const uint32_t method = g.ld32(vtable + 0x1BC);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {who + delta, who});
        }
        call(rdram, ctx, runtime, 0x1B2A98u, {g.ld32(0x339168u)});
    }
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, 0);
    ret(ctx, 1);
}
} // namespace fn_001084d0

// ===== 0x108670 InitLimits6B4238 (was 00108670_InitLimits6B4238.cpp) =====
// 0x108670 InitLimits6B4238(on, id): with id = 0xFFFF (whole register) and on set, fills the floats at 0x6B4238:
// +0x20, +0x2C, +0x30 = 1.0, +0x3C = -10.0, +0x40 = 10.0 (f0), +0x18, +0x1C, +0x28, +0x38 = 0; returns 0x6B4238. Else
// returns 0xFFFF (id not 0xFFFF) or 0x6B0000.
#include "ps2x_decomp.h"
namespace fn_00108670 {
PS2X_DECOMP(0x108670, InitLimits6B4238, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) != 0xFFFFu)
        return ret(ctx, 0xFFFFu);
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0x6B0000u);
    const uint32_t t = 0x6B4238u;
    ctx->f[1] = 1.0f;
    ctx->f[2] = -10.0f;
    ctx->f[0] = 10.0f;
    g.stf(t + 0x30, 1.0f);
    g.stf(t + 0x40, 10.0f);
    g.stf(t + 0x3C, -10.0f);
    g.stf(t + 0x20, 1.0f);
    g.st32(t + 0x18, 0);
    g.st32(t + 0x1C, 0);
    g.st32(t + 0x28, 0);
    g.stf(t + 0x2C, 1.0f);
    g.st32(t + 0x38, 0);
    ret(ctx, t);
}
} // namespace fn_00108670

// ===== 0x1086E0 Ratio28Over40 (was 001086e0_Ratio28Over40.cpp) =====
// 0x1086E0 Ratio28Over40(obj): the float obj+0x28 / obj+0x40 (f0; returns obj+0x18) when obj+0x1C and +0x18 are set,
// else 0.0 (returns 0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001086e0 {
PS2X_DECOMP(0x1086E0, Ratio28Over40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1C) == 0)
    {
        ctx->f[0] = 0.0f;
        return ret(ctx, 0);
    }
    const uint32_t v = g.ld32(obj + 0x18);
    if (v == 0)
    {
        ctx->f[0] = 0.0f;
        return ret(ctx, 0);
    }
    ctx->f[1] = g.ldf(obj + 0x40);
    ctx->f[0] = g.ldf(obj + 0x28);
    if (ctx->f[1] == 0.0f)
        ctx->fcr31 |= 0x100000; // divide-by-zero flag, as the EE sets it
    ctx->f[0] = FPU_DIV_S(ctx->f[0], ctx->f[1]);
    ret(ctx, v);
}
} // namespace fn_001086e0

// ===== 0x108720 Update_108720 (was 00108720_Update_108720.cpp) =====
// 0x108720 Update_108720(obj): returns 1 while obj->+0x1C is 0; with state obj->+0x44 == 1: r =
// func_108328 (0x108328)(obj) when obj->+0x18 is set, else returns 2; state 2: r = func_1084D0 (0x1084D0)(obj); other
// states return 2; when r is set the state goes back to 0; returns r
#include "ps2x_decomp.h"
namespace fn_00108720 {
PS2X_DECOMP(0x108720, Update_108720, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1C) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t state = g.ld32(obj + 0x44);
    uint32_t r = 0;
    if (state == 1 && g.ld32(obj + 0x18) != 0)
        r = call(rdram, ctx, runtime, 0x108328u, {obj});
    else if (state == 2)
        r = call(rdram, ctx, runtime, 0x1084D0u, {obj});
    else
    {
        ret(ctx, 2);
        return;
    }
    if (r != 0)
        g.st32(obj + 0x44, 0);
    retVoid(ctx);
}
} // namespace fn_00108720

// ===== 0x108798 StepFloat28 (was 00108798_StepFloat28.cpp) =====
// 0x108798 StepFloat28(obj): obj+0x28 += obj+0x30 * obj+0x34 (f0 = the sum); then sets +0x22C of the object at
// 0x339168 to 1.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00108798 {
PS2X_DECOMP(0x108798, StepFloat28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t1 = g.ldf(obj + 0x30);
    const float t2 = g.ldf(obj + 0x34);
    const float t3 = g.ldf(obj + 0x28);
    const float t4 = FPU_MUL_S(t1, t2);
    const float t5 = FPU_ADD_S(t3, t4);
    g.stf(obj + 0x28, t5);
    const uint32_t t6 = g.ld32(0x339168u);
    g.st32(t6 + 0x22C, 1);
    ctx->f[0] = t5;
    ret(ctx, t6);
}
} // namespace fn_00108798

// ===== 0x1087C8 SelectSide (was 001087c8_SelectSide.cpp) =====
// 0x1087C8 SelectSide(obj, side): obj = {.., side +4, a +8, b +0xC, left +0x10, right +0x14}. With +8 set: +8 = +0xC
// = 0 and left / right = 1 / 0 when side is +4 (whole register compared), else 0 / 1; returns 1. With +8 clear and
// +0xC set and neither left nor right set: +0xC = 0 and left (side is +4) or right = 1; returns 1. Otherwise returns
// the first of +0xC, right, left that stopped it.
#include "ps2x_decomp.h"
namespace fn_001087c8 {
PS2X_DECOMP(0x1087C8, SelectSide, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 8) != 0)
    {
        const bool match = reg64(ctx, 5) == sext(g.ld32(obj + 4));
        g.st32(obj + 0xC, 0);
        g.st32(obj + (match ? 0x10 : 0x14), 1);
        g.st32(obj + 8, 0);
        g.st32(obj + (match ? 0x14 : 0x10), 0);
        return ret(ctx, 1);
    }
    const uint32_t b = g.ld32(obj + 0xC);
    if (b == 0)
        return ret(ctx, 0);
    const uint32_t right = g.ld32(obj + 0x14);
    if (right != 0)
        return ret(ctx, right);
    const uint32_t left = g.ld32(obj + 0x10);
    if (left != 0)
        return ret(ctx, left);
    const bool match = reg64(ctx, 5) == sext(g.ld32(obj + 4));
    g.st32(obj + 0xC, 0);
    g.st32(obj + (match ? 0x10 : 0x14), 1);
    ret(ctx, 1);
}
} // namespace fn_001087c8

// ===== 0x108850 Start_108850 (was 00108850_Start_108850.cpp) =====
// 0x108850 Start_108850(obj, f): obj->+0 = f, +0x24 = 0, picks m = rand() % 4 (func_316030 (0x316030),
// again while it equals the old obj->+4), then +0xC = 1, +0x44 = 2, +4 = m, +0x14, +0x10, +8 = 0, and with the object
// at *0x339168 func_1B29C8 (0x1B29C8)(it, 1, 2) and func_1B2AB8 (0x1B2AB8)(it, m)
#include "ps2x_decomp.h"
namespace fn_00108850 {
PS2X_DECOMP(0x108850, Start_108850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj, ctx->f[12]);
    g.st32(obj + 0x24, 0);
    int32_t m;
    do
    {
        const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u));
        m = r - ((r < 0 ? r + 3 : r) >> 2 << 2);
    } while (static_cast<uint32_t>(m) == g.ld32(obj + 4));
    g.st32(obj + 0xC, 1);
    g.st32(obj + 0x44, 2);
    g.st32(obj + 4, static_cast<uint32_t>(m));
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 8, 0);
    call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 1, 2});
    call(rdram, ctx, runtime, 0x1B2AB8u, {g.ld32(0x339168u), g.ld32(obj + 4)});
    retVoid(ctx);
}
} // namespace fn_00108850

// ===== 0x1088F8 SetField18ClearField28 (was 001088f8_SetField18ClearField28.cpp) =====
// 0x1088F8 SetField18ClearField28(obj, value): obj+0x18 = value, obj+0x28 = 0.
#include "ps2x_decomp.h"
namespace fn_001088f8 {
PS2X_DECOMP(0x1088F8, SetField18ClearField28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x18, value);
    g.st32(obj + 0x28, 0);
    retVoid(ctx);
}
} // namespace fn_001088f8

// ===== 0x108908 SetField1CAndNotify_108908 (was 00108908_SetField1CAndNotify_108908.cpp) =====
// 0x108908 SetField1CAndNotify_108908(obj, value): obj->+0x1C = value, obj->+0x28 = 0, func_1B29C8
// (0x1B29C8)(the object at 0x339168, 1, 1), then obj->+0x44 = 1; returns 1
#include "ps2x_decomp.h"
namespace fn_00108908 {
PS2X_DECOMP(0x108908, SetField1CAndNotify_108908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1C, arg(ctx, 1));
    g.st32(obj + 0x28, 0);
    call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 1, 1});
    g.st32(obj + 0x44, 1);
    ret(ctx, 1);
}
} // namespace fn_00108908

// ===== 0x108950 SetField1CAndNotify_108950 (was 00108950_SetField1CAndNotify_108950.cpp) =====
// 0x108950 SetField1CAndNotify_108950(obj, value): obj->+0x1C = value, obj->+0x28 = 0, then func_1B29C8
// (0x1B29C8)(the object at 0x339168, 1, 2); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00108950 {
PS2X_DECOMP(0x108950, SetField1CAndNotify_108950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    g.st32(obj + 0x1C, arg(ctx, 1));
    g.st32(obj + 0x28, 0);
    call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 1, 2});
    retVoid(ctx);
}
} // namespace fn_00108950

// ===== 0x108980 SetField18_108980 (was 00108980_SetField18_108980.cpp) =====
// 0x108980 SetField18_108980(obj, value): the word at +0x18 of the object = value.
#include "ps2x_decomp.h"
namespace fn_00108980 {
PS2X_DECOMP(0x108980, SetField18_108980, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x18, value);
    retVoid(ctx);
}
} // namespace fn_00108980

// ===== 0x108988 SetPositionAndNotify_108988 (was 00108988_SetPositionAndNotify_108988.cpp) =====
// 0x108988 SetPositionAndNotify_108988(obj, float x, float y): obj->+0x2C = x, obj->+0x30 = y, then
// func_1B29C8 (0x1B29C8)(the object at 0x339168, 1, 1); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00108988 {
PS2X_DECOMP(0x108988, SetPositionAndNotify_108988, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    g.stf(obj + 0x30, ctx->f[13]);
    g.stf(obj + 0x2C, ctx->f[12]);
    call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 1, 1});
    retVoid(ctx);
}
} // namespace fn_00108988

// ===== 0x1089B8 ClearAndNotify_1089B8 (was 001089b8_ClearAndNotify_1089B8.cpp) =====
// 0x1089B8 ClearAndNotify_1089B8(obj): when obj->+0x44 is set, func_1B29C8 (0x1B29C8)(the object at 0x339168,
// 0, 0); then obj->+0x44, +0x18 and +0x1C = 0; returns what the call returned
#include "ps2x_decomp.h"
namespace fn_001089b8 {
PS2X_DECOMP(0x1089B8, ClearAndNotify_1089B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const bool pending = g.ld32(obj + 0x44) != 0;
    setReg(ctx, 2, 0x340000u);
    if (pending)
        call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 0, 0});
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x1C, 0);
    retVoid(ctx);
}
} // namespace fn_001089b8

// ===== 0x108A00 CallInitLimits6B4238_108A00 (was 00108a00_CallInitLimits6B4238_108A00.cpp) =====
// 0x108A00 CallInitLimits6B4238_108A00(): InitLimits6B4238 (0x108670)(1, 0xFFFF); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00108a00 {
PS2X_DECOMP(0x108A00, CallInitLimits6B4238_108A00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x108670u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00108a00

// ===== 0x108A20 CallInitLimits6B4238_108A20 (was 00108a20_CallInitLimits6B4238_108A20.cpp) =====
// 0x108A20 CallInitLimits6B4238_108A20(): InitLimits6B4238 (0x108670)(0, 0xFFFF); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00108a20 {
PS2X_DECOMP(0x108A20, CallInitLimits6B4238_108A20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x108670u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00108a20

// ===== 0x108A40 AllocSpan_108A40 (was 00108a40_AllocSpan_108A40.cpp) =====
// 0x108A40 AllocSpan_108A40(size): takes size (rounded up to 0x80) from one of two span heaps: the one at
// 0x6B4290 when there is a name at 0x338288 that does not begin with "do_" (strstr_317470 (0x317470)), else the one
// at 0x6B42B0. A heap has
// two vectors of [start, end) pairs (8 bytes): used at +0 and free at +0xC (begin, end, capacity), and +0x18 the
// bytes
// in use. The first free span big enough (FindSpanAtLeast_1094B0 (0x1094B0)) is split: its front goes onto the used
// vector, it is taken out of the free vector, and what is left goes back onto it (InsertAux_109808 (0x109808) when a
// vector is full); both vectors are then sorted (IntroSortPairs_10A050 (0x10A050) with depth 2 * log2 of the count,
// then SortPairsInsertion_10AE40 (0x10AE40)). Returns the start, or 0 when nothing is free.
#include "ps2x_decomp.h"
namespace fn_00108a40 {
PS2X_DECOMP(0x108A40, AllocSpan_108A40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = (arg(ctx, 0) + 0x7F) & 0xFFFFFF80u;
    const Frame frame(ctx, 0x90);
    const uint32_t taken = frame.at(0), key = frame.at(0x10), rest = frame.at(0x20);
    const uint32_t name = g.ld32(0x338288u);
    // a name that does not begin with "do_" picks the other heap
    const bool other = name != 0 && call(rdram, ctx, runtime, 0x317470u, {name, 0x689CA0u}) != g.ld32(0x338288u);
    const uint32_t heap = other ? 0x6B4290u : 0x6B42B0u;
    const uint32_t used = heap + 0x0, free = heap + 0xC;
    const int copyReg = other ? 8 : 7; // the register the game moves pairs through: t0 / a3
    // the key: the stack word (its 2nd byte cleared) and the size
    g.st8(taken + 1, 0);
    g.st32(taken + 4, size);
    g.st64(key, g.ld64(taken));
    const uint32_t span = call(rdram, ctx, runtime, 0x1094B0u, {g.ld32(free + 0), g.ld32(free + 4), key, 0});
    if (span == g.ld32(free + 4))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(taken + 0, g.ld32(span + 0));
    g.st32(taken + 4, g.ld32(span + 0) + size);
    g.st32(rest + 0, g.ld32(span + 0) + size);
    g.st32(rest + 4, g.ld32(span + 4));
    // push_back of the pair at `pair` onto vector v
    auto pushBack = [&](uint32_t v, uint32_t pair, bool moveReg) {
        const uint32_t end = g.ld32(v + 4);
        if (end == g.ld32(v + 8))
        {
            call(rdram, ctx, runtime, 0x109808u, {v, end, pair});
            return;
        }
        if (end != 0)
        {
            g.st64(end, g.ld64(pair));
            if (moveReg)
                setReg64(ctx, copyReg, g.ld64(pair));
        }
        g.st32(v + 4, g.ld32(v + 4) + 8);
    };
    pushBack(used, taken, false);
    // erase the span from the free vector
    const uint32_t freeEnd = g.ld32(free + 4);
    if (span + 8 != freeEnd)
    {
        for (int32_t n = static_cast<int32_t>(freeEnd - (span + 8)) >> 3, k = 0; k < n; ++k)
        {
            const uint64_t moved = g.ld64(span + 8 + 8 * k);
            g.st64(span + 8 * k, moved);
            setReg64(ctx, copyReg, moved);
        }
    }
    g.st32(free + 4, g.ld32(free + 4) - 8);
    if (g.ld32(rest + 4) != g.ld32(rest + 0))
        pushBack(free, rest, true);
    g.st32(heap + 0x18, g.ld32(heap + 0x18) + size);
    // sorts vector v
    auto sortPairs = [&](uint32_t v) {
        const uint32_t begin = g.ld32(v + 0), end = g.ld32(v + 4);
        if (begin == end)
            return;
        int32_t count = static_cast<int32_t>(end - begin) >> 3;
        uint32_t log2 = 0;
        while (count != 1)
        {
            count >>= 1;
            ++log2;
        }
        call(rdram, ctx, runtime, 0x10A050u, {begin, end, 0, log2 * 2});
        call(rdram, ctx, runtime, 0x10AE40u, {begin, end});
    };
    sortPairs(free);
    sortPairs(used);
    ret(ctx, g.ld32(taken));
}
} // namespace fn_00108a40

// ===== 0x108EB8 FreeSpan_108EB8 (was 00108eb8_FreeSpan_108EB8.cpp) =====
// 0x108EB8 FreeSpan_108EB8(start): gives a span back to the span heap that holds it (0x6B4290 first, else
// 0x6B42B0; see AllocSpan_108A40), with interrupts off (DisableInterrupts_326E90 (0x326E90) ..
// EnableInterrupts_326EE0
// (0x326EE0)). The used span starting there (FindById8_10A308 (0x10A308)) is taken off the used vector and its size
// off
// +0x18; on the free vector it is joined with the span ending at its start (FindByValue8_10A3D8 (0x10A3D8)) and the
// one
// starting at its end (FindById8_10A308), and the joined span pushed back (InsertAux_109808 (0x109808) when full).
// Both
// vectors are then sorted (IntroSortPairs_10A050 (0x10A050) with depth 2 * log2 of the count, then
// SortPairsInsertion_10AE40 (0x10AE40)).
#include "ps2x_decomp.h"
namespace fn_00108eb8 {
PS2X_DECOMP(0x108EB8, FreeSpan_108EB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t start = arg(ctx, 0);
    const Frame frame(ctx, 0xC0);
    const uint32_t span = frame.at(0), key = frame.at(0x10), probe = frame.at(0x20);
    const uint32_t key2 = frame.at(0x30), key3 = frame.at(0x40);
    call(rdram, ctx, runtime, 0x326E90u);
    // erase the pair at `at` from vector v, the pairs after it moved down through register `reg`
    auto erase = [&](uint32_t v, uint32_t at, int reg) {
        const uint32_t end = g.ld32(v + 4);
        if (at + 8 != end)
        {
            for (int32_t n = static_cast<int32_t>(end - (at + 8)) >> 3, k = 0; k < n; ++k)
            {
                const uint64_t moved = g.ld64(at + 8 + 8 * k);
                g.st64(at + 8 * k, moved);
                setReg64(ctx, reg, moved);
            }
        }
        g.st32(v + 4, g.ld32(v + 4) - 8);
    };
    // sorts vector v
    auto sortPairs = [&](uint32_t begin, uint32_t end) {
        if (begin == end)
            return;
        int32_t count = static_cast<int32_t>(end - begin) >> 3;
        uint32_t log2 = 0;
        while (count != 1)
        {
            count >>= 1;
            ++log2;
        }
        call(rdram, ctx, runtime, 0x10A050u, {begin, end, 0, log2 * 2});
        call(rdram, ctx, runtime, 0x10AE40u, {begin, end});
    };
    // gives the span back to one heap; false when that heap does not hold it
    auto freeIn = [&](uint32_t heap, int keyReg) {
        const uint32_t used = heap + 0x0, free = heap + 0xC;
        g.st8(span + 1, 0);
        g.st32(span + 4, start);
        g.st64(key, g.ld64(span));
        if (keyReg != 0)
            setReg64(ctx, keyReg, g.ld64(span)); // the register the game moves the key through
        const uint32_t it = call(rdram, ctx, runtime, 0x10A308u, {g.ld32(used + 0), g.ld32(used + 4), key, 0});
        if (it == g.ld32(used + 4))
            return false;
        g.st64(span, g.ld64(it));
        const uint32_t from = g.ld32(span + 0), to = g.ld32(span + 4);
        g.st32(heap + 0x18, g.ld32(heap + 0x18) - (to - from));
        // join the free span that ends at its start
        g.st32(probe + 4, from);
        g.st8(probe + 1, 0);
        g.st64(key2, g.ld64(probe));
        setReg64(ctx, 8, g.ld64(probe)); // t0: left by the copy
        const uint32_t before = call(rdram, ctx, runtime, 0x10A3D8u, {g.ld32(free + 0), g.ld32(free + 4), key2, 0});
        if (before != g.ld32(free + 4))
        {
            g.st32(span + 0, g.ld32(before + 0));
            erase(free, before, 5);
        }
        // and the one that starts at its end
        g.st32(probe + 4, g.ld32(span + 4));
        g.st8(probe + 1, 0);
        g.st64(key3, g.ld64(probe));
        setReg64(ctx, 9, g.ld64(probe)); // t1: left by the copy
        const uint32_t after = call(rdram, ctx, runtime, 0x10A308u, {g.ld32(free + 0), g.ld32(free + 4), key3, 0});
        if (after != g.ld32(free + 4))
        {
            g.st32(span + 4, g.ld32(after + 4));
            erase(free, after, 9);
        }
        // push the joined span back
        const uint32_t end = g.ld32(free + 4);
        if (end == g.ld32(free + 8))
            call(rdram, ctx, runtime, 0x109808u, {free, end, span});
        else
        {
            if (end != 0)
            {
                g.st64(end, g.ld64(span));
                setReg64(ctx, 8, g.ld64(span)); // t0: left by the copy
            }
            g.st32(free + 4, g.ld32(free + 4) + 8);
        }
        erase(used, it, 5);
        sortPairs(g.ld32(free + 0), g.ld32(free + 4));
        sortPairs(g.ld32(used + 0), g.ld32(used + 4));
        return true;
    };
    if (!freeIn(0x6B4290u, 0))
        freeIn(0x6B42B0u, 9);
    call(rdram, ctx, runtime, 0x326EE0u);
    retVoid(ctx);
}
} // namespace fn_00108eb8

// ===== 0x1094B0 FindSpanAtLeast (was 001094b0_FindSpanAtLeast.cpp) =====
// 0x1094B0 FindSpanAtLeast(first, last, want): std::find_if over 8-byte {begin, end} entries in [first, last): the
// first with end - begin >= want->+4 (unsigned). Returns it, or last.
#include "ps2x_decomp.h"
namespace fn_001094b0 {
PS2X_DECOMP(0x1094B0, FindSpanAtLeast, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0), last = arg(ctx, 1), want = arg(ctx, 2);
    uint32_t p = first;
    auto fits = [&]() { return !(g.ld32(p + 4) - g.ld32(p) < g.ld32(want + 4)); };
    auto found = [&]()
    {
        if (p == first)
            setReg64(ctx, 2, reg64(ctx, 4)); // a0 untouched
        else
            setReg(ctx, 2, p);
        retVoid(ctx);
    };
    // unrolled by 4 in the original: whole groups of 4 first, then the 0-3 left (any other count: none)
    for (int32_t groups = static_cast<int32_t>(last - first) >> 5; groups > 0; --groups)
        for (int i = 0; i < 4; ++i, p += 8)
            if (fits())
                return found();
    const int32_t rest = static_cast<int32_t>(last - p) >> 3;
    if (rest >= 1 && rest <= 3)
        for (int32_t i = 0; i < rest; ++i, p += 8)
            if (fits())
                return found();
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_001094b0

// ===== 0x1095F0 ChunkAlloc_1095F0 (was 001095f0_ChunkAlloc_1095F0.cpp) =====
// 0x1095F0 ChunkAlloc_1095F0(size, &count): the node allocator's chunk_alloc (the SGI STL kind): hands out
// size x *count bytes from the free area 0x3382D0..0x3382D4, or as many whole nodes as fit (*count lowered), else
// puts the leftover on its free list (16 lists at 0x338290, by 8 bytes), gets 2 x the need + heap/16 (0x3382D8) more
// from Malloc_3151C8 and tries again. When Malloc fails it takes a node from a bigger free list instead; failing that
// it retries Malloc under the out-of-memory handler *0x33828C (with none: prints to the stream 0x681878, flushes,
// Run1F6858Then1F63A0_1F6980(1) and calls what that returns). Returns the chunk.
#include "ps2x_decomp.h"
namespace fn_001095f0 {
PS2X_DECOMP(0x1095F0, ChunkAlloc_1095F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t size = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), arg(ctx, 1));
    const uint32_t kStart = 0x3382D0u, kEnd = 0x3382D4u, kHeap = 0x3382D8u, kLists = 0x338290u;
    auto listFor = [&](uint32_t bytes) { return kLists + ((bytes + 7) / 8 - 1) * 4; };
    for (;;)
    {
        const uint32_t countAt = g.ld32(frame.at(0));
        const uint32_t start = g.ld32(kStart);
        const uint32_t need = size * g.ld32(countAt);
        const uint32_t left = g.ld32(kEnd) - start;
        if (left >= need)
        {
            g.st32(kStart, start + need);
            ret(ctx, start);
            return;
        }
        if (left >= size) // as many whole nodes as are left
        {
            const uint32_t count = left / size;
            g.st32(countAt, count);
            const uint32_t from = g.ld32(kStart);
            g.st32(kStart, from + size * count);
            ret(ctx, from);
            return;
        }
        const uint32_t more = 2 * need + (((g.ld32(kHeap) >> 4) + 7) & ~7u);
        if (left != 0) // the leftover goes on its free list
        {
            const uint32_t list = listFor(left);
            g.st32(start, g.ld32(list));
            g.st32(list, g.ld32(kStart));
        }
        uint32_t block = call(rdram, ctx, runtime, 0x3151C8u, {more});
        g.st32(kStart, block);
        if (block == 0)
        {
            // a node from a free list of the same size or bigger
            bool found = false;
            for (uint32_t bytes = size; bytes <= 128; bytes += 8)
            {
                const uint32_t list = listFor(bytes);
                const uint32_t node = g.ld32(list);
                if (node != 0)
                {
                    g.st32(kEnd, node + bytes);
                    g.st32(list, g.ld32(node));
                    g.st32(kStart, node);
                    found = true;
                    break;
                }
            }
            if (found)
                continue;
            g.st32(kEnd, 0);
            block = call(rdram, ctx, runtime, 0x3151C8u, {more});
            if (block == 0)
            {
                uint32_t handler = g.ld32(0x33828Cu);
                do
                {
                    if (handler == 0)
                    {
                        const uint32_t os = call(rdram, ctx, runtime, 0x299248u, {0x681878u, 0x689CA8u});
                        call(rdram, ctx, runtime, 0x299850u, {os});
                        handler = call(rdram, ctx, runtime, 0x1F6980u, {1});
                    }
                    else
                        setReg(ctx, 4, 0x681878u);
                    call(rdram, ctx, runtime, handler);
                    block = call(rdram, ctx, runtime, 0x3151C8u, {more});
                    if (block == 0)
                        handler = g.ld32(0x33828Cu);
                } while (block == 0);
            }
            g.st32(kStart, block);
        }
        g.st32(kEnd, g.ld32(kStart) + more);
        g.st32(kHeap, g.ld32(kHeap) + more);
    }
}
} // namespace fn_001095f0

// ===== 0x109808 InsertAux_109808 (was 00109808_InsertAux_109808.cpp) =====
// 0x109808 InsertAux_109808(vec, pos, value): inserts the 8-byte value at pos in a vector of 8-byte items (+0 begin,
// +4 end, +8 capacity), the library's insert helper. With room left the items from pos on move up one. Otherwise a
// new
// block twice the size (1 item when empty) is taken: over 0x80 bytes from Malloc_3151C8 (0x3151C8), which retries
// through the out-of-memory handler at 0x33828C (with none it prints the message and exits); 0x80 or less from the
// small-block free lists at 0x338290 (one per 8-byte size), refilled by func_1095F0 (0x1095F0), which answers a count
// of blocks through its 2nd argument that are chained into the list. The items before pos, the value and the items
// after are copied over, and the old block goes back (Free_315218 (0x315218), or the free list). Returns the item
// moved
// last, or the new capacity end.
#include "ps2x_decomp.h"
namespace fn_00109808 {
PS2X_DECOMP(0x109808, InsertAux_109808, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t vec = arg(ctx, 0), pos = arg(ctx, 1), value = arg(ctx, 2);
    const Frame frame(ctx, 0xC0);
    const uint32_t kFreeLists = 0x338290u;
    const uint32_t end = g.ld32(vec + 4);
    if (end != g.ld32(vec + 8))
    {
        if (end != 0)
            g.stu64(end, g.ldu64(end - 8)); // a copy of the last item, one further on
        uint32_t to = g.ld32(vec + 4);
        uint32_t from = to - 8;
        g.st32(vec + 4, to + 8);
        g.stu64(frame.at(0), g.ldu64(value));
        for (int32_t n = static_cast<int32_t>(from - pos) >> 3; n > 0; --n)
        {
            to -= 8;
            from -= 8;
            g.stu64(to, g.ldu64(from));
        }
        g.stu64(pos, g.ldu64(frame.at(0)));
        ret(ctx, to);
        return;
    }
    const int32_t size = static_cast<int32_t>(end - g.ld32(vec)) >> 3;
    const uint32_t count = size != 0 ? static_cast<uint32_t>(size) << 1 : 1u;
    uint32_t mem = 0, bytes = 0;
    if (count != 0)
    {
        bytes = count << 3;
        if (bytes > 0x80)
        {
            mem = call(rdram, ctx, runtime, 0x3151C8u, {bytes});
            while (mem == 0)
            {
                uint32_t handler = g.ld32(0x33828Cu);
                setReg(ctx, 4, 0x681878u);
                if (handler == 0)
                {
                    const uint32_t os = call(rdram, ctx, runtime, 0x299248u, {0x681878u, 0x689CA8u});
                    call(rdram, ctx, runtime, 0x299850u, {os});
                    handler = call(rdram, ctx, runtime, 0x1F6980u, {1});
                }
                setReg(ctx, 2, handler);
                call(rdram, ctx, runtime, handler);
                mem = call(rdram, ctx, runtime, 0x3151C8u, {bytes});
            }
        }
        else
        {
            const uint32_t rounded = bytes + 7;
            const uint32_t slot = kFreeLists + ((rounded >> 3) - 1) * 4;
            const uint32_t head = g.ld32(slot);
            if (head != 0)
            {
                g.st32(slot, g.ld32(head));
                mem = head;
            }
            else
            {
                const uint32_t countAt = frame.at(0x10);
                g.st32(countAt, 20);
                const uint32_t blockSize = rounded & ~7u;
                const uint32_t chunk = call(rdram, ctx, runtime, 0x1095F0u, {blockSize, countAt});
                setReg(ctx, 7, chunk);
                const uint32_t got = g.ld32(countAt);
                if (got != 1)
                {
                    // the first block is the caller's; the rest are chained into the free list
                    uint32_t at = chunk + blockSize;
                    g.st32(kFreeLists + ((blockSize >> 3) - 1) * 4, at);
                    uint32_t next = at + blockSize;
                    uint32_t n = 1;
                    if (got - 1 != 1)
                    {
                        do
                        {
                            g.st32(at, next);
                            ++n;
                            at = next;
                            next = at + blockSize;
                        } while (g.ld32(countAt) - 1 != n);
                    }
                    g.st32(at, 0);
                }
                mem = chunk;
            }
        }
    }
    uint32_t out = mem;
    for (uint32_t in = g.ld32(vec); in != pos; in += 8, out += 8)
        if (out != 0)
            g.stu64(out, g.ldu64(in));
    if (out != 0)
    {
        const uint64_t item = g.ldu64(value);
        g.stu64(out, item);
        setReg64(ctx, 8, item); // t0: left from the copy
    }
    const uint32_t oldEnd = g.ld32(vec + 4);
    uint32_t newEnd = out + 8;
    for (uint32_t in = pos; in != oldEnd; in += 8, newEnd += 8)
        if (newEnd != 0)
            g.stu64(newEnd, g.ldu64(in));
    const uint32_t oldBegin = g.ld32(vec), cap = g.ld32(vec + 8);
    const int32_t oldCount = static_cast<int32_t>(cap - oldBegin) >> 3;
    if (oldCount != 0)
    {
        const uint32_t oldBytes = static_cast<uint32_t>(oldCount) << 3;
        if (oldBytes > 0x80)
        {
            setReg(ctx, 6, cap);
            call(rdram, ctx, runtime, 0x315218u, {oldBegin, oldBegin});
        }
        else
        {
            const uint32_t slot = kFreeLists + ((oldBytes >> 3) - 1) * 4;
            g.st32(oldBegin, g.ld32(slot));
            g.st32(slot, oldBegin);
        }
    }
    const uint32_t newCap = mem + bytes;
    g.st32(vec + 4, newEnd);
    g.st32(vec + 8, newCap);
    g.st32(vec, mem);
    ret(ctx, newCap);
}
} // namespace fn_00109808

// ===== 0x109B60 MakeHeapPairs (was 00109b60_MakeHeapPairs.cpp) =====
// 0x109B60 MakeHeapPairs(first, last): std::make_heap of the 8-byte entries in [first, last), ordered by their first
// word (unsigned), as libstdc++ does it (__adjust_heap / __push_heap inlined). v0 is left as the original leaves it.
#include "ps2x_decomp.h"
namespace fn_00109b60 {
PS2X_DECOMP(0x109B60, MakeHeapPairs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0);
    const int32_t len = static_cast<int32_t>(arg(ctx, 1) - first) >> 3;
    if (len < 2)
        return ret(ctx, 1);
    auto at = [&](int32_t i) { return first + static_cast<uint32_t>(i) * 8; };
    auto key = [&](int32_t i) { return g.ld32(at(i)); };
    uint32_t v0 = 0;
    for (int32_t parent = (len - 2) / 2;; --parent)
    {
        const uint64_t value = g.ld64(at(parent));
        const uint32_t vkey = static_cast<uint32_t>(value);
        // __adjust_heap: move the hole down to a leaf, always taking the larger child
        int32_t hole = parent, child = 2 * parent + 2;
        while (child < len)
        {
            if (key(child) < key(child - 1))
                --child;
            g.st64(at(hole), g.ld64(at(child)));
            hole = child;
            child = 2 * (child + 1);
        }
        if (child == len)
        {
            g.st64(at(hole), g.ld64(at(child - 1)));
            hole = child - 1;
        }
        // __push_heap: back up while the parent is smaller than value
        for (int32_t up = (hole - 1) / 2; parent < hole && key(up) < vkey; up = (hole - 1) / 2)
        {
            g.st64(at(hole), g.ld64(at(up)));
            hole = up;
        }
        g.st64(at(hole), value);
        v0 = at(hole);
        if (parent == 0)
            break;
    }
    ret(ctx, v0);
}
} // namespace fn_00109b60

// ===== 0x109CE8 SortHeapPairs (was 00109ce8_SortHeapPairs.cpp) =====
// 0x109CE8 SortHeapPairs(first, last): std::sort_heap of the 8-byte entries in [first, last), ordered by their first
// word (unsigned): the heap MakeHeapPairs builds becomes sorted. Returns the last end it used (first + 8), or 1 for
// fewer than 2 entries.
#include "ps2x_decomp.h"
namespace fn_00109ce8 {
PS2X_DECOMP(0x109CE8, SortHeapPairs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0);
    uint32_t last = arg(ctx, 1);
    if (static_cast<int32_t>(last - first) >> 3 < 2)
        return ret(ctx, 1);
    auto at = [&](int32_t i) { return first + static_cast<uint32_t>(i) * 8; };
    auto key = [&](int32_t i) { return g.ld32(at(i)); };
    do
    {
        // pop_heap: the largest goes to the end, the old last entry is pushed back in from the top
        const int32_t len = static_cast<int32_t>(last - first - 8) >> 3;
        const uint64_t value = g.ld64(last - 8);
        const uint32_t vkey = static_cast<uint32_t>(value);
        g.st64(last - 8, g.ld64(first));
        last -= 8;
        int32_t hole = 0, child = 2;
        while (child < len)
        {
            if (key(child) < key(child - 1))
                --child;
            g.st64(at(hole), g.ld64(at(child)));
            hole = child;
            child = 2 * (child + 1);
        }
        if (child == len)
        {
            g.st64(at(hole), g.ld64(at(child - 1)));
            hole = child - 1;
        }
        for (int32_t up = (hole - 1) / 2; hole > 0 && key(up) < vkey; up = (hole - 1) / 2)
        {
            g.st64(at(hole), g.ld64(at(up)));
            hole = up;
        }
        g.st64(at(hole), value);
    } while (!(static_cast<int32_t>(last - first) >> 3 < 2));
    ret(ctx, last);
}
} // namespace fn_00109ce8

// ===== 0x109E78 PartialSortPairs (was 00109e78_PartialSortPairs.cpp) =====
// 0x109E78 PartialSortPairs(first, middle, last): std::partial_sort on 8-byte pairs keyed by their first
// word (unsigned): makes a heap of first .. middle (MakeHeapPairs (0x109B60)), swaps every later pair with a smaller
// key into the top and sifts it down (the adjust-heap and push-heap steps written out here), then sorts the heap
// (SortHeapPairs (0x109CE8)(first, middle)); returns what that returned
#include "ps2x_decomp.h"
namespace fn_00109e78 {
PS2X_DECOMP(0x109E78, PartialSortPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t firstWhole = reg64(ctx, 4), middleWhole = reg64(ctx, 5);
    const uint32_t first = arg(ctx, 0), middle = arg(ctx, 1), last = arg(ctx, 2);
    const Frame frame(ctx, 0x70);
    const uint32_t tmp = frame.at(0), value = frame.at(0x20);
    auto key = [&](int32_t i) { return g.ld32(first + static_cast<uint32_t>(i) * 8); };
    auto at = [&](int32_t i) { return first + static_cast<uint32_t>(i) * 8; };
    setReg64(ctx, 6, 0);
    setReg64(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x109B60u);
    const int32_t len = static_cast<int32_t>(middle - first) >> 3;
    if (static_cast<uint64_t>(sext(middle)) < static_cast<uint64_t>(sext(last)))
    {
        // registers the game leaves set for the last call
        setReg(ctx, 8, first);
        setReg(ctx, 10, middle - first);
    }
    uint32_t i = middle;
    for (; i < last; i += 8)
    {
        setReg(ctx, 9, i + 8);
        if (!(g.ld32(i) < g.ld32(first)))
            continue;
        g.stu64(tmp, g.ldu64(i));
        g.stu64(i, g.ldu64(first));
        g.stu64(frame.at(0x10), g.ldu64(tmp));
        // sift the hole at the top down to a leaf
        int32_t hole = 0, child = 2;
        while (child < len)
        {
            child -= key(child) < key(child - 1) ? 1 : 0;
            g.stu64(at(hole), g.ldu64(at(child)));
            hole = child;
            child = 2 * (hole + 1);
        }
        if (child == len)
        {
            g.stu64(at(hole), g.ldu64(at(child - 1)));
            hole = child - 1;
        }
        // then push the saved pair back up
        g.stu64(value, g.ldu64(frame.at(0x10)));
        int32_t parent = (hole - 1) / 2;
        while (hole > 0 && key(parent) < g.ld32(value))
        {
            g.stu64(at(hole), g.ldu64(at(parent)));
            hole = parent;
            parent = (hole - 1) / 2;
        }
        g.stu64(at(hole), g.ldu64(value));
    }
    setReg64(ctx, 4, firstWhole);
    setReg64(ctx, 5, middleWhole);
    call(rdram, ctx, runtime, 0x109CE8u);
    retVoid(ctx);
}
} // namespace fn_00109e78

// ===== 0x10A050 IntroSortPairs (was 0010a050_IntroSortPairs.cpp) =====
// 0x10A050 IntroSortPairs(first, last, unused, depth): the quicksort loop of std::sort on 8-byte pairs
// keyed by their first word (unsigned): while more than 16 pairs are left, partitions around the median of the
// first, middle and last keys, sorts the upper part by calling itself and goes on with the lower one; when depth
// runs out the rest is heap-sorted (PartialSortPairs (0x109E78)(first, last, last)); returns 1 (or what that
// returned)
#include "ps2x_decomp.h"
namespace fn_0010a050 {
PS2X_DECOMP(0x10A050, IntroSortPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t first = arg(ctx, 0);
    uint64_t lastWhole = reg64(ctx, 5);
    uint32_t depth = arg(ctx, 3);
    auto key = [&](uint32_t at) { return g.ld32(at); };
    const Frame frame(ctx, 0x60);
    const uint32_t pivotCopy = frame.at(0), swapTmp = frame.at(0x10);
    while (true)
    {
        uint32_t last = static_cast<uint32_t>(lastWhole);
        const int32_t span = static_cast<int32_t>(last - first);
        if ((span >> 3) < 0x11)
        {
            ret(ctx, 1);
            return;
        }
        if (depth == 0)
        {
            setReg64(ctx, 4, static_cast<uint64_t>(sext(first)));
            setReg64(ctx, 5, lastWhole);
            setReg64(ctx, 6, lastWhole);
            setReg64(ctx, 7, 0);
            call(rdram, ctx, runtime, 0x109E78u);
            retVoid(ctx);
            return;
        }
        --depth;
        const int32_t pairs = span >> 3;
        const uint32_t mid = first + static_cast<uint32_t>(pairs / 2) * 8;
        const uint32_t a = key(first), b = key(mid);
        uint32_t pivot;
        if (a < b)
        {
            const uint32_t c = key(last - 8);
            pivot = b < c ? mid : (a < c ? last - 8 : first);
        }
        else
        {
            const uint32_t c = key(last - 8);
            pivot = a < c ? first : (b < c ? last - 8 : mid);
        }
        // t0 keeps the game's candidate (the last pair unless the first or middle was picked by the final test)
        if (a < b)
            setReg(ctx, 8, b < key(last - 8) ? last - 8 : pivot);
        else
            setReg(ctx, 8, a < key(last - 8) ? last - 8 : pivot);
        g.stu64(pivotCopy, g.ldu64(pivot));
        uint32_t lo = first, hi = last;
        while (true)
        {
            const uint32_t pv = g.ld32(pivotCopy);
            hi -= 8;
            while (key(lo) < pv)
                lo += 8;
            while (pv < key(hi))
                hi -= 8;
            if (!(lo < hi))
                break;
            g.stu64(swapTmp, g.ldu64(lo));
            g.stu64(lo, g.ldu64(hi));
            g.stu64(hi, g.ldu64(swapTmp));
            lo += 8;
        }
        setReg64(ctx, 4, static_cast<uint64_t>(sext(lo)));
        setReg64(ctx, 5, lastWhole);
        setReg64(ctx, 6, 0);
        setReg64(ctx, 7, static_cast<uint64_t>(sext(depth)));
        call(rdram, ctx, runtime, 0x10A050u);
        lastWhole = static_cast<uint64_t>(sext(lo));
    }
}
} // namespace fn_0010a050

// ===== 0x10A208 SortPairsByKey (was 0010a208_SortPairsByKey.cpp) =====
// 0x10A208 SortPairsByKey(first, last): std::__insertion_sort of the 8-byte entries in [first, last) by their first
// word (unsigned). v0 is left as the original leaves it.
#include "ps2x_decomp.h"
namespace fn_0010a208 {
PS2X_DECOMP(0x10A208, SortPairsByKey, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0), last = arg(ctx, 1);
    if (first == last || first + 8 == last)
        return retVoid(ctx);
    uint32_t v0 = 0;
    for (uint32_t i = first + 8; i != last; i += 8)
    {
        const uint64_t val = g.ld64(i);
        const uint32_t key = static_cast<uint32_t>(val);
        if (key < g.ld32(first))
        {
            // move [first, i) up by one entry, then val goes first
            for (uint32_t from = i; from != first;)
            {
                from -= 8;
                g.st64(from + 8, g.ld64(from));
            }
            g.st64(first, val);
            v0 = 0;
        }
        else
        {
            uint32_t at = i;
            v0 = 0;
            while (key < g.ld32(at - 8))
            {
                g.st64(at, g.ld64(at - 8));
                at -= 8;
                v0 = g.ld32(at - 8);
            }
            g.st64(at, val);
        }
    }
    setReg(ctx, 2, v0);
    retVoid(ctx);
}
} // namespace fn_0010a208

// ===== 0x10A308 FindById8 (was 0010a308_FindById8.cpp) =====
// 0x10A308 FindById8(first, last, key): std::find over 8-byte entries in [first, last): the first whose +0 word equals
// key->+4. Returns it, or last.
#include "ps2x_decomp.h"
namespace fn_0010a308 {
PS2X_DECOMP(0x10A308, FindById8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0), last = arg(ctx, 1);
    const uint32_t want = g.ld32(arg(ctx, 2) + 4);
    uint32_t p = first;
    auto found = [&]()
    {
        if (p == first)
            setReg64(ctx, 2, reg64(ctx, 4)); // a0 untouched
        else
            setReg(ctx, 2, p);
        retVoid(ctx);
    };
    // the original is unrolled by 4: whole groups of 4 first, then the 0-3 left (any other count: none)
    for (int32_t groups = static_cast<int32_t>(last - first) >> 5; groups > 0; --groups)
        for (int i = 0; i < 4; ++i, p += 8)
            if (g.ld32(p) == want)
                return found();
    const int32_t rest = static_cast<int32_t>(last - p) >> 3;
    if (rest >= 1 && rest <= 3)
        for (int32_t i = 0; i < rest; ++i, p += 8)
            if (g.ld32(p) == want)
                return found();
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_0010a308

// ===== 0x10A3D8 FindByValue8 (was 0010a3d8_FindByValue8.cpp) =====
// 0x10A3D8 FindByValue8(first, last, key): std::find over 8-byte entries in [first, last): the first whose +4 word
// equals key->+4. Returns it, or last.
#include "ps2x_decomp.h"
namespace fn_0010a3d8 {
PS2X_DECOMP(0x10A3D8, FindByValue8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0), last = arg(ctx, 1);
    const uint32_t want = g.ld32(arg(ctx, 2) + 4);
    uint32_t p = first;
    auto found = [&]()
    {
        if (p == first)
            setReg64(ctx, 2, reg64(ctx, 4)); // a0 untouched
        else
            setReg(ctx, 2, p);
        retVoid(ctx);
    };
    // the original is unrolled by 4: whole groups of 4 first, then the 0-3 left (any other count: none)
    for (int32_t groups = static_cast<int32_t>(last - first) >> 5; groups > 0; --groups)
        for (int i = 0; i < 4; ++i, p += 8)
            if (g.ld32(p + 4) == want)
                return found();
    const int32_t rest = static_cast<int32_t>(last - p) >> 3;
    if (rest >= 1 && rest <= 3)
        for (int32_t i = 0; i < rest; ++i, p += 8)
            if (g.ld32(p + 4) == want)
                return found();
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_0010a3d8

// ===== 0x10A4A8 StaticInitMemoryRanges_10A4A8 (was 0010a4a8_StaticInitMemoryRanges_10A4A8.cpp) =====
// 0x10A4A8 StaticInitMemoryRanges_10A4A8(initialize, priority): the static constructor / destructor of two globals at
// 0x6B4290 and
// 0x6B42B0, each two vectors of 8-byte ranges (+0 and +0xC: begin, end, capacity) and two words +0x18, +0x1C.
// Only for priority 0xFFFF. Building, each is cleared, its first vector given room for 256 / 32 ranges
// (Malloc_3151C8, retried through the out-of-memory handler at 0x33828C) and its second for 64 / 16 (the second
// one's 0x80 bytes from the small-block free list 0x338290 + 0x3C, refilled by func_1095F0), then the range
// (0x5400, 0x1E0000) / (0x1E0000, 0x200000) is pushed (InsertAux_109808 when full); +0x1C = 0x1DAC00 / 0x20000.
// Destroying, the four vectors' blocks go back (Free_315218 over 0x80 bytes, else the free list for their size).
// v0 at the end is what the game leaves there.
#include "ps2x_decomp.h"
namespace fn_0010a4a8 {
PS2X_DECOMP(0x10A4A8, StaticInitMemoryRanges_10A4A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t initialize = arg(ctx, 0), priority = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t kFreeLists = 0x338290u, kFirst = 0x6B4290u, kSecond = 0x6B42B0u;
    const uint32_t range = frame.at(0x20), countAt = frame.at(0x30);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    // Malloc_3151C8, trying again after the out-of-memory handler (with none: the message, then exit)
    auto allocate = [&](uint32_t bytes) {
        uint32_t mem = call(rdram, ctx, runtime, 0x3151C8u, {bytes});
        while (mem == 0)
        {
            uint32_t handler = g.ld32(0x33828Cu);
            setReg(ctx, 4, 0x681878u);
            if (handler == 0)
            {
                const uint32_t os = call(rdram, ctx, runtime, 0x299248u, {0x681878u, 0x689CA8u}); // "out of memory"
                call(rdram, ctx, runtime, 0x299850u, {os});
                handler = call(rdram, ctx, runtime, 0x1F6980u, {1});
            }
            setReg(ctx, 2, handler);
            call(rdram, ctx, runtime, handler);
            mem = call(rdram, ctx, runtime, 0x3151C8u, {bytes});
        }
        return mem;
    };
    // a vector's block given back: Free_315218 over 0x80 bytes, else onto the free list for its size; answers v0
    auto release = [&](uint32_t vec) {
        const uint32_t begin = g.ld32(vec);
        const int32_t count = static_cast<int32_t>(g.ld32(vec + 8) - begin) >> 3;
        if (count == 0)
            return 0u;
        const uint32_t bytes = static_cast<uint32_t>(count) << 3;
        if (bytes > 0x80)
            return call(rdram, ctx, runtime, 0x315218u, {begin});
        const uint32_t slot = kFreeLists + ((bytes >> 3) - 1) * 4;
        g.st32(begin, g.ld32(slot));
        g.st32(slot, begin);
        return slot;
    };
    // the items moved to a new block (none where it is 0)
    auto moveItems = [&](uint32_t from, uint32_t end, uint32_t to) {
        for (; from != end; from += 8, to += 8)
            if (to != 0)
                g.stu64(to, g.ldu64(from));
    };
    auto pushBack = [&](uint32_t vec, uint32_t low, uint32_t high) {
        g.st32(range, low);
        g.st32(range + 4, high);
        const uint32_t end = g.ld32(vec + 4);
        if (end != g.ld32(vec + 8))
        {
            if (end != 0)
                g.stu64(end, g.ldu64(range));
            g.st32(vec + 4, g.ld32(vec + 4) + 8);
        }
        else
            call(rdram, ctx, runtime, 0x109808u, {vec, end, range});
    };
    // a cleared vector given room for `count` ranges from Malloc (it was empty, so nothing moves)
    auto reserveEmpty = [&](uint32_t vec, uint32_t count) {
        const uint32_t mem = allocate(count * 8);
        release(vec);
        g.st32(vec + 8, mem + count * 8);
        g.st32(vec + 4, mem);
        g.st32(vec, mem);
    };

    if (initialize == 0)
    {
        // destroying: the blocks of both globals' vectors go back, the second global's first
        release(kSecond + 0xC);
        release(kSecond);
        release(kFirst + 0xC);
        setReg(ctx, 2, release(kFirst));
        retVoid(ctx);
        return;
    }

    // the first global
    g.st32(kFirst, 0);
    g.st32(kFirst + 4, 0);
    g.st32(kFirst + 0x14, 0);
    g.st32(kFirst + 8, 0);
    g.st32(kFirst + 0xC, 0);
    g.st32(kFirst + 0x10, 0);
    reserveEmpty(kFirst, 256);
    {
        const uint32_t vec = kFirst + 0xC, begin = g.ld32(vec);
        if (static_cast<uint32_t>(static_cast<int32_t>(g.ld32(vec + 8) - begin) >> 3) < 0x40) // room for under 64
        {
            const uint32_t end = g.ld32(vec + 4);
            const int32_t size = static_cast<int32_t>(end - begin) >> 3;
            const uint32_t mem = allocate(0x200);
            moveItems(begin, end, mem);
            release(vec);
            g.st32(vec + 8, mem + 0x200);
            g.st32(vec + 4, mem + (static_cast<uint32_t>(size) << 3));
            g.st32(vec, mem);
        }
        pushBack(vec, 0x5400, 0x1E0000);
    }

    // the second global
    g.st32(kFirst + 0x1C, 0x1DAC00);
    g.st32(kSecond, 0);
    g.st32(kSecond + 0x14, 0);
    g.st32(kFirst + 0x18, 0);
    g.st32(kSecond + 4, 0);
    g.st32(kSecond + 8, 0);
    g.st32(kSecond + 0xC, 0);
    g.st32(kSecond + 0x10, 0);
    reserveEmpty(kSecond, 32);
    {
        const uint32_t vec = kSecond + 0xC, begin = g.ld32(vec);
        if (static_cast<uint32_t>(static_cast<int32_t>(g.ld32(vec + 8) - begin) >> 3) < 0x10) // room for under 16
        {
            const uint32_t end = g.ld32(vec + 4);
            const int32_t size = static_cast<int32_t>(end - begin) >> 3;
            // 0x80 bytes: the head of the free list for that size, or a new chunk of 0x80-byte blocks
            const uint32_t slot = kFreeLists + 0x3C;
            uint32_t mem = g.ld32(slot);
            if (mem != 0)
                g.st32(slot, g.ld32(mem));
            else
            {
                g.st32(countAt, 20);
                const uint32_t chunk = call(rdram, ctx, runtime, 0x1095F0u, {0x80, countAt});
                const uint32_t got = g.ld32(countAt);
                if (got != 1)
                {
                    // the first block is ours; the rest are chained into the free list
                    uint32_t at = chunk + 0x80;
                    g.st32(slot, at);
                    if (got - 1 == 1)
                        g.st32(chunk + 0x80, 0);
                    else
                    {
                        uint32_t next = chunk + 0x100;
                        uint32_t n = 1;
                        do
                        {
                            g.st32(at, next);
                            ++n;
                            at = next;
                            next = at + 0x80;
                        } while (g.ld32(countAt) - 1 != n);
                        g.st32(at, 0);
                    }
                }
                mem = chunk;
            }
            moveItems(begin, end, mem);
            release(vec);
            g.st32(vec + 8, mem + 0x80);
            g.st32(vec + 4, mem + (static_cast<uint32_t>(size) << 3));
            g.st32(vec, mem);
        }
        pushBack(vec, 0x1E0000, 0x200000);
    }
    g.st32(kSecond + 0x18, 0);
    g.st32(kSecond + 0x1C, 0x20000);
    ret(ctx, 0x20000);
}
} // namespace fn_0010a4a8

// ===== 0x10ADB8 SetGlobal338288_10ADB8 (was 0010adb8_SetGlobal338288_10ADB8.cpp) =====
// 0x10ADB8 SetGlobal338288_10ADB8(value): the word at 0x338288 = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"
namespace fn_0010adb8 {
PS2X_DECOMP(0x10ADB8, SetGlobal338288_10ADB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338288u, value);
    ret(ctx, 0x340000u);
}
} // namespace fn_0010adb8

// ===== 0x10ADC8 SumOfTwoSpans_10ADC8 (was 0010adc8_SumOfTwoSpans_10ADC8.cpp) =====
// 0x10ADC8 SumOfTwoSpans_10ADC8(): (end - start) of the span at 0x6B42A8 plus (end - start) of the span at
// 0x6B42C8 (each a pair of words start, end)
#include "ps2x_decomp.h"
namespace fn_0010adc8 {
PS2X_DECOMP(0x10ADC8, SumOfTwoSpans_10ADC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t start1 = g.ld32(0x6B42A8u), end1 = g.ld32(0x6B42ACu);
    const uint32_t start2 = g.ld32(0x6B42C8u), end2 = g.ld32(0x6B42CCu);
    ret(ctx, (end1 - start1) + (end2 - start2));
}
} // namespace fn_0010adc8

// ===== 0x10ADF8 Call2ED828Ex_10ADF8 (was 0010adf8_Call2ED828Ex_10ADF8.cpp) =====
// 0x10ADF8 Call2ED828Ex_10ADF8(): *0x6B4280 = 0x108A40, then *0x6B4284 = 0x108EB8, then *0x6B4288 = 0x10ADC8, then
// 0x2ED828(0x6B4280, 0x108EB8, 0x10ADC8); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010adf8 {
PS2X_DECOMP(0x10ADF8, Call2ED828Ex_10ADF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B4280u, 0x108A40u);
    g.st32(0x6B4284u, 0x108EB8u);
    g.st32(0x6B4288u, 0x10ADC8u);
    call(rdram, ctx, runtime, 0x2ED828u, {0x6B4280u, 0x108EB8u, 0x10ADC8u});
    retVoid(ctx);
}
} // namespace fn_0010adf8

// ===== 0x10AE40 SortPairsInsertion (was 0010ae40_SortPairsInsertion.cpp) =====
// 0x10AE40 SortPairsInsertion(begin, end): 8-byte pairs ordered by their first word (unsigned): fewer than 17
// are left to SortPairsByKey (0x10A208)(begin, end); else that sorts the first 16 and the rest go in one by one,
// moving bigger ones up (the walk down has no lower bound, as in the game); returns what the last step leaves
#include "ps2x_decomp.h"
namespace fn_0010ae40 {
PS2X_DECOMP(0x10AE40, SortPairsInsertion, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t begin = arg(ctx, 0);
    const uint64_t endWhole = reg64(ctx, 5);
    const uint32_t end = arg(ctx, 1);
    if (static_cast<int32_t>(end - begin) >> 3 < 17)
    {
        call(rdram, ctx, runtime, 0x10A208u);
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x10A208u, {begin, begin + 0x80u});
    uint32_t p = begin + 0x80u;
    if (sext(p) == endWhole)
    {
        retVoid(ctx);
        return;
    }
    uint32_t v0 = 0;
    do
    {
        const uint64_t moving = g.ldu64(p);
        const uint32_t key = static_cast<uint32_t>(moving);
        uint32_t q = p;
        v0 = 0;
        while (key < g.ld32(q - 8))
        {
            g.stu64(q, g.ldu64(q - 8));
            q -= 8;
            v0 = g.ld32(q - 8);
        }
        g.stu64(q, moving);
        p += 8;
    } while (sext(p) != endWhole);
    ret(ctx, v0);
}
} // namespace fn_0010ae40
