// Hand-written game functions 0x1749E0 to 0x177E10 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x1749E0 PlayHandleSound_1749E0
//   0x174A68 PlayHandleSound_174A68
//   0x174AF0 StaticConstructors_174AF0
//   0x174B10 StaticDestructors_174B10
//   0x174B30 ReadRecords_174B30
//   0x174C80 FileStatics_174C80
//   0x174CF8 New174D40_174CF8
//   0x174D40 Construct_174D40
//   0x174DF0 Destruct_174DF0
//   0x174EC0 HandleMessage13_174EC0
//   0x174F10 PlaySlotSound_174F10
//   0x174FA0 Update80_174FA0
//   0x174FF0 CallOnPart5C_174FF0
//   0x175018 CallOnPart5C_175018
//   0x175040 CallOnPart5C_175040
//   0x175068 StaticConstructors_175068
//   0x175088 StaticDestructors_175088
//   0x1750A8 ReadRecords_1750A8
//   0x175228 PlayAt_175228
//   0x175378 FileStatics_175378
//   0x1753F0 New175438_1753F0
//   0x175438 Construct_175438
//   0x175498 Destroy_175498
//   0x175530 HandleMessage18_175530
//   0x175580 StopSounds_175580
//   0x175638 StaticConstructors_175638
//   0x175658 StaticDestructors_175658
//   0x175678 ReadRecords_175678
//   0x175798 FileStatics_175798
//   0x175810 New175858_175810
//   0x175858 Construct_175858
//   0x1758B8 Destroy_1758B8
//   0x175950 HandleMessage11_175950
//   0x1759A0 PlaySlotSound_1759A0
//   0x175A30 StaticConstructors_175A30
//   0x175A50 StaticDestructors_175A50
//   0x175A70 ReadRecords_175A70
//   0x175B90 FileStatics_175B90
//   0x175C08 New175C50_175C08
//   0x175C50 Construct_175C50
//   0x175CB0 Destroy_175CB0
//   0x175D48 HandleMessage12_175D48
//   0x175D98 PlaySlotSound_175D98
//   0x175E28 StaticConstructors_175E28
//   0x175E48 StaticDestructors_175E48
//   0x175E68 ReadRecords_175E68
//   0x175F60 FileStatics_175F60
//   0x175FD8 DoNothing_175FD8
//   0x175FE0 DoNothing_175FE0
//   0x175FE8 New176030_175FE8
//   0x176030 Construct_176030
//   0x176088 Destruct_176088
//   0x176148 HandleMessageF_176148
//   0x1761A8 StopSound4C_1761A8
//   0x1761F0 StopSound54_1761F0
//   0x176238 StaticConstructors_176238
//   0x176258 StaticDestructors_176258
//   0x176278 ReadRecords_176278
//   0x176388 FileStatics_176388
//   0x176400 New176448_176400
//   0x176448 Construct_176448
//   0x1764A8 Destroy_1764A8
//   0x176540 HandleMessage16_176540
//   0x176590 PlaySlotSound_176590
//   0x176620 StaticConstructors_176620
//   0x176640 StaticDestructors_176640
//   0x176660 ConstructZone_176660
//   0x176B38 Destruct_176B38
//   0x176D70 ClampCameraRange_176D70
//   0x176F08 ReadSettings_176F08
//   0x1775D8 HandleMessage_1775D8
//   0x177828 Spawn_177828
//   0x177B88 Close_177B88
//   0x177CA0 FreeBlocks_177CA0
//   0x177E10 Construct_177E10

// ===== 0x1749E0 PlayHandleSound_1749E0 (was 001749e0_PlayHandleSound_1749E0.cpp) =====
// 0x1749E0 PlayHandleSound_1749E0(obj): when obj's sound handle at +0x6C is set, plays the sound at
// 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from GetPart40_13C330
// (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_001749e0 {
PS2X_DECOMP(0x1749E0, PlayHandleSound_1749E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x6C));
    if (g.ld32(obj + 0x6C) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(obj + 0x6C));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    setReg(ctx, 6, g.ld32(pos + 8));
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_001749e0

// ===== 0x174A68 PlayHandleSound_174A68 (was 00174a68_PlayHandleSound_174A68.cpp) =====
// 0x174A68 PlayHandleSound_174A68(obj): when obj's sound handle at +0x70 is set, plays the sound at
// 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from GetPart40_13C330
// (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_00174a68 {
PS2X_DECOMP(0x174A68, PlayHandleSound_174A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x70));
    if (g.ld32(obj + 0x70) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(obj + 0x70));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    setReg(ctx, 6, g.ld32(pos + 8));
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_00174a68

// ===== 0x174AF0 StaticConstructors_174AF0 (was 00174af0_StaticConstructors_174AF0.cpp) =====
// 0x174AF0 StaticConstructors_174AF0(): runs the static constructors of one source file: func_1745A0 (0x1745A0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00174af0 {
PS2X_DECOMP(0x174AF0, StaticConstructors_174AF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1745A0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00174af0

// ===== 0x174B10 StaticDestructors_174B10 (was 00174b10_StaticDestructors_174B10.cpp) =====
// 0x174B10 StaticDestructors_174B10(): runs the static destructors of one source file: func_1745A0 (0x1745A0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00174b10 {
PS2X_DECOMP(0x174B10, StaticDestructors_174B10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1745A0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00174b10

// ===== 0x174B30 ReadRecords_174B30 (was 00174b30_ReadRecords_174B30.cpp) =====
// 0x174B30 ReadRecords_174B30(obj, src): ReadRecords_175E68 (0x175E68)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF7F0)) and walks its records {size, type, data...}
// until a size of 0 (jump table 0x695F30): types 0-5 keep DuplicateString (0x206D58)(data, 0) in obj+0x64 + 4*type,
// type 6 keeps FindEntry38ByName (0x10F398)(obj+0x5C, data) in obj+0x80. Each step moves the cursor by the size and
// calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00174b30 {
PS2X_DECOMP(0x174B30, ReadRecords_174B30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF7F0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type < 6)
            g.st32(obj + 0x64 + type * 4, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
        else if (type == 6)
            g.st32(obj + 0x80, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x5C, record + 8}));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00174b30

// ===== 0x174C80 FileStatics_174C80 (was 00174c80_FileStatics_174C80.cpp) =====
// 0x174C80 FileStatics_174C80(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF7F0 = func_1FC9A8 (0x1FC9A8)(0x695FF0) and the
// pool
// at 0x6BF7F8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x695FF0, New174D40_174CF8 (0x174CF8), 0x84));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00174c80 {
PS2X_DECOMP(0x174C80, FileStatics_174C80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF7F0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x695FF0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF7F8u, 0x695FF0u, 0x174CF8u, 0x84});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF7F8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00174c80

// ===== 0x174CF8 New174D40_174CF8 (was 00174cf8_New174D40_174CF8.cpp) =====
// 0x174CF8 New174D40_174CF8(owner): allocates 0x84 bytes (func_2023C0 (0x2023C0)(0x84, 2)),
// constructs it with func_174D40 (0x174D40)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00174cf8 {
PS2X_DECOMP(0x174CF8, New174D40_174CF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x84, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x174D40u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00174cf8

// ===== 0x174D40 Construct_174D40 (was 00174d40_Construct_174D40.cpp) =====
// 0x174D40 Construct_174D40(obj, name): base Construct_176030 (0x176030)(obj), the member +0x5C (InitVtable68A2D0
// (0x10F140)), +0x7C = +0x80 = 0, vtables +0x34 = 0x695F88, +0x60 = 0x695F50, +0x3C = 0x695F68, the 0x18 bytes at
// +0x64 cleared (memset (0x3124F4)), SetChildOn_15C (0x1B28A0)(the world at the word 0x339168, 0x13), and the member
// gets SetIfEmpty (0x10F1C8)(obj + 0x5C, func_1FE338 (0x1FE338)(name, 0x695F18)); returns obj
#include "ps2x_decomp.h"
namespace fn_00174d40 {
PS2X_DECOMP(0x174D40, Construct_174D40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), name = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x176030u);
    call(rdram, ctx, runtime, 0x10F140u, {obj + 0x5C});
    g.st32(obj + 0x7C, 0);
    g.st32(obj + 0x80, 0);
    g.st32(obj + 0x34, 0x695F88u);
    g.st32(obj + 0x60, 0x695F50u);
    g.st32(obj + 0x3C, 0x695F68u);
    setReg(ctx, 7, 0x695F88u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x64, 0, 0x18});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x13});
    setReg64(ctx, 4, name);
    setReg(ctx, 5, 0x695F18u);
    call(rdram, ctx, runtime, 0x1FE338u);
    setReg64(ctx, 5, reg64(ctx, 2));
    setReg(ctx, 4, obj + 0x5C);
    call(rdram, ctx, runtime, 0x10F1C8u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00174d40

// ===== 0x174DF0 Destruct_174DF0 (was 00174df0_Destruct_174DF0.cpp) =====
// 0x174DF0 Destruct_174DF0(obj, flags): puts back the vtables 0x695F68 (+0x3C), 0x695F50 (+0x60) and 0x695F88 (+0x34),
// frees the six arrays +0x64..+0x78 and the one at +0x7C (OperatorDeleteArray (0x202350), clearing each freed slot),
// turns the child 0x13 of the object at 0x339168 off (SetChildOff_15C (0x1B28E0)), destroys the member +0x5C
// (Destroy_10F158 (0x10F158)(member, 0)) and ends in Destruct_176088 (0x176088)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00174df0 {
PS2X_DECOMP(0x174DF0, Destruct_174DF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x3C, 0x695F68u);
    g.st32(obj + 0x60, 0x695F50u);
    g.st32(obj + 0x34, 0x695F88u);
    for (uint32_t slot = obj + 0x64; slot != obj + 0x7C; slot += 4)
    {
        if (const uint32_t array = g.ld32(slot); array != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {array});
            g.st32(slot, 0);
        }
    }
    if (const uint32_t array = g.ld32(obj + 0x7C); array != 0)
    {
        call(rdram, ctx, runtime, 0x202350u, {array});
        g.st32(obj + 0x7C, 0);
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x13});
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x5C, 0});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_00174df0

// ===== 0x174EC0 HandleMessage13_174EC0 (was 00174ec0_HandleMessage13_174EC0.cpp) =====
// 0x174EC0 HandleMessage13_174EC0(obj, msg): when msg->+0 is obj->+0x44 (its own id), func_1B0930
// (0x1B0930)(the object at 0x339168, 0x13, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00174ec0 {
PS2X_DECOMP(0x174EC0, HandleMessage13_174EC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 3, own);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(arg(ctx, 1)) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x13, static_cast<uint32_t>(obj), 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_00174ec0

// ===== 0x174F10 PlaySlotSound_174F10 (was 00174f10_PlaySlotSound_174F10.cpp) =====
// 0x174F10 PlaySlotSound_174F10(obj, i): when slot i of the sound handles at obj + 0x64 is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_00174f10 {
PS2X_DECOMP(0x174F10, PlaySlotSound_174F10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x64;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_00174f10

// ===== 0x174FA0 Update80_174FA0 (was 00174fa0_Update80_174FA0.cpp) =====
// 0x174FA0 Update80_174FA0(obj): when obj->+0x80 is set, func_10F1F0 (0x10F1F0)(obj + 0x5C, it, the position
// from GetPart40_13C330 (0x13C330)(obj))
#include "ps2x_decomp.h"
namespace fn_00174fa0 {
PS2X_DECOMP(0x174FA0, Update80_174FA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x80));
    if (g.ld32(obj + 0x80) != 0)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
        call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x5C, g.ld32(obj + 0x80), pos});
    }
    retVoid(ctx);
}
} // namespace fn_00174fa0

// ===== 0x174FF0 CallOnPart5C_174FF0 (was 00174ff0_CallOnPart5C_174FF0.cpp) =====
// 0x174FF0 CallOnPart5C_174FF0(obj): when obj->+0x80 is set, CallOnMain_10F220 (0x10F220)(obj + 0x5C, obj->+0x80);
// returns what that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"
namespace fn_00174ff0 {
PS2X_DECOMP(0x174FF0, CallOnPart5C_174FF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t y = g.ld32(obj + 0x80);
    setReg(ctx, 5, y);
    if (y != 0)
        call(rdram, ctx, runtime, 0x10F220u, {obj + 0x5Cu});
    retVoid(ctx);
}
} // namespace fn_00174ff0

// ===== 0x175018 CallOnPart5C_175018 (was 00175018_CallOnPart5C_175018.cpp) =====
// 0x175018 CallOnPart5C_175018(obj): when obj->+0x80 is set, CallOnMain_10F280 (0x10F280)(obj + 0x5C, obj->+0x80);
// returns what that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"
namespace fn_00175018 {
PS2X_DECOMP(0x175018, CallOnPart5C_175018, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t y = g.ld32(obj + 0x80);
    setReg(ctx, 5, y);
    if (y != 0)
        call(rdram, ctx, runtime, 0x10F280u, {obj + 0x5Cu});
    retVoid(ctx);
}
} // namespace fn_00175018

// ===== 0x175040 CallOnPart5C_175040 (was 00175040_CallOnPart5C_175040.cpp) =====
// 0x175040 CallOnPart5C_175040(obj): when obj->+0x80 is set, CallOnMain_10F2A8 (0x10F2A8)(obj + 0x5C, obj->+0x80);
// returns what that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"
namespace fn_00175040 {
PS2X_DECOMP(0x175040, CallOnPart5C_175040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t y = g.ld32(obj + 0x80);
    setReg(ctx, 5, y);
    if (y != 0)
        call(rdram, ctx, runtime, 0x10F2A8u, {obj + 0x5Cu});
    retVoid(ctx);
}
} // namespace fn_00175040

// ===== 0x175068 StaticConstructors_175068 (was 00175068_StaticConstructors_175068.cpp) =====
// 0x175068 StaticConstructors_175068(): runs the static constructors of one source file: func_174C80 (0x174C80)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175068 {
PS2X_DECOMP(0x175068, StaticConstructors_175068, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x174C80u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00175068

// ===== 0x175088 StaticDestructors_175088 (was 00175088_StaticDestructors_175088.cpp) =====
// 0x175088 StaticDestructors_175088(): runs the static destructors of one source file: func_174C80 (0x174C80)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175088 {
PS2X_DECOMP(0x175088, StaticDestructors_175088, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x174C80u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00175088

// ===== 0x1750A8 ReadRecords_1750A8 (was 001750a8_ReadRecords_1750A8.cpp) =====
// 0x1750A8 ReadRecords_1750A8(obj, src): ReadRecords_175E68 (0x175E68)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF800)) and walks its records {size, type, data...}
// until a size of 0 (jump table 0x696030): types 0-8 keep DuplicateString (0x206D58)(data, 0) in obj+0x5C + 4*type.
// Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor
// (0 without records).
#include "ps2x_decomp.h"
namespace fn_001750a8 {
PS2X_DECOMP(0x1750A8, ReadRecords_1750A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF800u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type < 9)
            g.st32(obj + 0x5C + type * 4, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_001750a8

// ===== 0x175228 PlayAt_175228 (was 00175228_PlayAt_175228.cpp) =====
// 0x175228 PlayAt_175228(obj, index): when the sound slot +0x5C + 4 * index is set, plays it at obj's position
// (GetPart40 0x13C330; a stack record {slot word, x, y, z}) through the ref 0x6B42D8 (NotifyAndRelease 0x1FF460 on the
// stack pair {ref, &record}, when not the empty ref 0x701A70 and live); for the indexes 4-8 it first plays the five
// slots +0x6C..+0x7C through the ref 0x6B42E0 the same way.
#include "ps2x_decomp.h"
namespace fn_00175228 {
PS2X_DECOMP(0x175228, PlayAt_175228, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), index = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t record = frame.at(0), pair = frame.at(0x10), pair2 = frame.at(0x20);
    const uint32_t slots = obj + 0x5C, offset = index << 2;
    setReg(ctx, 2, index - 4);
    if (g.ld32(slots + offset) == 0)
        return retVoid(ctx);
    // the record {slot word, the position} (copied as an unaligned doubleword and a word, as the game does)
    const auto fill = [&](uint32_t slotWord) {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        const uint32_t word = g.ld32(slotWord);
        g.st32(record, word);
        const uint64_t xy = g.ldu64(pos);
        const uint32_t z = g.ld32(pos + 8);
        g.stu64(record + 4, xy);
        g.st32(record + 0xC, z);
        return z;
    };
    if (index - 4 < 5)
    {
        for (uint32_t k = 0; k < 5; ++k)
        {
            const uint32_t z = fill(obj + 0x6C + k * 4);
            const uint32_t ref = g.ld32(0x6B42E0u);
            setReg(ctx, 5, z);
            setReg(ctx, 4, ref);
            g.st32(pair, ref);
            g.st32(pair + 4, record);
            if (ref == g.ld32(0x701A70u) || g.ld32(ref) == 0)
                continue;
            setReg(ctx, 4, pair);
            call(rdram, ctx, runtime, 0x1FF460u);
        }
    }
    const uint32_t z = fill(slots + offset);
    setReg(ctx, 4, z);
    const uint32_t ref = g.ld32(0x6B42D8u);
    g.st32(pair2 + 4, record);
    g.st32(pair2, ref);
    const uint32_t empty = g.ld32(0x701A70u);
    setReg(ctx, 2, empty);
    if (ref == empty)
        return retVoid(ctx);
    setReg(ctx, 2, g.ld32(ref));
    if (g.ld32(ref) == 0)
        return retVoid(ctx);
    setReg(ctx, 4, pair2);
    call(rdram, ctx, runtime, 0x1FF460u);
    retVoid(ctx);
}
} // namespace fn_00175228

// ===== 0x175378 FileStatics_175378 (was 00175378_FileStatics_175378.cpp) =====
// 0x175378 FileStatics_175378(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF800 = func_1FC9A8 (0x1FC9A8)(0x6960E0) and the
// pool
// at 0x6BF808 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6960E0, New175438_1753F0 (0x1753F0), 0x80));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00175378 {
PS2X_DECOMP(0x175378, FileStatics_175378, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF800u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6960E0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF808u, 0x6960E0u, 0x1753F0u, 0x80});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF808u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00175378

// ===== 0x1753F0 New175438_1753F0 (was 001753f0_New175438_1753F0.cpp) =====
// 0x1753F0 New175438_1753F0(owner): allocates 0x80 bytes (func_2023C0 (0x2023C0)(0x80, 2)),
// constructs it with func_175438 (0x175438)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001753f0 {
PS2X_DECOMP(0x1753F0, New175438_1753F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x80, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x175438u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001753f0

// ===== 0x175438 Construct_175438 (was 00175438_Construct_175438.cpp) =====
// 0x175438 Construct_175438(obj): a constructor: the base constructor func_176030 (0x176030)(obj), vtables
// +0x34 = 0x696078 and +0x3C = 0x696058, the 0x24 bytes at +0x5C cleared (memset), SetChildOn_15C (0x1B28A0)(the
// object at 0x339168, 0x18); returns obj
#include "ps2x_decomp.h"
namespace fn_00175438 {
PS2X_DECOMP(0x175438, Construct_175438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x176030u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x696078u);
    g.st32(o + 0x3C, 0x696058u);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x5C, 0, 0x24});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x18});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00175438

// ===== 0x175498 Destroy_175498 (was 00175498_Destroy_175498.cpp) =====
// 0x175498 Destroy_175498(obj, flags): a destructor: vtables +0x3C = 0x696058 and +0x34 = 0x696078; releases
// each of the 9 handles at +0x5C (func_202350 (0x202350)) that is set and clears it; SetChildOff_15C (0x1B28E0)(the
// object at 0x339168, 0x18); then the base destructor func_176088 (0x176088)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00175498 {
PS2X_DECOMP(0x175498, Destroy_175498, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x3C, 0x696058u);
    g.st32(obj + 0x34, 0x696078u);
    for (uint32_t i = 0; i < 9; ++i)
    {
        const uint32_t handle = obj + 0x5C + 4 * i;
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(handle)});
            g.st32(handle, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x18});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_00175498

// ===== 0x175530 HandleMessage18_175530 (was 00175530_HandleMessage18_175530.cpp) =====
// 0x175530 HandleMessage18_175530(obj, msg): when msg->+0 is obj->+0x44 (its own id), func_1B0930
// (0x1B0930)(the object at 0x339168, 0x18, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175530 {
PS2X_DECOMP(0x175530, HandleMessage18_175530, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 3, own);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(arg(ctx, 1)) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x18, static_cast<uint32_t>(obj), 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_00175530

// ===== 0x175580 StopSounds_175580 (was 00175580_StopSounds_175580.cpp) =====
// 0x175580 StopSounds_175580(obj): for each of the 9 ids at obj + 0x5C: builds {id, the 12 bytes at GetPart40
// (0x13C330)(obj)} on the stack and stops the sound handle at the word 0x6B42E0 with it (func_1FF460
// (0x1FF460)(&{handle, &that}); not the "none" handle 0x701A70 or when handle->+0 is 0)
#include "ps2x_decomp.h"
namespace fn_00175580 {
PS2X_DECOMP(0x175580, StopSounds_175580, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x80);
    const uint32_t info = frame.at(0), request = frame.at(0x10);
    for (uint32_t i = 0; i < 9; ++i)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x13C330u);
        const uint32_t part = reg(ctx, 2);
        const uint32_t handle = g.ld32(0x6B42E0u);
        g.st32(info, g.ld32(obj + 0x5C + 4 * i));
        g.stu64(info + 4, g.ldu64(part));
        const uint32_t third = g.ld32(part + 8);
        g.st32(info + 0xC, third);
        setReg(ctx, 6, third);
        setReg(ctx, 5, handle);
        g.st32(request, handle);
        g.st32(request + 4, info);
        setReg(ctx, 4, g.ld32(0x701A70u));
        if (handle == g.ld32(0x701A70u))
            continue;
        const uint32_t state = g.ld32(handle);
        setReg(ctx, 2, state);
        setReg(ctx, 4, request);
        if (state != 0)
            call(rdram, ctx, runtime, 0x1FF460u);
    }
    retVoid(ctx);
}
} // namespace fn_00175580

// ===== 0x175638 StaticConstructors_175638 (was 00175638_StaticConstructors_175638.cpp) =====
// 0x175638 StaticConstructors_175638(): runs the static constructors of one source file: func_175378 (0x175378)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175638 {
PS2X_DECOMP(0x175638, StaticConstructors_175638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x175378u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00175638

// ===== 0x175658 StaticDestructors_175658 (was 00175658_StaticDestructors_175658.cpp) =====
// 0x175658 StaticDestructors_175658(): runs the static destructors of one source file: func_175378 (0x175378)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175658 {
PS2X_DECOMP(0x175658, StaticDestructors_175658, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x175378u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00175658

// ===== 0x175678 ReadRecords_175678 (was 00175678_ReadRecords_175678.cpp) =====
// 0x175678 ReadRecords_175678(obj, src): ReadRecords_175E68 (0x175E68)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF810)) and walks its records {size, type, data...} until
// a size of 0 (jump table 0x696120): types 0-4 copy their data (DuplicateString (0x206D58)(data, 0)) to obj+0x68 /
// +0x64 / +0x5C / +0x60 / +0x6C. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader,
// 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00175678 {
PS2X_DECOMP(0x175678, ReadRecords_175678, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    static const uint32_t kField[5] = {0x68, 0x64, 0x5C, 0x60, 0x6C};
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF810u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type < 5)
        {
            // a2 is left as it was
            setReg(ctx, 4, record + 8);
            setReg(ctx, 5, 0);
            g.st32(obj + kField[type], call(rdram, ctx, runtime, 0x206D58u));
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00175678

// ===== 0x175798 FileStatics_175798 (was 00175798_FileStatics_175798.cpp) =====
// 0x175798 FileStatics_175798(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF810 = func_1FC9A8 (0x1FC9A8)(0x6961C0) and the
// pool
// at 0x6BF818 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6961C0, New175858_175810 (0x175810), 0x70));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00175798 {
PS2X_DECOMP(0x175798, FileStatics_175798, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF810u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6961C0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF818u, 0x6961C0u, 0x175810u, 0x70});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF818u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00175798

// ===== 0x175810 New175858_175810 (was 00175810_New175858_175810.cpp) =====
// 0x175810 New175858_175810(owner): allocates 0x70 bytes (func_2023C0 (0x2023C0)(0x70, 2)),
// constructs it with func_175858 (0x175858)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00175810 {
PS2X_DECOMP(0x175810, New175858_175810, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x70, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x175858u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00175810

// ===== 0x175858 Construct_175858 (was 00175858_Construct_175858.cpp) =====
// 0x175858 Construct_175858(obj): a constructor: the base constructor func_176030 (0x176030)(obj), vtables
// +0x34 = 0x696158 and +0x3C = 0x696138, the 0x14 bytes at +0x5C cleared (memset), SetChildOn_15C (0x1B28A0)(the
// object at 0x339168, 0x11); returns obj
#include "ps2x_decomp.h"
namespace fn_00175858 {
PS2X_DECOMP(0x175858, Construct_175858, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x176030u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x696158u);
    g.st32(o + 0x3C, 0x696138u);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x5C, 0, 0x14});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x11});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00175858

// ===== 0x1758B8 Destroy_1758B8 (was 001758b8_Destroy_1758B8.cpp) =====
// 0x1758B8 Destroy_1758B8(obj, flags): a destructor: vtables +0x3C = 0x696138 and +0x34 = 0x696158; releases
// each of the 5 handles at +0x5C (func_202350 (0x202350)) that is set and clears it; SetChildOff_15C (0x1B28E0)(the
// object at 0x339168, 0x11); then the base destructor func_176088 (0x176088)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_001758b8 {
PS2X_DECOMP(0x1758B8, Destroy_1758B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x3C, 0x696138u);
    g.st32(obj + 0x34, 0x696158u);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t handle = obj + 0x5C + 4 * i;
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(handle)});
            g.st32(handle, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x11});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_001758b8

// ===== 0x175950 HandleMessage11_175950 (was 00175950_HandleMessage11_175950.cpp) =====
// 0x175950 HandleMessage11_175950(obj, msg): when msg->+0 is obj->+0x44 (its own id), func_1B0930
// (0x1B0930)(the object at 0x339168, 0x11, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175950 {
PS2X_DECOMP(0x175950, HandleMessage11_175950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 3, own);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(arg(ctx, 1)) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x11, static_cast<uint32_t>(obj), 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_00175950

// ===== 0x1759A0 PlaySlotSound_1759A0 (was 001759a0_PlaySlotSound_1759A0.cpp) =====
// 0x1759A0 PlaySlotSound_1759A0(obj, i): when slot i of the sound handles at obj + 0x5C is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_001759a0 {
PS2X_DECOMP(0x1759A0, PlaySlotSound_1759A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x5C;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_001759a0

// ===== 0x175A30 StaticConstructors_175A30 (was 00175a30_StaticConstructors_175A30.cpp) =====
// 0x175A30 StaticConstructors_175A30(): runs the static constructors of one source file: func_175798 (0x175798)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175a30 {
PS2X_DECOMP(0x175A30, StaticConstructors_175A30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x175798u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00175a30

// ===== 0x175A50 StaticDestructors_175A50 (was 00175a50_StaticDestructors_175A50.cpp) =====
// 0x175A50 StaticDestructors_175A50(): runs the static destructors of one source file: func_175798 (0x175798)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175a50 {
PS2X_DECOMP(0x175A50, StaticDestructors_175A50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x175798u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00175a50

// ===== 0x175A70 ReadRecords_175A70 (was 00175a70_ReadRecords_175A70.cpp) =====
// 0x175A70 ReadRecords_175A70(obj, src): ReadRecords_175E68 (0x175E68)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF820)) and walks its records {size, type, data...} until
// a size of 0 (jump table 0x696200): types 0-4 copy their data (DuplicateString (0x206D58)(data, 0)) to obj+0x5C /
// +0x60 / +0x64 / +0x68 / +0x6C. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader,
// 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00175a70 {
PS2X_DECOMP(0x175A70, ReadRecords_175A70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    static const uint32_t kField[5] = {0x5C, 0x60, 0x64, 0x68, 0x6C};
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF820u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type < 5)
        {
            // a2 is left as it was
            setReg(ctx, 4, record + 8);
            setReg(ctx, 5, 0);
            g.st32(obj + kField[type], call(rdram, ctx, runtime, 0x206D58u));
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00175a70

// ===== 0x175B90 FileStatics_175B90 (was 00175b90_FileStatics_175B90.cpp) =====
// 0x175B90 FileStatics_175B90(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF820 = func_1FC9A8 (0x1FC9A8)(0x6962A0) and the
// pool
// at 0x6BF828 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6962A0, New175C50_175C08 (0x175C08), 0x70));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00175b90 {
PS2X_DECOMP(0x175B90, FileStatics_175B90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF820u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6962A0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF828u, 0x6962A0u, 0x175C08u, 0x70});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF828u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00175b90

// ===== 0x175C08 New175C50_175C08 (was 00175c08_New175C50_175C08.cpp) =====
// 0x175C08 New175C50_175C08(owner): allocates 0x70 bytes (func_2023C0 (0x2023C0)(0x70, 2)),
// constructs it with func_175C50 (0x175C50)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00175c08 {
PS2X_DECOMP(0x175C08, New175C50_175C08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x70, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x175C50u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00175c08

// ===== 0x175C50 Construct_175C50 (was 00175c50_Construct_175C50.cpp) =====
// 0x175C50 Construct_175C50(obj): a constructor: the base constructor func_176030 (0x176030)(obj), vtables
// +0x34 = 0x696238 and +0x3C = 0x696218, the 0x14 bytes at +0x5C cleared (memset), SetChildOn_15C (0x1B28A0)(the
// object at 0x339168, 0x12); returns obj
#include "ps2x_decomp.h"
namespace fn_00175c50 {
PS2X_DECOMP(0x175C50, Construct_175C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x176030u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x696238u);
    g.st32(o + 0x3C, 0x696218u);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x5C, 0, 0x14});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x12});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00175c50

// ===== 0x175CB0 Destroy_175CB0 (was 00175cb0_Destroy_175CB0.cpp) =====
// 0x175CB0 Destroy_175CB0(obj, flags): a destructor: vtables +0x3C = 0x696218 and +0x34 = 0x696238; releases
// each of the 5 handles at +0x5C (func_202350 (0x202350)) that is set and clears it; SetChildOff_15C (0x1B28E0)(the
// object at 0x339168, 0x12); then the base destructor func_176088 (0x176088)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00175cb0 {
PS2X_DECOMP(0x175CB0, Destroy_175CB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x3C, 0x696218u);
    g.st32(obj + 0x34, 0x696238u);
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t handle = obj + 0x5C + 4 * i;
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(handle)});
            g.st32(handle, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x12});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_00175cb0

// ===== 0x175D48 HandleMessage12_175D48 (was 00175d48_HandleMessage12_175D48.cpp) =====
// 0x175D48 HandleMessage12_175D48(obj, msg): when msg->+0 is obj->+0x44 (its own id), func_1B0930
// (0x1B0930)(the object at 0x339168, 0x12, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175d48 {
PS2X_DECOMP(0x175D48, HandleMessage12_175D48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 3, own);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(arg(ctx, 1)) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x12, static_cast<uint32_t>(obj), 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_00175d48

// ===== 0x175D98 PlaySlotSound_175D98 (was 00175d98_PlaySlotSound_175D98.cpp) =====
// 0x175D98 PlaySlotSound_175D98(obj, i): when slot i of the sound handles at obj + 0x5C is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_00175d98 {
PS2X_DECOMP(0x175D98, PlaySlotSound_175D98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x5C;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_00175d98

// ===== 0x175E28 StaticConstructors_175E28 (was 00175e28_StaticConstructors_175E28.cpp) =====
// 0x175E28 StaticConstructors_175E28(): runs the static constructors of one source file: func_175B90 (0x175B90)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175e28 {
PS2X_DECOMP(0x175E28, StaticConstructors_175E28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x175B90u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00175e28

// ===== 0x175E48 StaticDestructors_175E48 (was 00175e48_StaticDestructors_175E48.cpp) =====
// 0x175E48 StaticDestructors_175E48(): runs the static destructors of one source file: func_175B90 (0x175B90)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00175e48 {
PS2X_DECOMP(0x175E48, StaticDestructors_175E48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x175B90u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00175e48

// ===== 0x175E68 ReadRecords_175E68 (was 00175e68_ReadRecords_175E68.cpp) =====
// 0x175E68 ReadRecords_175E68(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF830)) and walks its records {size, type, data...} until a
// size of 0: type 0 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, its data, 0), type 1 to
// Call1FEB08Then1FE690 (0x1FF380)(obj + 0x4C, its data, 0), type 2 to the same
// with obj + 0x54. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the
// last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00175e68 {
PS2X_DECOMP(0x175E68, ReadRecords_175E68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF830u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 1)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, record + 8, 0});
        else if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type == 2)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x54, record + 8, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00175e68

// ===== 0x175F60 FileStatics_175F60 (was 00175f60_FileStatics_175F60.cpp) =====
// 0x175F60 FileStatics_175F60(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF830 = func_1FC9A8 (0x1FC9A8)(0x696338) and the
// pool
// at 0x6BF838 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x696338, New176030_175FE8 (0x175FE8), 0x5C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00175f60 {
PS2X_DECOMP(0x175F60, FileStatics_175F60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF830u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x696338u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF838u, 0x696338u, 0x175FE8u, 0x5C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF838u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00175f60

// ===== 0x175FD8 DoNothing_175FD8 (was 00175fd8_DoNothing_175FD8.cpp) =====
// 0x175FD8 DoNothing_175FD8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00175fd8 {
PS2X_DECOMP(0x175FD8, DoNothing_175FD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00175fd8

// ===== 0x175FE0 DoNothing_175FE0 (was 00175fe0_DoNothing_175FE0.cpp) =====
// 0x175FE0 DoNothing_175FE0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00175fe0 {
PS2X_DECOMP(0x175FE0, DoNothing_175FE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00175fe0

// ===== 0x175FE8 New176030_175FE8 (was 00175fe8_New176030_175FE8.cpp) =====
// 0x175FE8 New176030_175FE8(owner): allocates 0x5C bytes (func_2023C0 (0x2023C0)(0x5C, 2)),
// constructs it with func_176030 (0x176030)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00175fe8 {
PS2X_DECOMP(0x175FE8, New176030_175FE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x5C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x176030u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00175fe8

// ===== 0x176030 Construct_176030 (was 00176030_Construct_176030.cpp) =====
// 0x176030 Construct_176030(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6962B0 and +0x34 = 0x6962D0, each member at 0x44, 0x4C, 0x54 set up with func_1FEF98 (0x1FEF98);
// returns obj
#include "ps2x_decomp.h"
namespace fn_00176030 {
PS2X_DECOMP(0x176030, Construct_176030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6962B0u);
    g.st32(o + 0x34, 0x6962D0u);
    for (uint32_t at : {0x44u, 0x4Cu, 0x54u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00176030

// ===== 0x176088 Destruct_176088 (was 00176088_Destruct_176088.cpp) =====
// 0x176088 Destruct_176088(obj, flags): vtables +0x3C = 0x6962B0 and +0x34 = 0x6962D0; func_1FEC30 (0x1FEC30)(obj +
// 0x38, obj + 0x44), func_1FEB08 (0x1FEB08) on the members +0x44, +0x4C, +0x54 and destroys them (DeletingDtor
// (0x1FEFB0)(m, 2), last first); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00176088 {
PS2X_DECOMP(0x176088, Destruct_176088, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x6962B0u);
    g.st32(obj + 0x34, 0x6962D0u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    for (const uint32_t m : {0x44u, 0x4Cu, 0x54u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + m});
    for (const uint32_t m : {0x54u, 0x4Cu, 0x44u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + m, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00176088

// ===== 0x176148 HandleMessageF_176148 (was 00176148_HandleMessageF_176148.cpp) =====
// 0x176148 HandleMessageF_176148(obj, msg): first the base class (func_13C2F0 (0x13C2F0)(obj,
// msg)), then when msg->+0 is obj->+0x44 (its own id), func_1B0930 (0x1B0930)(the object at 0x339168, 0xF, obj, 1,
// 1)
#include "ps2x_decomp.h"
namespace fn_00176148 {
PS2X_DECOMP(0x176148, HandleMessageF_176148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 2, own);
    if (g.ld32(msg) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0xF, static_cast<uint32_t>(obj), 1});
    }
    retVoid(ctx);
}
} // namespace fn_00176148

// ===== 0x1761A8 StopSound4C_1761A8 (was 001761a8_StopSound4C_1761A8.cpp) =====
// 0x1761A8 StopSound4C_1761A8(obj): sound = obj->+0x4C; unless it is the
// "none" handle (the word at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, 0}); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_001761a8 {
PS2X_DECOMP(0x1761A8, StopSound4C_1761A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t none = g.ld32(0x701A70u), sound = g.ld32(arg(ctx, 0) + 0x4C);
    setReg(ctx, 2, none);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 4, sound);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        if (playing != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001761a8

// ===== 0x1761F0 StopSound54_1761F0 (was 001761f0_StopSound54_1761F0.cpp) =====
// 0x1761F0 StopSound54_1761F0(obj): sound = obj->+0x54; unless it is the
// "none" handle (the word at 0x701A70) or sound->+0 is 0, func_1FF460 (0x1FF460)(&{sound, 0}); returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_001761f0 {
PS2X_DECOMP(0x1761F0, StopSound54_1761F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t none = g.ld32(0x701A70u), sound = g.ld32(arg(ctx, 0) + 0x54);
    setReg(ctx, 2, none);
    setReg(ctx, 3, 0x700000u);
    setReg(ctx, 4, sound);
    if (sound != none)
    {
        const uint32_t playing = g.ld32(sound);
        setReg(ctx, 2, playing);
        if (playing != 0)
        {
            g.st32(frame.at(0), sound);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001761f0

// ===== 0x176238 StaticConstructors_176238 (was 00176238_StaticConstructors_176238.cpp) =====
// 0x176238 StaticConstructors_176238(): runs the static constructors of one source file: func_175F60 (0x175F60)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00176238 {
PS2X_DECOMP(0x176238, StaticConstructors_176238, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x175F60u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00176238

// ===== 0x176258 StaticDestructors_176258 (was 00176258_StaticDestructors_176258.cpp) =====
// 0x176258 StaticDestructors_176258(): runs the static destructors of one source file: func_175F60 (0x175F60)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00176258 {
PS2X_DECOMP(0x176258, StaticDestructors_176258, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x175F60u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00176258

// ===== 0x176278 ReadRecords_176278 (was 00176278_ReadRecords_176278.cpp) =====
// 0x176278 ReadRecords_176278(obj, src): ReadRecords_175E68 (0x175E68)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF840)) and walks its records {size, type, data...}
// until a size of 0: types 0 / 1 / 2 / 3 copy their data (DuplicateString (0x206D58)(data, 0)) to obj+0x5C / +0x60 /
// +0x64 / +0x68. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the
// last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00176278 {
PS2X_DECOMP(0x176278, ReadRecords_176278, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF840u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type <= 3)
        {
            // a2 is left as it was
            setReg(ctx, 4, record + 8);
            setReg(ctx, 5, 0);
            g.st32(obj + 0x5C + type * 4, call(rdram, ctx, runtime, 0x206D58u));
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00176278

// ===== 0x176388 FileStatics_176388 (was 00176388_FileStatics_176388.cpp) =====
// 0x176388 FileStatics_176388(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF840 = func_1FC9A8 (0x1FC9A8)(0x6963F8) and the
// pool
// at 0x6BF848 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6963F8, New176448_176400 (0x176400), 0x6C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00176388 {
PS2X_DECOMP(0x176388, FileStatics_176388, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF840u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6963F8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF848u, 0x6963F8u, 0x176400u, 0x6C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF848u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00176388

// ===== 0x176400 New176448_176400 (was 00176400_New176448_176400.cpp) =====
// 0x176400 New176448_176400(owner): allocates 0x6C bytes (func_2023C0 (0x2023C0)(0x6C, 2)),
// constructs it with func_176448 (0x176448)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00176400 {
PS2X_DECOMP(0x176400, New176448_176400, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x176448u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00176400

// ===== 0x176448 Construct_176448 (was 00176448_Construct_176448.cpp) =====
// 0x176448 Construct_176448(obj): a constructor: the base constructor func_176030 (0x176030)(obj), vtables
// +0x34 = 0x696390 and +0x3C = 0x696370, the 0x10 bytes at +0x5C cleared (memset), SetChildOn_15C (0x1B28A0)(the
// object at 0x339168, 0x16); returns obj
#include "ps2x_decomp.h"
namespace fn_00176448 {
PS2X_DECOMP(0x176448, Construct_176448, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x176030u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x696390u);
    g.st32(o + 0x3C, 0x696370u);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x5C, 0, 0x10});
    call(rdram, ctx, runtime, 0x1B28A0u, {g.ld32(0x339168u), 0x16});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00176448

// ===== 0x1764A8 Destroy_1764A8 (was 001764a8_Destroy_1764A8.cpp) =====
// 0x1764A8 Destroy_1764A8(obj, flags): a destructor: vtables +0x3C = 0x696370 and +0x34 = 0x696390; releases
// each of the 4 handles at +0x5C (func_202350 (0x202350)) that is set and clears it; SetChildOff_15C (0x1B28E0)(the
// object at 0x339168, 0x16); then the base destructor func_176088 (0x176088)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_001764a8 {
PS2X_DECOMP(0x1764A8, Destroy_1764A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x3C, 0x696370u);
    g.st32(obj + 0x34, 0x696390u);
    for (uint32_t i = 0; i < 4; ++i)
    {
        const uint32_t handle = obj + 0x5C + 4 * i;
        if (g.ld32(handle) != 0)
        {
            call(rdram, ctx, runtime, 0x202350u, {g.ld32(handle)});
            g.st32(handle, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1B28E0u, {g.ld32(0x339168u), 0x16});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x176088u);
    retVoid(ctx);
}
} // namespace fn_001764a8

// ===== 0x176540 HandleMessage16_176540 (was 00176540_HandleMessage16_176540.cpp) =====
// 0x176540 HandleMessage16_176540(obj, msg): when msg->+0 is obj->+0x44 (its own id), func_1B0930
// (0x1B0930)(the object at 0x339168, 0x16, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00176540 {
PS2X_DECOMP(0x176540, HandleMessage16_176540, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 3, own);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(arg(ctx, 1)) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x16, static_cast<uint32_t>(obj), 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
} // namespace fn_00176540

// ===== 0x176590 PlaySlotSound_176590 (was 00176590_PlaySlotSound_176590.cpp) =====
// 0x176590 PlaySlotSound_176590(obj, i): when slot i of the sound handles at obj + 0x5C is set, plays the
// sound at 0x6B42D8 at obj's position: func_1FF460 (0x1FF460)(&{sound, &{handle, the 12-byte position from
// GetPart40_13C330 (0x13C330)(obj)}}), unless the sound is the "none" handle (the word at 0x701A70) or sound->+0 is 0
#include "ps2x_decomp.h"
namespace fn_00176590 {
PS2X_DECOMP(0x176590, PlaySlotSound_176590, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x5C;
    const uint32_t slot = base + (arg(ctx, 1) << 2);
    setReg(ctx, 5, arg(ctx, 1) << 2);
    setReg(ctx, 2, base);
    if (g.ld32(slot) == 0)
    {
        retVoid(ctx);
        return;
    }
    const Frame frame(ctx, 0x40);
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
    // frame: +0 handle, +4..+0xF the position, +0x10 sound, +0x14 = &frame
    g.st32(frame.at(0), g.ld32(slot));
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(frame.at(4 + k), g.ld8(pos + k));
    const uint32_t sound = g.ld32(0x6B42D8u), none = g.ld32(0x701A70u);
    setReg(ctx, 5, sound);
    setReg(ctx, 4, none);
    g.st32(frame.at(0x10), sound);
    g.st32(frame.at(0x14), frame.at(0));
    if (sound != none)
    {
        setReg(ctx, 2, g.ld32(sound));
        if (g.ld32(sound) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0x10)});
    }
    retVoid(ctx);
}
} // namespace fn_00176590

// ===== 0x176620 StaticConstructors_176620 (was 00176620_StaticConstructors_176620.cpp) =====
// 0x176620 StaticConstructors_176620(): runs the static constructors of one source file: func_176388 (0x176388)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00176620 {
PS2X_DECOMP(0x176620, StaticConstructors_176620, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x176388u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00176620

// ===== 0x176640 StaticDestructors_176640 (was 00176640_StaticDestructors_176640.cpp) =====
// 0x176640 StaticDestructors_176640(): runs the static destructors of one source file: func_176388 (0x176388)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00176640 {
PS2X_DECOMP(0x176640, StaticDestructors_176640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x176388u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00176640

// ===== 0x176660 ConstructZone_176660 (was 00176660_ConstructZone_176660.cpp) =====
// 0x176660 ConstructZone_176660(zone, chunks): builds a level zone from its chunks after the base Construct_13C168:
// vtables (+0x34 / +0x3C / +0x48), cleared fields and the defaults +0xFC = 0.1, +0x100 = 1000, +0x104 = 1; finds its
// "rwID_WORLD" (+0x58), "rwID_CLUMP" (+0x60), the world loaded again (func_1FE428, +0x5C, whose sectors get the
// materials Find5C1424Field10(0x1101) and (3)), the "rwID_AINAVMESH" (set up as the navigation mesh at 0x6F81B0),
// adds the clump to the world, sets the six bounds at +0x114 to -9999999 and has the world's sectors widen them,
// registers its message handlers ("PlayZoneCue", "RePlayZoneCue", "StopZoneCue", "SetZoneCueVolume",
// "PublishPlayerSpawner") on its ref list (+0x38), its "rwID_SPLINE" (+0x64) and "rwID_AUDIOCUES", and sets flag 2
// (SetFlag339D90). Returns the zone.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00176660 {
PS2X_DECOMP(0x176660, ConstructZone_176660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t zone = arg(ctx, 0), chunks = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t refs = zone + 0x38, bounds = zone + 0x114;
    const auto find = [&](uint32_t name) { return call(rdram, ctx, runtime, 0x1FE338u, {chunks, name}); }; // FindInChunks
    const auto listen = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FF260u, {refs, id, 0, 0x8000}); }; // Call1FECD8IfNot701A70
    const auto handler = [&](uint32_t id, uint32_t name, uint32_t type) { call(rdram, ctx, runtime, 0x1FE690u, {id, name, type}); };

    call(rdram, ctx, runtime, 0x13C168u, {zone, chunks}); // Construct_13C168
    call(rdram, ctx, runtime, 0x10F140u, {zone + 0x44}); // InitVtable68A2D0
    g.st32(zone + 0x3C, 0x6969C8u);
    g.st32(zone + 0x48, 0x6969B0u);
    g.st32(zone + 0x34, 0x6969E8u);
    for (uint32_t f : {0x4Cu, 0x50u, 0x54u, 0x7Cu, 0x98u, 0x9Cu, 0xA0u})
        g.st32(zone + f, 0);
    g.st32(zone + 0xB0, 0x696A30u);
    g.st32(zone + 0xA4, 0);
    g.st32(zone + 0xAC, 0);
    g.st32(zone + 0xA8, 0);
    g.st32(zone + 0xBC, 0);
    g.st32(zone + 0x110, 0);
    g.st32(zone + 0xFC, 0x3DCCCCCDu); // 0.1
    g.st32(zone + 0x100, 0x447A0000u); // 1000
    g.st32(zone + 0x104, 0x3F800000u); // 1
    g.st32(zone + 0x58, find(0x696470u)); // "rwID_WORLD"
    g.st32(zone + 0x60, find(0x696490u)); // "rwID_CLUMP"
    const uint32_t copy = call(rdram, ctx, runtime, 0x1FE428u, {chunks, 0x696470u, 1});
    g.st32(zone + 0x5C, copy);
    if (copy != 0)
    {
        const uint32_t material = call(rdram, ctx, runtime, 0x265168u, {0x1101}); // Find5C1424Field10
        const uint32_t other = call(rdram, ctx, runtime, 0x265168u, {3});
        g.st32(g.ld32(zone + 0x5C) + 0x6C, other);
        call(rdram, ctx, runtime, 0x25CBC8u, {g.ld32(zone + 0x5C), 0x1788A0u, 0}); // RpWorldForAllWorldSectors
        const int32_t count = int32_t(g.ld32(g.ld32(zone + 0x5C) + 0x14));
        for (int32_t k = 0; k < count; ++k)
            g.st32(g.ld32(g.ld32(g.ld32(zone + 0x5C) + 0x10) + 4 * uint32_t(k)) + 8, material);
    }

    if (const uint32_t mesh = find(0x6965D0u); mesh != 0) // "rwID_AINAVMESH"
    {
        call(rdram, ctx, runtime, 0x1AA058u, {call(rdram, ctx, runtime, 0x1A9F10u, {})}); // Call1A96D8At_D0(GetSingleton_1A9F10)
        call(rdram, ctx, runtime, 0x1AA650u, {call(rdram, ctx, runtime, 0x1AA4A0u, {})}); // Call1AA670(GetSingleton_1AA4A0)
        const uint32_t nav = 0x6F81B0u;
        const uint32_t cells = g.ld32(mesh), first = g.ld32(mesh + 4);
        g.st32(nav + 8, first);
        g.st32(nav + 4, cells);
        uint32_t cell = first;
        for (uint32_t k = 0; k < cells; ++k)
            cell = call(rdram, ctx, runtime, 0x1A7FB8u, {cell}) + 0x30; // Reset_1A7FB8
        call(rdram, ctx, runtime, 0x1A8860u, {nav, mesh + 8}); // SetTwoVec3sOrWarn
        call(rdram, ctx, runtime, 0x1A88C0u, {nav, g.ld32(mesh + 0x24), g.ld32(mesh + 0x28), g.ld16(mesh + 0x20), g.ld16(mesh + 0x22)}); // SetupScale_1A8C00
    }
    const uint32_t world = g.ld32(zone + 0x58);
    g.st32(zone + 0x68, world + 0x50);
    if (const uint32_t clump = g.ld32(zone + 0x60); clump != 0)
        call(rdram, ctx, runtime, 0x25E578u, {world, clump}); // WorldAddClump25E578
    for (uint32_t k = 6; k-- > 0;)
        g.st32(bounds + 4 * k, 0xCB18967Fu); // -9999999
    g.st32(zone + 0x12C, 0);
    if (const uint32_t w = g.ld32(zone + 0x58); w != 0)
    {
        g.st32(zone + 0x110, call(rdram, ctx, runtime, 0x1DE2F8u, {w})); // Attach24A160Twice
        if (const uint32_t c = g.ld32(zone + 0x5C); c != 0)
            call(rdram, ctx, runtime, 0x252D20u, {c}); // EnableHandlerOnce
        call(rdram, ctx, runtime, 0x252D20u, {g.ld32(zone + 0x58)});
        call(rdram, ctx, runtime, 0x25CBC8u, {g.ld32(zone + 0x58), 0x178438u, bounds}); // RpWorldForAllWorldSectors
    }
    if (g.ld32(zone + 0x110) != 0)
        listen(0x6F8880u);

    g.st32(zone + 0x64, find(0x696598u)); // "rwID_SPLINE"
    g.st32(zone + 0x70, 0);
    g.st32(zone + 0x6C, g.ld32(zone + 0x58));
    call(rdram, ctx, runtime, 0x17B8F0u, {g.ld32(0x33870Cu), zone}); // CallAppendNodeB4_17B8F0
    handler(0x6B42D8u, 0x696608u, 0x696618u); // "PlayZoneCue", "ZoneCueMessage*"
    listen(0x6B42D8u);
    handler(0x6B42D0u, 0x696628u, 0x696618u); // "RePlayZoneCue"
    listen(0x6B42D0u);
    handler(0x6B42E0u, 0x696638u, 0x696618u); // "StopZoneCue"
    listen(0x6B42E0u);
    handler(0x6B42E8u, 0x696648u, 0x696660u); // "SetZoneCueVolume", "ZoneVolumeMessage*"
    listen(0x6B42E8u);
    call(rdram, ctx, runtime, 0x3124F4u, {zone + 0xF8, 0, 4}); // memset
    call(rdram, ctx, runtime, 0x3124F4u, {zone + 0xE8, 0, 0x10});
    call(rdram, ctx, runtime, 0x3124F4u, {zone + 0x108, 0, 4});
    for (uint32_t f : {0x80u, 0x88u, 0xC0u, 0xCCu, 0xD0u, 0xDCu, 0xE0u})
        g.st32(zone + f, 0);
    for (uint32_t f : {0xD8u, 0x10Cu, 0xC8u, 0xD4u})
        g.st32(zone + f, 1);
    call(rdram, ctx, runtime, 0x10F1C8u, {zone + 0x44, find(0x6965E0u)}); // SetIfEmpty(.., "rwID_AUDIOCUES")
    handler(0x6BEED8u, 0x696678u, 0); // "PublishPlayerSpawner"
    listen(0x6BEED8u);
    call(rdram, ctx, runtime, 0x1D81A0u, {2, 1}); // SetFlag339D90
    ret(ctx, zone);
}
} // namespace fn_00176660

// ===== 0x176B38 Destruct_176B38 (was 00176b38_Destruct_176B38.cpp) =====
// 0x176B38 Destruct_176B38(obj, flags): resets the tables (+0x34 = 0x6969E8, +0x3C = 0x6969C8, +0x48 = 0x6969B0),
// drops the refs 0x6B42D8, 0x6B42D0, 0x6B42E0, 0x6B42E8, 0x6BEED8 from the ref list +0x38 (ReleaseRef (0x1FEC30), then
// func_1FEB08 (0x1FEB08)(ref)), removes the clump +0x60 from world +0x58 (WorldRemoveClump25E668 (0x25E668)), releases
// +0x58 and +0x5C (ReleasePlugin561C (0x252D90)), drops the ref 0x6F8880 and frees the block +0x110 when it is set
// (FreeBlockAndData (0x24A4C8), clearing +0x110), deletes +0x4C, +0x50, +0x98, +0x9C, +0x54 (OperatorDelete
// (0x2022E0)), destroys +0x80 when +0x84 is set (Dtor_218780 (0x218780)(+0x80, 3)), SetFlag339D90 (0x1D81A0)(2, 0),
// empties the linked list at +0xA4 (count, head, tail; vtable +0xB0 = 0x696A30) deleting each node, then the
// members (Destroy_10F158 (0x10F158)(+0x44, 0)) and the base (Destroy_13C210 (0x13C210)(obj, flags)), returning its
// answer.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00176b38 {
PS2X_DECOMP(0x176B38, Destruct_176B38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    g.st32(obj + 0x34, 0x6969E8u);
    g.st32(obj + 0x3C, 0x6969C8u);
    g.st32(obj + 0x48, 0x6969B0u);
    const uint32_t refs = obj + 0x38;
    for (uint32_t ref : {0x6B42D8u, 0x6B42D0u, 0x6B42E0u, 0x6B42E8u, 0x6BEED8u})
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {refs, ref});
        call(rdram, ctx, runtime, 0x1FEB08u, {ref});
    }
    const uint32_t clump = g.ld32(obj + 0x60);
    if (clump != 0)
        call(rdram, ctx, runtime, 0x25E668u, {g.ld32(obj + 0x58), clump});
    call(rdram, ctx, runtime, 0x252D90u, {g.ld32(obj + 0x58)});
    const uint32_t second = g.ld32(obj + 0x5C);
    if (second != 0)
        call(rdram, ctx, runtime, 0x252D90u, {second});
    if (g.ld32(obj + 0x110) != 0)
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {refs, 0x6F8880u});
        const uint32_t block = g.ld32(obj + 0x110);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x24A4C8u, {block});
            g.st32(obj + 0x110, 0);
        }
    }
    for (uint32_t off : {0x4Cu, 0x50u, 0x98u, 0x9Cu, 0x54u})
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + off)});
    if (g.ld32(obj + 0x84) != 0)
    {
        const uint32_t owned = g.ld32(obj + 0x80);
        if (owned != 0)
            call(rdram, ctx, runtime, 0x218780u, {owned, 3});
    }
    call(rdram, ctx, runtime, 0x1D81A0u, {2, 0});

    // the node list: +0 count, +4 head, +8 tail; each node has next at +4 and prev at +8
    const uint32_t list = obj + 0xA4;
    g.st32(list + 0xC, 0x696A30u);
    uint32_t node;
    while ((node = g.ld32(list + 4)) != 0)
    {
        const uint32_t prev = g.ld32(node + 8);
        const uint32_t next = g.ld32(node + 4);
        g.st32(prev == 0 ? list + 4 : prev + 4, next);
        const uint32_t next2 = g.ld32(node + 4);
        const uint32_t prev2 = g.ld32(node + 8);
        g.st32(next2 == 0 ? list + 8 : next2 + 8, prev2);
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x44, 0});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, flags})), retVoid(ctx));
}
} // namespace fn_00176b38

// ===== 0x176D70 ClampCameraRange_176D70 (was 00176d70_ClampCameraRange_176D70.cpp) =====
// 0x176D70 ClampCameraRange_176D70(obj): [obj +8] +0 = obj, then asks Check_178960(obj); when that gives 0 the game
// spins here forever (an endless loop of nops, copied as it is). Otherwise it keeps the floats +0xFC <= +0x100 <=
// +0x104 * 1000 with gaps (+0x100 at least +0x104 + 1, +0xFC at most +0x100 - 1 and at least +0x104 + 0.1), printing
// a warning (Print_107A18, strings at 0x696690 / 0x6966D8 / 0x696720 / 0x696760) each time it moves one; then hands
// +0x100 and +0x104 to the camera of [Addr6F8948_1D8030() +0xC] (SetFar_224F30 / SetNear_224EF0, f12), sets its +0x88
// to +0xFC, copies obj +0xF8 (when +0x10C is set) or +0x108 to [0x33830C] +0x10 and sets [0x33830C] +0x1A0 to 1.
// The endless-loop path is UNTESTED (the kit's case makes Check_178960 answer non-zero); the rest is tested.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00176d70 {
PS2X_DECOMP(0x176D70, ClampCameraRange_176D70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    float *const f = ctx->f;
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const auto ld = [&](uint32_t at) { return g.ldf(at); };
    const auto st = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto warn = [&](uint32_t text) { call(rdram, ctx, runtime, 0x107A18u, {text}); };

    g.st32(g.ld32(obj + 8u), obj);
    if (call(rdram, ctx, runtime, 0x178960u, {}) == 0u)
        for (;;) // the game hangs here
        {
        }
    // PS2RECOMP-QUIRK: float math (add.s, sub.s, mul.s, c.lt.s) goes through the PS2 float helpers
    const float one = 1.0f;
    f[1] = ld(obj + 0x104u);
    f[0] = ld(obj + 0x100u);
    f[1] = add_s(f[1], one);
    if (lt_s(f[0], f[1]))
    {
        st(obj + 0x100u, f[1]);
        warn(0x696690u);
    }
    f[0] = ld(obj + 0x104u);
    f[1] = 1000.0f;
    f[2] = ld(obj + 0x100u);
    f[0] = mul_s(f[0], f[1]);
    if (lt_s(f[0], f[2]))
    {
        st(obj + 0x100u, f[0]);
        warn(0x6966D8u);
    }
    f[0] = ld(obj + 0x100u);
    f[1] = ld(obj + 0xFCu);
    f[0] = sub_s(f[0], one);
    if (lt_s(f[0], f[1]))
    {
        st(obj + 0xFCu, f[0]);
        warn(0x696720u);
    }
    f[0] = ld(obj + 0x104u);
    f[1] = std::bit_cast<float>(0x3DCCCCCDu); // 0.1
    f[2] = ld(obj + 0xFCu);
    f[0] = add_s(f[0], f[1]);
    setReg(ctx, 4, 0x690000u);
    if (lt_s(f[2], f[0]))
    {
        st(obj + 0xFCu, f[0]);
        warn(0x696760u);
    }
    const uint32_t camera = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0xCu);
    f[12] = ld(obj + 0x100u);
    call(rdram, ctx, runtime, 0x224F30u, {camera});
    f[12] = ld(obj + 0x104u);
    call(rdram, ctx, runtime, 0x224EF0u, {camera});
    f[0] = ld(obj + 0xFCu);
    st(camera + 0x88u, f[0]);
    const uint32_t state = g.ld32(0x33830Cu);
    const uint32_t word = g.ldu32(obj + (g.ld32(obj + 0x10Cu) != 0u ? 0xF8u : 0x108u)); // lwl / lwr
    setReg(ctx, 4, word);
    g.stu32(state + 0x10u, word); // swl / swr
    g.st32(g.ld32(0x33830Cu) + 0x1A0u, 1u);
    ret(ctx, 1u);
}
} // namespace fn_00176d70

// ===== 0x176F08 ReadSettings_176F08 (was 00176f08_ReadSettings_176F08.cpp) =====
// 0x176F08 ReadSettings_176F08(zone, stream): reads a zone's settings chunk (after 0x13BF68(zone, stream);
// InitPair_1FC320 with the id at 0x6BF850; records {size, kind, value at +8}; 27-entry jump table 0x6967B0) into its
// fields: names (DuplicateString), flags (value != 0), words, floats, a 12-byte vector taken from the record's +0x38,
// two colours (kind 5: four bytes to +0xF8 and over 255 to +0xE8..+0xF4; kind 25: four bytes to +0xF8+0x10) and a
// fog amount clamped to 0..1 (to 0x338698). Seeing a colour kind (5, 25, 26) copies the chosen colour (+0xF8 when
// +0x10C is set, else +0x108) to 0x33830C -> +0x10. Seeing a fog kind (9, 10, 12-18) applies them: the fog mode +0xC0
// (0-5, table 0x696820) to SetGlobals338474 (and a scale of 0.25 for mode 3, else 1.0, to 0x3386A8), +0xE0 to
// SetGlobal33E6F4_1E48C8, Update1E48D8, +0xD0 0 / 1 / 2 to 0x3384A0 = 0 / 0 / 1, +0xCC 0-5 to a level 0x100 / 0 / 0x40 /
// 0x80 / 0xC0 / 0x100 at 0x33849C (0 otherwise), +0xD4 to 0x3384A4, 1 to 0x33869C, +0xC8 to 0x3384B0 and
// SetFlag33849C(zone, 0). Returns what that last step leaves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00176f08 {
PS2X_DECOMP(0x176F08, ReadSettings_176F08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t zone = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t reader = frame.at(0);
    const auto copy4 = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 4; ++k)
            g.st8(to + k, g.ld8(from + k));
    };
    const auto duplicate = [&](uint32_t from) { return call(rdram, ctx, runtime, 0x206D58u, {from, 0}); }; // DuplicateString

    call(rdram, ctx, runtime, 0x13BF68u, {zone, stream});
    bool fog = false, colour = false;
    uint64_t v0 = 0;
    call(rdram, ctx, runtime, 0x1FC700u, {reader, stream, g.ld32(0x6BF850u)}); // InitPair_1FC320
    // PS2RECOMP-QUIRK: cvt.s.w / mul.s / c.lt.s go through the recompiler's FPU helpers.
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader), kind = g.ld32(record + 4), value = record + 8;
        const uint32_t word = g.ld32(value);
        switch (kind)
        {
        case 0: g.st32(zone + 0x4C, duplicate(value)); break;
        case 1: g.st32(zone + 0x98, duplicate(value)); break;
        case 2: g.st32(zone + 0x9C, duplicate(value)); break;
        case 3:
            g.stu64(zone + 0x8C, g.ldu64(record + 0x38));
            g.st32(zone + 0x94, g.ld32(record + 0x40));
            break;
        case 4: g.st32(zone + 0x88, word != 0); break;
        case 5:
        {
            copy4(zone + 0xF8, value);
            const float scale = fbits(0x3B808081u); // 1 / 255
            const auto channel = [&](uint32_t k) { return mul_s(cvtsw(int32_t(g.ld8(zone + 0xF8 + k))), scale); };
            const float r = channel(0), gr = channel(1), a = channel(3), b = channel(2);
            g.stf(zone + 0xE8, r);
            g.stf(zone + 0xEC, gr);
            g.stf(zone + 0xF4, a);
            g.stf(zone + 0xF0, b);
            colour = true;
            break;
        }
        case 6: g.st32(zone + 0xFC, word); break; // floats
        case 7: g.st32(zone + 0x104, word); break;
        case 8: g.st32(zone + 0x100, word); break;
        case 9: g.st32(zone + 0xC0, word); fog = true; break;
        case 10: g.st32(zone + 0xC4, word != 0); fog = true; break;
        case 11:
        {
            float amount = g.ldf(value);
            if (lt_s(amount, 0.0f))
                amount = 0.0f;
            if (lt_s(fbits(0x3F800000u), amount))
                amount = fbits(0x3F800000u);
            g.stf(0x338698u, amount);
            break;
        }
        case 12: g.st32(zone + 0xC8, word != 0); fog = true; break;
        case 13: g.st32(zone + 0xCC, word); fog = true; break;
        case 14: g.st32(zone + 0xD0, word); fog = true; break;
        case 15: g.st32(zone + 0xD4, word != 0); fog = true; break;
        case 16: g.st32(zone + 0xD8, word != 0); fog = true; break;
        case 17: g.st32(zone + 0xDC, word); fog = true; break;
        case 18: g.st32(zone + 0xE0, word != 0); fog = true; break;
        case 19: g.st32(zone + 0x54, duplicate(value)); break;
        case 20: g.st32(zone + 0x130, word); break; // floats
        case 21: g.st32(zone + 0x134, word); break;
        case 22: g.st32(zone + 0x138, word); break;
        case 23: g.st32(zone + 0x13C, word); break;
        case 24: g.st32(zone + 0x140, word); break;
        case 25: copy4(zone + 0x108, value); colour = true; break;
        case 26: g.st32(zone + 0x10C, word != 0); colour = true; break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1}); // SkipToNextChunk
        v0 = g.ld32(reader); // the end record once the walk stops (0 when it never started)
    }

    if (colour)
    {
        const uint32_t target = g.ld32(0x33830Cu) + 0x10;
        if (g.ld32(zone + 0x10C) != 0)
        {
            copy4(target, zone + 0xF8);
            v0 = 0x340000u;
        }
        else
        {
            copy4(target, zone + 0x108);
            v0 = sext(uint32_t(g.ld8(zone + 0x108)) | uint32_t(g.ld8(zone + 0x109)) << 8 |
                      uint32_t(g.ld8(zone + 0x10A)) << 16 | uint32_t(g.ld8(zone + 0x10B)) << 24);
        }
    }
    if (!fog)
    {
        setReg64(ctx, 2, v0);
        return retVoid(ctx);
    }

    float scale = fbits(0x3F800000u);
    switch (g.ld32(zone + 0xC0))
    {
    case 2: call(rdram, ctx, runtime, 0x146860u, {1, 1}); break; // SetGlobals338474
    case 3:
        scale = fbits(0x3E800000u);
        call(rdram, ctx, runtime, 0x146860u, {0, g.ld32(zone + 0xC4)});
        break;
    case 5: call(rdram, ctx, runtime, 0x146860u, {1, 0}); break;
    case 0: case 1: case 4: call(rdram, ctx, runtime, 0x146860u, {0, g.ld32(zone + 0xC4)}); break;
    default: break;
    }
    g.stf(0x3386A8u, scale);
    call(rdram, ctx, runtime, 0x1E48C8u, {g.ld32(zone + 0xE0)}); // SetGlobal33E6F4_1E48C8
    call(rdram, ctx, runtime, 0x178A00u, {zone}); // Update1E48D8
    const int32_t mode = int32_t(g.ld32(zone + 0xD0));
    if (mode == 0 || mode == 1)
        g.st32(0x3384A0u, 0);
    else if (mode == 2)
        g.st32(0x3384A0u, 1);
    static const uint32_t kLevels[6] = {0x100, 0, 0x40, 0x80, 0xC0, 0x100};
    const uint32_t level = g.ld32(zone + 0xCC) < 6 ? kLevels[g.ld32(zone + 0xCC)] : 0;
    g.st32(0x33849Cu, level);
    g.st32(0x3384A4u, g.ld32(zone + 0xD4));
    g.st32(0x33869Cu, 1);
    g.st32(0x3384B0u, g.ld32(zone + 0xC8));
    (static_cast<void>(call(rdram, ctx, runtime, 0x178A68u, {zone, 0})), retVoid(ctx)); // SetFlag33849C
}
} // namespace fn_00176f08

// ===== 0x1775D8 HandleMessage_1775D8 (was 001775d8_HandleMessage_1775D8.cpp) =====
// 0x1775D8 HandleMessage_1775D8(obj, msg): after the base DoNothing_13C2F0 (0x13C2F0), by the message id *msg (data =
// msg+4):
// - 0x6BEED8: CallWithPlayerContext_178C58 (0x178C58)(obj, data+4, data+0, 0, 0), then the player from the ref
//   0x6B45E0 (NotifyAndRelease (0x1FF460) on a live one) gets the names (SetNames_126E10 (0x126E10)(player, {obj+8's
//   +4}, obj+0x50)), a step of its float +0xBD8 when data+8 is set (AddFloatBDCUpToBD8 (0x126EF8)), and data+0xC is
//   sent to the ref 0x6BF948 when both are set;
// - 0x6B42D8 / 0x6B42D0 / 0x6B42E0 / 0x6B42E8: the entry named *data in obj+0x44 (FindEntry38ByName (0x10F398)) gets
//   CallOnMain3_10F1F0 (0x10F1F0)(list, entry, data+4) (0x6B42D0 only for a found entry with +0x20 set), CallOnMain_10F220
//   (0x10F220)(list, entry), or CallOnMain_10F2A8 (0x10F2A8)(list, entry) with f12 = data+4 (times entry+0x10 when
//   data+8 is set);
// - 0x6F8880: the block obj+0x110 gets ForEachSetTime_1DE3E0 (0x1DE3E0) (f12 = data+8) and ForEach_1DE450 (0x1DE450).
// Returns the last callee's answer or the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_001775d8 {
PS2X_DECOMP(0x1775D8, HandleMessage_1775D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    const uint32_t list = obj + 0x44;
    const uint32_t empty = 0x701A70u;

    if (id == g.ld32(0x6BEED8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        call(rdram, ctx, runtime, 0x178C58u, {obj, g.ld32(data + 4), g.ld32(data), 0, 0});
        const uint32_t pair = frame.at(0);
        const uint32_t ref = g.ld32(0x6B45E0u);
        g.st32(pair, ref);
        g.st32(pair + 4, 0);
        if (ref != g.ld32(empty) && g.ld32(ref) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {pair});
        const uint32_t names = frame.at(0x20);
        const uint32_t player = g.ld32(pair + 4);
        g.st32(names, g.ld32(g.ld32(obj + 8) + 4));
        call(rdram, ctx, runtime, 0x126E10u, {player, names, obj + 0x50});
        if (g.ld32(data + 8) != 0)
        {
            ctx->f[12] = g.ldf(player + 0xBD8);
            call(rdram, ctx, runtime, 0x126EF8u, {player});
        }
        else
            setReg(ctx, 4, player);
        const uint32_t value = g.ld32(data + 0xC);
        if (value == 0)
            return ret(ctx, 0x6C0000u); // the lui left in v0
        const uint32_t target = g.ld32(0x6BF948u);
        if (target == g.ld32(empty))
            return ret(ctx, 0x6C0000u);
        if (g.ld32(target) == 0)
            return ret(ctx, 0);
        const uint32_t send = frame.at(0x10);
        g.st32(send, target);
        g.st32(send + 4, value);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {send, value})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B42D8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, 0x6B0000u); // the lui left in v0
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {list, g.ld32(data)});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10F1F0u, {list, entry, data + 4})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B42D0u))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, 0x6B0000u);
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {list, g.ld32(data)});
        if (entry == 0 || g.ld32(entry + 0x20) == 0)
            return ret(ctx, 0);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10F1F0u, {list, entry, data + 4})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B42E0u))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, 0x6B0000u);
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {list, g.ld32(data)});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10F220u, {list, entry})), retVoid(ctx));
    }
    if (id == g.ld32(0x6B42E8u))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data == 0)
            return ret(ctx, 0x700000u); // the lui left in v0
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {list, g.ld32(data)});
        ctx->f[12] = g.ldf(data + 4);
        if (g.ld32(data + 8) != 0)
        {
            // PS2RECOMP-QUIRK: mul.s goes through the recompiler's FPU helpers.
            ctx->f[0] = g.ldf(entry + 0x10);
            ctx->f[12] = mul_s(ctx->f[12], ctx->f[0]);
        }
        return (static_cast<void>(call(rdram, ctx, runtime, 0x10F2A8u, {list, entry})), retVoid(ctx));
    }
    if (id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u);
    const uint32_t data = g.ld32(msg + 4);
    if (data == 0)
        return ret(ctx, 0x700000u);
    const uint32_t block = g.ld32(obj + 0x110);
    if (block == 0)
        return ret(ctx, 0x700000u);
    ctx->f[12] = g.ldf(data + 8);
    call(rdram, ctx, runtime, 0x1DE3E0u, {block, data});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1DE450u, {g.ld32(obj + 0x110)})), retVoid(ctx));
}
} // namespace fn_001775d8

// ===== 0x177828 Spawn_177828 (was 00177828_Spawn_177828.cpp) =====
// 0x177828 Spawn_177828(obj, name): once (flag 1 of +0xA0): the name (or else +0x4C) is copied (DuplicateString
// 0x206D58) to +0x50 and given to +8 (func_203C68). The refs 0x6BF898 and 0x6BF880 are told about obj, and
// 0x6BEED0 too when 0x6B45E0 gives no object (NotifyAndRelease 0x1FF460 on {ref, obj / 0} on the stack, for live
// refs only). Then ReplaceChild_178BA0 (0x178BA0)(obj, +0x6C, +0x70, +0x74, +0x78). When the store
// (FindOrCreate_6B4144 0x1F48D0, FindOrAddByName 0x1F4F58 with the name 0x3386F8) has a non-empty "Msg" text
// (Call1F5340Kind7 0x1F4DD0) the stack ref is pointed at it (ClearRef, func_1FE690, func_1FEB08), the current
// player's (0x33830C->+0x1A8, else its slot +0xD8 by +8) object asks its vtable (+0x84) for its data, and the "Dat"
// entry of the copied data (func_202490(data, 2), Call1F5340Kind8 0x1F4E20) is passed to vtable +0x8C, then freed
// (OperatorDelete 0x2022E0); then the store entry's vtable +0xC is called with 3 and the ref destroyed
// (DeletingDtor_1FEFB0). Sets flag 1; returns +0xA0.
#include "ps2x_decomp.h"
namespace fn_00177828 {
PS2X_DECOMP(0x177828, Spawn_177828, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t ref = frame.at(0), other = frame.at(0x10), text = frame.at(0x20), data = frame.at(0x24);
    const uint32_t release = 0x1FF460u, findStore = 0x1F48D0u, findByName = 0x1F4F58u;
    const uint32_t storeName = 0x3386F8u;
    // a live ref (not the empty one, its object set) is told about `owner` through a {ref, owner} pair at `pair`
    const auto tell = [&](uint32_t which, uint32_t pair, uint32_t owner) {
        if (which == g.ld32(0x701A70u) || g.ld32(which) == 0)
            return;
        g.st32(pair, which);
        g.st32(pair + 4, owner);
        call(rdram, ctx, runtime, release, {pair});
    };

    if (g.ld32(obj + 0xA0) & 1)
        return ret(ctx, 1);
    g.st32(obj + 0x50, call(rdram, ctx, runtime, 0x206D58u, {name, 0})); // DuplicateString
    if (name == 0)
        g.st32(obj + 0x50, call(rdram, ctx, runtime, 0x206D58u, {g.ld32(obj + 0x4C), 0}));
    call(rdram, ctx, runtime, 0x203C68u, {g.ld32(obj + 8), g.ld32(obj + 0x50)});
    tell(g.ld32(0x6BF898u), ref, obj);
    call(rdram, ctx, runtime, 0x178BA0u,
         {obj, g.ld32(obj + 0x6C), g.ld32(obj + 0x70), g.ld32(obj + 0x74), g.ld32(obj + 0x78)});

    // the player ref: when it gives no object, 0x6BEED0 is told (with none)
    const uint32_t player = g.ld32(0x6B45E0u);
    g.st32(ref + 4, 0);
    g.st32(ref, player);
    if (player != g.ld32(0x701A70u) && g.ld32(player) != 0)
        call(rdram, ctx, runtime, release, {ref});
    if (g.ld32(ref + 4) == 0)
        tell(g.ld32(0x6BEED0u), other, 0);
    tell(g.ld32(0x6BF880u), ref, obj);

    // the store entry's "Msg" text
    const auto findEntry = [&] {
        const uint32_t key = g.ld32(storeName);
        const uint32_t store = call(rdram, ctx, runtime, findStore, {});
        return store == 0 ? 0u : call(rdram, ctx, runtime, findByName, {store, key, 0});
    };
    g.st32(text, 0);
    bool haveText = false;
    if (const uint32_t entry = findEntry(); entry != 0)
        haveText = call(rdram, ctx, runtime, 0x1F4DD0u, {entry, 0x696858u, text}) != 0; // "Msg"
    if (!haveText || g.ld32(text) == 0 || int8_t(g.ld8(g.ld32(text))) == 0)
    {
        g.st32(obj + 0xA0, g.ld32(obj + 0xA0) | 1);
        return ret(ctx, g.ld32(obj + 0xA0));
    }

    call(rdram, ctx, runtime, 0x1FEF98u, {ref}); // ClearRef
    call(rdram, ctx, runtime, 0x1FE690u, {ref, g.ld32(text), 0});
    tell(g.ld32(ref), other, 0);
    call(rdram, ctx, runtime, 0x1FEB08u, {ref});

    // the current player's object
    const uint32_t players = g.ld32(0x33830Cu);
    const uint32_t current = g.ld32(players + 0x1A8);
    uint32_t target = current != 0 ? g.ld32(current) : 0;
    if (target == 0)
        target = g.ld32(players + 0xD8 + 4 * g.ld32(players + 8));
    if (target != 0)
    {
        const uint32_t vtable = g.ld32(target + 0x34);
        const uint32_t got = call(rdram, ctx, runtime, g.ld32(vtable + 0x84), {target + uint32_t(int16_t(g.ld16(vtable + 0x80)))});
        g.st32(data, got);
        if (got != 0)
        {
            const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {got, 2});
            bool haveData = false;
            if (const uint32_t entry = findEntry(); entry != 0)
                haveData = call(rdram, ctx, runtime, 0x1F4E20u, {entry, 0x696860u, copy, data}) != 0; // "Dat"
            setReg(ctx, 5, copy);
            if (haveData)
            {
                const uint32_t table = g.ld32(target + 0x34);
                call(rdram, ctx, runtime, g.ld32(table + 0x8C),
                     {target + uint32_t(int16_t(g.ld16(table + 0x88))), copy, g.ld32(data)});
            }
            call(rdram, ctx, runtime, 0x2022E0u, {copy}); // OperatorDelete
        }
    }
    if (const uint32_t entry = findEntry(); entry != 0)
    {
        const uint32_t table = g.ld32(entry + 0x24);
        call(rdram, ctx, runtime, g.ld32(table + 0xC), {entry + uint32_t(int16_t(g.ld16(table + 8))), 3, entry});
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2}); // DeletingDtor_1FEFB0
    g.st32(obj + 0xA0, g.ld32(obj + 0xA0) | 1);
    ret(ctx, g.ld32(obj + 0xA0));
}
} // namespace fn_00177828

// ===== 0x177B88 Close_177B88 (was 00177b88_Close_177B88.cpp) =====
// 0x177B88 Close_177B88(obj): when open (+0xA0 bit 0): tells the handle 0x6BF888 ({handle, obj} to NotifyAndRelease
// 0x1FF460 unless null or empty), calls func_2043B0 (0x2043B0) and func_177CA0 (0x177CA0)(obj), tells 0x6BF8A0 the
// same way, drops its child (ReplaceChild_178BA0 (0x178BA0)(obj, 0, 0, 0, 0)), clears bit 0, calls DoNothing_199440
// (0x199440)(the word 0x338BC4), tells 0x6BEFF0 ({handle, 0}) and resets the scales (ResetScales339CCC 0x1D7560).
#include "ps2x_decomp.h"
namespace fn_00177b88 {
PS2X_DECOMP(0x177B88, Close_177B88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t pair = frame.at(0);
    if ((g.ld32(obj + 0xA0) & 1) == 0)
        return ret(ctx, 0u);
    // {handle, value} to NotifyAndRelease unless the handle is the null one or empty
    const auto notify = [&](uint32_t handle, uint32_t value) {
        if (handle == g.ld32(0x701A70u) || g.ld32(handle) == 0)
            return false;
        g.st32(pair, handle);
        g.st32(pair + 4, value);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
        return true;
    };
    notify(g.ld32(0x6BF888u), obj);
    call(rdram, ctx, runtime, 0x2043B0u);
    call(rdram, ctx, runtime, 0x177CA0u, {obj});
    setReg(ctx, 5, 0);
    notify(g.ld32(0x6BF8A0u), obj);
    call(rdram, ctx, runtime, 0x178BA0u, {obj, 0, 0, 0, 0});
    g.st32(obj + 0xA0, g.ld32(obj + 0xA0) & ~1u);
    call(rdram, ctx, runtime, 0x199440u, {g.ld32(0x338BC4u)});
    notify(g.ld32(0x6BEFF0u), 0);
    call(rdram, ctx, runtime, 0x1D7560u);
    retVoid(ctx);
}
} // namespace fn_00177b88

// ===== 0x177CA0 FreeBlocks_177CA0 (was 00177ca0_FreeBlocks_177CA0.cpp) =====
// 0x177CA0 FreeBlocks_177CA0(obj): for each node {block, next} of the chain obj+0xA8 calls DecCountChain20
// (0x2049A0)(block) and, for a block (the chain is the list obj+0xA4: node {block, next, prev}), func_203758 (0x203758)(block), deletes block+4, stamps the block's list
// (block+0xC) with the vtable 0x696A48, unlinks and deletes every node of that list (head +4, tail +8, count +0;
// node next +4, prev +8) and deletes the block; then empties the list obj+0xA4 the same way. v0 = 0.
#include "ps2x_decomp.h"
namespace fn_00177ca0 {
namespace
{
    // unlinks and deletes every node of a {count, head, tail} list (node next +4, prev +8), as the game inlines it
    void deleteAllNodes(const ps2x_decomp::Guest &g, uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime,
                        uint32_t list)
    {
        using namespace ps2x_decomp;
        uint32_t node;
        while ((node = g.ld32(list + 4)) != 0)
        {
            const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 8, before);
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(list, g.ld32(list) - 1);
        }
    }
}

PS2X_DECOMP(0x177CA0, FreeBlocks_177CA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    constexpr uint32_t kListVtable = 0x696A48u;
    for (uint32_t node = g.ld32(obj + 0xA8); node != 0;)
    {
        const uint32_t block = g.ld32(node), next = g.ld32(node + 4);
        call(rdram, ctx, runtime, 0x2049A0u, {block});
        node = next;
        if (block == 0)
            continue;
        const uint32_t list = block + 0xC;
        call(rdram, ctx, runtime, 0x203758u, {block});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(block + 4)});
        const uint32_t head = g.ld32(list + 4);
        g.st32(list + 0xC, kListVtable);
        if (head != 0)
            deleteAllNodes(g, rdram, ctx, runtime, list);
        call(rdram, ctx, runtime, 0x2022E0u, {block});
    }
    deleteAllNodes(g, rdram, ctx, runtime, obj + 0xA4);
    ret(ctx, 0u);
}
} // namespace fn_00177ca0

// ===== 0x177E10 Construct_177E10 (was 00177e10_Construct_177E10.cpp) =====
// 0x177E10 Construct_177E10(obj, stream): builds a zone's surface settings from its stream. After the base
// constructor (Construct_13C168) it sets the vtables (+0x34 = 0x696968, +0x3C = 0x696948), clears the world (+0x44),
// the BSP (+0xC8), the surface table (+0xC0 / count +0xC4) and, for each of three settings sets (0x28 bytes from
// +0x48: two scales, two floats, two value pointers, a word, two flags, a colour set +0x24), its pointers, word and
// colour set. The settings chunk (InitPair_1FC320 with the id at 0x6BF85C; records {size, kind, value at +8}) fills
// the sets: kinds 0-8, 9-17 and 18-26 are the same nine fields of sets 0, 1 and 2 (27-entry jump table 0x696890;
// the scales are the value / 100). The chunk with the id at 0x701A68 names files (kind 0 records, FindByKey16): a
// "rwID_WORLD" gives the world (+0x18 of the file), a "rwID_RWS" is a colour set added to the bank at 0x338668
// (AddColourSet_163568(.., 0x696878, 0, 1)) for each set whose name (+0x14) equals the file's name (StrEqual), and a
// "rwID_CBSP" gives the BSP. Then, with a world, each of its sectors (count +0x14, list +0x10) gets a surface type in
// the table: its first plugin entry's array entry 0 when that entry is a kind 1 one whose name has "surfaceType",
// else set 0's word (+0x60). Returns obj.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00177e10 {
PS2X_DECOMP(0x177E10, Construct_177E10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), stream = arg(ctx, 1);
    const Frame frame(ctx, 0xE0);
    const uint32_t reader = frame.at(0), files = frame.at(0x10), matches = frame.at(0x20);
    const uint32_t typeAt = frame.at(0x30), nameAt = frame.at(0x34);
    g.st32(frame.at(0x38), obj + 0x5C);
    const auto next = [&](uint32_t at) {
        const uint32_t record = g.ld32(at);
        g.st32(at, record + g.ld32(record));
        call(rdram, ctx, runtime, 0x1FC320u, {at, 1}); // SkipToNextChunk
    };
    const auto strEqual = [&](uint32_t a, uint32_t b) { return call(rdram, ctx, runtime, 0x197160u, {a, b}) != 0; }; // StrEqual

    call(rdram, ctx, runtime, 0x13C168u, {obj, stream}); // Construct_13C168
    g.st32(obj + 0x34, 0x696968u);
    g.st32(obj + 0x3C, 0x696948u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xC0, 0);
    g.st32(obj + 0xC4, 0);
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t set = obj + 0x48 + 0x28 * k;
        g.st32(set + 0x10, 0);
        g.st32(set + 0x14, 0);
        g.st32(set + 0x18, 0);
        g.st32(set + 0x24, 0);
    }

    // PS2RECOMP-QUIRK: div.s goes through the recompiler's FPU helper.
    call(rdram, ctx, runtime, 0x1FC700u, {reader, stream, g.ld32(0x6BF85Cu)}); // InitPair_1FC320
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader), kind = g.ld32(record + 4), value = record + 8;
        if (kind < 27)
        {
            const uint32_t set = obj + 0x48 + 0x28 * (kind / 9);
            switch (kind % 9)
            {
            case 0: g.st32(set + 0x18, g.ld32(value)); break;
            case 1: g.st32(set + 0x14, value); break;
            case 2: g.stf(set + 0, div_s(g.ldf(value), fbits(0x42C80000u))); break; // / 100
            case 3: g.stf(set + 4, div_s(g.ldf(value), fbits(0x42C80000u))); break;
            case 4: g.st32(set + 8, g.ld32(value)); break; // floats
            case 5: g.st32(set + 0xC, g.ld32(value)); break;
            case 6: g.st32(set + 0x1C, g.ld32(value) != 0); break;
            case 7: g.st32(set + 0x10, value); break;
            case 8: g.st32(set + 0x20, g.ld32(value) != 0); break;
            }
        }
        next(reader);
    }

    call(rdram, ctx, runtime, 0x1FC700u, {files, stream, g.ld32(0x701A68u)}); // InitPair_1FC320
    while (g.ld32(g.ld32(files)) != 0)
    {
        const uint32_t record = g.ld32(files);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t key = record + 8;
            const uint32_t file = call(rdram, ctx, runtime, 0x2018F0u, {key, typeAt, 0, nameAt}); // FindByKey16
            if (strEqual(g.ld32(typeAt), 0x696470u)) // "rwID_WORLD"
                g.st32(obj + 0x44, g.ld32(file + 0x18));
            else if (strEqual(g.ld32(typeAt), 0x6965C0u)) // "rwID_RWS"
            {
                call(rdram, ctx, runtime, 0x3124F4u, {matches, ~0u, 0xC}); // memset
                uint32_t found = 0;
                for (uint32_t k = 0; k < 3; ++k)
                {
                    const uint32_t name = g.ld32(g.ld32(frame.at(0x38)) + 0x28 * k);
                    if (name == 0 || !strEqual(g.ld32(nameAt), name))
                        continue;
                    g.st32(matches + 4 * found, k);
                    ++found;
                }
                if (int32_t(found) > 0)
                {
                    const uint32_t colours = call(rdram, ctx, runtime, 0x163568u, {g.ld32(0x338668u), key, 0x696878u, 0, 1}); // AddColourSet_163568
                    if (colours != 0 && g.ld32(colours + 0x660) != 0)
                        for (uint32_t m = 0; m < found; ++m)
                        {
                            const uint32_t k = g.ld32(matches + 4 * m);
                            const int64_t product = int64_t(int32_t(k)) * 0x28;
                            ctx->lo = sext(uint32_t(product));
                            ctx->hi = sext(uint32_t(uint64_t(product) >> 32));
                            if (k < 3)
                                g.st32(obj + 0x6C + uint32_t(product), g.ld32(colours + 0x40));
                        }
                }
            }
            else if (strEqual(g.ld32(typeAt), 0x696540u)) // "rwID_CBSP"
                g.st32(obj + 0xC8, g.ld32(file + 0x18));
        }
        next(files);
    }

    if (const uint32_t world = g.ld32(obj + 0x44); world != 0)
        g.st32(obj + 0xC4, g.ld32(world + 0x14));
    const uint32_t table = call(rdram, ctx, runtime, 0x202490u, {g.ld32(obj + 0xC4) << 2, 2});
    g.st32(obj + 0xC0, table);
    call(rdram, ctx, runtime, 0x3124F4u, {table, 0, g.ld32(obj + 0xC4) << 2}); // memset
    // PS2RECOMP-QUIRK: blez tests the low 32 bits.
    for (int32_t k = 0; k < int32_t(g.ld32(obj + 0xC4)); ++k)
    {
        const uint32_t sector = g.ld32(g.ld32(g.ld32(obj + 0x44) + 0x10) + 4 * uint32_t(k));
        uint32_t surface = g.ld32(obj + 0x60);
        if (int32_t(call(rdram, ctx, runtime, 0x286FA8u, {sector})) > 0) // CountUsedPluginEntries_286FA8
        {
            const uint32_t entry = call(rdram, ctx, runtime, 0x286F78u, {sector, 0}); // GetTableEntry16_286F78
            const uint32_t entryKind = call(rdram, ctx, runtime, 0x287088u, {entry}); // GetField4_287088
            const uint32_t name = call(rdram, ctx, runtime, 0x287080u, {entry}); // GetField0_287080
            surface = g.ld32(obj + 0x60);
            if (entryKind == 1)
            {
                if (call(rdram, ctx, runtime, 0x317470u, {name, 0x696880u}) != 0) // strstr "surfaceType"
                    surface = call(rdram, ctx, runtime, 0x287090u, {entry, 0}); // GetArrayEntry_287090
                else
                    surface = g.ld32(obj + 0x60);
            }
        }
        g.st32(g.ld32(obj + 0xC0) + 4 * uint32_t(k), surface);
    }
    ret(ctx, obj);
}
} // namespace fn_00177e10
