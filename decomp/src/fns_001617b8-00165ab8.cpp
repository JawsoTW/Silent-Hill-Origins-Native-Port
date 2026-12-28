// Hand-written game functions 0x1617B8 to 0x165AB8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1617B8 Destruct_1617B8
//   0x1618A0 OnEvent1618A0
//   0x161948 SumOverList338650
//   0x1619A8 Construct_1619A8
//   0x161A80 Destruct_161A80
//   0x161AF0 HandleMessage_161AF0
//   0x161B50 StepColourFade
//   0x161CC0 DestroyStatics_161CC0
//   0x161CE0 StaticDestructors_161CE0
//   0x161D00 ReadEffects_161D00
//   0x161EE8 FileStatics_161EE8
//   0x161F60 New161FA8_161F60
//   0x161FA8 Construct_161FA8
//   0x162040 Destruct_162040
//   0x162088 CallDoNothing_162088
//   0x1620A8 GetTable338658Entry44
//   0x1620D0 StaticConstructors_1620D0
//   0x1620F0 StaticDestructors_1620F0
//   0x162110 ReadRecords_162110
//   0x1622A8 FileStatics_1622A8
//   0x162320 New162368_162320
//   0x162368 Construct_162368
//   0x162460 Destroy_162460
//   0x1624D0 CallDoNothing_1624D0
//   0x1624F0 StaticConstructors_1624F0
//   0x162510 StaticDestructors_162510
//   0x162530 Construct_162530
//   0x162710 ReadRecords_162710
//   0x162928 StepDriftAndSparks
//   0x162AD0 FileStatics_162AD0
//   0x162B48 New162530_162B48
//   0x162B90 Destruct_162B90
//   0x162C68 OnEvent162C68
//   0x162CE8 LookUp693B90_162CE8
//   0x162D20 StaticConstructors_162D20
//   0x162D40 StaticDestructors_162D40
//   0x162D60 Create_162D60
//   0x162E78 FindSameEntry2C
//   0x162F50 ForgetKey16
//   0x163040 ParseColourSets_163040
//   0x163568 AddColourSet_163568
//   0x163890 AddSfx_163890
//   0x163B38 BuildSceneNodes_163B38
//   0x164248 Remove_164248
//   0x1643D8 GetNodeMatrix_1643D8
//   0x164728 UpdateNode_164728
//   0x164B70 UpdateSlots_164B70
//   0x164CA0 OrientFrames_164CA0
//   0x164EC0 FileStatics_164EC0
//   0x164F28 EaseInOut
//   0x164FF8 Destruct_164FF8
//   0x165090 HandleSlotMessage_165090
//   0x165188 CloseSlots_165188
//   0x165290 FindHookedPlugin_165290
//   0x1653C8 AddSlot16
//   0x165478 AllocSlot2C
//   0x1654F8 LoadByName_1654F8
//   0x165588 CopyClumpData_165588
//   0x1656B8 FreeIfNotFound_1656B8
//   0x165718 SetSlotByte
//   0x165730 GetCurrentSlotByte
//   0x165748 GetSlotByte
//   0x165760 AnyByteSet24
//   0x1657A8 GetByte24_1657A8
//   0x1657B0 CallFindByKey16Ex_1657B0
//   0x1657E0 SetField28_1657E0
//   0x1657E8 IsActiveFlag34
//   0x165828 GetCurrentSlotByte6
//   0x165850 GetField4IfField0
//   0x165870 GetField24_165870
//   0x165878 OrHalf34
//   0x165888 Copy40FromItem4
//   0x165898 CopyMatrix_165898
//   0x165928 GetMatrix_165928
//   0x165AB8 StartOrGetList_165AB8

// ===== 0x1617B8 Destruct_1617B8 (was 001617b8_Destruct_1617B8.cpp) =====
// 0x1617B8 Destruct_1617B8(obj, flags): puts back the vtables 0x693660 (+0x3C) and 0x693680 (+0x34), releases the
// links +0x48 and +0x50 from the list +0x38 (ReleaseRef (0x1FEC30), func_1FEB08 (0x1FEB08)), rebuilds the list at the
// word 0x338650 (next at +0x6C) without obj (the others end up in reverse order), destroys the links
// (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2), +0x50 first) and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_001617b8 {
PS2X_DECOMP(0x1617B8, Destruct_1617B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    const uint32_t links = obj + 0x38, first = obj + 0x48, second = obj + 0x50, kHead = 0x338650u;
    g.st32(obj + 0x3C, 0x693660u);
    g.st32(obj + 0x34, 0x693680u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    uint32_t node = g.ld32(kHead);
    g.st32(kHead, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0x6C);
        if (sext(node) != objWhole)
        {
            g.st32(node + 0x6C, g.ld32(kHead));
            g.st32(kHead, node);
        }
        node = next;
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_001617b8

// ===== 0x1618A0 OnEvent1618A0 (was 001618a0_OnEvent1618A0.cpp) =====
// 0x1618A0 OnEvent1618A0(obj, ev): DoNothing_13C2F0 (0x13C2F0) first (the arguments as they came); when
// *ev is obj->+0x48 and the state obj->+0x64 is 0: state 1 and obj->+0x68 = 0; then unless *ev is obj->+0x50
// (returns that word): state 2 becomes 3 with obj->+0x68 = 1.0, state 1 becomes 3 (returns 3), else returns 1
#include "ps2x_decomp.h"
namespace fn_001618a0 {
PS2X_DECOMP(0x1618A0, OnEvent1618A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ev = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(ev) == g.ld32(obj + 0x48) && g.ld32(obj + 0x64) == 0)
    {
        g.st32(obj + 0x68, 0);
        g.st32(obj + 0x64, 1);
    }
    const uint32_t other = g.ld32(obj + 0x50);
    if (g.ld32(ev) != other)
    {
        ret(ctx, other);
        return;
    }
    if (g.ld32(obj + 0x64) == 2)
    {
        g.st32(obj + 0x64, 3);
        g.stf(obj + 0x68, 1.0f);
        ctx->f[0] = 1.0f;
    }
    if (g.ld32(obj + 0x64) != 1)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(obj + 0x64, 3);
    ret(ctx, 3);
}
} // namespace fn_001618a0

// ===== 0x161948 SumOverList338650 (was 00161948_SumOverList338650.cpp) =====
// 0x161948 SumOverList338650(x f12): walks the list at the word 0x338650 (next at +0x6C) and adds up
// func_160ED0 (0x160ED0)(node, x) for every node; f0 = the sum (0 for an empty list)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00161948 {
PS2X_DECOMP(0x161948, SumOverList338650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const float x = farg(ctx, 0);
    float sum = 0.0f;
    setReg(ctx, 2, 0x340000u);
    for (uint32_t node = g.ld32(0x338650u); node != 0;)
    {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x160ED0u, {node});
        node = g.ld32(node + 0x6C);
        sum = add_s(sum, ctx->f[0]);
    }
    ctx->f[0] = sum;
    retVoid(ctx);
}
} // namespace fn_00161948

// ===== 0x1619A8 Construct_1619A8 (was 001619a8_Construct_1619A8.cpp) =====
// 0x1619A8 Construct_1619A8(obj): a fresh object {1, vtable 0x693640, 0, 0, twelve zero bytes +0x10..+0x1B} that
// joins the lists 0x6F8880 and 0x6F8898 (priority 0x8000) and 0x6F8918 (priority 5) through Call1FECD8IfNot701A70
// (0x1FF260)(obj, list, 0, priority) and takes the current video mode's info at +0x1C (RwEngineGetVideoModeInfo
// (0x225908)(obj + 0x1C, RwEngineGetCurrentVideoMode (0x225950)())). Returns obj.
#include "ps2x_decomp.h"
namespace fn_001619a8 {
PS2X_DECOMP(0x1619A8, Construct_1619A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    for (uint32_t off = 0x10; off < 0x1C; ++off)
        g.st8(obj + off, 0);
    g.st32(obj, 1);
    g.st32(obj + 4, 0x693640u);
    const struct { uint32_t list, priority; } joins[] = {{0x6F8880u, 0x8000}, {0x6F8898u, 0x8000}, {0x6F8918u, 5}};
    for (const auto &join : joins)
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, join.list);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, join.priority);
        call(rdram, ctx, runtime, 0x1FF260u);
    }
    call(rdram, ctx, runtime, 0x225950u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg(ctx, 4, obj + 0x1C);
    call(rdram, ctx, runtime, 0x225908u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_001619a8

// ===== 0x161A80 Destruct_161A80 (was 00161a80_Destruct_161A80.cpp) =====
// 0x161A80 Destruct_161A80(obj, flags): vtable +4 = 0x693640, takes obj off the lists 0x6F8880, 0x6F8898 and
// 0x6F8918 (func_1FEC30 (0x1FEC30)(obj, list) each), then the base func_1FF188 (0x1FF188)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00161a80 {
PS2X_DECOMP(0x161A80, Destruct_161A80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x693640u);
    for (const uint32_t list : {0x6F8880u, 0x6F8898u, 0x6F8918u})
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, list);
        call(rdram, ctx, runtime, 0x1FEC30u);
    }
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_00161a80

// ===== 0x161AF0 HandleMessage_161AF0 (was 00161af0_HandleMessage_161AF0.cpp) =====
// 0x161AF0 HandleMessage_161AF0(obj, msg): when msg->+0 is the word at 0x6F8880 or 0x6F8898,
// func_161B50 (0x161B50)(obj, msg) with the float at msg->+4->+8; when it is the word at 0x6F8918, func_161010
// (0x161010)(obj, msg)
#include "ps2x_decomp.h"
namespace fn_00161af0 {
PS2X_DECOMP(0x161AF0, HandleMessage_161AF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t msg = arg(ctx, 1), id = g.ld32(msg);
    setReg(ctx, 6, id);
    if (id == g.ld32(0x6F8880u) || id == g.ld32(0x6F8898u))
    {
        setReg(ctx, 2, g.ld32(msg + 4));
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        call(rdram, ctx, runtime, 0x161B50u);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6F8918u))
        call(rdram, ctx, runtime, 0x161010u);
    retVoid(ctx);
}
} // namespace fn_00161af0

// ===== 0x161B50 StepColourFade (was 00161b50_StepColourFade.cpp) =====
// 0x161B50 StepColourFade(fade, dt f12): fade = {+8 length, +0xC time, +0x10 start RGBA bytes, +0x14
// current, +0x18 end}: nothing while the length is not above 0 (returns 0); time += dt; past the length: current =
// end, time and length = 0 (returns those 4 bytes as a word); else each current byte = start + (int)(time / length *
// (end - start)), returning the first of those steps (f0 = the last float it worked out)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00161b50 {
PS2X_DECOMP(0x161B50, StepColourFade, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fade = arg(ctx, 0);
    const float len = g.ldf(fade + 8);
    if (!setCC(ctx, FPU_C_LT_S(0.0f, len)))
    {
        ret(ctx, 0);
        return;
    }
    const float time = FPU_ADD_S(g.ldf(fade + 0xC), farg(ctx, 0));
    const bool done = setCC(ctx, FPU_C_LT_S(len, time));
    g.stf(fade + 0xC, time);
    if (done)
    {
        const uint32_t end = g.ldu32(fade + 0x18);
        g.stu32(fade + 0x14, end);
        g.stf(fade + 0xC, 0.0f);
        g.stf(fade + 8, 0.0f);
        ctx->f[0] = time;
        ret(ctx, end);
        return;
    }
    const float t = FPU_DIV_S(time, len);
    auto byteF = [&](uint32_t off) { return FPU_CVT_S_W(static_cast<uint32_t>(g.ld8(fade + off))); };
    const float dr = FPU_SUB_S(byteF(0x18), byteF(0x10)), dg = FPU_SUB_S(byteF(0x19), byteF(0x11));
    const float da = FPU_SUB_S(byteF(0x1B), byteF(0x13)), db = FPU_SUB_S(byteF(0x1A), byteF(0x12));
    const float sr = FPU_MUL_S(t, dr), sg = FPU_MUL_S(t, dg), sa = FPU_MUL_S(t, da), sb = FPU_MUL_S(t, db);
    const int32_t ir = cvtWS(sr), ig = cvtWS(sg), ib = cvtWS(sb), ia = cvtWS(sa);
    const uint8_t r0 = g.ld8(fade + 0x10), g0 = g.ld8(fade + 0x11), b0 = g.ld8(fade + 0x12), a0 = g.ld8(fade + 0x13);
    g.st8(fade + 0x14, static_cast<uint8_t>(r0 + ir));
    g.st8(fade + 0x15, static_cast<uint8_t>(g0 + ig));
    g.st8(fade + 0x16, static_cast<uint8_t>(b0 + ib));
    g.st8(fade + 0x17, static_cast<uint8_t>(a0 + ia));
    ctx->f[0] = sa;
    ret(ctx, static_cast<uint32_t>(ir));
}
} // namespace fn_00161b50

// ===== 0x161CC0 DestroyStatics_161CC0 (was 00161cc0_DestroyStatics_161CC0.cpp) =====
// 0x161CC0 DestroyStatics_161CC0(): the file's static destructor (called from the .dtors list): FileStatics_161368(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"
namespace fn_00161cc0 {
PS2X_DECOMP(0x161CC0, DestroyStatics_161CC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x161368u, {}); // FileStatics_161368(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_00161cc0

// ===== 0x161CE0 StaticDestructors_161CE0 (was 00161ce0_StaticDestructors_161CE0.cpp) =====
// 0x161CE0 StaticDestructors_161CE0(): runs the static destructors of one source file: func_161368 (0x161368)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00161ce0 {
PS2X_DECOMP(0x161CE0, StaticDestructors_161CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x161368u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00161ce0

// ===== 0x161D00 ReadEffects_161D00 (was 00161d00_ReadEffects_161D00.cpp) =====
// 0x161D00 ReadEffects_161D00(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x701A68)) and walks its records {size, type, data...} until a
// size of 0: for type 0 it loads the named effect (LoadByName_1654F8 (0x1654F8)(the word 0x338668, data)) and, when
// it has a kind name (+0x660 set, the name at +0x664), finds it among "Generic_Hit", "Generic_Block", "Player_Hit",
// "Player_Block", "Chain_Impact", "Head_Button", "Blood_Spot", "Blood_Pool" (0x6937B0 + 0x10 * k, strcmp
// (0x31287C)) and keeps the effect's +0x40 in obj+0x44 + 4 * k. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00161d00 {
PS2X_DECOMP(0x161D00, ReadEffects_161D00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0xB0);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t effect = call(rdram, ctx, runtime, 0x1654F8u, {g.ld32(0x338668u), record + 8});
            if (effect != 0 && g.ld32(effect + 0x660) != 0)
            {
                uint32_t kind = 8;
                for (uint32_t k = 0; k < 8; ++k)
                    if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(effect + 0x664), 0x6937B0u + 0x10 * k}) == 0)
                    {
                        kind = k;
                        break;
                    }
                if (kind != 8)
                    g.st32(obj + 0x44 + 4 * kind, g.ld32(effect + 0x40));
            }
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00161d00

// ===== 0x161EE8 FileStatics_161EE8 (was 00161ee8_FileStatics_161EE8.cpp) =====
// 0x161EE8 FileStatics_161EE8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF5A8 = func_1FC9A8 (0x1FC9A8)(0x693898) and the
// pool
// at 0x6BF5B0 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x693898, New161FA8_161F60 (0x161F60), 0x64));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00161ee8 {
PS2X_DECOMP(0x161EE8, FileStatics_161EE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF5A8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693898u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF5B0u, 0x693898u, 0x161F60u, 0x64});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF5B0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00161ee8

// ===== 0x161F60 New161FA8_161F60 (was 00161f60_New161FA8_161F60.cpp) =====
// 0x161F60 New161FA8_161F60(owner): allocates 0x64 bytes (func_2023C0 (0x2023C0)(0x64, 2)),
// constructs it with func_161FA8 (0x161FA8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00161f60 {
PS2X_DECOMP(0x161F60, New161FA8_161F60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x64, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x161FA8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00161f60

// ===== 0x161FA8 Construct_161FA8 (was 00161fa8_Construct_161FA8.cpp) =====
// 0x161FA8 Construct_161FA8(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x693830 and
// +0x34 = 0x693850, the word 0x338658 = obj (the one instance), the 8 words +0x44 .. +0x60 cleared (memset
// (0x3124F4)(p, 0, 4) and then 0 each); returns obj
#include "ps2x_decomp.h"
namespace fn_00161fa8 {
PS2X_DECOMP(0x161FA8, Construct_161FA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x693830u);
    g.st32(obj + 0x34, 0x693850u);
    g.st32(0x338658u, obj);
    for (uint32_t p = obj + 0x44; p != obj + 0x64; p += 4)
    {
        call(rdram, ctx, runtime, 0x3124F4u, {p, 0, 4});
        g.st32(p, 0);
    }
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00161fa8

// ===== 0x162040 Destruct_162040 (was 00162040_Destruct_162040.cpp) =====
// 0x162040 Destruct_162040(obj, ...): obj->+0x34 = 0x693850 and obj->+0x3C = 0x693830 (its vtables); the
// pointer at 0x338658 is cleared when it is obj; then func_13C210 (0x13C210) with the same arguments (the base
// class);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00162040 {
PS2X_DECOMP(0x162040, Destruct_162040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    g.st32(static_cast<uint32_t>(obj) + 0x34, 0x693850u);
    g.st32(static_cast<uint32_t>(obj) + 0x3C, 0x693830u);
    setReg(ctx, 3, 0x340000u);
    const uint32_t current = g.ld32(0x338658u);
    setReg(ctx, 2, current);
    if (sext(current) == obj)
        g.st32(0x338658u, 0);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00162040

// ===== 0x162088 CallDoNothing_162088 (was 00162088_CallDoNothing_162088.cpp) =====
// 0x162088 CallDoNothing_162088(): DoNothing_13C2F0 (0x13C2F0)(); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00162088 {
PS2X_DECOMP(0x162088, CallDoNothing_162088, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13C2F0u);
    retVoid(ctx);
}
} // namespace fn_00162088

// ===== 0x1620A8 GetTable338658Entry44 (was 001620a8_GetTable338658Entry44.cpp) =====
// 0x1620A8 GetTable338658Entry44(i): word i at +0x44 of the table pointed to by 0x338658, or 0 when there is none.
#include "ps2x_decomp.h"
namespace fn_001620a8 {
PS2X_DECOMP(0x1620A8, GetTable338658Entry44, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = g.ld32(0x338658u);
    ret(ctx, t == 0 ? 0 : g.ld32(t + (arg(ctx, 0) << 2) + 0x44));
}
} // namespace fn_001620a8

// ===== 0x1620D0 StaticConstructors_1620D0 (was 001620d0_StaticConstructors_1620D0.cpp) =====
// 0x1620D0 StaticConstructors_1620D0(): runs the static constructors of one source file: func_161EE8 (0x161EE8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001620d0 {
PS2X_DECOMP(0x1620D0, StaticConstructors_1620D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x161EE8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001620d0

// ===== 0x1620F0 StaticDestructors_1620F0 (was 001620f0_StaticDestructors_1620F0.cpp) =====
// 0x1620F0 StaticDestructors_1620F0(): runs the static destructors of one source file: func_161EE8 (0x161EE8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001620f0 {
PS2X_DECOMP(0x1620F0, StaticDestructors_1620F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x161EE8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001620f0

// ===== 0x162110 ReadRecords_162110 (was 00162110_ReadRecords_162110.cpp) =====
// 0x162110 ReadRecords_162110(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF5B8)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6938B0): type 0 keeps "data word set" in obj+0x4C, types 1-13 copy the data float to
// obj+0x50 / +0x54 / +0x58 / +0x5C / +0x60 / +0x84 / +0x88 / +0x8C / +0x90 / +0x74 / +0x78 / +0x7C / +0x80. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
namespace fn_00162110 {
PS2X_DECOMP(0x162110, ReadRecords_162110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    static const uint32_t kFloatField[13] = {0x50, 0x54, 0x58, 0x5C, 0x60, 0x84, 0x88,
                                             0x8C, 0x90, 0x74, 0x78, 0x7C, 0x80};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF5B8u));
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
            g.st32(obj + 0x4C, g.ld32(record + 8) != 0 ? 1u : 0u);
        else if (type < 14)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloatField[type - 1], ctx->f[0]);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00162110

// ===== 0x1622A8 FileStatics_1622A8 (was 001622a8_FileStatics_1622A8.cpp) =====
// 0x1622A8 FileStatics_1622A8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF5B8 = func_1FC9A8 (0x1FC9A8)(0x693950) and the
// pool
// at 0x6BF5C0 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x693950, New162368_162320 (0x162320), 0x94));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_001622a8 {
PS2X_DECOMP(0x1622A8, FileStatics_1622A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF5B8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693950u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF5C0u, 0x693950u, 0x162320u, 0x94});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF5C0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001622a8

// ===== 0x162320 New162368_162320 (was 00162320_New162368_162320.cpp) =====
// 0x162320 New162368_162320(owner): allocates 0x94 bytes (func_2023C0 (0x2023C0)(0x94, 2)),
// constructs it with func_162368 (0x162368)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00162320 {
PS2X_DECOMP(0x162320, New162368_162320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x94, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x162368u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00162320

// ===== 0x162368 Construct_162368 (was 00162368_Construct_162368.cpp) =====
// 0x162368 Construct_162368(obj): the base Construct_13C168 (0x13C168)(obj) and member ReturnArg0_1E4928 (0x1E4928)
// (obj + 0x44), the vtables 0x6938E8 (+0x3C) and 0x693908 (+0x34), the float settings +0x50 = 0.78, +0x74..+0x80 =
// 1.5, 2, 2.5, 3 and +0x84..+0x90 = -0.03, 0.02, -0.01, 0.03, the words +0x4C and +0x54..+0x70 cleared, and the global
// 0x33865C = obj. Returns obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00162368 {
PS2X_DECOMP(0x162368, Construct_162368, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x20);
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x1E4928u, {obj + 0x44});
    // The game builds the constants in f0-f8 and leaves them there.
    const struct { int fr; uint32_t off, bits; } kSettings[] = {
        {8, 0x50, 0x3F47AE14u}, {7, 0x74, 0x3FC00000u}, {6, 0x78, 0x40000000u}, {5, 0x7C, 0x40200000u},
        {0, 0x80, 0x40400000u}, {1, 0x84, 0xBCF5C28Fu}, {2, 0x88, 0x3CA3D70Au}, {3, 0x8C, 0xBC23D70Au},
        {4, 0x90, 0x3CF5C28Fu}};
    g.st32(obj + 0x3C, 0x6938E8u);
    g.st32(obj + 0x34, 0x693908u);
    for (const auto &setting : kSettings)
    {
        ctx->f[setting.fr] = fbits(setting.bits);
        g.st32(obj + setting.off, setting.bits);
    }
    g.st32(obj + 0x4C, 0);
    for (uint32_t off = 0x54; off <= 0x70; off += 4)
        g.st32(obj + off, 0);
    g.st32(0x33865Cu, obj);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00162368

// ===== 0x162460 Destroy_162460 (was 00162460_Destroy_162460.cpp) =====
// 0x162460 Destroy_162460(obj, flags): a destructor: vtables +0x3C = 0x6938E8 and +0x34 = 0x693908; clears the
// word at 0x33865C when it points to obj; func_1E4930 (0x1E4930)(obj + 0x44, 0); then the base destructor func_13C210
// (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00162460 {
PS2X_DECOMP(0x162460, Destroy_162460, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6938E8u);
    g.st32(o + 0x34, 0x693908u);
    if (sext(g.ld32(0x33865Cu)) == obj)
        g.st32(0x33865Cu, 0);
    call(rdram, ctx, runtime, 0x1E4930u, {o + 0x44, 0});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00162460

// ===== 0x1624D0 CallDoNothing_1624D0 (was 001624d0_CallDoNothing_1624D0.cpp) =====
// 0x1624D0 CallDoNothing_1624D0(): DoNothing_13C2F0 (0x13C2F0)(); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001624d0 {
PS2X_DECOMP(0x1624D0, CallDoNothing_1624D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13C2F0u);
    retVoid(ctx);
}
} // namespace fn_001624d0

// ===== 0x1624F0 StaticConstructors_1624F0 (was 001624f0_StaticConstructors_1624F0.cpp) =====
// 0x1624F0 StaticConstructors_1624F0(): runs the static constructors of one source file: func_1622A8 (0x1622A8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001624f0 {
PS2X_DECOMP(0x1624F0, StaticConstructors_1624F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1622A8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001624f0

// ===== 0x162510 StaticDestructors_162510 (was 00162510_StaticDestructors_162510.cpp) =====
// 0x162510 StaticDestructors_162510(): runs the static destructors of one source file: func_1622A8 (0x1622A8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00162510 {
PS2X_DECOMP(0x162510, StaticDestructors_162510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1622A8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00162510

// ===== 0x162530 Construct_162530 (was 00162530_Construct_162530.cpp) =====
// 0x162530 Construct_162530(obj): Construct_13C168 (0x13C168)(obj), sets the vtables obj+0x34 = 0x693BC8 and +0x3C =
// 0x693BA8, clears the refs +0x1D2C / +0x1D34 (ClearRef (0x1FEF98)), takes the ref 0x6F8880 into obj+0x38
// (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, 0x6F8880, 0, 0x8000)), keeps obj in the word 0x338660, sets the tuning
// floats +0x1D08 ... +0x1D24 (0.5, 1.6, 20, 10, 0.6, 0.15, 30, 0.4) and clears a few words, fills 600 random points
// at +0x44 (12 bytes each, rand (0x316030) * 2^-31 per coordinate), clears the eight words +0x1D00 - 0x14 * k, sets
// +0x1D98 = -1.0, clears +0x1D04 / +0x1D94 / +0x1D9C, zeroes both refs (SetWord (0x1FEFE0)(ref, 0)) and sets +0x1D28.
// v0 = obj.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00162530 {
PS2X_DECOMP(0x162530, Construct_162530, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    static const uint32_t kTuning[8] = {0x3F000000u, 0x3FCCCCCDu, 0x41A00000u, 0x41200000u,
                                        0x3F19999Au, 0x3E19999Au, 0x41F00000u, 0x3ECCCCCDu};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    call(rdram, ctx, runtime, 0x13C168u);
    const float kScale = fbits(0x30000000u); // 2^-31
    g.st32(obj + 0x34, 0x693BC8u);
    g.st32(obj + 0x3C, 0x693BA8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x1D2C});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x1D34});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(0x338660u, obj);
    for (uint32_t k = 0; k < 8; ++k)
    {
        ctx->f[k] = fbits(kTuning[k]);
        g.stf(obj + 0x1D08 + 4 * k, ctx->f[k]);
    }
    for (const uint32_t off : {0x1D3Cu, 0x1D4Cu, 0x1D50u, 0x1D54u, 0x1DA0u, 0x1DA4u, 0x1DA8u})
        g.st32(obj + off, 0);
    for (uint32_t point = obj + 0x44, k = 0; k < 600; ++k, point += 12)
        for (uint32_t c = 0; c < 3; ++c)
        {
            ctx->f[0] = mul_s(cvtsw(call(rdram, ctx, runtime, 0x316030u)), kScale);
            g.stf(point + 4 * c, ctx->f[0]);
        }
    for (uint32_t k = 0; k < 8; ++k)
        g.st32(obj + 0x1D00 - 0x14 * k, 0);
    ctx->f[0] = -1.0f;
    g.st32(obj + 0x1D04, 0);
    g.st32(obj + 0x1D94, 0);
    g.st32(obj + 0x1D9C, 0);
    g.stf(obj + 0x1D98, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x1D2C, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {obj + 0x1D34, 0});
    g.st32(obj + 0x1D28, 1);
    setReg(ctx, 3, 1);
    ret(ctx, obj);
}
} // namespace fn_00162530

// ===== 0x162710 ReadRecords_162710 (was 00162710_ReadRecords_162710.cpp) =====
// 0x162710 ReadRecords_162710(obj, src): func_13BF68 (0x13BF68)(obj, src), then reads src twice with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, key); records {size, type, data...} until a size of 0, each step
// moving the cursor by the size and calling SkipToNextChunk (0x1FC320)(&reader, 1)):
// - with the key 0x6BF5C8 (jump table 0x693B60): types 0-7 copy the data float to the tuning floats obj+0x1D08 ...
//   +0x1D24, 8 keeps "data word set" in +0x1D28, 9 / 10 assign the refs +0x1D2C / +0x1D34 (AssignRef1FECD8
//   (0x1FF3D0)(obj+0x38, ref, data, 0)).
// - with the key 0x701A68: type 1 stores the negated direction data+0x10 / +0x14 / +0x18 in +0x1D94 / +0x1D98 /
//   +0x1D9C.
// v0 = the last cursor of the second pass (0 without records there).
#include "ps2x_decomp.h"
namespace fn_00162710 {
PS2X_DECOMP(0x162710, ReadRecords_162710, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0), second = frame.at(0x10);
    const auto next = [&](uint32_t r) {
        const uint32_t at = g.ld32(r);
        g.st32(r, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {r, 1});
    };
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF5C8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type < 8)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x1D08 + 4 * type, ctx->f[0]);
        }
        else if (type == 8)
            g.st32(obj + 0x1D28, g.ld32(record + 8) != 0 ? 1u : 0u);
        else if (type == 9 || type == 10)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (type == 9 ? 0x1D2Cu : 0x1D34u), record + 8, 0});
        next(reader);
    }
    setReg(ctx, 4, second);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(second)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(second);
        if (g.ld32(record + 4) == 1)
        {
            const uint32_t data = record + 8;
            ctx->f[0] = -g.ldf(data + 0x10);
            g.stf(obj + 0x1D94, ctx->f[0]);
            ctx->f[1] = -g.ldf(data + 0x14);
            g.stf(obj + 0x1D98, ctx->f[1]);
            ctx->f[0] = -g.ldf(data + 0x18);
            g.stf(obj + 0x1D9C, ctx->f[0]);
        }
        next(second);
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00162710

// ===== 0x162928 StepDriftAndSparks (was 00162928_StepDriftAndSparks.cpp) =====
// 0x162928 StepDriftAndSparks(obj, dt f12): while obj->+0x1D28 is set: the drift obj->+0x1DA0 =
// obj->+0x1D94 * (obj->+0x1D14 * dt / obj->+0x1D10) is added to the 600 points at obj + 0x44; the 8 sparks at
// obj + 0x1C70 (0x14 bytes: time, live flag, ...) age by dt * obj->+0x1D20 and die at 5.0; the timer obj->+0x1D04
// counts down by dt and at 0 restarts at 1/3 and starts the last free spark (0x166E28(spark, &n), then its +0x10 =
// 1, +0xC = 0, and the timer is divided by n); returns 0 or what that call returned (obj + 0x44 when off)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00162928 {
PS2X_DECOMP(0x162928, StepDriftAndSparks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = farg(ctx, 0);
    const Frame frame(ctx, 0x50);
    if (g.ld32(obj + 0x1D28) == 0)
    {
        ret(ctx, obj + 0x44);
        return;
    }
    const float k = FPU_DIV_S(FPU_MUL_S(g.ldf(obj + 0x1D14), dt), g.ldf(obj + 0x1D10));
    {
        const float dx = FPU_MUL_S(g.ldf(obj + 0x1D94), k), dy = FPU_MUL_S(g.ldf(obj + 0x1D98), k);
        const float dz = FPU_MUL_S(g.ldf(obj + 0x1D9C), k);
        g.stf(obj + 0x1DA0, dx);
        g.stf(obj + 0x1DA4, dy);
        g.stf(obj + 0x1DA8, dz);
    }
    for (uint32_t p = obj + 0x44, i = 0; i < 600; ++i, p += 12)
    {
        const float px = g.ldf(p + 0), py = g.ldf(p + 4), pz = g.ldf(p + 8);
        g.stf(p + 0, FPU_ADD_S(px, g.ldf(obj + 0x1DA0)));
        g.stf(p + 4, FPU_ADD_S(py, g.ldf(obj + 0x1DA4)));
        g.stf(p + 8, FPU_ADD_S(pz, g.ldf(obj + 0x1DA8)));
    }
    const uint32_t sparks = obj + 0x1C70;
    for (uint32_t i = 0; i < 8; ++i)
    {
        const uint32_t sp = sparks + i * 0x14;
        if (g.ld32(sp + 4) == 0)
            continue;
        const float t = FPU_ADD_S(g.ldf(sp), FPU_MUL_S(dt, g.ldf(obj + 0x1D20)));
        g.stf(sp, t);
        if (setCC(ctx, FPU_C_LE_S(5.0f, t)))
            g.st32(sp + 4, 0);
    }
    const float timer = FPU_SUB_S(g.ldf(obj + 0x1D04), dt);
    g.stf(obj + 0x1D04, timer);
    ctx->f[0] = timer;
    if (!setCC(ctx, FPU_C_LE_S(timer, 0.0f)))
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = asFloat(0x3EAAAAABu);
    g.stf(obj + 0x1D04, ctx->f[0]);
    uint32_t spark = 0;
    for (uint32_t i = 0; i < 8; ++i)
        if (g.ld32(sparks + 4 + i * 0x14) == 0)
            spark = obj + 0x1C64 + i * 0x14;
    if (spark == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(frame.at(0), 1);
    call(rdram, ctx, runtime, 0x166E28u, {spark, frame.at(0)});
    if (reg64(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(spark + 0x10, 1);
    g.st32(spark + 0xC, 0);
    const float n = FPU_CVT_S_W(g.ld32(frame.at(0)));
    ctx->f[0] = FPU_DIV_S(g.ldf(obj + 0x1D04), n);
    g.stf(obj + 0x1D04, ctx->f[0]);
    retVoid(ctx);
}
} // namespace fn_00162928

// ===== 0x162AD0 FileStatics_162AD0 (was 00162ad0_FileStatics_162AD0.cpp) =====
// 0x162AD0 FileStatics_162AD0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF5C8 = func_1FC9A8 (0x1FC9A8)(0x693C10) and the
// pool
// at 0x6BF5D0 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x693C10, New162530_162B48 (0x162B48), 0x1DAC));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00162ad0 {
PS2X_DECOMP(0x162AD0, FileStatics_162AD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF5C8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693C10u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF5D0u, 0x693C10u, 0x162B48u, 0x1DAC});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF5D0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00162ad0

// ===== 0x162B48 New162530_162B48 (was 00162b48_New162530_162B48.cpp) =====
// 0x162B48 New162530_162B48(owner): allocates 0x1DAC bytes (func_2023C0 (0x2023C0)(0x1DAC, 2)),
// constructs it with func_162530 (0x162530)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00162b48 {
PS2X_DECOMP(0x162B48, New162530_162B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x1DAC, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x162530u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00162b48

// ===== 0x162B90 Destruct_162B90 (was 00162b90_Destruct_162B90.cpp) =====
// 0x162B90 Destruct_162B90(obj, flags): puts back the vtables 0x693BA8 (+0x3C) and 0x693BC8 (+0x34), leaves the list
// 0x6F8880 and releases the links +0x1D2C and +0x1D34 from obj's list +0x38 (ReleaseRef (0x1FEC30), func_1FEB08
// (0x1FEB08)), clears the global 0x338660 if it points at obj, destroys the links (DeletingDtor_1FEFB0 (0x1FEFB0)(ref,
// 2), +0x1D34 first) and ends in Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00162b90 {
PS2X_DECOMP(0x162B90, Destruct_162B90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    const uint32_t links = obj + 0x38, first = obj + 0x1D2C, second = obj + 0x1D34;
    g.st32(obj + 0x3C, 0x693BA8u);
    g.st32(obj + 0x34, 0x693BC8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    if (sext(g.ld32(0x338660u)) == objWhole)
        g.st32(0x338660u, 0);
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00162b90

// ===== 0x162C68 OnEvent162C68 (was 00162c68_OnEvent162C68.cpp) =====
// 0x162C68 OnEvent162C68(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; when *p ==
// the word at 0x6F8880: 0x162928(obj, f12 = (p->+4)->+8 (float)); then obj->+0x1D28 = 1 when *p == obj->+0x1D2C,
// and = 0 when *p == obj->+0x1D34; returns obj->+0x1D34
#include "ps2x_decomp.h"
namespace fn_00162c68 {
PS2X_DECOMP(0x162C68, OnEvent162C68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(p) == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(p + 4) + 8);
        call(rdram, ctx, runtime, 0x162928u, {obj});
    }
    if (g.ld32(p) == g.ld32(obj + 0x1D2C))
        g.st32(obj + 0x1D28, 1);
    const uint32_t key = g.ld32(p), last = g.ld32(obj + 0x1D34);
    if (key == last)
        g.st32(obj + 0x1D28, 0);
    ret(ctx, last);
}
} // namespace fn_00162c68

// ===== 0x162CE8 LookUp693B90_162CE8 (was 00162ce8_LookUp693B90_162CE8.cpp) =====
// 0x162CE8 LookUp693B90_162CE8(obj): obj->+0x1D3C = func_1FC8A0 (0x1FC8A0)(obj + 4, 0x693B90); returns
// it
#include "ps2x_decomp.h"
namespace fn_00162ce8 {
PS2X_DECOMP(0x162CE8, LookUp693B90_162CE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t found = call(rdram, ctx, runtime, 0x1FC8A0u, {obj + 4, 0x693B90u});
    g.st32(obj + 0x1D3C, found);
    retVoid(ctx);
}
} // namespace fn_00162ce8

// ===== 0x162D20 StaticConstructors_162D20 (was 00162d20_StaticConstructors_162D20.cpp) =====
// 0x162D20 StaticConstructors_162D20(): runs the static constructors of one source file: func_162AD0 (0x162AD0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00162d20 {
PS2X_DECOMP(0x162D20, StaticConstructors_162D20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x162AD0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00162d20

// ===== 0x162D40 StaticDestructors_162D40 (was 00162d40_StaticDestructors_162D40.cpp) =====
// 0x162D40 StaticDestructors_162D40(): runs the static destructors of one source file: func_162AD0 (0x162AD0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00162d40 {
PS2X_DECOMP(0x162D40, StaticDestructors_162D40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x162AD0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00162d40

// ===== 0x162D60 Create_162D60 (was 00162d60_Create_162D60.cpp) =====
// 0x162D60 Create_162D60(): makes the 0x6B24-byte manager (func_2023C0 (0x2023C0)(0x6B24, 2)): +0 = 1, vtable
// 0x693EB0 at +4, clears byte +0x1008 and +0x648C / +0x6490, registers it for 0x6F8888 (flags 0) and 0x6BF888,
// 0x6BF890, 0x6BF880 (0x8000) (Call1FECD8IfNot701A70 0x1FF260), calls func_1FE690 (0x1FE690)(0x6BF5E0, 0x693E18,
// 0x693E38), clears its 96 slots (+0x3C0C, 0x6C bytes each) and +0x6B20, and becomes 0x338668. Returns 0x338668.
#include "ps2x_decomp.h"
namespace fn_00162d60 {
PS2X_DECOMP(0x162D60, Create_162D60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x6B24, 2});
    g.st32(obj + 0, 1);
    g.st32(obj + 4, 0x693EB0u);
    setReg(ctx, 3, 1);
    setReg(ctx, 2, 0x693EB0u);
    g.st8(obj + 0x1008, 0);
    g.st32(obj + 0x648C, 0);
    g.st32(obj + 0x6490, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8888u, 0, 0});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF888u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF890u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6BF880u, 0, 0x8000u});
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BF5E0u, 0x693E18u, 0x693E38u});
    for (uint32_t k = 0; k < 96; ++k)
        g.st32(obj + 0x3C0C + k * 0x6C, 0);
    setReg(ctx, 4, 96);
    g.st32(0x338668u, obj);
    g.st32(obj + 0x6B20, 0);
    const uint32_t made = g.ld32(0x338668u);
    g.st32(made + 0x648C, 0);
    const uint32_t again = g.ld32(0x338668u);
    setReg(ctx, 3, again);
    g.st8(again + 0x1008, 0);
    ret(ctx, made);
}
} // namespace fn_00162d60

// ===== 0x162E78 FindSameEntry2C (was 00162e78_FindSameEntry2C.cpp) =====
// 0x162E78 FindSameEntry2C(obj, key): of obj's entries (count at +0x648C, 0x2C bytes each from +0x100C), the first that
// matches key: same +0x28 word, +0x24 byte (n), +0 word and n * 4 bytes from +4. Returns it, or 0.
#include "ps2x_decomp.h"
namespace fn_00162e78 {
PS2X_DECOMP(0x162E78, FindSameEntry2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(obj + 0x648C);
    if (count == 0)
        return ret(ctx, 0);
    const uint32_t k28 = g.ld32(key + 0x28);
    uint32_t e = obj + 0x100C;
    for (uint32_t i = 0; i < count; ++i, e += 0x2C)
    {
        if (g.ld32(e + 0x28) != k28 || g.ld8(key + 0x24) != g.ld8(e + 0x24) || g.ld32(key) != g.ld32(e))
            continue;
        const uint32_t n = g.ld8(key + 0x24);
        uint32_t j = 0;
        while (j < n * 4 && g.ld8(key + 4 + j) == g.ld8(e + 4 + j))
            ++j;
        if (j == n * 4)
            return ret(ctx, e);
    }
    ret(ctx, 0);
}
} // namespace fn_00162e78

// ===== 0x162F50 ForgetKey16 (was 00162f50_ForgetKey16.cpp) =====
// 0x162F50 ForgetKey16(obj, key): key = 4 words; clears the pointer of each of the obj->+0x648C
// entries at obj + 0x100C (0x2C bytes each) whose 16 bytes it points to are key; then of the (byte) obj->+0x1008
// keys at obj + 8 (16 bytes each), zeroes the first that is key and returns whether more come after it; else 0
#include "ps2x_decomp.h"
namespace fn_00162f50 {
PS2X_DECOMP(0x162F50, ForgetKey16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    auto same = [&](uint32_t p) {
        for (uint32_t k = 0; k < 16; k += 4)
            if (g.ld32(p + k) != g.ld32(key + k))
                return false;
        return true;
    };
    uint32_t v0 = g.ld32(obj + 0x648C);
    if (v0 != 0)
    {
        for (uint32_t i = 0; i < g.ld32(obj + 0x648C); ++i)
        {
            const uint32_t e = obj + 0x100C + i * 0x2C;
            const uint32_t p = g.ld32(e);
            if (p != 0 && same(p))
                g.st32(e, 0);
        }
    }
    const uint32_t m = g.ld8(obj + 0x1008);
    if (m == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0; i < m;)
    {
        const uint32_t e = obj + 8 + i * 0x10;
        ++i;
        if (same(e))
        {
            g.st32(e + 0xC, 0);
            g.st32(e + 0, 0);
            g.st32(e + 4, 0);
            g.st32(e + 8, 0);
            ret(ctx, i < m ? 1u : 0u);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00162f50

// ===== 0x163040 ParseColourSets_163040 (was 00163040_ParseColourSets_163040.cpp) =====
// 0x163040 ParseColourSets_163040(bank, text, slot): reads colour sets from text like "name@colours@n;name@...".
// Each ';'-separated item (the last one runs to the end of the text) has a name before its first '@'. The name is
// found among bank's names (+0x6494, 0x44 bytes each, count +0x6AF4) or added. A set is built on the stack: the slot,
// a count byte (+0x24) and up to 8 four-byte pieces (+4: kind, value, shade, flag). The text after the first '@' (up
// to a second '@' or the item's end) is either '~'-separated values (kind 3, flag byte 1; the count stops at 8
// before the final piece, which goes in anyway) or one value: 9997 = kind 2, 9998 = kind 0, a negative one = kind 1
// with its bits flipped, 9999 = 0xFF; the piece also gets the digit after a second '@' and whether the name is
// "Constant". The count byte is read back from the stack for every store, as the game does, so a ninth '~' piece
// lands on the count itself. An equal set already kept (FindSameEntry2C) is reused, else a new 0x2C-byte one
// (AllocSlot2C) is filled; the name keeps it at +0x40. Returns 1 after the last item (0 for empty text).
#include "ps2x_decomp.h"
namespace fn_00163040 {
PS2X_DECOMP(0x163040, ParseColourSets_163040, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0), text = arg(ctx, 1), slot = arg(ctx, 2);
    const Frame frame(ctx, 0x130);
    const uint32_t word = frame.at(0), set = frame.at(0x20), digit = frame.at(0x50);
    const uint32_t names = bank + 0x6494, nameCount = bank + 0x6AF4;
    const auto ch = [&](uint32_t i) { return int8_t(g.ld8(text + i)); };
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };
    const auto parse = [&](uint32_t at) { return call(rdram, ctx, runtime, 0x314F78u, {at}); }; // ParseDecimal
    const auto strchrTilde = [&](uint32_t at) { return call(rdram, ctx, runtime, 0x3126DCu, {at, '~'}); };
    // stores one byte of the current piece, reading the count back each time
    const auto piece = [&](uint32_t offset, uint32_t value) { g.st8(set + offset + 4 * g.ld8(set + 0x24), uint8_t(value)); };
    const auto nextPiece = [&]() { g.st8(set + 0x24, uint8_t(g.ld8(set + 0x24) + 1)); };

    if (ch(0) == 0)
        return ret(ctx, 0);
    uint32_t start = 0, pos = 0;
    for (;;)
    {
        const bool last = ch(pos + 1) == 0;
        if (ch(pos) == ';' || last)
        {
            pos += last ? 1 : 0;

            // the name, up to the first '@'
            uint32_t at = start;
            while (ch(at) != '@')
                ++at;
            call(rdram, ctx, runtime, 0x312FA8u, {word, text + start, at - start}); // strncpy
            g.st8(word + (at - start), 0);
            const uint32_t constant = call(rdram, ctx, runtime, 0x31287Cu, {word, 0x693E50u}) == 0 ? 1 : 0; // "Constant"
            uint32_t entry = 0;
            for (uint32_t i = 0; i < g.ld32(nameCount); ++i)
            {
                const uint32_t name = names + mult(i, 0x44);
                if (call(rdram, ctx, runtime, 0x31287Cu, {name, word}) == 0) // strcmp
                {
                    entry = name;
                    break;
                }
            }
            if (entry == 0)
            {
                entry = names + mult(g.ld32(nameCount), 0x44);
                call(rdram, ctx, runtime, 0x3129C8u, {entry, word}); // strcpy
                g.st32(nameCount, g.ld32(nameCount) + 1);
            }

            // the colours, up to a second '@' or the item's end
            g.st8(set + 0x24, 0);
            g.st32(set, slot);
            g.st32(set + 0x28, 0);
            uint32_t end = at + 1;
            bool second = false;
            for (; int32_t(end) < int32_t(pos); ++end)
                if (ch(end) == '@')
                {
                    second = true;
                    break;
                }
            const uint32_t length = (second ? end : pos) - at - 1;
            call(rdram, ctx, runtime, 0x312FA8u, {word, text + at + 1, length}); // strncpy
            g.st8(word + length, 0);
            uint32_t shade = 0;
            if (second)
            {
                g.st8(digit + 1, 0);
                g.st8(digit, g.ld8(text + end + 1));
                shade = parse(digit);
            }

            if (uint32_t tilde = strchrTilde(word); tilde != 0)
            {
                g.st8(set + 0x24, 0);
                uint32_t from = word;
                for (;;)
                {
                    const uint32_t value = parse(from);
                    from = tilde + 1;
                    tilde = strchrTilde(from);
                    piece(5, value);
                    piece(4, 3);
                    piece(6, 1);
                    piece(7, 0);
                    nextPiece();
                    if (tilde == 0 || !(g.ld8(set + 0x24) < 8))
                        break;
                }
                piece(5, parse(from));
                piece(4, 3);
                piece(6, 1);
                piece(7, 0);
                nextPiece();
            }
            else
            {
                int32_t value = int32_t(parse(word));
                uint32_t kind = 0;
                if (value == 9997)
                {
                    kind = 2;
                    value = 0;
                }
                else if (value == 9998)
                    value = 0;
                else if (value < 0)
                {
                    kind = 1;
                    value = ~value;
                }
                piece(4, kind);
                piece(5, value == 9999 ? 0xFF : uint32_t(value));
                piece(6, shade);
                piece(7, constant);
                nextPiece();
            }

            if (const uint32_t same = call(rdram, ctx, runtime, 0x162E78u, {bank, set}); same != 0) // FindSameEntry2C
                g.st32(entry + 0x40, same);
            else
            {
                const uint32_t kept = call(rdram, ctx, runtime, 0x165478u, {bank}); // AllocSlot2C
                g.st32(entry + 0x40, kept);
                g.st32(kept + 0x28, g.ld32(set + 0x28));
                g.st8(kept + 0x24, g.ld8(set + 0x24));
                g.st32(kept, g.ld32(set));
                for (uint32_t j = 0; j < g.ld8(set + 0x24); ++j)
                {
                    g.st8(kept + 4 + 4 * j, g.ld8(set + 4 + 4 * j));
                    g.st8(kept + 7 + 4 * j, g.ld8(set + 7 + 4 * j));
                    g.st8(kept + 6 + 4 * j, g.ld8(set + 6 + 4 * j));
                    g.st8(kept + 5 + 4 * j, g.ld8(set + 5 + 4 * j));
                }
            }
            if (last)
                return ret(ctx, 1);
            start = pos + 1;
        }
        ++pos;
        if (ch(pos) == 0)
            return ret(ctx, text + pos);
    }
}
} // namespace fn_00163040

// ===== 0x163568 AddColourSet_163568 (was 00163568_AddColourSet_163568.cpp) =====
// 0x163568 AddColourSet_163568(bank, key, name, colours, count): clears bank+0x6AF4 and looks up the key's file type
// (FindByKey16 0x2018F0, type to the stack, bank+0x6AF8); only a "rwID_RWS" one (strcmp hook 0x7310B0) goes on.
// Copies `name` to bank+0x6494, finds the 16-byte key among bank's slots (bank+8, count byte at +0x1008) or adds it
// (AddSlot16 0x1653C8), and builds a set on the stack: the slot, `count` (low byte) colours of 3 bytes taken from
// `colours` (4 bytes each: r, g, b at 0 / 1 / 2, or zeros without a list). An equal set already kept
// (FindSameEntry2C 0x162E78) is reused, else the set goes into the first free 0x2C-byte entry at bank+0x100C (count
// +0x648C, grown when none is free). The entry goes to bank+0x64D4, bank+0x6AF4 = 1. Returns bank+0x6494.
#include "ps2x_decomp.h"
namespace fn_00163568 {
PS2X_DECOMP(0x163568, AddColourSet_163568, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0), key = arg(ctx, 1), name = arg(ctx, 2), colours = arg(ctx, 3);
    const uint32_t count = arg(ctx, 4) & 0xFF;
    const Frame frame(ctx, 0xB0);
    const uint32_t set = frame.at(0), type = frame.at(0x30);
    const uint32_t result = bank + 0x6494;
    const auto mult = [ctx](uint32_t a, uint32_t b) {
        const int64_t product = int64_t(int32_t(a)) * int32_t(b);
        ctx->lo = sext(uint32_t(product));
        ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
        return uint32_t(product);
    };

    g.st32(bank + 0x6AF4, 0);
    if (call(rdram, ctx, runtime, 0x2018F0u, {key, type, 0, bank + 0x6AF8}) == 0)
        return ret(ctx, result);
    if (call(rdram, ctx, runtime, g.ld32(0x7310B0u), {0x693DD0u, g.ld32(type)}) != 0) // not "rwID_RWS"
        return ret(ctx, result);
    call(rdram, ctx, runtime, 0x3129C8u, {result, name}); // strcpy

    // the key's slot: an equal one, else a new one
    uint32_t slot = 0, slotIndex = 0;
    const uint32_t slots = g.ld8(bank + 0x1008);
    for (uint32_t i = 0; i < slots; ++i)
    {
        const uint32_t at = bank + 8 + (i << 4);
        if (g.ld32(at) == g.ld32(key) && g.ld32(at + 4) == g.ld32(key + 4) && g.ld32(at + 8) == g.ld32(key + 8) &&
            g.ld32(at + 0xC) == g.ld32(key + 0xC))
        {
            slot = at;
            slotIndex = i;
            break;
        }
    }
    if (slot == 0)
    {
        const uint32_t at = bank + (call(rdram, ctx, runtime, 0x1653C8u, {bank}) << 4);
        for (uint32_t w = 0; w < 4; ++w)
            g.st32(at + 8 + 4 * w, g.ld32(key + 4 * w));
        slot = at + 8;
        setReg(ctx, 6, at); // left in a2 / a3 for FindSameEntry2C
        setReg(ctx, 7, at + 8);
    }
    else
    {
        setReg(ctx, 6, slotIndex << 4);
        setReg(ctx, 7, slot);
        setReg(ctx, 8, g.ld32(key));
    }
    g.st32(set, slot);

    // the colours; the count byte (set+0x24) is read back from the stack for each store, as the game does
    g.st8(set + 0x24, 0);
    g.st32(set + 0x28, 0);
    for (uint32_t i = 0; i < count; i = (i + 1) & 0xFF)
    {
        g.st8(set + 5 + 4 * g.ld8(set + 0x24), colours != 0 ? g.ld8(colours + 4 * i + 1) : 0);
        g.st8(set + 4 + 4 * g.ld8(set + 0x24), colours != 0 ? g.ld8(colours + 4 * i) : 0);
        g.st8(set + 6 + 4 * g.ld8(set + 0x24), colours != 0 ? g.ld8(colours + 4 * i + 2) : 0);
        g.st8(set + 0x24, uint8_t(g.ld8(set + 0x24) + 1));
    }

    if (count != 0)
    {
        setReg(ctx, 6, set + 6);
        setReg(ctx, 7, set + 4);
        setReg(ctx, 8, set + 5);
    }
    const uint32_t same = call(rdram, ctx, runtime, 0x162E78u, {bank, set});
    if (same != 0)
    {
        g.st32(result + 0x40, same);
        g.st32(bank + 0x6AF4, 1);
        return ret(ctx, result);
    }

    // a free entry (+0x100C of 0), else a new one at the end
    const uint32_t used = g.ld32(bank + 0x648C);
    int32_t index = -1;
    if (used != 0)
    {
        if (g.ld32(bank + 0x100C) == 0)
            index = 0;
        else
            for (uint32_t i = 1; i < used; ++i)
            {
                if (g.ld32(bank + 0x100C + mult(i, 0x2C)) == 0)
                {
                    index = int32_t(i);
                    break;
                }
            }
    }
    if (index == -1)
    {
        index = int32_t(used);
        g.st32(bank + 0x648C, used + 1);
    }
    const uint32_t entry = bank + 0x100C + mult(uint32_t(index), 0x2C);
    g.st32(result + 0x40, entry);
    g.st32(entry + 0x28, g.ld32(set + 0x28));
    g.st8(entry + 0x24, g.ld8(set + 0x24));
    g.st32(entry, g.ld32(set));
    for (uint32_t j = 0; j < g.ld8(set + 0x24); ++j)
    {
        g.st8(entry + 4 + 4 * j, g.ld8(set + 4 + 4 * j));
        g.st8(entry + 7 + 4 * j, g.ld8(set + 7 + 4 * j));
        g.st8(entry + 6 + 4 * j, g.ld8(set + 6 + 4 * j));
        g.st8(entry + 5 + 4 * j, g.ld8(set + 5 + 4 * j));
    }
    g.st32(bank + 0x6AF4, 1);
    ret(ctx, result);
}
} // namespace fn_00163568

// ===== 0x163890 AddSfx_163890 (was 00163890_AddSfx_163890.cpp) =====
// 0x163890 AddSfx_163890(bank, desc): clears bank+0x6AF4; a desc whose type (desc+0x14) is not "rwID_RWS" (strcmp
// hook 0x7310B0) returns 0. Otherwise bank+0x6AF8 = the sfx name desc+0x10 (or, with none, "Broken.Name" after the
// warning "AddSFX: Please send sfx names to target"), loads the clump named by desc+0x18 (FormatNth_196C70 (0x196C70)
// (name, bank, 0)) and, when there is one, finds its "sfx_attach_data" text: first among the plugin entries of its
// frame (clump+4: CountUsedPluginEntries_286E90, GetTableEntry16_286E60, the entry name GetField0_287080 + 2;
// GetArrayEntry_2870B0(entry, 0) is the text), else by RpClumpForAllAtomics (0x255168) with the callback 0x165290
// and a {text, &text} pair on the stack. The text, less a leading "6.sfx_attach_data:", is added under the 16-byte
// key desc+0x28: the slot in bank+8 (bank+0x1008 = slot count) holding that key, else a new one (AddSlot16 (0x1653C8))
// given the key, goes to func_163040 (0x163040)(bank, text, slot). The clump is then destroyed (0x2557E0). Returns
// bank+0x6494 (kept on the stack).
#include "ps2x_decomp.h"
namespace fn_00163890 {
PS2X_DECOMP(0x163890, AddSfx_163890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0);
    const uint32_t desc = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t hooks = 0x73108Cu;
    const uint32_t strcmpHook = hooks + 0x24;
    const uint32_t text = frame.at(0), textRef = frame.at(4), result = frame.at(8);

    g.st32(bank + 0x6AF4, 0);
    if (call(rdram, ctx, runtime, g.ld32(strcmpHook), {g.ld32(desc + 0x14), 0x693DD0u}) != 0) // "rwID_RWS"
        return ret(ctx, 0);
    const uint32_t sfxName = g.ld32(desc + 0x10);
    g.st32(bank + 0x6AF8, sfxName);
    const uint32_t clumpName = g.ld32(desc + 0x18);
    if (sfxName == 0)
    {
        call(rdram, ctx, runtime, 0x107A18u, {0x693E60u}); // "AddSFX: Please send sfx names to target"
        g.st32(bank + 0x6AF8, 0x693E88u); // "Broken.Name"
    }
    g.st32(result, bank + 0x6494);
    const uint32_t clump = call(rdram, ctx, runtime, 0x196C70u, {clumpName, bank, 0});
    if (clump == 0)
        return ret(ctx, g.ld32(result));

    // look for the "sfx_attach_data" plugin entry of the clump's frame
    g.st32(text, 0);
    g.st32(textRef, text);
    const uint32_t frameObj = g.ld32(clump + 4);
    const int32_t entries = int32_t(call(rdram, ctx, runtime, 0x286E90u, {frameObj}));
    bool found = false;
    for (int32_t i = 0; i < entries;)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x286E60u, {frameObj, uint32_t(i)});
        const uint32_t entryName = call(rdram, ctx, runtime, 0x287080u, {entry}) + 2;
        const uint32_t differs = call(rdram, ctx, runtime, g.ld32(strcmpHook), {0x693E40u, entryName});
        ++i;
        if (differs == 0)
        {
            call(rdram, ctx, runtime, 0x287088u, {entry});
            g.st32(g.ld32(textRef), call(rdram, ctx, runtime, 0x2870B0u, {entry, 0}));
            found = true;
            break;
        }
    }
    if (!found)
        call(rdram, ctx, runtime, 0x255168u, {clump, 0x165290u, text}); // RpClumpForAllAtomics(clump, callback, pair)

    if (g.ld32(text) != 0)
    {
        const uint32_t prefix = 0x693E98u; // "6.sfx_attach_data:"
        const uint32_t prefixLength = call(rdram, ctx, runtime, 0x312AE0u, {prefix});
        if (call(rdram, ctx, runtime, 0x312DE0u, {g.ld32(text), prefix, prefixLength}) == 0)
            g.st32(text, g.ld32(text) + prefixLength);
        const uint32_t count = g.ld8(bank + 0x1008);
        const uint32_t key = desc + 0x28;
        const uint32_t name = g.ld32(text);
        uint32_t slot = 0;
        setReg(ctx, 6, 0);
        if (count != 0)
        {
            // registers as the game's search loop leaves them
            setReg(ctx, 5, g.ld32(key));
            setReg(ctx, 8, count);
            for (uint32_t k = 0; k < count; ++k)
            {
                const uint32_t at = bank + 8 + k * 0x10;
                setReg(ctx, 6, k + 1);
                if (g.ld32(at) == g.ld32(key) && g.ld32(at + 4) == g.ld32(key + 4) &&
                    g.ld32(at + 8) == g.ld32(key + 8) && g.ld32(at + 0xC) == g.ld32(key + 0xC))
                {
                    setReg(ctx, 6, k);
                    slot = at;
                    break;
                }
            }
        }
        if (slot == 0)
        {
            setReg(ctx, 7, 0);
            const uint32_t index = call(rdram, ctx, runtime, 0x1653C8u, {bank});
            slot = bank + (index << 4) + 8;
            g.st32(slot, g.ld32(key));
            g.st32(slot + 4, g.ld32(key + 4));
            g.st32(slot + 8, g.ld32(key + 8));
            g.st32(slot + 0xC, g.ld32(key + 0xC));
        }
        call(rdram, ctx, runtime, 0x163040u, {bank, name, slot, slot}); // a3 still holds the slot too
    }
    call(rdram, ctx, runtime, 0x2557E0u, {clump});
    ret(ctx, g.ld32(result));
}
} // namespace fn_00163890

// ===== 0x163B38 BuildSceneNodes_163B38 (was 00163b38_BuildSceneNodes_163B38.cpp) =====
// 0x163B38 BuildSceneNodes(scene, desc, owner, params, flags, count, parent, record): makes the scene nodes for one
// description. desc {key*, then per part 4 bytes from +4 (kind, -, -, shown), parts +0x24 (a byte), child +0x28}.
// Nothing without parts or a key (four words, not all 0). The key's resource (FindByKey16 0x2018F0, its +0x18) gives
// four named sub-resources (CallWithZero_196B88 with 0x693D60 / 0x693D68 / 0x693D70 / 0x693CB0). Nodes come from the
// 96-entry pool at scene+0x3C0C (0x6C bytes, free when +0 is 0), searched from 0, or from 16 while the hint
// scene+0x6B20 is 0 (else it counts down). Kind 3 makes one node for the whole description: a clump from the
// resource (FormatNth_196C70, ForEachWith_165E48 with params +0x14 / +0x1C), an object for it (0xB8 bytes,
// Construct_15A9E8 with the part list copied to the stack), the clump destroyed. Otherwise each part (when flags bit
// 2 is clear or the part is shown) gets a node with its own clump, the four sub-resources' +0x18 applied (skin,
// hierarchy, effect set, animation), registered with the owner list, a record when asked and, for kind 2, a 0x40-
// byte object made by params +0 with params +0x1C; a child description is built under it (recursively, with its own
// params on the stack). Every node takes params +0..+0x10, +0x18, +0x1C, flags, owner, the parent's link (+0x60)
// and goes in the table at scene+0x6AFC (count scene+0x6B1C, total scene+0x6490). Returns scene+0x6AFC.
#include "ps2x_decomp.h"
namespace fn_00163b38 {
PS2X_DECOMP(0x163B38, BuildSceneNodes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scene = arg(ctx, 0), desc = arg(ctx, 1), params = arg(ctx, 3);
    const Frame frame(ctx, 0x120);
    const uint32_t sp = frame.at(0), ownerAt = frame.at(0x48), flagsAt = frame.at(0x4C), parentAt = frame.at(0x50),
                   recordAt = frame.at(0x54), resAt = frame.at(0x58), subAt = frame.at(0x5C), tableAt = frame.at(0x78);
    const int saves[10][2] = {{19, 0xE0}, {20, 0xD0}, {21, 0xC0}, {16, 0x110}, {17, 0x100},
                              {18, 0xF0}, {22, 0xB0}, {23, 0xA0}, {30, 0x90}, {31, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, scene + 0x6AFCu);
    };

    uint64_t r[8]; // a0-t3 as the game leaves them
    const auto reload = [&]() { for (int k = 0; k < 8; ++k) r[k] = reg64(ctx, 4 + k); };
    const auto sync = [&]() { for (int k = 0; k < 8; ++k) setReg64(ctx, 4 + k, r[k]); };
    uint64_t &a0 = r[0], &a1 = r[1], &a2 = r[2], &a3 = r[3], &t0 = r[4], &t1 = r[5], &t2 = r[6], &t3 = r[7];
    const auto callAt = [&](uint32_t fn) {
        sync();
        call(rdram, ctx, runtime, fn, {});
        reload();
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto mult = [&](uint32_t x, uint32_t y) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(x)) * static_cast<int32_t>(y);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    const auto S = [](uint32_t v) { return sext(v); };
    constexpr uint32_t kPool = 0x3C0Cu, kNodeSize = 0x6Cu, kAlloc = 0x2023C0u, kFormatNth = 0x196C70u;
    constexpr uint32_t kForEachWith = 0x165E48u;
    reload();

    t0 &= 0xFFFFu;
    g.st32(ownerAt, static_cast<uint32_t>(a2));
    g.st32(parentAt, static_cast<uint32_t>(t2));
    g.st32(recordAt, static_cast<uint32_t>(t3));
    g.st32(flagsAt, static_cast<uint32_t>(t0));
    g.st32(scene + 0x6B1Cu, static_cast<uint32_t>(t1));
    if (desc == 0 || g.ld8(desc + 0x24u) == 0)
        return finish();
    const uint32_t key = g.ld32(desc);
    if (key == 0 || (g.ld32(key) == 0 && g.ld32(key + 4u) == 0 && g.ld32(key + 8u) == 0 && g.ld32(key + 0xCu) == 0))
        return finish();
    a0 = S(g.ld32(desc));
    a1 = S(sp + 0x40u);
    a2 = 0;
    a3 = S(sp + 0x44u);
    const uint32_t found = callAt(0x2018F0u); // FindByKey16
    if (found == 0)
        return finish();
    const uint32_t res = g.ld32(found + 0x18u);
    g.st32(resAt, res);
    static const uint32_t kNames[4] = {0x693D60u, 0x693D68u, 0x693D70u, 0x693CB0u};
    for (uint32_t k = 0; k < 4; ++k) // the four sub-resources
    {
        a0 = S(g.ld32(resAt));
        a1 = kNames[k];
        g.st32(subAt + k * 4u, callAt(0x196B88u)); // CallWithZero_196B88
    }

    // the first free node from the hint's start; a0 / a1 / a2 left as the game's search leaves them
    const auto freeNode = [&](bool single) {
        uint32_t start = 0x10u;
        if (g.ld32(scene + 0x6B20u) != 0)
        {
            g.st32(scene + 0x6B20u, g.ld32(scene + 0x6B20u) - 1u);
            start = 0;
        }
        a0 = start;
        if (!(start < 0x60u))
            return 0u;
        uint32_t off = mult(start, kNodeSize);
        if (single)
        {
            a1 = S(off);
            for (uint32_t i = start;;)
            {
                const uint32_t at = scene + kPool + off;
                a0 = i + 1u;
                if (g.ld32(at) == 0)
                    return at;
                ++i;
                off += kNodeSize;
                a1 = S(off);
                if (!(i < 0x60u))
                    return 0u;
            }
        }
        a2 = S(off);
        for (uint32_t i = start;;)
        {
            const uint32_t at = scene + kPool + off;
            a1 = S(off);
            if (g.ld32(at) == 0)
                return at;
            a0 = ++i;
            off += kNodeSize;
            a2 = S(off);
            if (!(i < 0x60u))
                return 0u;
        }
    };
    // the fields every node starts with
    const auto initNode = [&](uint32_t node) {
        for (uint32_t off : {0x40u, 0x44u, 0x48u, 0x50u, 0x2Cu, 0x30u, 4u, 8u, 0xCu, 0x10u, 0x18u, 0x1Cu, 0x14u, 0x38u,
                             0x5Cu, 0x58u, 0x60u, 0x3Cu, 0x64u, 0x20u})
            g.st32(node + off, 0u);
    };
    const auto takeParams = [&](uint32_t node) {
        for (uint32_t off = 0; off <= 0x10u; off += 4u)
            g.st32(node + 0x40u + off, g.ld32(params + off));
        g.st32(node + 0x58u, g.ld32(params + 0x18u));
    };
    // the node joins its parent and the scene's table
    const auto enlist = [&](uint32_t node) {
        g.st32(scene + 0x6490u, g.ld32(scene + 0x6490u) + 1u);
        g.st32(g.ld32(tableAt) + g.ld32(scene + 0x6B1Cu) * 4u, node);
        g.st32(scene + 0x6B1Cu, g.ld32(scene + 0x6B1Cu) + 1u);
    };

    if (g.ld8(desc + 4u) == 3u) // one node for the whole description
    {
        g.st32(tableAt, scene + 0x6AFCu);
        const uint32_t node = freeNode(true);
        if (node == 0)
            return finish();
        if (g.ld32(desc + 0x28u) != 0)
            g.st32(desc + 0x28u, 0u);
        const uint32_t parts = g.ld8(desc + 0x24u);
        a2 = S(sp);
        a1 = 0;
        g.st8(sp, static_cast<uint8_t>(parts));
        if (parts != 0)
        {
            uint32_t to = sp + 2u, from = desc + 5u;
            do
            {
                const uint32_t v = g.ld8(from);
                a1 = a1 + 1u;
                from += 4u;
                g.st16(to, static_cast<uint16_t>(v));
                to += 2u;
            } while (static_cast<uint32_t>(a1) < g.ld8(sp));
            a0 = S(to);
        }
        g.st32(sp + 0x18u, 0u);
        a1 = S(scene);
        a0 = S(g.ld32(resAt));
        g.st32(sp + 0x14u, static_cast<uint32_t>(a0));
        a2 = 0;
        const uint32_t clump = callAt(kFormatNth);
        a2 = S(g.ld32(params + 0x14u));
        g.st32(sp + 0x18u, clump);
        if (a2 != 0)
        {
            a3 = S(g.ld32(params + 0x1Cu));
            a1 = S(clump);
            a0 = S(scene);
            callAt(kForEachWith);
        }
        a0 = 0xB8u;
        a1 = 2u;
        const uint32_t block = callAt(kAlloc);
        a2 = S(g.ld32(ownerAt));
        a0 = S(block);
        a1 = S(sp);
        a3 = 1;
        const uint32_t object = callAt(0x15A9E8u); // Construct_15A9E8
        a0 = S(g.ld32(sp + 0x18u));
        callAt(0x2557E0u); // DestroyPluginObject2557E0
        g.st32(node + 0x24u, desc);
        a0 = 1;
        initNode(node);
        g.st16(node + 0x34u, static_cast<uint16_t>(g.ld32(flagsAt)));
        g.st8(node + 0x28u, 0u);
        takeParams(node);
        g.st32(node + 0x38u, object);
        g.st32(node, 1u);
        g.st32(node + 0x5Cu, g.ld32(params + 0x1Cu));
        g.st32(node + 0x64u, g.ld32(ownerAt));
        if (g.ld32(parentAt) != 0)
            g.st32(g.ld32(parentAt) + 0x60u, node);
        enlist(node);
        return finish();
    }

    // a node per part
    g.st32(tableAt, scene + 0x6AFCu);
    if (g.ld8(desc + 0x24u) == 0)
        return finish();
    g.st32(sp + 0x6Cu, g.ld32(flagsAt) & 4u);
    for (uint32_t part = 0;;)
    {
        const uint32_t node = freeNode(false);
        if (node == 0)
            return finish();
        g.st32(sp + 0x7Cu, part * 4u);
        const bool onlyShown = g.ld32(sp + 0x6Cu) != 0;
        if (!onlyShown || g.ld8(desc + part * 4u + 7u) != 0)
        {
            uint32_t made = 0, anim = 0, hierarchy = 0; // s0, s7, fp
            initNode(node);
            g.st32(sp + 0x70u, 0u);
            g.st32(sp + 0x74u, 0u);
            g.st32(node + 0x24u, desc);
            g.st8(node + 0x28u, static_cast<uint8_t>(part));
            g.st16(node + 0x34u, static_cast<uint16_t>(g.ld32(flagsAt)));
            takeParams(node);
            g.st32(node + 0x20u, 0u);
            g.st32(node + 0x5Cu, g.ld32(params + 0x1Cu));
            if (g.ld32(subAt) != 0)
                g.st32(sp + 0x70u, g.ld32(g.ld32(subAt) + 0x18u));
            if (g.ld32(subAt + 4u) != 0)
                hierarchy = g.ld32(g.ld32(subAt + 4u) + 0x18u);
            if (g.ld32(subAt + 8u) != 0)
                g.st32(sp + 0x74u, g.ld32(g.ld32(subAt + 8u) + 0x18u));
            if (g.ld32(subAt + 0xCu) != 0)
                anim = g.ld32(g.ld32(subAt + 0xCu) + 0x18u);
            a0 = S(g.ld32(resAt));
            a1 = S(scene);
            a2 = 0;
            const uint32_t clump = callAt(kFormatNth); // s2
            if (clump != 0)
            {
                a2 = S(g.ld32(params + 0x14u));
                a3 = S(g.ld32(sp + 0x70u));
                if (a2 != 0)
                {
                    a3 = S(g.ld32(params + 0x1Cu));
                    a0 = S(scene);
                    a1 = S(clump);
                    callAt(kForEachWith);
                    a3 = S(g.ld32(sp + 0x70u));
                }
                a0 = S(clump);
                a1 = 0;
                a2 = S(hierarchy);
                callAt(0x1DB878u); // Call255168With1DBF78
                a1 = S(g.ld32(sp + 0x74u));
                a0 = S(clump);
                const uint32_t effects = callAt(0x1ECE68u); // LoadEffectSet_1ECE68
                g.st32(node + 0x20u, effects);
                if (effects != 0)
                {
                    a0 = S(effects);
                    callAt(0x1ED558u); // MarkAllTrees
                }
                a2 = S(g.ld32(ownerAt));
                a0 = S(g.ld32(0x33870Cu));
                a1 = S(clump);
                callAt(0x17BA40u); // CallOnOwnerList_17BA40
                a0 = S(clump);
                made = callAt(0x206F90u); // Query2266F0
                a0 = S(clump);
                a1 = S(made);
                callAt(0x206FE8u); // Call255168_206FC0
                a0 = S(made);
                g.st32(made, g.ld32(made) | 0x1000u);
                callAt(0x250638u); // RpHAnimHierarchyAttach
                if (anim != 0 && made != 0)
                {
                    a0 = S(g.ld32(made + 0x20u));
                    a1 = S(anim);
                    callAt(0x275570u); // AnimInterpolatorSetCurrentAnim
                }
            }
            g.st32(node + 8u, made);
            g.st32(node + 0x10u, anim);
            g.st32(node + 0xCu, 0u);
            g.st32(node + 4u, clump);
            if (g.ld32(recordAt) != 0)
            {
                a0 = S(clump);
                g.st32(node + 0xCu, callAt(0x108298u)); // NewRecord_108298
            }
            if (hierarchy != 0)
                g.st32(node + 0x18u, hierarchy);
            if (g.ld32(sp + 0x70u) != 0)
                g.st32(node + 0x14u, g.ld32(sp + 0x70u));
            if (g.ld32(sp + 0x74u) != 0)
                g.st32(node + 0x1Cu, g.ld32(sp + 0x74u));
            a0 = 2;
            if (g.ld8(g.ld32(node + 0x24u) + g.ld32(sp + 0x7Cu) + 4u) == 2u) // kind 2: an object from params +0
            {
                a0 = 0x40u;
                a1 = 2u;
                const uint32_t object = callAt(kAlloc);
                a1 = S(g.ld32(node + 0x5Cu));
                a0 = S(object);
                callAt(g.ld32(node + 0x40u));
                g.st32(node + 0x38u, object);
            }
            if (g.ld32(parentAt) != 0)
                g.st32(g.ld32(parentAt) + 0x60u, node);
            g.st32(node, 1u);
            g.st32(node + 0x64u, g.ld32(ownerAt));
            enlist(node);
            a0 = S(sp + 0x20u);
            if (g.ld32(desc + 0x28u) != 0) // the child description, under this node
            {
                a1 = 0;
                a2 = 0x20u;
                callAt(0x3124F4u); // memset
                a1 = S(g.ld32(desc + 0x28u));
                t1 = S(g.ld32(scene + 0x6B1Cu));
                g.st32(sp + 0x24u, 0x165928u);
                t2 = S(node);
                a2 = S(g.ld32(ownerAt));
                t0 = S(g.ld32(flagsAt));
                t3 = S(g.ld32(recordAt));
                a0 = S(scene);
                g.st32(sp + 0x3Cu, clump);
                a3 = S(sp + 0x20u);
                g.st32(sp + 0x20u, 0x165898u);
                g.st32(sp + 0x28u, 0u);
                g.st32(sp + 0x30u, 0u);
                callAt(0x163B38u); // BuildSceneNodes
            }
        }
        part = (part + 1u) & 0xFFu;
        if (!(part < g.ld8(desc + 0x24u)))
            return finish();
    }
}
} // namespace fn_00163b38

// ===== 0x164248 Remove_164248 (was 00164248_Remove_164248.cpp) =====
// 0x164248 Remove_164248(mgr, ent): removes a used entry (ent+0 set): clears every reference to it among mgr's 96
// slots (0x6C bytes from +0x3C0C; the pointer at +0x60 of a used slot), deletes ent+0x3C, destroys ent+0x20
// (DtorVcallOf24CB50 (0x1ED508)(it, 3)), then by its kind (the byte at ent+0x24's +4 + 4 * the byte ent+0x28):
// kind 3 destroys or flags the object +0x38 (Destroy_15CB28 (0x15CB28)(it, 3) unless 0x338664 is clear and its +0x38
// is set, then SetFlag34 (0x15CDD8) and it stays); other kinds destroy +0xC (Destroy_1081F0 (0x1081F0)(it, 3)),
// detach the model +4 (FindThenApply_17BA68 (0x17BA68)(the word 0x33870C, model), func_2557E0 (0x2557E0)) and, for
// kind 2, delete +0x38. A removed entry is cleared and counted off (mgr+0x6490). Either way the chained entry +0x60
// goes too (recursively).
#include "ps2x_decomp.h"
namespace fn_00164248 {
PS2X_DECOMP(0x164248, Remove_164248, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0), ent = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    if (g.ld32(ent) == 0)
        return ret(ctx, 0u);
    for (uint32_t slot = mgr + 0x3C0C; static_cast<int32_t>(slot) < static_cast<int32_t>(mgr + 0x648C); slot += 0x6C)
        if (g.ld32(slot) != 0 && g.ld32(slot + 0x60) == ent)
            g.st32(slot + 0x60, 0);
    if (const uint32_t buffer = g.ld32(ent + 0x3C); buffer != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {buffer});
        g.st32(ent + 0x3C, 0);
    }
    const uint32_t resource = g.ld32(ent + 0x20);
    const uint32_t kinds = g.ld32(ent + 0x24), which = g.ld8(ent + 0x28);
    if (resource != 0)
    {
        call(rdram, ctx, runtime, 0x1ED508u, {resource, 3});
        g.st32(ent + 0x20, 0);
    }
    const uint32_t kind = kinds + 4 + which * 4;
    setReg(ctx, 4, 3);
    if (g.ld8(kind) == 3)
    {
        const uint32_t object = g.ld32(ent + 0x38);
        if (object != 0)
        {
            if (g.ld32(0x338664u) == 0 && g.ld32(object + 0x38) == 0)
            {
                call(rdram, ctx, runtime, 0x15CDD8u, {object});
                if (const uint32_t next = g.ld32(ent + 0x60); next != 0)
                    call(rdram, ctx, runtime, 0x164248u, {mgr, next});
                return retVoid(ctx);
            }
            call(rdram, ctx, runtime, 0x15CB28u, {object, 3});
            g.st32(ent + 0x38, 0);
        }
    }
    else
    {
        const uint32_t part = g.ld32(ent + 0xC);
        const uint32_t model = g.ld32(ent + 4);
        if (part != 0)
        {
            call(rdram, ctx, runtime, 0x1081F0u, {part, 3});
            g.st32(ent + 0xC, 0);
        }
        if (model != 0)
        {
            call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), model});
            call(rdram, ctx, runtime, 0x2557E0u, {model});
        }
        if (g.ld8(kind) == 2)
            call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(ent + 0x38)});
    }
    g.st32(ent, 0);
    const uint32_t left = g.ld32(mgr + 0x6490) - 1;
    g.st32(mgr + 0x6490, left);
    if (const uint32_t next = g.ld32(ent + 0x60); next != 0)
    {
        call(rdram, ctx, runtime, 0x164248u, {mgr, next});
        return retVoid(ctx);
    }
    ret(ctx, left);
}
} // namespace fn_00164248

// ===== 0x1643D8 GetNodeMatrix_1643D8 (was 001643d8_GetNodeMatrix_1643D8.cpp) =====
// 0x1643D8 GetNodeMatrix_1643D8(unused, node, out): the matrix of a node for its current step (node->+0x24 steps of
// 4 bytes, index byte +0x28; the step's kind at +4, its target at +5, 0xFF = 9999). Kinds 3 / 4, or no +4, give 0.
// A fixed matrix (+0x3C) is copied (64 bytes); otherwise, with a getter (+0x40) and the ready test (+0x50, on
// +0x5C) passing (a failing test sets +0x2C, 0), the getter fills a matrix on the stack and: kind 0 combines the
// target's matrix (+0x44 getter) with it (RwMatrixTransform 0x24BE90); kind 1 takes the target's rotation only
// (its position moved to the origin and back through func_24BCD0); other kinds take the getter's matrix of +0x38
// (refreshing it when +0x34 has flag 2 or 4, then clearing flag 2). Returns 1 with a matrix.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001643d8 {
PS2X_DECOMP(0x1643D8, GetNodeMatrix_1643D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 1), out = arg(ctx, 2);
    const Frame frame(ctx, 0x180);
    const uint32_t target = frame.at(0), own = frame.at(0x40), rotation = frame.at(0x80);
    const uint32_t move = frame.at(0xC0), work = frame.at(0xD0);
    const uint32_t transform = 0x24BE90u, translate = 0x24BCD0u;
    // copies a 64-byte matrix (unaligned)
    const auto copy64 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 0x40; k += 8)
            g.stu64(to + k, g.ldu64(from + k));
    };

    const uint32_t steps = g.ld32(node + 0x24);
    const uint32_t kind = g.ld8(steps + 4 * g.ld8(node + 0x28) + 4);
    if (kind - 3 < 2 || g.ld32(node + 4) == 0)
        return ret(ctx, 0);
    if (const uint32_t fixed = g.ld32(node + 0x3C); fixed != 0)
    {
        copy64(out, fixed);
        return ret(ctx, 1);
    }
    if (g.ld32(node + 0x40) == 0)
        return ret(ctx, 0);
    if (const uint32_t ready = g.ld32(node + 0x50); ready != 0 && call(rdram, ctx, runtime, ready, {g.ld32(node + 0x5C)}) == 0)
    {
        g.st32(node + 0x2C, 1);
        return ret(ctx, 0);
    }

    uint32_t which = g.ld8(steps + 4 * g.ld8(node + 0x28) + 5);
    if (which == 0xFF)
        which = 9999;
    const uint32_t getter = g.ld32(node + 0x40);
    call(rdram, ctx, runtime, getter, {own, g.ld32(node + 0x5C), getter});
    if (kind == 0)
    {
        call(rdram, ctx, runtime, g.ld32(node + 0x44), {which, target, g.ld32(node + 0x5C)});
        call(rdram, ctx, runtime, transform, {out, target, 0});
        call(rdram, ctx, runtime, transform, {out, own, 2});
        return ret(ctx, 1);
    }
    if (kind == 1)
    {
        call(rdram, ctx, runtime, g.ld32(node + 0x44), {which, target, g.ld32(node + 0x5C)});
        // the target's rotation about its own position: to the origin, rotate, and back
        copy64(rotation, target);
        const uint32_t pos = rotation + 0x30;
        // PS2RECOMP-QUIRK: neg.s goes through the recompiler's FPU helper.
        g.stf(move, neg_s(g.ldf(pos)));
        g.stf(move + 4, neg_s(g.ldf(pos + 4)));
        g.stf(move + 8, neg_s(g.ldf(pos + 8)));
        g.st32(pos + 4, 0);
        g.st32(pos + 8, 0);
        g.st32(pos, 0);
        call(rdram, ctx, runtime, translate, {work, move, 0});
        call(rdram, ctx, runtime, transform, {work, rotation, 2});
        g.stf(move, neg_s(g.ldf(move)));
        g.stf(move + 4, neg_s(g.ldf(move + 4)));
        g.stf(move + 8, neg_s(g.ldf(move + 8)));
        call(rdram, ctx, runtime, translate, {work, move, 2});
        call(rdram, ctx, runtime, transform, {out, work, 0});
        call(rdram, ctx, runtime, transform, {out, own, 2});
        return ret(ctx, 1);
    }
    if ((g.ld32(node + 0x34) & 6) != 0)
    {
        call(rdram, ctx, runtime, g.ld32(node + 0x40), {g.ld32(node + 0x38), g.ld32(node + 0x5C)});
        g.st16(node + 0x34, uint16_t(g.ld16(node + 0x34) & 0xFFFD));
    }
    call(rdram, ctx, runtime, transform, {out, g.ld32(node + 0x38), 0});
    ret(ctx, 1);
}
} // namespace fn_001643d8

// ===== 0x164728 UpdateNode_164728 (was 00164728_UpdateNode_164728.cpp) =====
// 0x164728 UpdateNode_164728(owner, node, target; f12 = time): the time is scaled by the node's speed (+0x48 getter
// on +0x5C, default 1). A node with an object (+4) gets its matrix (GetNodeMatrix_1643D8; RwFrameTransform 0x2267A0
// on the object's frame), its scale step (Call255168WithClampedScale 0x1DBC78) and its animation advanced
// (Advance_1ED828 on +0x20). One without, on a kind 3 step, builds the points of its shape (+0x38): unless the
// shape is fixed (+0x34), the base matrix (+0x40 getter; used when the +0x58 test clears the flag) times each point's
// matrix (+0x44 getter by the id bytes at shape+2, stride 2; RwMatrixTransform 0x24BE90) gives a position row on the
// stack, and func_15AE10 (0x15AE10)(shape, positions, base matrix or 0) updates it (+0x2C set when shape+0x38 is).
// Then, with +0x10 and the animation player +8 (ReturnTrue 0x203480), the player advances (func_275930,
// func_250BC8, func_1DEDE0 on the object's frame with `target`) and, past its end (+0x20->+4 dropping below what
// it was) unless +0x34 flag 1 is set, it loops (flag 0x10: +0x30 = 1, func_1DBB20 and StepTowards to the old time,
// again) or stops at 0 (+0x2C = 1); the +0xC callback (func_107F58) is told. Returns the last value left in v0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00164728 {
PS2X_DECOMP(0x164728, UpdateNode_164728, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), node = arg(ctx, 1), target = arg(ctx, 2);
    float time = ctx->f[12];
    const Frame frame(ctx, 0x220);
    const uint32_t matrix = frame.at(0), positions = frame.at(0x40), base = frame.at(0xA0), part = frame.at(0xE0);
    const uint32_t combined = frame.at(0x120), speed = frame.at(0x160), useBase = frame.at(0x164);
    const float one = fbits(0x3F800000u);
    const auto copy64 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 0x40; k += 8)
            g.stu64(to + k, g.ldu64(from + k));
    };

    g.stf(speed, one);
    if (const uint32_t getSpeed = g.ld32(node + 0x48); getSpeed != 0)
        call(rdram, ctx, runtime, getSpeed, {speed, g.ld32(node + 0x5C)});
    const uint32_t kind = g.ld8(g.ld32(node + 0x24) + 4 * g.ld8(node + 0x28) + 4);
    const uint32_t object = g.ld32(node + 4);
    // PS2RECOMP-QUIRK: mul.s / c.lt.s go through the recompiler's FPU helpers.
    ctx->f[0] = g.ldf(speed);
    time = mul_s(time, ctx->f[0]);

    if (object != 0)
    {
        if (call(rdram, ctx, runtime, 0x1643D8u, {owner, node, matrix}) != 0) // GetNodeMatrix_1643D8
            call(rdram, ctx, runtime, 0x2267A0u, {g.ld32(object + 4), matrix, 0}); // RwFrameTransform
        ctx->f[12] = time;
        call(rdram, ctx, runtime, 0x1DBC78u, {object}); // Call255168WithClampedScale
        if (const uint32_t animation = g.ld32(node + 0x20); animation != 0)
        {
            ctx->f[12] = time;
            call(rdram, ctx, runtime, 0x1ED828u, {animation}); // Advance_1ED828
        }
    }
    else if (kind == 3)
    {
        // the shape's points
        const uint32_t shape = g.ld32(node + 0x38);
        g.st32(useBase, 1);
        g.stf(matrix + 0x28, one);
        g.stf(matrix, one);
        g.st32(matrix + 0x30, 0);
        g.st32(matrix + 0xC, g.ld32(matrix + 0xC) | 0x20003);
        g.stf(matrix + 0x14, one);
        for (uint32_t off : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
            g.st32(matrix + off, 0);
        uint32_t points = 0;
        if (g.ld32(shape + 0x34) == 0)
        {
            call(rdram, ctx, runtime, g.ld32(node + 0x40), {base, g.ld32(node + 0x5C)});
            if (const uint32_t test = g.ld32(node + 0x58); test != 0)
                call(rdram, ctx, runtime, test, {useBase, g.ld32(node + 0x5C)});
            if (g.ld32(useBase) == 0)
                copy64(matrix, base);
            for (uint32_t i = 0, row = positions; i < g.ld8(shape); ++i, row += 0xC)
            {
                call(rdram, ctx, runtime, g.ld32(node + 0x44), {g.ld8(shape + 2 + 2 * i), part, g.ld32(node + 0x5C)});
                copy64(combined, part);
                setReg64(ctx, 7, g.ldu64(part + 0x20)); // the copy's last words, left in a3 / t0
                setReg64(ctx, 8, g.ldu64(part + 0x28));
                call(rdram, ctx, runtime, 0x24BE90u, {combined, base, 2}); // RwMatrixTransform
                g.stu64(row, g.ldu64(combined + 0x30));
                g.st32(row + 8, g.ld32(combined + 0x38));
            }
            points = positions;
        }
        ctx->f[12] = time;
        call(rdram, ctx, runtime, 0x15AE10u, {shape, points, g.ld32(useBase) != 1 ? matrix : 0});
        if (g.ld32(shape + 0x38) != 0)
            g.st32(node + 0x2C, 1);
    }

    // the animation player
    if (g.ld32(node + 0x10) == 0 || g.ld32(node + 8) == 0)
        return ret(ctx, 0);
    const uint32_t ready = call(rdram, ctx, runtime, 0x203480u, {}); // ReturnTrue
    ctx->f[12] = time;
    if (ready == 0)
        return ret(ctx, 0);
    const float before = g.ldf(g.ld32(g.ld32(node + 8) + 0x20) + 4);
    call(rdram, ctx, runtime, 0x275930u, {g.ld32(g.ld32(node + 8) + 0x20)});
    uint32_t answer = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(node + 8)});
    if (target != 0)
        answer = call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(node + 4) + 4), target});
    const uint32_t flags = g.ld16(node + 0x34);
    const uint32_t clip = g.ld32(g.ld32(node + 8) + 0x20);
    answer = g.ld32(node + 8);
    setReg(ctx, 4, clip);
    setReg(ctx, 5, flags);
    const float now = g.ldf(clip + 4);
    ctx->f[0] = now;
    if ((flags & 1) == 0)
    {
        answer = flags & 0x10;
        if (lt_s(now, before))
        {
            if ((flags & 0x10) != 0)
            {
                g.st32(node + 0x30, 1);
                ctx->f[12] = before;
                call(rdram, ctx, runtime, 0x1DBB20u, {object}); // Call255168Float_1DBAE8
                ctx->f[12] = before;
                call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(node + 8) + 0x20)}); // StepTowards
                answer = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(node + 8)});
                if (target != 0)
                    answer = call(rdram, ctx, runtime, 0x1DEDE0u, {g.ld32(g.ld32(node + 4) + 4), target});
            }
            else
            {
                ctx->f[12] = 0.0f;
                answer = call(rdram, ctx, runtime, 0x276498u, {}); // StepTowards(clip, 0)
                g.st32(node + 0x2C, 1);
            }
        }
    }
    if (const uint32_t callback = g.ld32(node + 0xC); callback != 0)
        answer = call(rdram, ctx, runtime, 0x107F58u, {callback});
    ret(ctx, answer);
}
} // namespace fn_00164728

// ===== 0x164B70 UpdateSlots_164B70 (was 00164b70_UpdateSlots_164B70.cpp) =====
// 0x164B70 UpdateSlots_164B70(obj, dt in f12): when ReturnTrue (0x203480) says so, updates each of the obj->+0x6490
// live slots (0x60 slots of 0x6C bytes from +0x3C0C; live: +0 set, +0x30 clear) with UpdateSlot_164728
// (0x164728)(obj, slot, Addr6F8948 (0x1D8030)->+0xC->+4, dt), noting those that end with +0x2C set; then for each
// noted slot calls its callback +0x4C (when set) with (slot, slot->+0x5C) and FinishSlot_164248 (0x164248)(obj,
// slot).
#include "ps2x_decomp.h"
namespace fn_00164b70 {
PS2X_DECOMP(0x164B70, UpdateSlots_164B70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x220);
    const uint32_t done = frame.at(0x10); // up to 0x60 slot pointers
    if (call(rdram, ctx, runtime, 0x203480u) == 0)
        return retVoid(ctx);
    uint32_t live = g.ld32(obj + 0x6490);
    const uint32_t holder = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t world = g.ld32(g.ld32(holder + 0xC) + 4);
    uint32_t v0 = holder, count = 0;
    if (live != 0)
    {
        uint32_t slot = obj + 0x3C0C;
        for (int32_t index = 0;;)
        {
            if (g.ld32(slot) != 0 && g.ld32(slot + 0x30) == 0)
            {
                ctx->f[12] = dt;
                call(rdram, ctx, runtime, 0x164728u, {obj, slot, world});
                if (g.ld32(slot + 0x2C) != 0)
                {
                    g.st32(done + count * 4, slot);
                    ++count;
                }
                --live;
            }
            ++index;
            slot += 0x6C;
            v0 = index < 0x60 ? 1u : 0u;
            if (v0 == 0 || live == 0)
                break;
        }
    }
    if (count == 0)
        return ret(ctx, v0);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t slot = g.ld32(done + i * 4);
        if (const uint32_t callback = g.ld32(slot + 0x4C); callback != 0)
            call(rdram, ctx, runtime, callback, {slot, g.ld32(slot + 0x5C)});
        call(rdram, ctx, runtime, 0x164248u, {obj, g.ld32(done + i * 4)});
    }
    ret(ctx, 0u);
}
} // namespace fn_00164b70

// ===== 0x164CA0 OrientFrames_164CA0 (was 00164ca0_OrientFrames_164CA0.cpp) =====
// 0x164CA0 OrientFrames_164CA0(obj, find, a2, a3, pos, dir): clears obj+0x6B1C; the list is obj+0x6AFC when find is 0,
// else func_163B38 (0x163B38)(obj, find, a2, a3, 8, 0, 0, 0). For each of its list+0x20 entries (a byte counter), the
// entry's frame (*(*(entry+4)+4) when *entry is set, else the word at 4) gets a matrix built from dir: at =
// Vec3Normalize (0x24EA20)(dir), right = normalize(up x at) with up = (0, 1, 0), or (0, 0, 1) x at when |at.y| > 0.7,
// up = at x right, pos copied in, and RwFrameTransform (0x2267A0)(frame, matrix, 0). Returns the list.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00164ca0 {
namespace
{
    struct Vec3
    {
        float x, y, z;
    };
} // namespace

PS2X_DECOMP(0x164CA0, OrientFrames_164CA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t find = arg(ctx, 1);
    const uint32_t pos = arg(ctx, 4);
    const uint32_t dir = arg(ctx, 5);
    const Frame frame(ctx, 0xD0);
    g.st32(obj + 0x6B1C, 0);
    const uint32_t list = find == 0 ? obj + 0x6AFC
                                    : call(rdram, ctx, runtime, 0x163B38u, {obj, find, arg(ctx, 2), arg(ctx, 3), 8, 0, 0, 0});

    // two fixed axes on the stack: up (0, 1, 0) at sp+0 and forward (0, 0, 1) at sp+0x10
    const Vec3 up{0.0f, 1.0f, 0.0f}, fwd{0.0f, 0.0f, 1.0f};
    g.stf(frame.at(0x00), up.x);
    g.stf(frame.at(0x04), up.y);
    g.stf(frame.at(0x08), up.z);
    g.stf(frame.at(0x10), fwd.x);
    g.stf(frame.at(0x14), fwd.y);
    g.stf(frame.at(0x18), fwd.z);
    ctx->f[0] = 1.0f;

    const uint32_t matrix = frame.at(0x20);
    const uint32_t right = matrix, upOut = matrix + 0x10, at = matrix + 0x20, posOut = matrix + 0x30;
    const auto load = [&](uint32_t p) { return Vec3{g.ldf(p), g.ldf(p + 4), g.ldf(p + 8)}; };
    const auto store = [&](uint32_t p, const Vec3 &v) {
        g.stf(p, v.x);
        g.stf(p + 8, v.z);
        g.stf(p + 4, v.y);
    };
    // PS2RECOMP-QUIRK: the cross products and abs.s / c.lt.s go through the recompiler's FPU helpers.
    if (g.ld32(list + 0x20) != 0)
    {
        uint8_t i = 0;
        do
        {
            const uint32_t entry = g.ld32(list + 4u * i);
            const uint32_t owner = g.ld32(entry) != 0 ? g.ld32(entry + 4) : 0;
            const uint32_t target = g.ld32(owner + 4);
            call(rdram, ctx, runtime, 0x24EA20u, {at, dir});
            const Vec3 n = load(at);
            Vec3 r;
            if (lt_s(fbits(0x3F333333u), abs_s(n.y))) // 0.7
            {
                r.x = sub_s(mul_s(n.y, fwd.z), mul_s(n.z, fwd.y));
                r.z = sub_s(mul_s(n.x, fwd.y), mul_s(n.y, fwd.x));
                r.y = sub_s(mul_s(n.z, fwd.x), mul_s(n.x, fwd.z));
            }
            else
            {
                r.x = sub_s(mul_s(up.y, n.z), mul_s(up.z, n.y));
                r.z = sub_s(mul_s(up.x, n.y), mul_s(up.y, n.x));
                r.y = sub_s(mul_s(up.z, n.x), mul_s(up.x, n.z));
            }
            store(right, r);
            call(rdram, ctx, runtime, 0x24EA20u, {right, right});
            const Vec3 a = load(at), rn = load(right);
            Vec3 u;
            u.x = sub_s(mul_s(a.y, rn.z), mul_s(a.z, rn.y));
            u.z = sub_s(mul_s(a.x, rn.y), mul_s(a.y, rn.x));
            u.y = sub_s(mul_s(a.z, rn.x), mul_s(a.x, rn.z));
            store(upOut, u);
            ctx->f[0] = u.z;
            g.stu64(posOut, g.ldu64(pos));
            g.st32(posOut + 8, g.ld32(pos + 8));
            call(rdram, ctx, runtime, 0x2267A0u, {target, right, 0});
            i = uint8_t(i + 1);
        } while (i < g.ld32(list + 0x20));
    }
    ret(ctx, list);
}
} // namespace fn_00164ca0

// ===== 0x164EC0 FileStatics_164EC0 (was 00164ec0_FileStatics_164EC0.cpp) =====
// 0x164EC0 FileStatics_164EC0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the list at 0x6BF5E0 is set up (func_1FEF98 (0x1FEF98)) and the
// word
// at 0x6BF5E8 = func_1FC9A8 (0x1FC9A8)(0x693ED0); else the list is destroyed (func_1FEFB0 (0x1FEFB0)(list, 2))
#include "ps2x_decomp.h"
namespace fn_00164ec0 {
PS2X_DECOMP(0x164EC0, FileStatics_164EC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            call(rdram, ctx, runtime, 0x1FEF98u, {0x6BF5E0u});
            g.st32(0x6BF5E8u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x693ED0u}));
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FEFB0u, {0x6BF5E0u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00164ec0

// ===== 0x164F28 EaseInOut (was 00164f28_EaseInOut.cpp) =====
// 0x164F28 EaseInOut(t f12, in f13, out f14): an ease-in / ease-out curve: returns t when in + out is 0;
// in and out are scaled down to add up to 1 when they add up to more; with k = 1 / (2 - in - out): k / in * t * t
// for t < in, k * (2t - in) up to 1 - out, else 1 - k / out * (1 - t) * (1 - t) (in f0)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00164f28 {
PS2X_DECOMP(0x164F28, EaseInOut, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const float t = farg(ctx, 0);
    float in = farg(ctx, 1), out = farg(ctx, 2);
    const float sum = FPU_ADD_S(in, out);
    if (setCC(ctx, FPU_C_EQ_S(sum, 0.0f)))
    {
        fret(ctx, t);
        return;
    }
    if (setCC(ctx, FPU_C_LT_S(1.0f, sum)))
    {
        out = FPU_DIV_S(out, sum);
        in = FPU_DIV_S(in, sum);
    }
    const bool early = setCC(ctx, FPU_C_LT_S(t, in));
    const float k = FPU_DIV_S(1.0f, FPU_SUB_S(FPU_SUB_S(2.0f, in), out));
    if (early)
    {
        fret(ctx, FPU_MUL_S(FPU_MUL_S(FPU_DIV_S(k, in), t), t));
        return;
    }
    const float outStart = FPU_SUB_S(1.0f, out);
    if (setCC(ctx, FPU_C_LT_S(t, outStart)))
    {
        fret(ctx, FPU_MUL_S(k, FPU_SUB_S(FPU_ADD_S(t, t), in)));
        return;
    }
    const float rest = FPU_SUB_S(1.0f, t);
    fret(ctx, FPU_SUB_S(1.0f, FPU_MUL_S(FPU_MUL_S(FPU_DIV_S(k, out), rest), rest)));
}
} // namespace fn_00164f28

// ===== 0x164FF8 Destruct_164FF8 (was 00164ff8_Destruct_164FF8.cpp) =====
// 0x164FF8 Destruct_164FF8(obj, flags): vtable +4 = 0x693EB0; takes obj off the lists 0x6BF880, 0x6BF888, 0x6BF890 and
// 0x6F8888 (func_1FEC30 (0x1FEC30)(obj, list)), func_1FEB08 (0x1FEB08)(0x6BF5E0), then the base func_1FF188
// (0x1FF188)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00164ff8 {
PS2X_DECOMP(0x164FF8, Destruct_164FF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), flags = reg64(ctx, 5);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x693EB0u);
    for (const uint32_t list : {0x6BF880u, 0x6BF888u, 0x6BF890u, 0x6F8888u})
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, list);
        call(rdram, ctx, runtime, 0x1FEC30u);
    }
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6BF5E0u});
    setReg64(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1FF188u);
    retVoid(ctx);
}
} // namespace fn_00164ff8

// ===== 0x165090 HandleSlotMessage_165090 (was 00165090_HandleSlotMessage_165090.cpp) =====
// 0x165090 HandleSlotMessage_165090(self, msg): message handler of the slots: message [0x6F8888] updates them
// (UpdateSlots_164B70 with the step [Addr6F8948()+8] * +0x24, when +0x1C is set); [0x6BF888] closes them
// (CloseSlots_165188(self, 0)); [0x6BF880] forgets every key (+0x100C, 0x2C bytes each, count +0x648C) that
// FindByKey16 no longer finds (ForgetKey16).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00165090 {
PS2X_DECOMP(0x165090, HandleSlotMessage_165090, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x20}, {16, 0x30}, {18, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    const auto finish = [&]() {
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, g.ld32(0x6F8888u));
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    setReg64(ctx, 17, selfReg);
    if (id == g.ld32(0x6F8888u))
    {
        call(rdram, ctx, runtime, 0x1D8030u, {}); // Addr6F8948()
        const uint32_t step = static_cast<uint32_t>(reg64(ctx, 2));
        setReg64(ctx, 3, reg64(ctx, 2));
        setReg(ctx, 2, g.ld32(step + 0x1Cu));
        if (g.ld32(step + 0x1Cu) == 0)
            return finish();
        ctx->f[0] = g.ldf(step + 0x24u);
        setReg64(ctx, 4, selfReg);
        ctx->f[12] = mul_s(g.ldf(step + 8u), ctx->f[0]);
        call(rdram, ctx, runtime, 0x164B70u, {}); // UpdateSlots_164B70(self, step)
        return finish();
    }
    setReg(ctx, 2, 0x6C0000u);
    setReg(ctx, 3, g.ld32(0x6BF888u));
    if (id == g.ld32(0x6BF888u))
    {
        setReg64(ctx, 4, selfReg);
        setReg(ctx, 5, 0u);
        call(rdram, ctx, runtime, 0x165188u, {}); // CloseSlots_165188(self, 0)
        return finish();
    }
    setReg(ctx, 3, g.ld32(0x6BF880u));
    if (id != g.ld32(0x6BF880u))
        return finish();
    setReg(ctx, 2, g.ld32(self + 0x648Cu));
    setReg(ctx, 18, 0u);
    if (g.ld32(self + 0x648Cu) == 0)
        return finish();
    uint32_t key = self + 0x100Cu;
    for (uint32_t i = 0;;)
    {
        setReg(ctx, 16, key);
        setReg(ctx, 4, g.ld32(key));
        setReg(ctx, 5, 0u);
        bool forget = false;
        if (g.ld32(key) != 0)
        {
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, 0u);
            call(rdram, ctx, runtime, 0x2018F0u, {}); // FindByKey16(key, 0, 0, 0)
            forget = reg64(ctx, 2) == 0;
        }
        if (forget)
        {
            setReg(ctx, 5, g.ld32(key));
            setReg64(ctx, 4, selfReg);
            call(rdram, ctx, runtime, 0x162F50u, {}); // ForgetKey16(self, key)
        }
        setReg(ctx, 2, g.ld32(self + 0x648Cu));
        ++i;
        setReg(ctx, 18, i);
        key += 0x2Cu;
        const bool more = static_cast<uint64_t>(i) < sext(g.ld32(self + 0x648Cu));
        setReg(ctx, 2, more ? 1u : 0u);
        setReg(ctx, 16, key);
        if (!more)
            break;
    }
    finish();
}
} // namespace fn_00165090

// ===== 0x165188 CloseSlots_165188 (was 00165188_CloseSlots_165188.cpp) =====
// 0x165188 CloseSlots_165188(obj, key): with the flag 0x338664 set meanwhile, goes through the 96 slots of 0x6C bytes
// at obj+0x3C0C while obj+0x6490 is set: a used slot (+0) whose owner +0x64 matches key (any when key is 0, or when
// the slot has none) gets its callback (+0x4C, called with the slot and +0x5C) and is closed (func_164248
// (0x164248)(obj, slot)). Returns 0.
#include "ps2x_decomp.h"
namespace fn_00165188 {
PS2X_DECOMP(0x165188, CloseSlots_165188, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t key = reg64(ctx, 5); // compared as the whole register
    const Frame frame(ctx, 0x90);
    g.st32(0x338664u, 1);
    if (g.ld32(obj + 0x6490) != 0)
    {
        for (uint32_t slot = obj + 0x3C0C; slot < obj + 0x648C; slot += 0x6C)
        {
            if (g.ld32(slot) != 0)
            {
                const int64_t owner = static_cast<int32_t>(g.ld32(slot + 0x64));
                if (key == 0 || owner == 0 || static_cast<uint64_t>(owner) == key)
                {
                    if (const uint32_t callback = g.ld32(slot + 0x4C); callback != 0)
                    {
                        setReg(ctx, 4, slot);
                        setReg(ctx, 5, g.ld32(slot + 0x5C));
                        call(rdram, ctx, runtime, callback);
                    }
                    call(rdram, ctx, runtime, 0x164248u, {obj, slot});
                }
            }
            if (slot + 0x6C >= obj + 0x648C || g.ld32(obj + 0x6490) == 0)
                break;
        }
    }
    g.st32(0x338664u, 0);
    ret(ctx, 0u);
}
} // namespace fn_00165188

// ===== 0x165290 FindHookedPlugin_165290 (was 00165290_FindHookedPlugin_165290.cpp) =====
// 0x165290 FindHookedPlugin_165290(obj, out): when *out is still 0, goes through the chain of plugin tables from
// obj+4 (each +4 -> the next) and their used entries (CountUsedPluginEntries_286E90 / GetTableEntry16_286E60); at
// the first entry whose name + 2 (GetField0_287080) the hook at 0x7310B0 says no to (hook(0x693E40, name + 2)),
// *out = its first array entry (GetField4_287088, then GetArrayEntry_2870B0(entry, 0)). Returns obj.

// PS2RECOMP-QUIRK: the count test (blez on the callee's 64-bit result) looks at the low 32 bits only in PS2Recomp;
// the real EE tests all 64 bits (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
namespace fn_00165290 {
PS2X_DECOMP(0x165290, FindHookedPlugin_165290, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    static const struct { int reg; uint32_t at; } saves[] = {{22, 0x30}, {23, 0x20}, {16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}, {20, 0x50}, {21, 0x40}, {30, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t objReg = reg64(ctx, 4), outReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    setReg64(ctx, 23, outReg);
    setReg64(ctx, 22, objReg);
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
    uint32_t table = g.ld32(obj + 4u);
    setReg(ctx, 18, table);
    if (table == 0)
        return finish();
    table = g.ld32(table + 4u);
    setReg(ctx, 18, table);
    setReg(ctx, 30, 0x730000u);
    if (table == 0)
        return finish();
    for (;;)
    {
        setReg(ctx, 4, table);
        setReg(ctx, 17, 0u);
        call(rdram, ctx, runtime, 0x286E90u, {}); // CountUsedPluginEntries_286E90(table)
        const uint64_t count = reg64(ctx, 2);
        setReg64(ctx, 19, count);
        setReg(ctx, 2, 0u);
        bool found = false;
        if (static_cast<int32_t>(count) > 0) // PS2RECOMP-QUIRK: low 32 bits only
        {
            setReg(ctx, 21, 0x73108Cu);
            setReg(ctx, 20, 0x690000u);
            for (uint64_t i = 0;;)
            {
                setReg64(ctx, 5, i);
                setReg(ctx, 4, table);
                call(rdram, ctx, runtime, 0x286E60u, {}); // GetTableEntry16_286E60(table, i)
                const uint64_t entry = reg64(ctx, 2);
                setReg64(ctx, 16, entry);
                setReg64(ctx, 4, entry);
                call(rdram, ctx, runtime, 0x287080u, {}); // GetField0_287080(entry): its name
                const uint32_t hook = g.ld32(0x7310B0u);
                setReg(ctx, 3, hook);
                setReg(ctx, 5, static_cast<uint32_t>(reg64(ctx, 2)) + 2u);
                setReg(ctx, 4, 0x693E40u);
                call(rdram, ctx, runtime, hook, {}); // hook(0x693E40, name + 2)
                ++i;
                setReg64(ctx, 17, i);
                if (reg64(ctx, 2) == 0)
                {
                    setReg64(ctx, 4, entry);
                    call(rdram, ctx, runtime, 0x287088u, {}); // GetField4_287088(entry)
                    setReg64(ctx, 4, entry);
                    setReg(ctx, 5, 0u);
                    call(rdram, ctx, runtime, 0x2870B0u, {}); // GetArrayEntry_2870B0(entry, 0)
                    g.st32(out, static_cast<uint32_t>(reg64(ctx, 2)));
                    found = true;
                    break;
                }
                const bool more = static_cast<int64_t>(i) < static_cast<int64_t>(count);
                setReg(ctx, 2, more ? 1u : 0u);
                setReg64(ctx, 5, i);
                if (!more)
                    break;
            }
            if (!found)
                setReg(ctx, 2, 0u);
        }
        if (found)
            return finish();
        const uint32_t next = g.ld32(table + 4u);
        setReg(ctx, 4, next);
        setReg(ctx, 18, next);
        if (next == 0)
            break;
        table = next;
    }
    finish();
}
} // namespace fn_00165290

// ===== 0x1653C8 AddSlot16 (was 001653c8_AddSlot16.cpp) =====
// 0x1653C8 AddSlot16(obj): the index of the first free 16-byte slot (all four words 0) among obj's slots (from +8,
// count: byte at +0x1008), or else the count, which then goes up by one (a new slot at the end). Returns the index.
#include "ps2x_decomp.h"
namespace fn_001653c8 {
PS2X_DECOMP(0x1653C8, AddSlot16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld8(obj + 0x1008);
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t e = obj + 8 + i * 16;
        if (g.ld32(e) == 0 && g.ld32(e + 4) == 0 && g.ld32(e + 8) == 0 && g.ld32(e + 0xC) == 0)
            return ret(ctx, i);
    }
    g.st8(obj + 0x1008, static_cast<uint8_t>(n + 1));
    ret(ctx, n);
}
} // namespace fn_001653c8

// ===== 0x165478 AllocSlot2C (was 00165478_AllocSlot2C.cpp) =====
// 0x165478 AllocSlot2C(obj): the first free (+0 is 0) 0x2C-byte slot from obj+0x100C among the obj+0x648C in use; if
// none, the next one (the count goes up by one). Returns its address.
#include "ps2x_decomp.h"
namespace fn_00165478 {
PS2X_DECOMP(0x165478, AllocSlot2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint64_t idx = ~0ull;
    if (g.ld32(obj + 0x648C) != 0)
    {
        if (g.ld32(obj + 0x100C) == 0)
            idx = 0;
        else
            for (uint64_t i = 1; i < sext(g.ld32(obj + 0x648C)); ++i) // re-read each time, compared as 64-bit registers
                if (g.ld32(static_cast<uint32_t>(i) * 0x2Cu + obj + 0x100C) == 0)
                {
                    idx = i;
                    break;
                }
    }
    uint32_t k = static_cast<uint32_t>(idx);
    if (idx == ~0ull)
    {
        k = g.ld32(obj + 0x648C);
        g.st32(obj + 0x648C, k + 1);
    }
    ret(ctx, obj + (k * 0x2Cu + 0x100C));
}
} // namespace fn_00165478

// ===== 0x1654F8 LoadByName_1654F8 (was 001654f8_LoadByName_1654F8.cpp) =====
// 0x1654F8 LoadByName_1654F8(obj, name): obj->+0x6AF4 = 0; finds name (FindByKey16 (0x2018F0)(name, &kind, 0, 0)); when
// found and the kind string is 0x693DD0 (the compare hook at the word 0x7310B0 says 0): returns the entry's +0x18->+8
// when set, else func_163890 (0x163890)(obj, entry). Otherwise returns obj + 0x6494.
#include "ps2x_decomp.h"
namespace fn_001654f8 {
PS2X_DECOMP(0x1654F8, LoadByName_1654F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    g.st32(obj + 0x6AF4, 0);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 5, frame.at(0));
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x2018F0u);
    const uint64_t entry = reg64(ctx, 2);
    setReg(ctx, 3, 0x730000u);
    if (entry == 0)
    {
        ret(ctx, obj + 0x6494);
        return;
    }
    const uint32_t compare = g.ld32(0x7310B0u);
    setReg(ctx, 2, compare);
    if (call(rdram, ctx, runtime, compare, {0x693DD0u, g.ld32(frame.at(0))}) != 0)
    {
        ret(ctx, obj + 0x6494);
        return;
    }
    const uint32_t loaded = g.ld32(g.ld32(static_cast<uint32_t>(entry) + 0x18) + 8);
    if (loaded != 0)
    {
        ret(ctx, loaded);
        return;
    }
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, entry);
    call(rdram, ctx, runtime, 0x163890u);
    retVoid(ctx);
}
} // namespace fn_001654f8

// ===== 0x165588 CopyClumpData_165588 (was 00165588_CopyClumpData_165588.cpp) =====
// 0x165588 CopyClumpData_165588(obj, item): for an item whose name (+0x14) is not "rwID_RWS" (0x693DD0, through the
// string compare in RwEngineInstance 0x7310B0) clears item->+0x18->+8 and, when item->+0x10 is set, stores there a
// fresh copy (Alloc 0x2023C0 with 2) of the 0x668-byte block from MakeBlock_163890 (0x163890)(obj, item), copied 32
// bytes at a time as the game does.
#include "ps2x_decomp.h"
namespace fn_00165588 {
PS2X_DECOMP(0x165588, CopyClumpData_165588, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    setReg(ctx, 3, 0x730000u);
    call(rdram, ctx, runtime, g.ld32(0x7310B0u), {g.ld32(item + 0x14), 0x693DD0u});
    if (reg64(ctx, 2) != 0)
        return retVoid(ctx);
    const uint32_t target = g.ld32(item + 0x18);
    g.st32(target + 8, 0);
    setReg(ctx, 5, item);
    if (g.ld32(item + 0x10) == 0)
        return retVoid(ctx);
    const uint32_t from = call(rdram, ctx, runtime, 0x163890u, {obj, item});
    const uint32_t copy = call(rdram, ctx, runtime, 0x2023C0u, {0x668, 2});
    setReg(ctx, 4, copy);
    uint32_t s = from, d = copy;
    for (; s != from + 0x660; s += 0x20, d += 0x20)
    {
        const uint64_t a = g.ldu64(s), b = g.ldu64(s + 8), c = g.ldu64(s + 0x10), e = g.ldu64(s + 0x18);
        g.stu64(d, a);
        g.stu64(d + 8, b);
        g.stu64(d + 0x10, c);
        g.stu64(d + 0x18, e);
        setReg64(ctx, 5, a);
        setReg64(ctx, 6, b);
        setReg64(ctx, 7, c);
        setReg64(ctx, 8, e);
    }
    const uint64_t last = g.ldu64(s);
    g.stu64(d, last);
    setReg(ctx, 3, d);
    g.st32(target + 8, copy);
    setReg64(ctx, 2, last);
    retVoid(ctx);
}
} // namespace fn_00165588

// ===== 0x1656B8 FreeIfNotFound_1656B8 (was 001656b8_FreeIfNotFound_1656B8.cpp) =====
// 0x1656B8 FreeIfNotFound_1656B8(unused, x): unless the function at 0x7310B0 finds something
// (fn(x->+0x14, 0x693DD0)), frees x->+0x18->+8 (func_2022E0 (0x2022E0)) when set and clears it
#include "ps2x_decomp.h"
namespace fn_001656b8 {
PS2X_DECOMP(0x1656B8, FreeIfNotFound_1656B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 1);
    if (call(rdram, ctx, runtime, g.ld32(0x7310B0u), {g.ld32(x + 0x14), 0x693DD0u}) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t p = g.ld32(x + 0x18);
    if (g.ld32(p + 8) != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(p + 8)});
        g.st32(p + 8, 0);
    }
    retVoid(ctx);
}
} // namespace fn_001656b8

// ===== 0x165718 SetSlotByte (was 00165718_SetSlotByte.cpp) =====
// 0x165718 SetSlotByte(unused, list, value): byte +4 of entry (byte +0x28) of the 4-byte-entry array at +0x24 = value.
#include "ps2x_decomp.h"
namespace fn_00165718 {
PS2X_DECOMP(0x165718, SetSlotByte, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 1);
    const uint32_t entry = g.ld32(list + 0x24) + g.ld8(list + 0x28) * 4u;
    g.st8(entry + 4, static_cast<uint8_t>(arg(ctx, 2)));
    retVoid(ctx);
}
} // namespace fn_00165718

// ===== 0x165730 GetCurrentSlotByte (was 00165730_GetCurrentSlotByte.cpp) =====
// 0x165730 GetCurrentSlotByte(obj): byte +4 of slot (byte +0x28) of the table at +0x24 of p.
#include "ps2x_decomp.h"
namespace fn_00165730 {
PS2X_DECOMP(0x165730, GetCurrentSlotByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    ret(ctx, g.ld8(g.ld32(obj + 0x24) + (g.ld8(obj + 0x28) << 2) + 4));
}
} // namespace fn_00165730

// ===== 0x165748 GetSlotByte (was 00165748_GetSlotByte.cpp) =====
// 0x165748 GetSlotByte(value, value2): byte +4 of the 4-byte slot (b & 0xFF) of the table at p.
#include "ps2x_decomp.h"
namespace fn_00165748 {
PS2X_DECOMP(0x165748, GetSlotByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1), value2 = arg(ctx, 2);
    ret(ctx, g.ld8(value + ((value2 & 255u) << 2) + 4));
}
} // namespace fn_00165748

// ===== 0x165760 AnyByteSet24 (was 00165760_AnyByteSet24.cpp) =====
// 0x165760 AnyByteSet24(_, p): 1 if any of the first (byte p+0x24) bytes at p+7, p+11, p+15 ... (every 4th) is set,
// else 0.
#include "ps2x_decomp.h"
namespace fn_00165760 {
PS2X_DECOMP(0x165760, AnyByteSet24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    const uint8_t n = g.ld8(p + 0x24);
    for (uint8_t i = 0; i < n; ++i)
        if (g.ld8(p + 7 + i * 4u) != 0)
            return ret(ctx, 1);
    ret(ctx, 0);
}
} // namespace fn_00165760

// ===== 0x1657A8 GetByte24_1657A8 (was 001657a8_GetByte24_1657A8.cpp) =====
// 0x1657A8 GetByte24_1657A8(obj): the byte at +0x24 of the object.
#include "ps2x_decomp.h"
namespace fn_001657a8 {
PS2X_DECOMP(0x1657A8, GetByte24_1657A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    ret(ctx, g.ld8(obj + 0x24));
}
} // namespace fn_001657a8

// ===== 0x1657B0 CallFindByKey16Ex_1657B0 (was 001657b0_CallFindByKey16Ex_1657B0.cpp) =====
// 0x1657B0 CallFindByKey16Ex_1657B0(obj): FindByKey16 (0x2018F0)(*obj, buf, 0, buf + 4), then returns buf->+4
#include "ps2x_decomp.h"
namespace fn_001657b0 {
PS2X_DECOMP(0x1657B0, CallFindByKey16Ex_1657B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const Frame frame(ctx, 0x20); // its stack frame (buffers the callees fill)
    call(rdram, ctx, runtime, 0x2018F0u, {g.ld32(obj), frame.at(0), 0, frame.at(4)});
    ret(ctx, g.ld32(frame.at(4)));
}
} // namespace fn_001657b0

// ===== 0x1657E0 SetField28_1657E0 (was 001657e0_SetField28_1657E0.cpp) =====
// 0x1657E0 SetField28_1657E0(obj, value): the word at +0x28 of the object = value.
#include "ps2x_decomp.h"
namespace fn_001657e0 {
PS2X_DECOMP(0x1657E0, SetField28_1657E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), value = arg(ctx, 2);
    g.st32(obj + 0x28, value);
    retVoid(ctx);
}
} // namespace fn_001657e0

// ===== 0x1657E8 IsActiveFlag34 (was 001657e8_IsActiveFlag34.cpp) =====
// 0x1657E8 IsActiveFlag34(_, p): 0 if p->+0 is 0; else 1 if p->+0x10 is 0; else bit 0 of the halfword p->+0x34.
#include "ps2x_decomp.h"
namespace fn_001657e8 {
PS2X_DECOMP(0x1657E8, IsActiveFlag34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    if (g.ld32(p) == 0)
        return ret(ctx, 0);
    if (g.ld32(p + 0x10) == 0)
        return ret(ctx, 1);
    ret(ctx, g.ld16(p + 0x34) & 1u);
}
} // namespace fn_001657e8

// ===== 0x165828 GetCurrentSlotByte6 (was 00165828_GetCurrentSlotByte6.cpp) =====
// 0x165828 GetCurrentSlotByte6(r, p): byte +6 of slot (byte p+0x28) of the table at p+0x24, or 0 when p+0 is 0.
#include "ps2x_decomp.h"
namespace fn_00165828 {
PS2X_DECOMP(0x165828, GetCurrentSlotByte6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    if (g.ld32(p) == 0)
        return ret(ctx, 0);
    const uint32_t slot = g.ld8(p + 0x28);
    ret(ctx, g.ld8(g.ld32(p + 0x24) + (slot << 2) + 6));
}
} // namespace fn_00165828

// ===== 0x165850 GetField4IfField0 (was 00165850_GetField4IfField0.cpp) =====
// 0x165850 GetField4IfField0(_, p): p->+4 when p->+0 is set, else 0.
#include "ps2x_decomp.h"
namespace fn_00165850 {
PS2X_DECOMP(0x165850, GetField4IfField0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    ret(ctx, g.ld32(p) == 0 ? 0 : g.ld32(p + 4));
}
} // namespace fn_00165850

// ===== 0x165870 GetField24_165870 (was 00165870_GetField24_165870.cpp) =====
// 0x165870 GetField24_165870(obj): the word at +0x24 of the object.
#include "ps2x_decomp.h"
namespace fn_00165870 {
PS2X_DECOMP(0x165870, GetField24_165870, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    ret(ctx, g.ld32(obj + 0x24));
}
} // namespace fn_00165870

// ===== 0x165878 OrHalf34 (was 00165878_OrHalf34.cpp) =====
// 0x165878 OrHalf34(obj): ORs the third argument (whole register) into the halfword at obj+0x34 (obj = the second
// argument); returns the 64-bit OR.
#include "ps2x_decomp.h"
namespace fn_00165878 {
PS2X_DECOMP(0x165878, OrHalf34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint64_t t1 = (static_cast<uint64_t>(g.ld16(obj + 0x34)) | reg64(ctx, 6));
    g.st16(obj + 0x34, static_cast<uint16_t>(static_cast<uint32_t>(t1)));
    setReg64(ctx, 2, t1);
    retVoid(ctx);
}
} // namespace fn_00165878

// ===== 0x165888 Copy40FromItem4 (was 00165888_Copy40FromItem4.cpp) =====
// 0x165888 Copy40FromItem4(dst, src, out): out->+0x18 = 0, then copies the 0x40 bytes at (src->+4) + 0x10
// to dst (any alignment, 0x20 bytes at a time as the game does); returns src->+4
#include "ps2x_decomp.h"
namespace fn_00165888 {
PS2X_DECOMP(0x165888, Copy40FromItem4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1), out = arg(ctx, 2);
    g.st32(out + 0x18, 0);
    const uint32_t from = g.ld32(src + 4);
    for (uint32_t half = 0; half < 0x40; half += 0x20)
    {
        uint64_t w[4];
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ldu64(from + 0x10 + half + i * 8);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + half + i * 8, w[i]);
        if (half == 0x20)
            setReg64(ctx, 3, w[0]);
    }
    ret(ctx, from);
}
} // namespace fn_00165888

// ===== 0x165898 CopyMatrix_165898 (was 00165898_CopyMatrix_165898.cpp) =====
// 0x165898 CopyMatrix_165898(dst, src): copies the 64-byte matrix at [src +4] +0x10 to dst, 8 bytes at a time
// (the last four words are left in v1 / a1 / a2 / a3, v0 = [src +4]). Nothing calls it directly and no table
// holds its address; funcs2 starts it 4 words early (dead tails).
#include "ps2x_decomp.h"
namespace fn_00165898 {
PS2X_DECOMP(0x165898, CopyMatrix_165898, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0);
    const uint32_t from = g.ld32(arg(ctx, 1) + 4u) + 0x10u;
    setReg(ctx, 2, from - 0x10u);
    for (uint32_t half = 0; half < 0x40u; half += 0x20u)
    {
        uint64_t words[4];
        for (uint32_t k = 0; k < 4u; ++k)
            words[k] = g.ldu64(from + half + 8u * k);
        for (uint32_t k = 0; k < 4u; ++k)
            g.stu64(dst + half + 8u * k, words[k]);
        setReg64(ctx, 3, words[0]);
        setReg64(ctx, 5, words[1]);
        setReg64(ctx, 6, words[2]);
        setReg64(ctx, 7, words[3]);
    }
    retVoid(ctx);
}
} // namespace fn_00165898

// ===== 0x165928 GetMatrix_165928 (was 00165928_GetMatrix_165928.cpp) =====
// 0x165928 GetMatrix_165928(key, out, src): looks key up in src's hierarchy (Query2266F0 (0x206F90)(src),
// FindIndex16 (0x2506E0)(hierarchy, key)) and copies that node's 0x40-byte matrix (GetField8_2506A0 (0x2506A0) +
// 64 * index) to out; for a key it does not have, copies src's own matrix (src+4's +0x10) instead. v0 = the last
// doubleword copied from a node, or src+4's word.
#include "ps2x_decomp.h"
namespace fn_00165928 {
PS2X_DECOMP(0x165928, GetMatrix_165928, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 4), src = reg64(ctx, 6);
    const uint32_t out = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    setReg64(ctx, 4, src);
    const uint32_t hierarchy = call(rdram, ctx, runtime, 0x206F90u);
    setReg(ctx, 4, hierarchy);
    setReg64(ctx, 5, key);
    const uint32_t index = call(rdram, ctx, runtime, 0x2506E0u);
    auto copyMatrix = [&](uint32_t from) {
        uint64_t last = 0;
        for (uint32_t half = 0; half < 0x40; half += 0x20)
        {
            uint64_t d[4];
            for (uint32_t k = 0; k < 4; ++k)
                d[k] = g.ldu64(from + half + k * 8);
            for (uint32_t k = 0; k < 4; ++k)
                g.stu64(out + half + k * 8, d[k]);
            last = d[0];
        }
        return last;
    };
    if (!(index < g.ld32(hierarchy + 4)))
    {
        const uint32_t own = g.ld32(static_cast<uint32_t>(src) + 4);
        copyMatrix(own + 0x10);
        return ret(ctx, own);
    }
    const uint32_t matrices = call(rdram, ctx, runtime, 0x2506A0u, {hierarchy});
    setReg64(ctx, 2, copyMatrix(matrices + index * 64));
    retVoid(ctx);
}
} // namespace fn_00165928

// ===== 0x165AB8 StartOrGetList_165AB8 (was 00165ab8_StartOrGetList_165AB8.cpp) =====
// 0x165AB8 StartOrGetList_165AB8(obj, on, a2, a3, t0, t1): obj->+0x6B1C = 0; when on is set,
// func_163B38 (0x163B38)(obj, on, a2, a3, t0 & 0xFFFF, 0, 0, t1) and returns what that returns; else returns
// obj + 0x6AFC
#include "ps2x_decomp.h"
namespace fn_00165ab8 {
PS2X_DECOMP(0x165AB8, StartOrGetList_165AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 8, reg64(ctx, 8) & 0xFFFF);
    g.st32(obj + 0x6B1C, 0);
    if (reg64(ctx, 5) != 0)
    {
        setReg64(ctx, 11, reg64(ctx, 9));
        setReg64(ctx, 10, 0);
        setReg64(ctx, 9, 0);
        call(rdram, ctx, runtime, 0x163B38u);
    }
    else
    {
        setReg(ctx, 2, obj + 0x6AFC);
    }
    retVoid(ctx);
}
} // namespace fn_00165ab8
