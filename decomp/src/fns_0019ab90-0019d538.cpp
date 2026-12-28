// Hand-written game functions 0x19AB90 to 0x19D538 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x19AB90 StepFade_19AB90
//   0x19AC48 FileStatics_19AC48
//   0x19ACC0 New19A5F8_19ACC0
//   0x19AD08 HandleMessage_19AD08
//   0x19ADA0 StartPreset_19ADA0
//   0x19AE70 RestorePreset_19AE70
//   0x19AF40 Apply_19AF40
//   0x19AFA0 ApplyPreset_19AFA0
//   0x19B068 StaticConstructors_19B068
//   0x19B088 StaticDestructors_19B088
//   0x19B0A8 Construct_19B0A8
//   0x19B268 Destruct_19B268
//   0x19B458 ReadRecords_19B458
//   0x19B798 HandleMessage_19B798
//   0x19B958 StepLevel_19B958
//   0x19BA48 FileStatics_19BA48
//   0x19BAC0 New19B0A8_19BAC0
//   0x19BB08 Start_19BB08
//   0x19BB88 MarkIfKey94_2
//   0x19BBB8 MarkIfKey94
//   0x19BBE8 StopOnMessage_19BBE8
//   0x19BC60 Start_19BC60
//   0x19BCF8 Restart_19BCF8
//   0x19BD80 GetTable339060Float
//   0x19BD98 StaticConstructors_19BD98
//   0x19BDB8 StaticDestructors_19BDB8
//   0x19BDD8 Construct_19BDD8
//   0x19BF60 ReadFrameRecords_19BF60
//   0x19C030 Destruct_19C030
//   0x19C0A8 SyncFramePosition_19C0A8
//   0x19C128 ReadRecords_19C128
//   0x19C278 FileStatics_19C278
//   0x19C2F0 New19C338_19C2F0
//   0x19C338 Construct_19C338
//   0x19C418 Destruct_19C418
//   0x19C520 OnEvent19C520
//   0x19C5A8 OpenStream_19C5A8
//   0x19C628 StaticConstructors_19C628
//   0x19C648 StaticDestructors_19C648
//   0x19C668 LoadNamedResource_19C668
//   0x19C810 BuildCommandTree_19C810
//   0x19CD28 ReadPluginChunks_19CD28
//   0x19D138 SetName_19D138
//   0x19D260 DoNothing_19D260
//   0x19D268 Delete_19D268
//   0x19D298 ChunkWorldName
//   0x19D2A8 ChunkWorldId
//   0x19D2B0 Delete_19D2B0
//   0x19D2E0 ChunkAtomicName
//   0x19D2F0 ChunkAtomicId
//   0x19D2F8 Delete_19D2F8
//   0x19D328 ChunkClumpName
//   0x19D338 ChunkClumpId
//   0x19D340 Delete_19D340
//   0x19D370 ChunkHanimanimationName
//   0x19D380 ChunkHanimanimationId
//   0x19D388 Delete_19D388
//   0x19D3B8 ChunkDmorphanimationName
//   0x19D3C8 ChunkDmorphanimationId
//   0x19D3D0 Delete_19D3D0
//   0x19D400 ChunkKfontName
//   0x19D410 ChunkKfontId
//   0x19D418 Delete_19D418
//   0x19D448 ChunkTexdictionaryName
//   0x19D458 ChunkTexdictionaryId
//   0x19D460 Delete_19D460
//   0x19D490 ChunkBodydefName
//   0x19D4A0 ChunkBodydefId
//   0x19D4A8 Delete_19D4A8
//   0x19D4D8 ChunkRagdolldefName
//   0x19D4E8 ChunkRagdolldefId
//   0x19D4F0 Delete_19D4F0
//   0x19D520 ChunkPolyareaName
//   0x19D530 ChunkPolyareaId
//   0x19D538 Delete_19D538

// ===== 0x19AB90 StepFade_19AB90 (was 0019ab90_StepFade_19AB90.cpp) =====
// 0x19AB90 StepFade_19AB90(obj): level = Addr_339DD8 (0x1D9928)(); mode obj->+0xA4: 1 steps the level towards -1000,
// 2 towards obj->+0xB0 (StepToward339DD8 (0x1D9508)(target, obj->+0x90)); when it got there the mode ends (+0xA4 =
// 0) and the sound handle +0xA8 is stopped (func_1FF460 (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or
// when handle->+0 is 0). Either way obj->+0x44 = the level's current value. Other modes do nothing.
#include "ps2x_decomp.h"
namespace fn_0019ab90 {
PS2X_DECOMP(0x19AB90, StepFade_19AB90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x1D9928u);
    const uint32_t level = reg(ctx, 2);
    const int32_t mode = static_cast<int32_t>(g.ld32(obj + 0xA4));
    uint32_t target;
    if (mode == 1)
        target = 0xFFFFFC18u; // -1000
    else if (mode < 2)
        return ret(ctx, 1);
    else if (mode == 2)
        target = g.ld32(obj + 0xB0);
    else
        return ret(ctx, 2);
    call(rdram, ctx, runtime, 0x1D9508u, {target, g.ld32(obj + 0x90)});
    if (reg64(ctx, 2) != 0)
    {
        g.st32(obj + 0xA4, 0);
        const uint32_t handle = g.ld32(obj + 0xA8);
        setReg(ctx, 4, handle);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    const uint32_t value = g.ld32(level);
    g.st32(obj + 0x44, value);
    ret(ctx, value);
}
} // namespace fn_0019ab90

// ===== 0x19AC48 FileStatics_19AC48 (was 0019ac48_FileStatics_19AC48.cpp) =====
// 0x19AC48 FileStatics_19AC48(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6F8140 = func_1FC9A8 (0x1FC9A8)(0x69A050) and the
// pool
// at 0x6F8148 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x69A050, New19A5F8_19ACC0 (0x19ACC0), 0xB4));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0019ac48 {
PS2X_DECOMP(0x19AC48, FileStatics_19AC48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6F8140u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x69A050u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8148u, 0x69A050u, 0x19ACC0u, 0xB4});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6F8148u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0019ac48

// ===== 0x19ACC0 New19A5F8_19ACC0 (was 0019acc0_New19A5F8_19ACC0.cpp) =====
// 0x19ACC0 New19A5F8_19ACC0(owner): allocates 0xB4 bytes (func_2023C0 (0x2023C0)(0xB4, 2)),
// constructs it with func_19A5F8 (0x19A5F8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0019acc0 {
PS2X_DECOMP(0x19ACC0, New19A5F8_19ACC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xB4, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x19A5F8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0019acc0

// ===== 0x19AD08 HandleMessage_19AD08 (was 0019ad08_HandleMessage_19AD08.cpp) =====
// 0x19AD08 HandleMessage_19AD08(obj, msg): by the message id msg->+0: obj->+0x7C -> func_19ADA0 (0x19ADA0)(obj,
// id); obj->+0x84 -> +0x8C = 0 and func_19AFA0 (0x19AFA0)(obj, 0, obj->+0x44); obj->+0x94 -> +0xA4 = 1;
// obj->+0x9C -> +0xA4 = 2; the id at the word 0x6F8880 -> func_19AB90 (0x19AB90)(obj, id)
#include "ps2x_decomp.h"
namespace fn_0019ad08 {
PS2X_DECOMP(0x19AD08, HandleMessage_19AD08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t id = g.ld32(arg(ctx, 1));
    setReg(ctx, 5, id);
    if (id == g.ld32(obj + 0x7C))
    {
        call(rdram, ctx, runtime, 0x19ADA0u);
        return retVoid(ctx);
    }
    if (id == g.ld32(obj + 0x84))
    {
        g.st32(obj + 0x8C, 0);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, g.ld32(obj + 0x44));
        call(rdram, ctx, runtime, 0x19AFA0u);
        return retVoid(ctx);
    }
    if (id == g.ld32(obj + 0x94))
    {
        g.st32(obj + 0xA4, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(obj + 0x9C))
    {
        g.st32(obj + 0xA4, 2);
        return ret(ctx, 2);
    }
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6F8880u))
        call(rdram, ctx, runtime, 0x19AB90u);
    retVoid(ctx);
}
} // namespace fn_0019ad08

// ===== 0x19ADA0 StartPreset_19ADA0 (was 0019ada0_StartPreset_19ADA0.cpp) =====
// 0x19ADA0 StartPreset_19ADA0(obj): marks obj started (+0x8C = 1). Without a source +0x74 it applies its preset
// (ApplyPreset_19AFA0 (0x19AFA0)(obj, +0x40, +0x44)); otherwise the 0x30 bytes at obj+0x44 are copied to the block at
// Addr_339DD8 (0x1D9928)() and func_2EAD20 (0x2EAD20)(Global6F8A64 (0x1D9908)(), block) sets them.
#include "ps2x_decomp.h"
namespace fn_0019ada0 {
PS2X_DECOMP(0x19ADA0, StartPreset_19ADA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 0x8C, 1);
    if (g.ld32(obj + 0x74) == 0)
    {
        setReg(ctx, 5, g.ld32(obj + 0x40));
        setReg(ctx, 6, g.ld32(obj + 0x44));
        call(rdram, ctx, runtime, 0x19AFA0u);
        return retVoid(ctx);
    }
    call(rdram, ctx, runtime, 0x1D9928u);
    const uint64_t blockWhole = reg64(ctx, 2);
    const uint32_t block = static_cast<uint32_t>(blockWhole);
    // Copied as the game does it, 32 bytes then 16 (the two can overlap).
    uint64_t words[4];
    for (uint32_t i = 0; i < 4; ++i)
        words[i] = g.ldu64(obj + 0x44 + i * 8);
    for (uint32_t i = 0; i < 4; ++i)
        g.stu64(block + i * 8, words[i]);
    for (uint32_t i = 0; i < 2; ++i)
        words[i] = g.ldu64(obj + 0x64 + i * 8);
    for (uint32_t i = 0; i < 2; ++i)
        g.stu64(block + 0x20 + i * 8, words[i]);
    call(rdram, ctx, runtime, 0x1D9908u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, blockWhole);
    call(rdram, ctx, runtime, 0x2EAD20u);
    retVoid(ctx);
}
} // namespace fn_0019ada0

// ===== 0x19AE70 RestorePreset_19AE70 (was 0019ae70_RestorePreset_19AE70.cpp) =====
// 0x19AE70 RestorePreset_19AE70(obj): for a started obj (+0x8C): with a source +0x74 the 0x30 bytes at obj+0x44 are
// copied to the block at Addr_339DD8 (0x1D9928)() and func_2EAD20 (0x2EAD20)(Global6F8A64 (0x1D9908)(), block) sets
// them; without one it applies its preset (ApplyPreset_19AFA0 (0x19AFA0)(obj, +0x40, +0x44)). Returns 0 when not
// started.
#include "ps2x_decomp.h"
namespace fn_0019ae70 {
PS2X_DECOMP(0x19AE70, RestorePreset_19AE70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x1D9928u);
    const uint64_t blockWhole = reg64(ctx, 2);
    const uint32_t block = static_cast<uint32_t>(blockWhole);
    if (g.ld32(obj + 0x8C) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0x74) == 0)
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, g.ld32(obj + 0x40));
        setReg(ctx, 6, g.ld32(obj + 0x44));
        call(rdram, ctx, runtime, 0x19AFA0u);
        return retVoid(ctx);
    }
    // Copied as the game does it, 32 bytes then 16 (the two can overlap).
    uint64_t words[4];
    for (uint32_t i = 0; i < 4; ++i)
        words[i] = g.ldu64(obj + 0x44 + i * 8);
    for (uint32_t i = 0; i < 4; ++i)
        g.stu64(block + i * 8, words[i]);
    for (uint32_t i = 0; i < 2; ++i)
        words[i] = g.ldu64(obj + 0x64 + i * 8);
    for (uint32_t i = 0; i < 2; ++i)
        g.stu64(block + 0x20 + i * 8, words[i]);
    call(rdram, ctx, runtime, 0x1D9908u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, blockWhole);
    call(rdram, ctx, runtime, 0x2EAD20u);
    retVoid(ctx);
}
} // namespace fn_0019ae70

// ===== 0x19AF40 Apply_19AF40 (was 0019af40_Apply_19AF40.cpp) =====
// 0x19AF40 Apply_19AF40(obj): p = func_1D9928 (0x1D9928)(obj); p->+0 and obj->+0x44 = obj->+0xB0; when
// obj->+0x8C is set, func_2EAD20 (0x2EAD20)(func_1D9908 (0x1D9908)(), p)
#include "ps2x_decomp.h"
namespace fn_0019af40 {
PS2X_DECOMP(0x19AF40, Apply_19AF40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = call(rdram, ctx, runtime, 0x1D9928u);
    g.st32(p, g.ld32(obj + 0xB0));
    g.st32(obj + 0x44, g.ld32(obj + 0xB0));
    setReg(ctx, 2, g.ld32(obj + 0x8C));
    if (g.ld32(obj + 0x8C) != 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x1D9908u, {obj});
        call(rdram, ctx, runtime, 0x2EAD20u, {r, p});
    }
    retVoid(ctx);
}
} // namespace fn_0019af40

// ===== 0x19AFA0 ApplyPreset_19AFA0 (was 0019afa0_ApplyPreset_19AFA0.cpp) =====
// 0x19AFA0 ApplyPreset_19AFA0(obj, index, value): copies the 0x30-byte preset index of the table at 0x338BE0 into the
// settings at Addr_339DD8 (0x1D9928)() (any alignment), sets its first word to value and hands it to func_2EAD20
// (0x2EAD20)(Global6F8A64 (0x1D9908)(), settings)
#include "ps2x_decomp.h"
namespace fn_0019afa0 {
PS2X_DECOMP(0x19AFA0, ApplyPreset_19AFA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t index = arg(ctx, 1), value = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x1D9928u);
    const uint64_t settingsWhole = reg64(ctx, 2);
    const uint32_t settings = static_cast<uint32_t>(settingsWhole);
    const uint32_t preset = index * 0x30u + 0x338BE0u;
    uint64_t words[6];
    for (uint32_t i = 0; i < 4; ++i)
        words[i] = g.ldu64(preset + 8 * i);
    for (uint32_t i = 0; i < 4; ++i)
        g.stu64(settings + 8 * i, words[i]);
    for (uint32_t i = 4; i < 6; ++i)
        words[i] = g.ldu64(preset + 8 * i);
    for (uint32_t i = 4; i < 6; ++i)
        g.stu64(settings + 8 * i, words[i]);
    g.st32(settings, value);
    setReg64(ctx, 4, words[2]);
    setReg64(ctx, 5, words[3]);
    call(rdram, ctx, runtime, 0x1D9908u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, settingsWhole);
    call(rdram, ctx, runtime, 0x2EAD20u);
    retVoid(ctx);
}
} // namespace fn_0019afa0

// ===== 0x19B068 StaticConstructors_19B068 (was 0019b068_StaticConstructors_19B068.cpp) =====
// 0x19B068 StaticConstructors_19B068(): runs the static constructors of one source file: func_19AC48 (0x19AC48)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019b068 {
PS2X_DECOMP(0x19B068, StaticConstructors_19B068, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x19AC48u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0019b068

// ===== 0x19B088 StaticDestructors_19B088 (was 0019b088_StaticDestructors_19B088.cpp) =====
// 0x19B088 StaticDestructors_19B088(): runs the static destructors of one source file: func_19AC48 (0x19AC48)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019b088 {
PS2X_DECOMP(0x19B088, StaticDestructors_19B088, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x19AC48u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0019b088

// ===== 0x19B0A8 Construct_19B0A8 (was 0019b0a8_Construct_19B0A8.cpp) =====
// 0x19B0A8 Construct_19B0A8(obj): Construct_19BDD8 (0x19BDD8)(obj), then the holder obj+0x44 {1, 0x69A168} (its
// vtable first set to 0x6A35D0), the vtable +0x34 = 0x69A188, cleared refs +0x4C / +0x54 / +0x5C / +0x78 / +0x80 /
// +0x8C (ClearRef (0x1FEF98)), +0x70 = 1, +0x64 = +0x6C = 0, the rate +0x68 = 48000.0, +0x74 = 0.03, +0x88 = 0,
// +0x98 = +0x9C = 0, +0x94 = -1. Sets the static names 0x6F8110 / 0x6F8118 / 0x6F8128 / 0x6F8120 (func_1FE690
// (0x1FE690)(name, text, 0x69A0A0)) and takes them and 0x6F8880 into the holder (Call1FECD8IfNot701A70 (0x1FF260)
// (obj+0x44, name, 0, 0x8000)). v0 = obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0019b0a8 {
PS2X_DECOMP(0x19B0A8, Construct_19B0A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    static const uint32_t kNames[4][2] = {
        {0x6F8110u, 0x69A080u}, {0x6F8118u, 0x69A0B0u}, {0x6F8128u, 0x69A0D0u}, {0x6F8120u, 0x69A0F0u}};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t holder = obj + 0x44;
    call(rdram, ctx, runtime, 0x19BDD8u);
    g.st32(holder + 4, 0x6A35D0u);
    g.st32(obj + 0x44, 1);
    g.st32(obj + 0x48, 0x69A168u);
    g.st32(obj + 0x34, 0x69A188u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C, 0x69A188u});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x54});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x5C});
    ctx->f[1] = fbits(0x473B8000u); // 48000.0
    ctx->f[0] = fbits(0x3CF5C28Fu); // 0.03
    g.st32(obj + 0x70, 1);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x6C, 0);
    g.stf(obj + 0x68, ctx->f[1]);
    g.stf(obj + 0x74, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x78});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x80});
    g.st32(obj + 0x88, 0);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x8C});
    g.st32(obj + 0x98, 0);
    g.st32(obj + 0x9C, 0);
    g.st32(obj + 0x94, 0xFFFFFFFFu);
    for (const auto &name : kNames)
    {
        call(rdram, ctx, runtime, 0x1FE690u, {name[0], name[1], 0x69A0A0u});
        call(rdram, ctx, runtime, 0x1FF260u, {holder, name[0], 0, 0x8000});
    }
    call(rdram, ctx, runtime, 0x1FF260u, {holder, 0x6F8880u, 0, 0x8000});
    ret(ctx, obj);
}
} // namespace fn_0019b0a8

// ===== 0x19B268 Destruct_19B268 (was 0019b268_Destruct_19B268.cpp) =====
// 0x19B268 Destruct_19B268(obj, flags): sets the vtables obj+0x48 = 0x69A168 and +0x34 = 0x69A188, releases from the
// holder obj+0x44 (ReleaseRef (0x1FEC30)) and destroys (func_1FEB08 (0x1FEB08)) the refs +0x4C / +0x54 / +0x5C /
// +0x80 / +0x78 / +0x8C and the static names 0x6F8110 / 0x6F8118 / 0x6F8128 / 0x6F8120, releases 0x6F8880, runs
// the ref destructors (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)) for +0x8C / +0x80 / +0x78 / +0x5C / +0x54 / +0x4C,
// then Dtor_6A35D0 (0x1FF188)(holder, 0) and Destruct_19C030 (0x19C030)(obj, flags). v0 = its result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0019b268 {
PS2X_DECOMP(0x19B268, Destruct_19B268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t holder = obj + 0x44;
    g.st32(frame.at(0), arg(ctx, 1));
    g.st32(obj + 0x48, 0x69A168u);
    g.st32(obj + 0x34, 0x69A188u);
    for (const uint32_t ref : {obj + 0x4C, obj + 0x54, obj + 0x5C, obj + 0x80, obj + 0x78, obj + 0x8C, 0x6F8110u,
                               0x6F8118u, 0x6F8128u, 0x6F8120u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, ref});
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8880u});
    for (const uint32_t off : {0x8Cu, 0x80u, 0x78u, 0x5Cu, 0x54u, 0x4Cu})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    call(rdram, ctx, runtime, 0x1FF188u, {holder, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x19C030u, {obj, g.ld32(frame.at(0))})), retVoid(ctx));
}
} // namespace fn_0019b268

// ===== 0x19B458 ReadRecords_19B458 (was 0019b458_ReadRecords_19B458.cpp) =====
// 0x19B458 ReadRecords_19B458(obj, src): ReadFrameRecords_19BF60 (0x19BF60)(obj, src) first, then the chunk reader
// on the stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6F8154)) walks the records {size, type, value at
// +8} until a size of 0. By type (a table at 0x69A120 for 0-17): references through AssignRef1FECD8 (0x1FF3D0) into
// obj+0x4C ("RwMatrix*"), +0x54, +0x80, +0x78 and Call1FEB08Then1FE690 (0x1FF380) into +0x5C / +0x8C; 3 restarts
// (Restart_19BCF8); words / floats into obj+0x70, +0x74, +0x6C and the light obj->+0x40 (+0x58 / +0x5C / +0x90 /
// +0x94, positive floats +0x88 / +0x8C, flag 4 of +0x4C), telling the light's handler (+0x48) through
// CallHandlerEntryByRef (0x2D9C40) / CallHandlerEntryFloatRef (0x2D9D48); 16 looks a float up (GetTable339060Float
// 0x19BD80) for +0x68 and the light's +0x54. Each step moves the cursor by the size and calls SkipToNextChunk
// (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0019b458 {
PS2X_DECOMP(0x19B458, ReadRecords_19B458, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), src = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    const uint32_t assignRef = 0x1FF3D0u, assignOther = 0x1FF380u, tellFloat = 0x2D9D48u;

    call(rdram, ctx, runtime, 0x19BF60u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6F8154u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);

    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t value = record + 8;
        const uint32_t light = g.ld32(obj + 0x40);
        // tells the light's handler (when it has one) a float setting
        const auto tell = [&](uint32_t what, float setting) {
            const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48);
            if (handler != 0)
            {
                ctx->f[12] = setting;
                call(rdram, ctx, runtime, tellFloat, {handler, what, 1});
            }
        };
        switch (g.ld32(record + 4))
        {
        case 0:
            call(rdram, ctx, runtime, assignRef, {obj + 0x44, obj + 0x4C, value, 0x69A110u}); // "RwMatrix*"
            break;
        case 1:
            call(rdram, ctx, runtime, assignRef, {obj + 0x44, obj + 0x54, value, 0});
            break;
        case 2:
            call(rdram, ctx, runtime, assignOther, {obj + 0x5C, value, 0});
            break;
        case 3:
            setReg64(ctx, 4, objWhole); // the whole register
            setReg(ctx, 5, value);
            call(rdram, ctx, runtime, 0x19BCF8u, {});
            break;
        case 4:
            g.st32(obj + 0x70, g.ld32(value));
            break;
        case 5:
            call(rdram, ctx, runtime, assignRef, {obj + 0x44, obj + 0x80, value, 0});
            break;
        case 6:
            call(rdram, ctx, runtime, assignRef, {obj + 0x44, obj + 0x78, value, 0});
            break;
        case 7:
            call(rdram, ctx, runtime, assignOther, {obj + 0x8C, value, 0});
            break;
        case 8:
            ctx->f[0] = g.ldf(value);
            g.stf(obj + 0x74, ctx->f[0]);
            break;
        case 9:
        {
            if (g.ld32(value) != 0)
                g.st32(light + 0x4C, g.ld32(light + 0x4C) | 4);
            else
                g.st32(light + 0x4C, g.ld32(light + 0x4C) & 0xFFFFFFFBu);
            const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48);
            if (handler != 0)
                call(rdram, ctx, runtime, 0x2D9C40u, {handler, 8, 1, g.ld32(value)});
            break;
        }
        case 10:
            g.stf(light + 0x58, g.ldf(value));
            tell(5, g.ldf(value));
            ctx->f[0] = g.ldf(g.ld32(obj + 0x40) + 0x58);
            g.stf(obj + 0x64, ctx->f[0]);
            break;
        case 11:
            ctx->f[0] = g.ldf(value);
            g.stf(light + 0x5C, ctx->f[0]);
            tell(0xA, g.ldf(value));
            break;
        case 12:
            ctx->f[0] = g.ldf(value);
            g.stf(light + 0x90, ctx->f[0]);
            break;
        case 13:
            ctx->f[0] = g.ldf(value);
            g.stf(light + 0x94, ctx->f[0]);
            break;
        case 14:
        case 15:
        {
            // PS2RECOMP-QUIRK: c.lt.s goes through the recompiler's FPU compare.
            ctx->f[0] = 0.0f;
            ctx->f[12] = g.ldf(value);
            if (lt_s(0.0f, ctx->f[12]))
            {
                g.stf(light + (g.ld32(record + 4) == 14 ? 0x88 : 0x8C), ctx->f[12]);
                tell(g.ld32(record + 4) == 14 ? 2 : 3, ctx->f[12]);
            }
            break;
        }
        case 16:
        {
            setReg64(ctx, 4, objWhole);
            setReg(ctx, 5, g.ld32(value));
            call(rdram, ctx, runtime, 0x19BD80u, {});
            const float looked = ctx->f[0];
            g.stf(obj + 0x68, looked);
            g.stf(g.ld32(obj + 0x40) + 0x54, looked);
            tell(4, g.ldf(obj + 0x68));
            break;
        }
        case 17:
            g.st32(obj + 0x6C, g.ld32(value));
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
} // namespace fn_0019b458

// ===== 0x19B798 HandleMessage_19B798 (was 0019b798_HandleMessage_19B798.cpp) =====
// 0x19B798 HandleMessage_19B798(obj, msg): by the message id:
// - obj+0x4C's: Start_19BB08 (0x19BB08)(obj) when +0x70 is set, or when +0x38 is set and the clip +0x40 is not
//   flagged 2 (+0x4C).
// - obj+0x54's: SetActiveNow (0x2E1E70)(clip, 0) and releases the sound ref +0x5C when it is live (NotifyAndRelease
//   (0x1FF460)({ref, 0})).
// - 0x6F8880's: while +0x38 is set, the clip is not flagged 2 and +0x9C is set, releases a live +0x5C and clears
//   +0x9C; then StepLevel_19B958 (0x19B958)(obj).
// - +0x78's / +0x80's: obj+0x88 = 1 / 2.
// - 0x6F8110's / 0x6F8118's / 0x6F8128's / 0x6F8120's: MarkIfKey94 (0x19BBB8) / MarkIfKey94_2 (0x19BB88) /
//   Start_19BC60 (0x19BC60) / StopOnMessage_19BBE8 (0x19BBE8)(obj).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0019b798 {
PS2X_DECOMP(0x19B798, HandleMessage_19B798, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t box = frame.at(0);
    const auto release = [&](uint32_t ref) {
        g.st32(box, ref);
        g.st32(box + 4, 0);
        return call(rdram, ctx, runtime, 0x1FF460u, {box});
    };
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x4C))
    {
        if (g.ld32(obj + 0x70) == 0)
        {
            if (g.ld32(obj + 0x38) == 0)
                return ret(ctx, 0);
            const uint32_t flagged = g.ld32(g.ld32(obj + 0x40) + 0x4C) & 2;
            if (flagged != 0)
                return ret(ctx, flagged);
        }
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BB08u, {obj})), retVoid(ctx));
    }
    if (id == g.ld32(obj + 0x54))
    {
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 0});
        const uint32_t ref = g.ld32(obj + 0x5C);
        if (ref == g.ld32(0x701A70u))
            return ret(ctx, 0x700000u);
        if (g.ld32(ref) == 0)
            return ret(ctx, 0);
        return ret(ctx, release(ref));
    }
    if (id == g.ld32(0x6F8880u))
    {
        if (g.ld32(obj + 0x38) != 0 && (g.ld32(g.ld32(obj + 0x40) + 0x4C) & 2) == 0 && g.ld32(obj + 0x9C) != 0)
        {
            const uint32_t ref = g.ld32(obj + 0x5C);
            if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
                release(ref);
            g.st32(obj + 0x9C, 0);
        }
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19B958u, {obj})), retVoid(ctx));
    }
    if (id == g.ld32(obj + 0x78))
    {
        g.st32(obj + 0x88, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(obj + 0x80))
    {
        g.st32(obj + 0x88, 2);
        return ret(ctx, 2);
    }
    if (id == g.ld32(0x6F8110u))
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BBB8u, {obj})), retVoid(ctx));
    if (id == g.ld32(0x6F8118u))
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BB88u, {obj})), retVoid(ctx));
    if (id == g.ld32(0x6F8128u))
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BC60u, {obj})), retVoid(ctx));
    if (id == g.ld32(0x6F8120u))
        return (static_cast<void>(call(rdram, ctx, runtime, 0x19BBE8u, {obj})), retVoid(ctx));
    ret(ctx, 0x700000u);
}
} // namespace fn_0019b798

// ===== 0x19B958 StepLevel_19B958 (was 0019b958_StepLevel_19B958.cpp) =====
// 0x19B958 StepLevel_19B958(obj): in state +0x88 = 1 the level of obj->+0x40 steps toward 0, in state 2 toward the
// float +0x64, at the speed +0x74 (StepLevel58 (0x1D9860)(that, target f12, speed f13)). When it gets there the state
// goes to 0 and the level (+0x58) is kept at 0x6F8150; then a pending flag +0x98 is just cleared, otherwise the sound
// handle +0x8C is stopped ({handle, 0} on the stack to NotifyAndRelease (0x1FF460), unless it is the null handle at
// 0x701A70 or empty). States below 1 return 1, above 2 return 2.
#include "ps2x_decomp.h"
namespace fn_0019b958 {
PS2X_DECOMP(0x19B958, StepLevel_19B958, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x88));
    if (state == 1)
        ctx->f[12] = 0.0f;
    else if (state < 2)
        return ret(ctx, 1u);
    else if (state == 2)
        ctx->f[12] = g.ldf(obj + 0x64);
    else
        return ret(ctx, 2u);
    ctx->f[13] = g.ldf(obj + 0x74);
    call(rdram, ctx, runtime, 0x1D9860u, {g.ld32(obj + 0x40)});
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    g.st32(obj + 0x88, 0);
    ctx->f[0] = g.ldf(g.ld32(obj + 0x40) + 0x58);
    g.stf(0x6F8150u, ctx->f[0]);
    if (const uint32_t pending = g.ld32(obj + 0x98); pending != 0)
    {
        g.st32(obj + 0x98, 0);
        return ret(ctx, pending);
    }
    const uint32_t handle = g.ld32(obj + 0x8C), none = g.ld32(0x701A70u);
    if (handle == none)
        return ret(ctx, none);
    if (g.ld32(handle) == 0)
        return ret(ctx, 0u);
    const uint32_t pair = frame.at(0);
    g.st32(pair, handle);
    g.st32(pair + 4, 0);
    call(rdram, ctx, runtime, 0x1FF460u, {pair});
    retVoid(ctx);
}
} // namespace fn_0019b958

// ===== 0x19BA48 FileStatics_19BA48 (was 0019ba48_FileStatics_19BA48.cpp) =====
// 0x19BA48 FileStatics_19BA48(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6F8154 = func_1FC9A8 (0x1FC9A8)(0x69A1C8) and the
// pool
// at 0x6F8158 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x69A1C8, New19B0A8_19BAC0 (0x19BAC0), 0xA0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0019ba48 {
PS2X_DECOMP(0x19BA48, FileStatics_19BA48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6F8154u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x69A1C8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8158u, 0x69A1C8u, 0x19BAC0u, 0xA0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6F8158u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0019ba48

// ===== 0x19BAC0 New19B0A8_19BAC0 (was 0019bac0_New19B0A8_19BAC0.cpp) =====
// 0x19BAC0 New19B0A8_19BAC0(owner): allocates 0xA0 bytes (func_2023C0 (0x2023C0)(0xA0, 2)),
// constructs it with func_19B0A8 (0x19B0A8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0019bac0 {
PS2X_DECOMP(0x19BAC0, New19B0A8_19BAC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xA0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x19B0A8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0019bac0

// ===== 0x19BB08 Start_19BB08 (was 0019bb08_Start_19BB08.cpp) =====
// 0x19BB08 Start_19BB08(obj, msg): +0x9C = 1; func_2E1EC0 (0x2E1EC0)(obj->+0x40, obj->+0x38); SetActiveNow
// (0x2E1E70)(obj->+0x40, 1); obj->+0x40's +0x54 = obj->+0x68 (a float); CallHandlerEntryFloatRef (0x2D9D48)(its
// +0x48, 4, 1, obj->+0x68) when that is set; then SyncFramePosition_19C0A8 (0x19C0A8)(obj, msg->+4)
#include "ps2x_decomp.h"
namespace fn_0019bb08 {
PS2X_DECOMP(0x19BB08, Start_19BB08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    g.st32(obj + 0x9C, 1);
    call(rdram, ctx, runtime, 0x2E1EC0u, {g.ld32(obj + 0x40), g.ld32(obj + 0x38)});
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 1});
    const uint32_t player = g.ld32(obj + 0x40);
    ctx->f[0] = g.ldf(obj + 0x68);
    g.stf(player + 0x54, ctx->f[0]);
    const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48);
    setReg(ctx, 5, 4);
    if (handler != 0)
    {
        ctx->f[12] = g.ldf(obj + 0x68);
        call(rdram, ctx, runtime, 0x2D9D48u, {handler, 4, 1});
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(msg + 4));
    call(rdram, ctx, runtime, 0x19C0A8u);
    retVoid(ctx);
}
} // namespace fn_0019bb08

// ===== 0x19BB88 MarkIfKey94_2 (was 0019bb88_MarkIfKey94_2.cpp) =====
// 0x19BB88 MarkIfKey94_2(obj, p): with q = p->+4 set: when obj+0x94 is q->+0, obj+0x98 = 1 and obj+0x88 = 2, returns
// 1; else returns obj+0x94. q = 0: nothing (v0 left as it was).
#include "ps2x_decomp.h"
namespace fn_0019bb88 {
PS2X_DECOMP(0x19BB88, MarkIfKey94_2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t q = g.ld32(arg(ctx, 1) + 4);
    if (q == 0)
        return retVoid(ctx);
    const uint32_t key = g.ld32(q);
    const uint32_t v = g.ld32(obj + 0x94);
    if (v != key)
        return ret(ctx, v);
    g.st32(obj + 0x98, 1);
    g.st32(obj + 0x88, 2);
    ret(ctx, 1);
}
} // namespace fn_0019bb88

// ===== 0x19BBB8 MarkIfKey94 (was 0019bbb8_MarkIfKey94.cpp) =====
// 0x19BBB8 MarkIfKey94(obj, p): with q = p->+4 set: when obj+0x94 is q->+0, obj+0x98 = obj+0x88 = 1; returns 1. q =
// 0: nothing (v0 left as it was).
#include "ps2x_decomp.h"
namespace fn_0019bbb8 {
PS2X_DECOMP(0x19BBB8, MarkIfKey94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t q = g.ld32(arg(ctx, 1) + 4);
    if (q == 0)
        return retVoid(ctx);
    const uint32_t key = g.ld32(q);
    if (g.ld32(obj + 0x94) == key)
    {
        g.st32(obj + 0x98, 1);
        g.st32(obj + 0x88, 1);
    }
    ret(ctx, 1);
}
} // namespace fn_0019bbb8

// ===== 0x19BBE8 StopOnMessage_19BBE8 (was 0019bbe8_StopOnMessage_19BBE8.cpp) =====
// 0x19BBE8 StopOnMessage_19BBE8(obj, msg): when msg->+4 points at obj->+0x94: SetActiveNow (0x2E1E70)(obj->+0x40, 0)
// and stops the sound handle obj->+0x5C with func_1FF460 (0x1FF460)(&{handle, 0}) (not for the "none" handle at
// 0x701A70 or when handle->+0 is 0)
#include "ps2x_decomp.h"
namespace fn_0019bbe8 {
PS2X_DECOMP(0x19BBE8, StopOnMessage_19BBE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t ref = g.ld32(msg + 4);
    setReg(ctx, 3, ref);
    if (ref == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t id = g.ld32(obj + 0x94);
    setReg(ctx, 3, g.ld32(ref));
    setReg(ctx, 2, id);
    if (id != g.ld32(ref))
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 0});
    const uint32_t handle = g.ld32(obj + 0x5C);
    setReg(ctx, 2, 0x700000u);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0019bbe8

// ===== 0x19BC60 Start_19BC60 (was 0019bc60_Start_19BC60.cpp) =====
// 0x19BC60 Start_19BC60(obj, msg): when msg->+4 is set and its first word is obj's id +0x94: +0x9C = 1, starts the
// animation obj->+0x40 with obj->+0x38 (func_2E1EC0 (0x2E1EC0)) and SetActiveNow (0x2E1E70)(it, 1), copies the speed
// float +0x68 to it (+0x54) and, when it has a handler (+0x48), CallHandlerEntryFloatRef (0x2D9D48)(handler, 4, 1,
// speed); then SyncFramePosition_19C0A8 (0x19C0A8)(obj, msg->+4)
#include "ps2x_decomp.h"
namespace fn_0019bc60 {
PS2X_DECOMP(0x19BC60, Start_19BC60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    const uint32_t ref = g.ld32(msg + 4);
    if (ref == 0)
        return retVoid(ctx);
    const uint32_t id = g.ld32(obj + 0x94);
    if (id != g.ld32(ref))
        return ret(ctx, id);
    g.st32(obj + 0x9C, 1);
    call(rdram, ctx, runtime, 0x2E1EC0u, {g.ld32(obj + 0x40), g.ld32(obj + 0x38)});
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 1});
    const float speed = g.ldf(obj + 0x68);
    ctx->f[0] = speed;
    g.stf(g.ld32(obj + 0x40) + 0x54, speed);
    const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48);
    setReg(ctx, 5, 4);
    if (handler != 0)
    {
        ctx->f[12] = g.ldf(obj + 0x68);
        call(rdram, ctx, runtime, 0x2D9D48u, {handler, 4, 1});
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(msg + 4));
    call(rdram, ctx, runtime, 0x19C0A8u);
    retVoid(ctx);
}
} // namespace fn_0019bc60

// ===== 0x19BCF8 Restart_19BCF8 (was 0019bcf8_Restart_19BCF8.cpp) =====
// 0x19BCF8 Restart_19BCF8(obj, x): when obj->+0x38 is set: SetActiveNow (0x2E1E70)(obj->+0x40, 0) and stops the
// sound handle obj->+0x5C (func_1FF460 (0x1FF460)(&{handle, 0}); not for the "none" handle at 0x701A70 or when
// handle->+0 is 0). Then obj->+0x38 = func_1D9638 (0x1D9638)(x) and obj->+0x94 = func_1D96B8 (0x1D96B8)(x).
#include "ps2x_decomp.h"
namespace fn_0019bcf8 {
PS2X_DECOMP(0x19BCF8, Restart_19BCF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 0x38) != 0)
    {
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(obj + 0x40), 0});
        const uint32_t handle = g.ld32(obj + 0x5C);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    setReg64(ctx, 4, x);
    const uint32_t a = call(rdram, ctx, runtime, 0x1D9638u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x38, a);
    const uint32_t b = call(rdram, ctx, runtime, 0x1D96B8u);
    g.st32(obj + 0x94, b);
    retVoid(ctx);
}
} // namespace fn_0019bcf8

// ===== 0x19BD80 GetTable339060Float (was 0019bd80_GetTable339060Float.cpp) =====
// 0x19BD80 GetTable339060Float(value): float value (the second argument) of the table at 0x339060 (f0); returns the
// table address.
#include "ps2x_decomp.h"
namespace fn_0019bd80 {
PS2X_DECOMP(0x19BD80, GetTable339060Float, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1);
    ctx->f[0] = g.ldf(0x339060u + (value << 2));
    ret(ctx, 0x339060u);
}
} // namespace fn_0019bd80

// ===== 0x19BD98 StaticConstructors_19BD98 (was 0019bd98_StaticConstructors_19BD98.cpp) =====
// 0x19BD98 StaticConstructors_19BD98(): runs the static constructors of one source file: func_19BA48 (0x19BA48)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019bd98 {
PS2X_DECOMP(0x19BD98, StaticConstructors_19BD98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x19BA48u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0019bd98

// ===== 0x19BDB8 StaticDestructors_19BDB8 (was 0019bdb8_StaticDestructors_19BDB8.cpp) =====
// 0x19BDB8 StaticDestructors_19BDB8(): runs the static destructors of one source file: func_19BA48 (0x19BA48)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019bdb8 {
PS2X_DECOMP(0x19BDB8, StaticDestructors_19BDB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x19BA48u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0019bdb8

// ===== 0x19BDD8 Construct_19BDD8 (was 0019bdd8_Construct_19BDD8.cpp) =====
// 0x19BDD8 Construct_19BDD8(obj, name): builds the base part in place (vtables obj+0x34 = 0x6A32D0, obj+0x20 =
// 0x68F7A8, the lists cleared), then obj+0x34 = 0x69A1F0, clears +0x38 / +0x3C, attaches the model FindAndAttach_17B988
// (0x17B988)(the word 0x33870C, name, 0) to +0x3C (destroying a different old one, Destroy1DA7C8 (0x1DA7C8)), calls
// func_1DA6C0 (0x1DA6C0)(model, name), takes a sound slot (TakeFreeSlot6F8A68 (0x1D9760)) into +0x40, clears its
// flag bit 2 (+0x4C) and sets its handler values 8 = 1 (CallHandlerEntryByRef (0x2D9C40)), 5 = 30.0 (+0x58) and
// 10 = 0.5 (+0x5C) (CallHandlerEntryFloatRef (0x2D9D48)) when it has a handler (+0x48). v0 = obj.
#include "ps2x_decomp.h"
namespace fn_0019bdd8 {
PS2X_DECOMP(0x19BDD8, Construct_19BDD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    // the base part, in the game's store order
    g.st32(obj + 0x34, 0x6A32D0u);
    g.st32(obj + 4, 0);
    g.st32(obj + 0x10, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    for (uint32_t off : {0x14u, 0x1Cu, 0x18u, 0x24u, 0x30u, 0x28u, 0x2Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x34, 0x69A1F0u);
    g.st32(obj + 0x38, 0);
    g.st32(obj + 0x3C, 0);
    setReg(ctx, 4, g.ld32(0x33870Cu));
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0x69A1F0u);
    setReg(ctx, 8, obj + 0x24);
    const uint32_t model = call(rdram, ctx, runtime, 0x17B988u);
    const uint32_t old = g.ld32(obj + 0x3C);
    if (old != model)
    {
        if (old != 0)
            call(rdram, ctx, runtime, 0x1DA7C8u, {old});
        g.st32(obj + 0x3C, model);
    }
    if (g.ld32(obj + 0x3C) != 0)
    {
        setReg(ctx, 4, g.ld32(obj + 0x3C));
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x1DA6C0u);
    }
    const uint32_t slot = call(rdram, ctx, runtime, 0x1D9760u);
    g.st32(obj + 0x40, slot);
    g.st32(slot + 0x4C, g.ld32(slot + 0x4C) & 0xFFFFFFFBu);
    setReg(ctx, 5, 8);
    if (const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48); handler != 0)
        call(rdram, ctx, runtime, 0x2D9C40u, {handler, 8, 1, 0});
    struct FloatValue { uint32_t off, id; float value; };
    for (const FloatValue &v : {FloatValue{0x58u, 5u, 30.0f}, FloatValue{0x5Cu, 10u, 0.5f}})
    {
        ctx->f[12] = v.value;
        g.stf(g.ld32(obj + 0x40) + v.off, v.value);
        setReg(ctx, 5, v.id);
        if (const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48); handler != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {handler, v.id, 1});
    }
    ret(ctx, obj);
}
} // namespace fn_0019bdd8

// ===== 0x19BF60 ReadFrameRecords_19BF60 (was 0019bf60_ReadFrameRecords_19BF60.cpp) =====
// 0x19BF60 ReadFrameRecords_19BF60(obj, src): with a clump +0x3C, func_1DA6C0 (0x1DA6C0)(clump, src) first. Then the
// chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x701A68)) walks its records {size,
// type, data...} until a size of 0: for type 1 the clump's frame (+4) gets Call1FE5A0Plus8 (0x1FE580)(frame, record)
// when set, and SyncFramePosition_19C0A8 (0x19C0A8)(obj, RwFrameGetLTM (0x226528)(frame)). Each step moves the cursor
// by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0019bf60 {
PS2X_DECOMP(0x19BF60, ReadFrameRecords_19BF60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), src = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    if (const uint32_t clump = g.ld32(obj + 0x3C); clump != 0)
    {
        setReg(ctx, 4, clump);
        call(rdram, ctx, runtime, 0x1DA6C0u);
    }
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
        setReg(ctx, 5, record);
        if (g.ld32(record + 4) == 1)
        {
            if (const uint32_t target = g.ld32(g.ld32(obj + 0x3C) + 4); target != 0)
            {
                setReg(ctx, 4, target);
                call(rdram, ctx, runtime, 0x1FE580u);
            }
            call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(obj + 0x3C) + 4)});
            setReg64(ctx, 5, reg64(ctx, 2));
            setReg64(ctx, 4, objWhole);
            call(rdram, ctx, runtime, 0x19C0A8u);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0019bf60

// ===== 0x19C030 Destruct_19C030 (was 0019c030_Destruct_19C030.cpp) =====
// 0x19C030 Destruct_19C030(obj, flags): vtable +0x34 = 0x69A1F0; func_1D97A8 (0x1D97A8)(obj->+0x40); +0x38 = 0;
// func_1DA7C8 (0x1DA7C8)(obj->+0x3C) when set; func_1FC470 (0x1FC470)(obj + 4, 0); frees obj (func_2022E0
// (0x2022E0)) when flags bit 0 is set
#include "ps2x_decomp.h"
namespace fn_0019c030 {
PS2X_DECOMP(0x19C030, Destruct_19C030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t flags = arg(ctx, 1);
    g.st32(obj + 0x34, 0x69A1F0u);
    call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(obj + 0x40)});
    const uint32_t child = g.ld32(obj + 0x3C);
    g.st32(obj + 0x38, 0);
    if (child != 0)
        call(rdram, ctx, runtime, 0x1DA7C8u, {child});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x2022E0u);
    }
    retVoid(ctx);
}
} // namespace fn_0019c030

// ===== 0x19C0A8 SyncFramePosition_19C0A8 (was 0019c0a8_SyncFramePosition_19C0A8.cpp) =====
// 0x19C0A8 SyncFramePosition_19C0A8(obj, matrix): when matrix is set, RwFrameTransform (0x2267A0)(the frame
// obj->+0x3C->+4, matrix, 0 = replace); copies the frame's position (its +0x40 .. +0x4B) to obj->+0x40's +0x70 ..
// +0x7B; then CallHandlerEntry (0x2D9BE8)(obj->+0x40->+0x48, 0, 1, frame + 0x40) when that is set
#include "ps2x_decomp.h"
namespace fn_0019c0a8 {
PS2X_DECOMP(0x19C0A8, SyncFramePosition_19C0A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 4, g.ld32(g.ld32(obj + 0x3C) + 4));
        setReg(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x2267A0u); // a1 = matrix as it came
    }
    const uint32_t target = g.ld32(obj + 0x40);
    const uint32_t frame = g.ld32(g.ld32(obj + 0x3C) + 4);
    const uint64_t xy = g.ldu64(frame + 0x40); // ldl / ldr: any alignment
    const uint32_t z = g.ld32(frame + 0x48);
    g.stu64(target + 0x70, xy); // sdl / sdr
    g.st32(target + 0x78, z);
    setReg(ctx, 2, frame);
    setReg64(ctx, 3, xy);
    const uint32_t handler = g.ld32(g.ld32(obj + 0x40) + 0x48);
    setReg(ctx, 5, 0);
    if (handler != 0)
        call(rdram, ctx, runtime, 0x2D9BE8u, {handler, 0, 1, g.ld32(g.ld32(obj + 0x3C) + 4) + 0x40});
    retVoid(ctx);
}
} // namespace fn_0019c0a8

// ===== 0x19C128 ReadRecords_19C128 (was 0019c128_ReadRecords_19C128.cpp) =====
// 0x19C128 ReadRecords_19C128(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader,
// src, the word 0x6F8160)) and walks its records {size, type, data...} until a size of 0: types 0 / 1
// AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x40 / +0x48, data, 0); type 2 stops a playing sound obj+0x50
// (Call2EDCF0At2C0 (0x2E9D80)(it, 1), DetachSoundChannel (0x2DA708)(it, 0, 0)), frees the name obj+0x54 through the
// allocator table 0x730FC8 (+0x10C), keeps a fresh copy of the data string (+0x108 (strlen + 1, 0x10000), strncpy) in
// obj+0x54 and calls OpenStream_19C5A8 (0x19C5A8)(obj, it). Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0x730000 without records).
#include "ps2x_decomp.h"
namespace fn_0019c128 {
PS2X_DECOMP(0x19C128, ReadRecords_19C128, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6F8160u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0x730000u);
    constexpr uint32_t kAllocTable = 0x730FC8u;
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 5, record); // still in a1 / a2 when the free function at +0x10C is called
        setReg(ctx, 6, data);
        if (type == 0 || type == 1)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (type == 0 ? 0x40u : 0x48u), data, 0});
        else if (type == 2)
        {
            if (g.ld32(obj + 0x50) != 0)
            {
                call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x50), 1});
                call(rdram, ctx, runtime, 0x2DA708u, {g.ld32(obj + 0x50), 0, 0});
                g.st32(obj + 0x50, 0);
            }
            if (g.ld32(obj + 0x54) != 0)
                call(rdram, ctx, runtime, g.ld32(kAllocTable + 0x10C), {g.ld32(obj + 0x54)});
            const uint32_t size = call(rdram, ctx, runtime, 0x312AE0u, {data}) + 1;
            g.st32(obj + 0x54, call(rdram, ctx, runtime, g.ld32(kAllocTable + 0x108), {size, 0x10000}));
            const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {data});
            call(rdram, ctx, runtime, 0x312FA8u, {g.ld32(obj + 0x54), data, length + 1});
            call(rdram, ctx, runtime, 0x19C5A8u, {obj, g.ld32(obj + 0x54)});
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0019c128

// ===== 0x19C278 FileStatics_19C278 (was 0019c278_FileStatics_19C278.cpp) =====
// 0x19C278 FileStatics_19C278(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6F8160 = func_1FC9A8 (0x1FC9A8)(0x69A290) and the
// pool
// at 0x6F8168 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x69A290, New19C338_19C2F0 (0x19C2F0), 0x7C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0019c278 {
PS2X_DECOMP(0x19C278, FileStatics_19C278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6F8160u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x69A290u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6F8168u, 0x69A290u, 0x19C2F0u, 0x7C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6F8168u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0019c278

// ===== 0x19C2F0 New19C338_19C2F0 (was 0019c2f0_New19C338_19C2F0.cpp) =====
// 0x19C2F0 New19C338_19C2F0(owner): allocates 0x7C bytes (func_2023C0 (0x2023C0)(0x7C, 2)),
// constructs it with func_19C338 (0x19C338)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0019c2f0 {
PS2X_DECOMP(0x19C2F0, New19C338_19C2F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x7C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x19C338u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0019c2f0

// ===== 0x19C338 Construct_19C338 (was 0019c338_Construct_19C338.cpp) =====
// 0x19C338 Construct_19C338(obj): layer by layer (each layer's vtables overwrite the last): +4..+0x1C and +0x24..+0x30
// cleared, +0x20 = 0x68F7A8, +0x34 = 0x6A32D0 then 0x69A250, +0x3C = 0x6A35D0 then 0x69A230, +0x38 = 1; the refs +0x40
// and +0x48 cleared (ClearRef (0x1FEF98)), +0x50 = +0x54 = 0, and the list +0x38 joins 0x6F8880 (Call1FECD8IfNot701A70
// (0x1FF260)(obj + 0x38, 0x6F8880, 0, 0x8000)). Returns obj.
#include "ps2x_decomp.h"
namespace fn_0019c338 {
PS2X_DECOMP(0x19C338, Construct_19C338, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x30);
    g.st32(obj + 0x34, 0x6A32D0u);
    for (const uint32_t off : {0x04u, 0x10u, 0x08u, 0x0Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x20, 0x68F7A8u);
    for (const uint32_t off : {0x14u, 0x1Cu, 0x18u, 0x24u, 0x30u, 0x28u, 0x2Cu})
        g.st32(obj + off, 0);
    g.st32(obj + 0x3C, 0x6A35D0u);
    g.st32(obj + 0x34, 0x69A250u);
    g.st32(obj + 0x3C, 0x69A230u);
    g.st32(obj + 0x38, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x40});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    g.st32(obj + 0x50, 0);
    g.st32(obj + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0019c338

// ===== 0x19C418 Destruct_19C418 (was 0019c418_Destruct_19C418.cpp) =====
// 0x19C418 Destruct_19C418(obj, flags): vtables 0x69A230 (+0x3C) / 0x69A250 (+0x34), unregisters the listener +0x38
// from 0x6F8880 and its refs +0x40 / +0x48 (ReleaseRef 0x1FEC30, func_1FEB08 0x1FEB08), frees +0x50 (func_2DA708
// (0x2DA708)(it, 0, 0)) and +0x54 (the engine function at 0x7310D4), deletes the refs (DeletingDtor_1FEFB0 0x1FEFB0
// with 2), the listener (Dtor_6A35D0 0x1FF188 with 0) and the part at +4 (func_1FC470 (0x1FC470) with 0), and with
// flags bit 0 the obj itself (OperatorDelete 0x2022E0).
#include "ps2x_decomp.h"
namespace fn_0019c418 {
PS2X_DECOMP(0x19C418, Destruct_19C418, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t listener = obj + 0x38, first = obj + 0x40, second = obj + 0x48;
    g.st32(obj + 0x3C, 0x69A230u);
    g.st32(obj + 0x34, 0x69A250u);
    setReg(ctx, 2, 0x69A230u);
    setReg(ctx, 3, 0x69A250u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, second});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    call(rdram, ctx, runtime, 0x2DA708u, {g.ld32(obj + 0x50), 0, 0});
    setReg(ctx, 3, 0x730000u);
    const uint32_t release = g.ld32(0x7310D4u);
    setReg(ctx, 2, release);
    setReg(ctx, 4, g.ld32(obj + 0x54));
    call(rdram, ctx, runtime, release);
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    call(rdram, ctx, runtime, 0x1FF188u, {listener, 0});
    call(rdram, ctx, runtime, 0x1FC470u, {obj + 4, 0});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0019c418

// ===== 0x19C520 OnEvent19C520 (was 0019c520_OnEvent19C520.cpp) =====
// 0x19C520 OnEvent19C520(obj, p): h = obj->+0x50; *p == the word at 0x6F8880: no h returns 0x700000 (an
// address's upper half, as the code leaves it), else 0x2E9DA0(h, *p) then returns 0x2E9DD0(obj->+0x50); *p ==
// obj->+0x40: returns 0x2E9D80(obj->+0x50, 2); *p == obj->+0x48: returns 0x2E9D80(obj->+0x50, 1); else returns
// obj->+0x48
#include "ps2x_decomp.h"
namespace fn_0019c520 {
PS2X_DECOMP(0x19C520, OnEvent19C520, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t want = g.ld32(0x6F8880u);
    const uint32_t key = g.ld32(p);
    if (key == want)
    {
        const uint32_t h = g.ld32(obj + 0x50);
        if (h == 0)
        {
            ret(ctx, 0x700000u);
            return;
        }
        call(rdram, ctx, runtime, 0x2E9DA0u, {h, key});
        call(rdram, ctx, runtime, 0x2E9DD0u, {g.ld32(obj + 0x50)});
        retVoid(ctx);
        return;
    }
    if (key == g.ld32(obj + 0x40))
    {
        call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x50), 2});
        retVoid(ctx);
        return;
    }
    const uint32_t k2 = g.ld32(obj + 0x48);
    if (key != k2)
    {
        ret(ctx, k2);
        return;
    }
    call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x50), 1});
    retVoid(ctx);
}
} // namespace fn_0019c520

// ===== 0x19C5A8 OpenStream_19C5A8 (was 0019c5a8_OpenStream_19C5A8.cpp) =====
// 0x19C5A8 OpenStream_19C5A8(obj, x): sets up the stream info at +0x58 (+0x58 = x, +0x5C = 1, +0x60 .. +0x6C = 0,
// +0x70 = 8, +0x74 = 4, +0x78 = 1), opens it: +0x50 = Send70E400 (0x2E9B80)(Global6F8A64 (0x1D9908)(), 0, 0, 0, 0),
// then SetStreamInfo2E9C80 (0x2E9C80)(that, obj + 0x58)
#include "ps2x_decomp.h"
namespace fn_0019c5a8 {
PS2X_DECOMP(0x19C5A8, OpenStream_19C5A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x70, 8);
    g.st32(obj + 0x58, arg(ctx, 1));
    g.st32(obj + 0x78, 1);
    g.st32(obj + 0x5C, 1);
    g.st32(obj + 0x74, 4);
    setReg(ctx, 4, 1);
    call(rdram, ctx, runtime, 0x1D9908u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x2E9B80u);
    const uint64_t stream = reg64(ctx, 2);
    g.st32(obj + 0x50, static_cast<uint32_t>(stream));
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, obj + 0x58);
    call(rdram, ctx, runtime, 0x2E9C80u);
    retVoid(ctx);
}
} // namespace fn_0019c5a8

// ===== 0x19C628 StaticConstructors_19C628 (was 0019c628_StaticConstructors_19C628.cpp) =====
// 0x19C628 StaticConstructors_19C628(): runs the static constructors of one source file: func_19C278 (0x19C278)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019c628 {
PS2X_DECOMP(0x19C628, StaticConstructors_19C628, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x19C278u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0019c628

// ===== 0x19C648 StaticDestructors_19C648 (was 0019c648_StaticDestructors_19C648.cpp) =====
// 0x19C648 StaticDestructors_19C648(): runs the static destructors of one source file: func_19C278 (0x19C278)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0019c648 {
PS2X_DECOMP(0x19C648, StaticDestructors_19C648, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x19C278u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0019c648

// ===== 0x19C668 LoadNamedResource_19C668 (was 0019c668_LoadNamedResource_19C668.cpp) =====
// 0x19C668 LoadNamedResource(name): opens the file name (OpenFile_205110, size into a stack word) and has the
// handler of type 0x69A348 (FindHandler_702CC0) read it through its vtable (+0x20 this adjust, +0x24 the reader:
// this, 0x69A4B0, 0x69A348, 0x69A4B0, file, size, &size), then registers the file (RegisterAndRefresh). For the
// resource read: 0x19DA00 on its +0x18, then its +0x10 and +0x14 become fresh copies of name and of 0x69A348
// (strlen / strcpy from the table at 0x73108C, 0x2023C0 (len + 1, 2) for the memory; 0 for an empty or missing
// string), its +0x1C the size and +0x20 counts up, and it is released (Release_5C0168, 1). Answers 1, or 0 when
// the file or the resource is missing.
#include "ps2x_decomp.h"
namespace fn_0019c668 {
PS2X_DECOMP(0x19C668, LoadNamedResource, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t name = reg64(ctx, 4);
    const Frame frame(ctx, 0x70);
    const uint32_t sizeAt = frame.at(0);
    const int saves[6][2] = {{18, 0x40}, {17, 0x50}, {20, 0x20}, {16, 0x60}, {19, 0x30}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    constexpr uint32_t kType = 0x69A348u, kReaderTag = 0x69A4B0u, kStrings = 0x73108Cu, kDelete = 0x2022E0u;
    const auto callWith = [&](uint32_t fn, uint64_t a0) {
        setReg64(ctx, 4, a0);
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    setReg(ctx, 6, 0u);
    setReg(ctx, 5, sizeAt);
    g.st32(sizeAt, 0u);
    const uint32_t file = callWith(0x205110u, name); // OpenFile_205110
    if (file == 0)
        return finish(0u);
    setReg(ctx, 5, 0u);
    const uint32_t handler = callWith(0x200368u, kType); // FindHandler_702CC0
    const uint32_t vtable = g.ld32(handler + 0x14u);
    setReg(ctx, 5, kReaderTag);
    setReg64(ctx, 9, sext(g.ld32(sizeAt)));
    const uint32_t self = handler + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x20u))));
    setReg(ctx, 8, file);
    const uint32_t reader = g.ld32(vtable + 0x24u);
    setReg(ctx, 10, sizeAt);
    setReg(ctx, 6, kType);
    setReg(ctx, 7, kReaderTag);
    const uint32_t res = callWith(reader, sext(self));
    callWith(0x205F98u, sext(file)); // RegisterAndRefresh
    if (res == 0)
        return finish(0u);

    callWith(0x19DA00u, sext(g.ld32(res + 0x18u))); // CallWith19D988_19DA00
    // a fresh copy of a string into res+at, or 0
    const auto copyString = [&](uint32_t at, uint64_t text) {
        callWith(kDelete, sext(g.ld32(res + at)));
        if (text == 0)
        {
            g.st32(res + at, 0u);
            return;
        }
        if (callWith(g.ld32(kStrings + 0x30u), text) == 0) // strlen
        {
            g.st32(res + at, 0u);
            return;
        }
        const uint32_t length = callWith(g.ld32(kStrings + 0x30u), text);
        setReg(ctx, 5, 2u);
        const uint32_t copy = callWith(0x2023C0u, sext(length + 1u));
        g.st32(res + at, copy);
        setReg64(ctx, 5, text);
        callWith(g.ld32(kStrings + 8u), reg64(ctx, 2)); // strcpy
    };
    copyString(0x10u, name);
    copyString(0x14u, kType);
    const uint32_t count = g.ld32(res + 0x20u);
    g.st32(res + 0x1Cu, g.ld32(sizeAt));
    setReg(ctx, 5, 1u);
    g.st32(res + 0x20u, count + 1u);
    callWith(0x201820u, sext(res)); // Release_5C0168
    finish(1u);
}
} // namespace fn_0019c668

// ===== 0x19C810 BuildCommandTree_19C810 (was 0019c810_BuildCommandTree_19C810.cpp) =====
// 0x19C810 BuildCommandTree_19C810(): sets up the debug command registry: a new registry node (0x339078), a root
// node (0x24 bytes, Ctor_6A3848, type 0x69A500 at +0x14) with 23 command children appended (20-byte nodes, cleared,
// handler type at +0x10, the table below), its ids gathered (GetIds19D8F8), and the root kept in 0x6F8170. Returns
// what GetIds19D8F8 leaves.
#include "ps2x_decomp.h"
namespace fn_0019c810 {
PS2X_DECOMP(0x19C810, BuildCommandTree_19C810, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    static constexpr uint32_t kCommands[23] = {
        0x69AC10u, 0x69ABC0u, 0x69AB70u, 0x69AB20u, 0x69AAD0u, 0x69AA80u, 0x69AA30u, 0x69A940u, 0x69A8F0u, 0x69A7B0u, 0x69A760u, 0x69A710u,
        0x69A8A0u, 0x69A850u, 0x69A800u, 0x69A670u, 0x69A620u, 0x69A5D0u, 0x69A9E0u, 0x69A990u, 0x69A6C0u, 0x69A530u, 0x69A580u};

    g.st32(0x339078u, call(rdram, ctx, runtime, 0x22AAC8u, {})); // NewRegistryNode22AAC8
    const uint32_t root = call(rdram, ctx, runtime, 0x2023C0u, {0x24, 2});
    call(rdram, ctx, runtime, 0x200A98u, {root, 0}); // Ctor_6A3848
    g.st32(root + 0x14, 0x69A500u);
    for (uint32_t type : kCommands)
    {
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0x14});
        g.st32(node + 0x10, type);
        for (uint32_t k = 0; k < 4; ++k)
            g.st32(node + 4 * k, 0);
        call(rdram, ctx, runtime, 0x200B78u, {root, node, 1}); // AppendChild
    }
    const uint32_t v0 = call(rdram, ctx, runtime, 0x19D8F8u, {root}); // GetIds19D8F8
    g.st32(0x6F8170u, root);
    ret(ctx, v0);
}
} // namespace fn_0019c810

// ===== 0x19CD28 ReadPluginChunks_19CD28 (was 0019cd28_ReadPluginChunks_19CD28.cpp) =====
// 0x19CD28 ReadPluginChunks(owner, stream, size): reads the plug-in chunks of a stream section (0xC-byte headers
// {type, size, version}, RwStreamReadInt32 0x249EF8) after InitKeyObj (0x2015C8) and the name 0x69A6A8 at +0x3C.
// Types 0x29 / 0x2A open and close a nesting level (skipped); the loop runs while size is left or a level is open.
// Any other type is looked up in the plug-in list [0x6F8170] (FindInListById 0x200C08); types 0x2B / 0xA04 / 0xA0A
// first check the plug-in's version against the list's +0x18 / +0x1C / +0x20 (reporting a mismatch through
// VarArgsStub107A18 and then ignoring the plug-in). Type 0x23, unknown and ignored ones are skipped; else the
// plug-in's reader (vtable +0x28 / +0x2C) makes an entry (+0x38 the plug-in, +0x24 the bytes it took from the
// three counters at 0x5C0278 / 0x5C0280 / 0x5C0284, also added to the plug-in's +0xC and [0x5C0160], +0x1C the chunk
// size) and its name (vtable +0x18 / +0x1C) is copied into +0x14 through the string hooks at [0x7310BC] / [0x731094].
// The entries go on the stack, 4 bytes each from sp (past 32 they run over the header and the saved registers, as in
// the game), then into a table of {count, entries, 0} (+0x18 of the owner), each entry's +0x20 counted up.
// Returns owner.
#include "ps2x_decomp.h"
namespace fn_0019cd28 {
PS2X_DECOMP(0x19CD28, ReadPluginChunks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 1);
    uint32_t left = arg(ctx, 2); // signed, as the game's s7
    const Frame frame(ctx, 0x140);
    const uint32_t sp = frame.at(0), header = frame.at(0x80), ownerAt = frame.at(0x90), depthAt = frame.at(0x94);
    const int saves[10][2] = {{16, 0x130}, {21, 0xE0}, {22, 0xD0}, {23, 0xC0}, {30, 0xB0},
                              {17, 0x120}, {18, 0x110}, {19, 0x100}, {20, 0xF0}, {31, 0xA0}};
    g.st32(ownerAt, arg(ctx, 0));
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    const auto args = [&](std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kSkip = 0x24D880u, kCounterA = 0x5C0278u, kCounterB = 0x5C0280u, kCounterC = 0x5C0284u;
    constexpr uint32_t kStrings = 0x73108Cu;

    callAt(0x2015C8u); // InitKeyObj_5C0168 (owner, stream, size)
    g.st32(g.ld32(ownerAt) + 0x3Cu, 0x69A6A8u);
    args({0xCu, 2u});
    const uint32_t table = callAt(0x2023C0u);
    g.st32(depthAt, 0u);
    g.st32(table + 4u, 0u);
    g.st32(table, 0u);
    g.st32(table + 8u, 0u);
    uint32_t entries = 0; // fp

    const auto skip = [&]() {
        args({stream, g.ld32(header + 4u)});
        callAt(kSkip); // StreamSkip24D880
    };
    const auto positive = [&]() { return static_cast<int32_t>(left) > 0; };
    if (positive())
        do
        {
            args({stream, header, 0xCu});
            callAt(0x249EF8u); // RwStreamReadInt32
            const uint32_t type = g.ld32(header);
            if (type == 0x29u || type == 0x2Au) // a nesting level opens or closes
            {
                g.st32(depthAt, (g.ld32(depthAt) + (type == 0x29u ? 1u : 0xFFFFFFFFu)) & 0xFFu);
                skip();
            }
            else
            {
                const uint32_t plugins = g.ld32(0x6F8170u);
                args({plugins, type});
                uint32_t plugin = callAt(0x200C08u); // FindInListById
                uint32_t slot = 0;
                if (type == 0xA04u)
                    slot = callAt(0x1DDB60u); // GetSlotAt33E688
                else if (type == 0x2Bu)
                    slot = 0x686290u;
                else if (type == 0xA0Au)
                    slot = callAt(0x1EE0D0u); // GetSlotAt33E7C0
                const uint32_t version = slot != 0 ? g.ld32(g.ld32(slot + 0x10u) + 8u) : 0u;
                if (version != 0) // the version the list expects
                {
                    uint32_t expected = 0, what = 0x69A460u;
                    if (type == 0xA04u)
                        expected = g.ld32(plugins + 0x1Cu), what = 0x69A470u;
                    else if (type == 0x2Bu)
                        expected = g.ld32(plugins + 0x18u), what = 0x69A468u;
                    else if (type == 0xA0Au)
                        expected = g.ld32(plugins + 0x20u), what = 0x69A478u;
                    if (expected != version)
                    {
                        args({0x69A480u, what, expected, version});
                        plugin = 0;
                        callAt(0x107A18u); // VarArgsStub107A18
                    }
                }
                if (g.ld32(header) == 0x23u)
                    plugin = 0;
                if (plugin == 0)
                    skip();
                else // the plug-in reads its entry
                {
                    const uint32_t vtable = g.ld32(plugin + 0x10u);
                    const uint32_t a0 = g.ld32(kCounterA), b0 = g.ld32(kCounterB), c0 = g.ld32(kCounterC);
                    args({plugin + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vtable + 0x28u)))),
                          0u, 0u, stream, 0u});
                    const uint32_t entry = callAt(g.ld32(vtable + 0x2Cu));
                    const uint32_t at = sp + entries * 4u;
                    g.st32(at, entry);
                    g.st32(entry + 0x38u, plugin);
                    int32_t used = static_cast<int32_t>((g.ld32(kCounterA) - a0) + (g.ld32(kCounterC) - c0) + (g.ld32(kCounterB) - b0));
                    const uint32_t notNegative = used > -1 ? 1u : 0u; // left in a2
                    if (used < 0)
                        used = 0;
                    g.st32(plugin + 0xCu, g.ld32(plugin + 0xCu) + static_cast<uint32_t>(used));
                    g.st32(0x5C0160u, g.ld32(0x5C0160u) + static_cast<uint32_t>(used));
                    g.st32(g.ld32(at) + 0x24u, static_cast<uint32_t>(used));
                    g.st32(g.ld32(at) + 0x1Cu, g.ld32(header + 4u));
                    const uint32_t vt = g.ld32(plugin + 0x10u);
                    setReg(ctx, 5, g.ld32(at));
                    setReg(ctx, 6, notNegative);
                    setReg(ctx, 4, plugin + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u)))));
                    const uint32_t name = callAt(g.ld32(vt + 0x1Cu));
                    const uint32_t made = g.ld32(at);
                    setReg(ctx, 4, g.ld32(made + 0x14u));
                    callAt(0x2022E0u); // OperatorDelete
                    bool copied = false;
                    if (name != 0)
                    {
                        setReg(ctx, 4, name);
                        if (callAt(g.ld32(kStrings + 0x30u)) != 0) // strlen
                        {
                            setReg(ctx, 4, name);
                            const uint32_t len = callAt(g.ld32(kStrings + 0x30u));
                            args({len + 1u, 2u});
                            const uint32_t copy = callAt(0x2023C0u);
                            g.st32(made + 0x14u, copy);
                            args({copy, name});
                            callAt(g.ld32(kStrings + 8u)); // strcpy
                            copied = true;
                        }
                    }
                    if (!copied)
                        g.st32(made + 0x14u, 0u);
                    entries = (entries + 1u) & 0xFFu;
                }
            }
            left -= g.ld32(header + 4u) + 0xCu;
        } while (positive() || g.ld32(depthAt) != 0);

    if (entries != 0) // the table of entries
    {
        g.st32(table, entries);
        args({entries << 2, 2u});
        g.st32(table + 4u, callAt(0x202490u));
        for (uint32_t k = 0; k < entries; ++k)
        {
            g.st32(g.ld32(table + 4u) + k * 4u, g.ld32(sp + k * 4u));
            const uint32_t e = g.ld32(g.ld32(table + 4u) + k * 4u);
            g.st32(e + 0x20u, g.ld32(e + 0x20u) + 1u);
        }
    }
    const uint32_t owner = g.ld32(ownerAt);
    g.st32(owner + 0x18u, table);
    finish(owner);
}
} // namespace fn_0019cd28

// ===== 0x19D138 SetName_19D138 (was 0019d138_SetName_19D138.cpp) =====
// 0x19D138 SetName_19D138(name): frees the name copy 0x339080 (OperatorDelete 0x2022E0) and, for a name that is not
// empty and does not start with '\', keeps a copy of it (DuplicateString 0x206D58) with the extension 0x69A4E0
// (compared from each '.', strcasecmp 0x317258) cut off; a copy left empty is freed again. Then 0x339084 = 1 when
// both 0x33907C and the copy are set and differ (strcasecmp), else 0.
#include "ps2x_decomp.h"
namespace fn_0019d138 {
PS2X_DECOMP(0x19D138, SetName_19D138, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    constexpr uint32_t kOther = 0x33907Cu, kCopy = 0x339080u, kChanged = 0x339084u, kExtension = 0x69A4E0u;
    uint32_t v0 = call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(kCopy)});
    g.st32(kCopy, 0);
    if (name != 0)
    {
        v0 = call(rdram, ctx, runtime, 0x312AE0u, {name});
        if (v0 != 0)
        {
            v0 = 0x5C;
            const int8_t first = static_cast<int8_t>(g.ld8(name));
            if (first != 0 && first != '\\')
            {
                uint32_t at = call(rdram, ctx, runtime, 0x206D58u, {name, 0});
                g.st32(kCopy, at);
                for (;;)
                {
                    const int8_t c = static_cast<int8_t>(g.ld8(at));
                    if (c == 0)
                    {
                        v0 = 0x2E;
                        break;
                    }
                    if (c == '.' && call(rdram, ctx, runtime, 0x317258u, {at, kExtension}) == 0)
                    {
                        g.st8(at, 0);
                        const uint32_t copy = g.ld32(kCopy);
                        v0 = static_cast<uint32_t>(static_cast<int8_t>(g.ld8(copy)));
                        if (v0 == 0)
                        {
                            v0 = call(rdram, ctx, runtime, 0x2022E0u, {copy});
                            g.st32(kCopy, 0);
                        }
                        break;
                    }
                    ++at;
                }
            }
        }
    }
    setReg(ctx, 2, v0);
    const uint32_t other = g.ld32(kOther);
    g.st32(kChanged, 0);
    setReg(ctx, 4, other);
    if (other == 0)
        return retVoid(ctx);
    const uint32_t copy = g.ld32(kCopy);
    setReg(ctx, 5, copy);
    if (copy == 0)
        return retVoid(ctx);
    if (call(rdram, ctx, runtime, 0x317258u) != 0)
        g.st32(kChanged, 1);
    ret(ctx, 1u);
}
} // namespace fn_0019d138

// ===== 0x19D260 DoNothing_19D260 (was 0019d260_DoNothing_19D260.cpp) =====
// 0x19D260 DoNothing_19D260(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0019d260 {
PS2X_DECOMP(0x19D260, DoNothing_19D260, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0019d260

// ===== 0x19D268 Delete_19D268 (was 0019d268_Delete_19D268.cpp) =====
// 0x19D268 Delete_19D268(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d268 {
PS2X_DECOMP(0x19D268, Delete_19D268, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d268

// ===== 0x19D298 ChunkWorldName (was 0019d298_ChunkWorldName.cpp) =====
// 0x19D298 ChunkWorldName(): the type name "rwID_WORLD" (0x69A2C8).
#include "ps2x_decomp.h"
namespace fn_0019d298 {
PS2X_DECOMP(0x19D298, ChunkWorldName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A2C8u);
}
} // namespace fn_0019d298

// ===== 0x19D2A8 ChunkWorldId (was 0019d2a8_ChunkWorldId.cpp) =====
// 0x19D2A8 ChunkWorldId(): the type id for "rwID_WORLD".
#include "ps2x_decomp.h"
namespace fn_0019d2a8 {
PS2X_DECOMP(0x19D2A8, ChunkWorldId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 11u);
}
} // namespace fn_0019d2a8

// ===== 0x19D2B0 Delete_19D2B0 (was 0019d2b0_Delete_19D2B0.cpp) =====
// 0x19D2B0 Delete_19D2B0(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d2b0 {
PS2X_DECOMP(0x19D2B0, Delete_19D2B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d2b0

// ===== 0x19D2E0 ChunkAtomicName (was 0019d2e0_ChunkAtomicName.cpp) =====
// 0x19D2E0 ChunkAtomicName(): the type name "rwID_ATOMIC" (0x69A2D8).
#include "ps2x_decomp.h"
namespace fn_0019d2e0 {
PS2X_DECOMP(0x19D2E0, ChunkAtomicName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A2D8u);
}
} // namespace fn_0019d2e0

// ===== 0x19D2F0 ChunkAtomicId (was 0019d2f0_ChunkAtomicId.cpp) =====
// 0x19D2F0 ChunkAtomicId(): the type id for "rwID_ATOMIC".
#include "ps2x_decomp.h"
namespace fn_0019d2f0 {
PS2X_DECOMP(0x19D2F0, ChunkAtomicId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 20u);
}
} // namespace fn_0019d2f0

// ===== 0x19D2F8 Delete_19D2F8 (was 0019d2f8_Delete_19D2F8.cpp) =====
// 0x19D2F8 Delete_19D2F8(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d2f8 {
PS2X_DECOMP(0x19D2F8, Delete_19D2F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d2f8

// ===== 0x19D328 ChunkClumpName (was 0019d328_ChunkClumpName.cpp) =====
// 0x19D328 ChunkClumpName(): the type name "rwID_CLUMP" (0x69A2E8).
#include "ps2x_decomp.h"
namespace fn_0019d328 {
PS2X_DECOMP(0x19D328, ChunkClumpName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A2E8u);
}
} // namespace fn_0019d328

// ===== 0x19D338 ChunkClumpId (was 0019d338_ChunkClumpId.cpp) =====
// 0x19D338 ChunkClumpId(): the type id for "rwID_CLUMP".
#include "ps2x_decomp.h"
namespace fn_0019d338 {
PS2X_DECOMP(0x19D338, ChunkClumpId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 16u);
}
} // namespace fn_0019d338

// ===== 0x19D340 Delete_19D340 (was 0019d340_Delete_19D340.cpp) =====
// 0x19D340 Delete_19D340(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d340 {
PS2X_DECOMP(0x19D340, Delete_19D340, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d340

// ===== 0x19D370 ChunkHanimanimationName (was 0019d370_ChunkHanimanimationName.cpp) =====
// 0x19D370 ChunkHanimanimationName(): the type name "rwID_HANIMANIMATION" (0x69A2F8).
#include "ps2x_decomp.h"
namespace fn_0019d370 {
PS2X_DECOMP(0x19D370, ChunkHanimanimationName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A2F8u);
}
} // namespace fn_0019d370

// ===== 0x19D380 ChunkHanimanimationId (was 0019d380_ChunkHanimanimationId.cpp) =====
// 0x19D380 ChunkHanimanimationId(): the type id for "rwID_HANIMANIMATION".
#include "ps2x_decomp.h"
namespace fn_0019d380 {
PS2X_DECOMP(0x19D380, ChunkHanimanimationId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 27u);
}
} // namespace fn_0019d380

// ===== 0x19D388 Delete_19D388 (was 0019d388_Delete_19D388.cpp) =====
// 0x19D388 Delete_19D388(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d388 {
PS2X_DECOMP(0x19D388, Delete_19D388, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d388

// ===== 0x19D3B8 ChunkDmorphanimationName (was 0019d3b8_ChunkDmorphanimationName.cpp) =====
// 0x19D3B8 ChunkDmorphanimationName(): the type name "rwID_DMORPHANIMATION" (0x69A310).
#include "ps2x_decomp.h"
namespace fn_0019d3b8 {
PS2X_DECOMP(0x19D3B8, ChunkDmorphanimationName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A310u);
}
} // namespace fn_0019d3b8

// ===== 0x19D3C8 ChunkDmorphanimationId (was 0019d3c8_ChunkDmorphanimationId.cpp) =====
// 0x19D3C8 ChunkDmorphanimationId(): the type id for "rwID_DMORPHANIMATION".
#include "ps2x_decomp.h"
namespace fn_0019d3c8 {
PS2X_DECOMP(0x19D3C8, ChunkDmorphanimationId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 30u);
}
} // namespace fn_0019d3c8

// ===== 0x19D3D0 Delete_19D3D0 (was 0019d3d0_Delete_19D3D0.cpp) =====
// 0x19D3D0 Delete_19D3D0(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d3d0 {
PS2X_DECOMP(0x19D3D0, Delete_19D3D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d3d0

// ===== 0x19D400 ChunkKfontName (was 0019d400_ChunkKfontName.cpp) =====
// 0x19D400 ChunkKfontName(): the type name "rwID_KFONT" (0x69A338).
#include "ps2x_decomp.h"
namespace fn_0019d400 {
PS2X_DECOMP(0x19D400, ChunkKfontName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A338u);
}
} // namespace fn_0019d400

// ===== 0x19D410 ChunkKfontId (was 0019d410_ChunkKfontId.cpp) =====
// 0x19D410 ChunkKfontId(): the type id for "rwID_KFONT".
#include "ps2x_decomp.h"
namespace fn_0019d410 {
PS2X_DECOMP(0x19D410, ChunkKfontId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x1000u);
}
} // namespace fn_0019d410

// ===== 0x19D418 Delete_19D418 (was 0019d418_Delete_19D418.cpp) =====
// 0x19D418 Delete_19D418(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d418 {
PS2X_DECOMP(0x19D418, Delete_19D418, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d418

// ===== 0x19D448 ChunkTexdictionaryName (was 0019d448_ChunkTexdictionaryName.cpp) =====
// 0x19D448 ChunkTexdictionaryName(): the type name "rwID_TEXDICTIONARY" (0x69A348).
#include "ps2x_decomp.h"
namespace fn_0019d448 {
PS2X_DECOMP(0x19D448, ChunkTexdictionaryName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A348u);
}
} // namespace fn_0019d448

// ===== 0x19D458 ChunkTexdictionaryId (was 0019d458_ChunkTexdictionaryId.cpp) =====
// 0x19D458 ChunkTexdictionaryId(): the type id for "rwID_TEXDICTIONARY".
#include "ps2x_decomp.h"
namespace fn_0019d458 {
PS2X_DECOMP(0x19D458, ChunkTexdictionaryId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 22u);
}
} // namespace fn_0019d458

// ===== 0x19D460 Delete_19D460 (was 0019d460_Delete_19D460.cpp) =====
// 0x19D460 Delete_19D460(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d460 {
PS2X_DECOMP(0x19D460, Delete_19D460, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d460

// ===== 0x19D490 ChunkBodydefName (was 0019d490_ChunkBodydefName.cpp) =====
// 0x19D490 ChunkBodydefName(): the type name "rwpID_BODYDEF" (0x69A360).
#include "ps2x_decomp.h"
namespace fn_0019d490 {
PS2X_DECOMP(0x19D490, ChunkBodydefName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A360u);
}
} // namespace fn_0019d490

// ===== 0x19D4A0 ChunkBodydefId (was 0019d4a0_ChunkBodydefId.cpp) =====
// 0x19D4A0 ChunkBodydefId(): the type id for "rwpID_BODYDEF".
#include "ps2x_decomp.h"
namespace fn_0019d4a0 {
PS2X_DECOMP(0x19D4A0, ChunkBodydefId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x907u);
}
} // namespace fn_0019d4a0

// ===== 0x19D4A8 Delete_19D4A8 (was 0019d4a8_Delete_19D4A8.cpp) =====
// 0x19D4A8 Delete_19D4A8(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d4a8 {
PS2X_DECOMP(0x19D4A8, Delete_19D4A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d4a8

// ===== 0x19D4D8 ChunkRagdolldefName (was 0019d4d8_ChunkRagdolldefName.cpp) =====
// 0x19D4D8 ChunkRagdolldefName(): the type name "rwpID_RAGDOLLDEF" (0x69A370).
#include "ps2x_decomp.h"
namespace fn_0019d4d8 {
PS2X_DECOMP(0x19D4D8, ChunkRagdolldefName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A370u);
}
} // namespace fn_0019d4d8

// ===== 0x19D4E8 ChunkRagdolldefId (was 0019d4e8_ChunkRagdolldefId.cpp) =====
// 0x19D4E8 ChunkRagdolldefId(): the type id for "rwpID_RAGDOLLDEF".
#include "ps2x_decomp.h"
namespace fn_0019d4e8 {
PS2X_DECOMP(0x19D4E8, ChunkRagdolldefId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x909u);
}
} // namespace fn_0019d4e8

// ===== 0x19D4F0 Delete_19D4F0 (was 0019d4f0_Delete_19D4F0.cpp) =====
// 0x19D4F0 Delete_19D4F0(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d4f0 {
PS2X_DECOMP(0x19D4F0, Delete_19D4F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d4f0

// ===== 0x19D520 ChunkPolyareaName (was 0019d520_ChunkPolyareaName.cpp) =====
// 0x19D520 ChunkPolyareaName(): the type name "rwID_POLYAREA" (0x69A388).
#include "ps2x_decomp.h"
namespace fn_0019d520 {
PS2X_DECOMP(0x19D520, ChunkPolyareaName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x69A388u);
}
} // namespace fn_0019d520

// ===== 0x19D530 ChunkPolyareaId (was 0019d530_ChunkPolyareaId.cpp) =====
// 0x19D530 ChunkPolyareaId(): the type id for "rwID_POLYAREA".
#include "ps2x_decomp.h"
namespace fn_0019d530 {
PS2X_DECOMP(0x19D530, ChunkPolyareaId, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xC00u);
}
} // namespace fn_0019d530

// ===== 0x19D538 Delete_19D538 (was 0019d538_Delete_19D538.cpp) =====
// 0x19D538 Delete_19D538(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"
namespace fn_0019d538 {
PS2X_DECOMP(0x19D538, Delete_19D538, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
} // namespace fn_0019d538
