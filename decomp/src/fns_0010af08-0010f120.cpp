// Hand-written game functions 0x10AF08 to 0x10F120 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x10AF08 StaticConstructors_10AF08
//   0x10AF28 StaticDestructors_10AF28
//   0x10AF48 StaticInit_10AF48
//   0x10AFE0 ClearFields_10AFE0
//   0x10B010 Destroy_10B010
//   0x10B0C0 StaticConstructors_10B0C0
//   0x10B0E0 StaticDestructors_10B0E0
//   0x10B100 ReadRecords_10B100
//   0x10B1E8 HandleMessage_10B1E8
//   0x10B2F0 FileStatics_10B2F0
//   0x10B368 New10B3B0_10B368
//   0x10B3B0 Construct_10B3B0
//   0x10B450 Destroy_10B450
//   0x10B510 StaticConstructors_10B510
//   0x10B530 StaticDestructors_10B530
//   0x10B550 ReadRecords_10B550
//   0x10B660 OnMessage_10B660
//   0x10B8F0 FileStatics_10B8F0
//   0x10B968 New10B9B0_10B968
//   0x10B9B0 Construct_10B9B0
//   0x10BA70 Destroy_10BA70
//   0x10BB40 StaticConstructors_10BB40
//   0x10BB60 StaticDestructors_10BB60
//   0x10BB88 ApplyVoice_10BB88
//   0x10BCA8 Construct_10BCA8
//   0x10C0A0 Construct_10C0A0
//   0x10C278 StopAll_10C278
//   0x10C3A0 StopBankChannels_10C3A0
//   0x10C500 Play_10C500
//   0x10C690 StopCue_10C690
//   0x10C8C8 MoveSound_10C8C8
//   0x10CA90 SetCuePitch_10CA90
//   0x10CBF8 OnMessage_10CBF8
//   0x10CE40 ResetChannels_10CE40
//   0x10CF80 Resume_10CF80
//   0x10D0A8 ResumeAll_10D0A8
//   0x10D1D8 UpdateVoices_10D1D8
//   0x10D460 PlaySound_10D460
//   0x10D908 StartStream_10D908
//   0x10DB38 UpdateMusicStream_10DB38
//   0x10E140 StaticInit_10E140
//   0x10E278 ResetTransform18
//   0x10E340 Open_10E340
//   0x10E398 SetFieldCOnce
//   0x10E3B0 Clear_10E3B0
//   0x10E440 Enter_10E440
//   0x10E4A8 Refresh_10E4A8
//   0x10E528 ResetEntriesB20ById
//   0x10E570 StartVoice_10E570
//   0x10E6C0 SetVolumeFor_10E6C0
//   0x10E760 SetVolumeAll_10E760
//   0x10E810 FindEntry20ByPairUnset
//   0x10E880 FindEntryB20ByPair
//   0x10E8E0 IsIdle13E8
//   0x10E900 GetFloat10_10E900
//   0x10E908 GetFloat14_10E908
//   0x10E910 GetFloat18_10E910
//   0x10E918 GetFloat1C_10E918
//   0x10E920 SetVolume_10E920
//   0x10EA00 SetMusic_10EA00
//   0x10EAE0 SetSpeech_10EAE0
//   0x10EBC8 SetEffects_10EBC8
//   0x10ECA8 GetFloatByKind
//   0x10ED08 StaticConstructors_10ED08
//   0x10ED28 StaticDestructors_10ED28
//   0x10ED48 ReadRecords_10ED48
//   0x10EEA8 FileStatics_10EEA8
//   0x10EF20 New10EF78_10EF20
//   0x10EF68 Global338300_10EF68
//   0x10EF78 Construct_10EF78
//   0x10F030 Destroy_10F030
//   0x10F0B0 DoNothing_10F0B0
//   0x10F0B8 CallForPair_10F0B8
//   0x10F100 StaticConstructors_10F100
//   0x10F120 StaticDestructors_10F120

// ===== 0x10AF08 StaticConstructors_10AF08 (was 0010af08_StaticConstructors_10AF08.cpp) =====
// 0x10AF08 StaticConstructors_10AF08(): runs the static constructors of one source file: func_10A4A8 (0x10A4A8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010af08 {
PS2X_DECOMP(0x10AF08, StaticConstructors_10AF08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10A4A8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010af08

// ===== 0x10AF28 StaticDestructors_10AF28 (was 0010af28_StaticDestructors_10AF28.cpp) =====
// 0x10AF28 StaticDestructors_10AF28(): runs the static destructors of one source file: func_10A4A8 (0x10A4A8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010af28 {
PS2X_DECOMP(0x10AF28, StaticDestructors_10AF28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10A4A8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010af28

// ===== 0x10AF48 StaticInit_10AF48 (was 0010af48_StaticInit_10AF48.cpp) =====
// 0x10AF48 StaticInit_10AF48(initialize, priority): the file's static setup, only for priority 0xFFFF: the
// members at 0x6B42D0, 0x6B42D8, 0x6B42E0, 0x6B42E8 set up (func_1FEF98 (0x1FEF98)) when initialize, otherwise their
// destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse order
#include "ps2x_decomp.h"
namespace fn_0010af48 {
PS2X_DECOMP(0x10AF48, StaticInit_10AF48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 2, 0xFFFF);
    if (arg(ctx, 1) != 0xFFFFu)
    {
        retVoid(ctx);
        return;
    }
    if (reg64(ctx, 4) != 0)
    {
        for (uint32_t at = 0x6B42D0u; at <= 0x6B42E8u; at += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {at});
    }
    else
    {
        for (uint32_t at = 0x6B42E8u; at >= 0x6B42D0u; at -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {at, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0010af48

// ===== 0x10AFE0 ClearFields_10AFE0 (was 0010afe0_ClearFields_10AFE0.cpp) =====
// 0x10AFE0 ClearFields_10AFE0(): memset (0x3124F4)(a0 as it came, 0, 56), then returns value (64-bit)
#include "ps2x_decomp.h"
namespace fn_0010afe0 {
PS2X_DECOMP(0x10AFE0, ClearFields_10AFE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t valueWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 56u);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg64(ctx, 2, valueWhole); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
} // namespace fn_0010afe0

// ===== 0x10B010 Destroy_10B010 (was 0010b010_Destroy_10B010.cpp) =====
// 0x10B010 Destroy_10B010(obj, flags): deletes (func_202350 (0x202350)) obj->+0, each set one of the
// obj->+0x30 pointers in the array obj->+0x34, and the array itself (each when set), then frees obj (func_2022E0
// (0x2022E0)) when flags & 1
#include "ps2x_decomp.h"
namespace fn_0010b010 {
PS2X_DECOMP(0x10B010, Destroy_10B010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    if (g.ld32(obj) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj)});
    setReg(ctx, 2, g.ld32(obj + 0x30));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 0x30)); ++i)
    {
        const uint32_t p = g.ld32(g.ld32(obj + 0x34) + static_cast<uint32_t>(i) * 4);
        if (p != 0)
            call(rdram, ctx, runtime, 0x202350u, {p});
        setReg(ctx, 2, 0);
    }
    if (g.ld32(obj + 0x34) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 0x34)});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_0010b010

// ===== 0x10B0C0 StaticConstructors_10B0C0 (was 0010b0c0_StaticConstructors_10B0C0.cpp) =====
// 0x10B0C0 StaticConstructors_10B0C0(): runs the static constructors of one source file: func_10AF48 (0x10AF48)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010b0c0 {
PS2X_DECOMP(0x10B0C0, StaticConstructors_10B0C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10AF48u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010b0c0

// ===== 0x10B0E0 StaticDestructors_10B0E0 (was 0010b0e0_StaticDestructors_10B0E0.cpp) =====
// 0x10B0E0 StaticDestructors_10B0E0(): runs the static destructors of one source file: func_10AF48 (0x10AF48)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010b0e0 {
PS2X_DECOMP(0x10B0E0, StaticDestructors_10B0E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10AF48u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010b0e0

// ===== 0x10B100 ReadRecords_10B100 (was 0010b100_ReadRecords_10B100.cpp) =====
// 0x10B100 ReadRecords_10B100(obj, x): the base call func_13BF68 (0x13BF68)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B42F0) finds x's records; for
// each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): records
// of kind 0 and 1 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44 or obj + 0x4C, r + 8, 0), kind 2 sets
// +0x54 = func_206D58 (0x206D58)(r + 8, 0)
#include "ps2x_decomp.h"
namespace fn_0010b100 {
PS2X_DECOMP(0x10B100, ReadRecords_10B100, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B42F0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 0 || kind == 1)
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (kind == 0 ? 0x44u : 0x4Cu), r + 8, 0});
            else if (kind == 2)
                g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0, r + 8}));
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0010b100

// ===== 0x10B1E8 HandleMessage_10B1E8 (was 0010b1e8_HandleMessage_10B1E8.cpp) =====
// 0x10B1E8 HandleMessage_10B1E8(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg); for the message
// obj->+0x44: a sound request {obj->+0x54, the position func_13C330 (0x13C330)(obj)} on the stack is sent with the
// handle *0x6B42D8 (func_1FF460 (0x1FF460)({handle, &request})) and +0x58 = 1, returning 1; for the message obj->
// +0x4C: the same with the handle *0x6B42E0 and +0x58 = 0; each send skipped when the handle is the "none" handle
// *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"
namespace fn_0010b1e8 {
PS2X_DECOMP(0x10B1E8, HandleMessage_10B1E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    const bool on = id == g.ld32(obj + 0x44);
    if (!on && id != g.ld32(obj + 0x4C))
    {
        setReg(ctx, 2, g.ld32(obj + 0x4C));
        retVoid(ctx);
        return;
    }
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
    g.st32(frame.at(0), g.ld32(obj + 0x54));
    const uint32_t handle = g.ld32(on ? 0x6B42D8u : 0x6B42E0u);
    g.stu64(frame.at(4), g.ldu64(pos));
    g.st32(frame.at(0xC), g.ld32(pos + 8));
    const uint32_t send = frame.at(on ? 0x10 : 0x20);
    g.st32(send, handle);
    g.st32(send + 4, frame.at(0));
    setReg(ctx, 2, pos);
    if (handle != g.ld32(0x701A70u))
    {
        setReg(ctx, 2, g.ld32(handle));
        if (g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {send});
    }
    g.st32(obj + 0x58, on ? 1u : 0u);
    if (on)
        setReg(ctx, 2, 1);
    retVoid(ctx);
}
} // namespace fn_0010b1e8

// ===== 0x10B2F0 FileStatics_10B2F0 (was 0010b2f0_FileStatics_10B2F0.cpp) =====
// 0x10B2F0 FileStatics_10B2F0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B42F0 = func_1FC9A8 (0x1FC9A8)(0x689D30) and the
// pool
// at 0x6B42F8 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x689D30, New10B3B0_10B368 (0x10B368), 0x5C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0010b2f0 {
PS2X_DECOMP(0x10B2F0, FileStatics_10B2F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B42F0u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x689D30u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B42F8u, 0x689D30u, 0x10B368u, 0x5C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B42F8u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0010b2f0

// ===== 0x10B368 New10B3B0_10B368 (was 0010b368_New10B3B0_10B368.cpp) =====
// 0x10B368 New10B3B0_10B368(owner): allocates 0x5C bytes (func_2023C0 (0x2023C0)(0x5C, 2)),
// constructs it with func_10B3B0 (0x10B3B0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0010b368 {
PS2X_DECOMP(0x10B368, New10B3B0_10B368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x5C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x10B3B0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0010b368

// ===== 0x10B3B0 Construct_10B3B0 (was 0010b3b0_Construct_10B3B0.cpp) =====
// 0x10B3B0 Construct_10B3B0(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj), vtables
// +0x34 = 0x689CE8 and +0x3C = 0x689CC8, the members at +0x44 and +0x4C set up (func_1FEF98 (0x1FEF98)) and twice
// cleared (func_1FEFE0 (0x1FEFE0)(member, 0)), +0x54 and +0x58 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0010b3b0 {
PS2X_DECOMP(0x10B3B0, Construct_10B3B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x689CE8u);
    g.st32(o + 0x3C, 0x689CC8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x44, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x4C, 0});
    g.st32(o + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x44, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x4C, 0});
    g.st32(o + 0x58, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0010b3b0

// ===== 0x10B450 Destroy_10B450 (was 0010b450_Destroy_10B450.cpp) =====
// 0x10B450 Destroy_10B450(obj, flags): a destructor: vtables +0x3C = 0x689CC8 and +0x34 = 0x689CE8,
// func_1FEC30 (0x1FEC30)(obj + 0x38, member) for the members at +0x44, +0x4C, func_1FEB08
// (0x1FEB08) on +0x44, +0x4C, frees +0x54 (func_2022E0 (0x2022E0)), the member
// destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse order, then the base destructor func_13C210
// (0x13C210)(obj,
// flags)
#include "ps2x_decomp.h"
namespace fn_0010b450 {
PS2X_DECOMP(0x10B450, Destroy_10B450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x689CC8u);
    g.st32(obj + 0x34, 0x689CE8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x54)});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x4C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0010b450

// ===== 0x10B510 StaticConstructors_10B510 (was 0010b510_StaticConstructors_10B510.cpp) =====
// 0x10B510 StaticConstructors_10B510(): runs the static constructors of one source file: func_10B2F0 (0x10B2F0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010b510 {
PS2X_DECOMP(0x10B510, StaticConstructors_10B510, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10B2F0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010b510

// ===== 0x10B530 StaticDestructors_10B530 (was 0010b530_StaticDestructors_10B530.cpp) =====
// 0x10B530 StaticDestructors_10B530(): runs the static destructors of one source file: func_10B2F0 (0x10B2F0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010b530 {
PS2X_DECOMP(0x10B530, StaticDestructors_10B530, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10B2F0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010b530

// ===== 0x10B550 ReadRecords_10B550 (was 0010b550_ReadRecords_10B550.cpp) =====
// 0x10B550 ReadRecords_10B550(obj, x): the base reader func_13BF68 (0x13BF68)
// (obj, x), then func_1FC700 (0x1FC700)(&cursor, x, *0x6B4300) finds x's records; for each record r (until one with
// r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)) the switch on the kind r->+4: kinds 0
// and 1
// give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44 or + 0x4C, r + 8, 0), kind 2 sets +0x54 = func_206D58 (0x206D58)
// (r + 8, 0), kinds 3 and 4 set the floats +0x58 and +0x5C from r->+8
#include "ps2x_decomp.h"
namespace fn_0010b550 {
PS2X_DECOMP(0x10B550, ReadRecords_10B550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4300u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x689DB0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, r + 8, 0});
                break;
            case 2:
                g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x58, ctx->f[0]);
                break;
            case 4:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x5C, ctx->f[0]);
                break;
            default:
                break;
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0010b550

// ===== 0x10B660 OnMessage_10B660 (was 0010b660_OnMessage_10B660.cpp) =====
// 0x10B660 OnMessage_10B660(obj, msg): after the base handler DoNothing_13C2F0 (0x13C2F0) the message id (*msg)
// picks: +0x44 turns the effect on (+0x60 = 1) and +0x4C off (+0x60 = 0); each sends {+0x54, the position
// (GetPart40_13C330 (0x13C330))} through the reference at 0x6B42D8 / 0x6B42E0 (func_1FF460 (0x1FF460), skipped for
// the
// empty reference at 0x701A70 or one with no target). While on, the update id at 0x6F8880 with a sender (msg + 4, its
// +0x14) sends {+0x54, level, 1} through the reference at 0x6B42E8, the level being the distance between the two
// positions placed in +0x58 .. +0x5C and clamped to 0 .. 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010b660 {
PS2X_DECOMP(0x10B660, OnMessage_10B660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t send = frame.at(0);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    auto sendPosition = [&](uint32_t ref, uint32_t pair) -> uint32_t {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
        g.st32(send, g.ld32(obj + 0x54));
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(send + 4 + i, g.ld32(pos + i));
        g.st32(pair, ref);
        g.st32(pair + 4, send);
        setReg(ctx, 6, g.ld32(pos + 8)); // a2: left by the copy
        if (ref == g.ld32(0x701A70u))
            return pos;
        if (g.ld32(ref) == 0)
            return 0;
        return call(rdram, ctx, runtime, 0x1FF460u, {pair, ref});
    };
    if (id == g.ld32(obj + 0x44))
    {
        sendPosition(g.ld32(0x6B42D8u), frame.at(0x10));
        g.st32(obj + 0x60, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0x4C))
    {
        const uint32_t v0 = sendPosition(g.ld32(0x6B42E0u), frame.at(0x20));
        g.st32(obj + 0x60, 0);
        ret(ctx, v0);
        return;
    }
    if (id != g.ld32(0x6F8880u))
    {
        ret(ctx, 0x700000u); // the lui of the id's address, left in v0
        return;
    }
    const uint32_t on = g.ld32(obj + 0x60);
    if (on == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t sender = g.ld32(msg + 4);
    setReg(ctx, 4, sender);
    if (sender == 0 || g.ld32(sender + 0x14) == 0)
    {
        ret(ctx, on);
        return;
    }
    const uint32_t other = g.ld32(sender + 0x14);
    const uint32_t here = frame.at(0), there = frame.at(0x10), diff = frame.at(0x30), level = frame.at(0x40);
    const uint32_t pair = frame.at(0x50);
    uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(here + i, g.ld32(pos + i));
    setReg(ctx, 5, g.ld32(here + 8)); // a1: left by the copy
    pos = call(rdram, ctx, runtime, 0x13C330u, {other});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(there + i, g.ld32(pos + i));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(level + i, FPU_SUB_S(g.ldf(here + i), g.ldf(there + i)));
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(diff + i, g.ld32(level + i));
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(there + 4)) << 32 | g.ld32(there)); // t0: left by the copy
    setReg(ctx, 7, g.ld32(diff + 8)); // a3: likewise
    const float dx = g.ldf(diff), dy = g.ldf(diff + 4), dz = g.ldf(diff + 8);
    ctx->f[0] = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz)));
    const float zero = 0.0f, one = 1.0f;
    const float nearAt = g.ldf(obj + 0x58), span = FPU_SUB_S(g.ldf(obj + 0x5C), nearAt);
    if (span == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    ctx->f[0] = FPU_ADD_S(FPU_DIV_S(FPU_SUB_S(ctx->f[0], nearAt), span), zero);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], zero)))
        ctx->f[0] = zero;
    else if (setCC(ctx, FPU_C_OLT_S(one, ctx->f[0])))
        ctx->f[0] = one;
    const uint32_t ref = g.ld32(0x6B42E8u);
    g.st32(level, g.ld32(obj + 0x54));
    g.stf(level + 4, ctx->f[0]);
    g.st32(level + 8, 1);
    g.st32(pair, ref);
    g.st32(pair + 4, level);
    setReg(ctx, 6, level);
    uint32_t v0 = g.ld32(0x701A70u);
    if (ref != v0)
    {
        v0 = g.ld32(ref);
        if (v0 != 0)
            v0 = call(rdram, ctx, runtime, 0x1FF460u, {pair, pair});
    }
    ret(ctx, v0);
}
} // namespace fn_0010b660

// ===== 0x10B8F0 FileStatics_10B8F0 (was 0010b8f0_FileStatics_10B8F0.cpp) =====
// 0x10B8F0 FileStatics_10B8F0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4300 = func_1FC9A8 (0x1FC9A8)(0x689E30) and the
// pool
// at 0x6B4308 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x689E30, New10B9B0_10B968 (0x10B968), 0x64));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0010b8f0 {
PS2X_DECOMP(0x10B8F0, FileStatics_10B8F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4300u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x689E30u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4308u, 0x689E30u, 0x10B968u, 0x64});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4308u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0010b8f0

// ===== 0x10B968 New10B9B0_10B968 (was 0010b968_New10B9B0_10B968.cpp) =====
// 0x10B968 New10B9B0_10B968(owner): allocates 0x64 bytes (func_2023C0 (0x2023C0)(0x64, 2)),
// constructs it with func_10B9B0 (0x10B9B0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0010b968 {
PS2X_DECOMP(0x10B968, New10B9B0_10B968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x64, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x10B9B0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0010b968

// ===== 0x10B9B0 Construct_10B9B0 (was 0010b9b0_Construct_10B9B0.cpp) =====
// 0x10B9B0 Construct_10B9B0(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj), vtables
// +0x34 = 0x689DE8 and +0x3C = 0x689DC8, the members at +0x44 and +0x4C set up (func_1FEF98 (0x1FEF98)) and twice
// cleared (func_1FEFE0 (0x1FEFE0)(member, 0)), +0x54, +0x58, +0x5C, +0x60 = 0, then the message *0x6F8880 registered
// on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); returns obj
#include "ps2x_decomp.h"
namespace fn_0010b9b0 {
PS2X_DECOMP(0x10B9B0, Construct_10B9B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x34, 0x689DE8u);
    g.st32(o + 0x3C, 0x689DC8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x44, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x4C, 0});
    g.st32(o + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x44, 0});
    call(rdram, ctx, runtime, 0x1FEFE0u, {o + 0x4C, 0});
    g.st32(o + 0x58, 0);
    g.st32(o + 0x5C, 0);
    g.st32(o + 0x60, 0);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6F8880u, 0, 0x8000});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0010b9b0

// ===== 0x10BA70 Destroy_10BA70 (was 0010ba70_Destroy_10BA70.cpp) =====
// 0x10BA70 Destroy_10BA70(obj, flags): a destructor: vtables +0x3C = 0x689DC8 and +0x34 = 0x689DE8,
// func_1FEC30 (0x1FEC30)(obj + 0x38, x) for the message 0x6F8880 and the members +0x44 and +0x4C, func_1FEB08
// (0x1FEB08) on +0x44 and +0x4C, frees +0x54 (func_2022E0 (0x2022E0)), the member destructors func_1FEFB0 (0x1FEFB0)
// (member, 2) on +0x4C and +0x44, then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0010ba70 {
PS2X_DECOMP(0x10BA70, Destroy_10BA70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x689DC8u);
    g.st32(obj + 0x34, 0x689DE8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x54)});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x4C, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0010ba70

// ===== 0x10BB40 StaticConstructors_10BB40 (was 0010bb40_StaticConstructors_10BB40.cpp) =====
// 0x10BB40 StaticConstructors_10BB40(): runs the static constructors of one source file: func_10B8F0 (0x10B8F0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010bb40 {
PS2X_DECOMP(0x10BB40, StaticConstructors_10BB40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10B8F0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010bb40

// ===== 0x10BB60 StaticDestructors_10BB60 (was 0010bb60_StaticDestructors_10BB60.cpp) =====
// 0x10BB60 StaticDestructors_10BB60(): runs the static destructors of one source file: func_10B8F0 (0x10B8F0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010bb60 {
PS2X_DECOMP(0x10BB60, StaticDestructors_10BB60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10B8F0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010bb60

// ===== 0x10BB88 ApplyVoice_10BB88 (was 0010bb88_ApplyVoice_10BB88.cpp) =====
// 0x10BB88 ApplyVoice_10BB88(voice, f12): for a playing voice (+0 channel, +0x28 pending, *0x3382F4 sound on):
// the pitch +0x1C clamped to 500..100000 goes to channel +0x54 (func_2D9D48 (0x2D9D48)(stream, 4, 1)), the pan +0x18
// to
// +0x60 (func_2D9C98 (0x2D9C98)(stream, 7, 1, pan)), the volume f12 to +0x58 (func_2D9D48(stream, 5, 1)), each when
// the
// channel has a stream +0x48; then func_2E1E70 (0x2E1E70)(channel, 1), +0x28 = +0x18 = 0, +0x1C = 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010bb88 {
PS2X_DECOMP(0x10BB88, ApplyVoice_10BB88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = arg(ctx, 0);
    const float volume = ctx->f[12];
    if (g.ld32(voice) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(voice + 0x28) == 0 || g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 0x340000u); // left in v0 by a delay slot
        return;
    }
    ctx->f[12] = g.ldf(voice + 0x1C);
    ctx->f[0] = asFloat(0x47C35000u); // 100000
    ctx->f[1] = 500.0f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[12])))
        ctx->f[12] = ctx->f[0];
    else if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], ctx->f[1])))
        ctx->f[12] = ctx->f[1];
    g.stf(g.ld32(voice) + 0x54, ctx->f[12]);
    setReg(ctx, 5, 4);
    if (g.ld32(g.ld32(voice) + 0x48) != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {g.ld32(g.ld32(voice) + 0x48), 4, 1});
    g.st32(g.ld32(voice) + 0x60, g.ld32(voice + 0x18));
    setReg(ctx, 5, 7);
    if (g.ld32(g.ld32(voice) + 0x48) != 0)
        call(rdram, ctx, runtime, 0x2D9C98u, {g.ld32(g.ld32(voice) + 0x48), 7, 1, g.ld32(voice + 0x18)});
    g.stf(g.ld32(voice) + 0x58, volume);
    ctx->f[12] = volume;
    if (g.ld32(g.ld32(voice) + 0x48) != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {g.ld32(g.ld32(voice) + 0x48), 5, 1});
    const uint32_t v0 = call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(voice), 1});
    ctx->f[0] = 1.0f;
    g.st32(voice + 0x28, 0);
    g.stf(voice + 0x1C, ctx->f[0]);
    g.st32(voice + 0x18, 0);
    ret(ctx, v0);
}
} // namespace fn_0010bb88

// ===== 0x10BCA8 Construct_10BCA8 (was 0010bca8_Construct_10BCA8.cpp) =====
// 0x10BCA8 Construct_10BCA8(obj): builds the audio event handler. Sets +0 = 1 and the vtable 0x68A198, clears the
// 64 voice slots at +0x20 (0x2C bytes each, words +0x14 and +0x1C = 1.0) and the 64 transforms at +0xB20 (0x1C bytes
// each,
// ResetTransform18_10E278 (0x10E278), then +0x14 = 1.0 again), sets +8/+0xC = 0 and +0x10..+0x1C = 1.0, and calls
// InitOnce_180DA8 (0x180DA8) with f12 = 1.0. Clears the three queues (+0x1248 / +0x12D0 / +0x1358) and the state
// words,
// sets +0x1224 = +0x1240 = 1, +0x123C = 4, +0x1238 = 8. Then names the nine audio messages (RefSetString_1FE690
// (0x1FE690): AudioVoicesDestroyed .. AudioStopAllSFX at 0x6B4318..0x6B4358, the type string "") and registers obj
// for
// seven of them plus 0x6F8880, 0x6F8898, 0x6BF8B8 and 0x6BF8C0 (Call1FECD8IfNot701A70_1FF260 (0x1FF260), flags
// 0x8000),
// then names IGCStart / IGCEnd (0x6CBCF0 / 0x6CBCF8, type "IGCInfo*") and registers for both. Returns obj.
#include "ps2x_decomp.h"
namespace fn_0010bca8 {
PS2X_DECOMP(0x10BCA8, Construct_10BCA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const float one = 1.0f;
    g.st32(obj + 0x0, 1);
    g.st32(obj + 0x4, 0x68A198u);
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i;
        for (uint32_t o = 0; o < 0x2C; o += 4)
            g.st32(voice + o, 0);
        g.stf(voice + 0x14, one);
        g.stf(voice + 0x1C, one);
    }
    for (uint32_t i = 0; i < 64; ++i)
    {
        const uint32_t xform = obj + 0xB20 + 0x1C * i;
        call(rdram, ctx, runtime, 0x10E278u, {xform});
        g.st32(xform + 0x0, 0);
        g.st32(xform + 0x4, 0);
        g.stf(xform + 0x14, one);
    }
    g.st32(obj + 0x8, 0);
    g.st32(obj + 0xC, 0);
    for (uint32_t o = 0x10; o <= 0x1C; o += 4)
        g.stf(obj + o, one);
    ctx->f[12] = one;
    call(rdram, ctx, runtime, 0x180DA8u); // a0 is left over from the loop above
    for (uint32_t queue : {0x1248u, 0x12D0u, 0x1358u})
    {
        g.st8(obj + queue, 0);
        g.st32(obj + queue + 0x84, 0);
        g.st32(obj + queue + 0x80, 0);
    }
    for (uint32_t o : {0x122Cu, 0x1230u, 0x1228u, 0x1234u, 0x1244u})
        g.st32(obj + o, 0);
    for (uint32_t o = 0x13E0; o <= 0x13F4; o += 4)
        g.st32(obj + o, 0);
    g.st32(obj + 0x123C, 4);
    g.st32(obj + 0x1240, 1);
    g.st32(obj + 0x1224, 1);
    g.st32(obj + 0x1238, 8);
    // the nine audio messages and their names
    static const uint32_t kNames[9] = {0x68A000u, 0x68A020u, 0x68A038u, 0x68A048u, 0x68A060u,
                                       0x68A070u, 0x68A080u, 0x68A090u, 0x68A0A8u};
    const uint32_t noType = 0x68A018u; // ""
    call(rdram, ctx, runtime, 0x1FE690u, {0x6B4318u, kNames[0], noType, 8});
    for (uint32_t i = 1; i < 9; ++i)
        call(rdram, ctx, runtime, 0x1FE690u, {0x6B4318u + 8 * i, kNames[i], noType});
    // listen for all but VoicesDestroyed / VoicesRecreated, and four more
    static const uint32_t kListen[11] = {0x6B4328u, 0x6B4330u, 0x6B4338u, 0x6B4340u, 0x6B4348u, 0x6B4350u,
                                         0x6B4358u, 0x6F8880u, 0x6F8898u, 0x6BF8B8u, 0x6BF8C0u};
    for (uint32_t msg : kListen)
        call(rdram, ctx, runtime, 0x1FF260u, {obj, msg, 0, 0x8000});
    const uint32_t igcType = 0x68A0C8u; // "IGCInfo*"
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF0u, 0x68A0B8u, igcType}); // IGCStart
    call(rdram, ctx, runtime, 0x1FE690u, {0x6CBCF8u, 0x68A0D8u, igcType}); // IGCEnd
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6CBCF0u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6CBCF8u, 0, 0x8000});
    ret(ctx, obj);
}
} // namespace fn_0010bca8

// ===== 0x10C0A0 Construct_10C0A0 (was 0010c0a0_Construct_10C0A0.cpp) =====
// 0x10C0A0 Construct_10C0A0(obj, x): +4 = 0x68A198; the messages 0x6F8880, 0x6F8898, 0x6BF8B8, 0x6BF8C0
// and the sounds 0x6B4328..0x6B4358 are added to obj's list (func_1FEC30 (0x1FEC30)); the sounds 0x6B4328..0x6B4358,
// 0x6B4318 and 0x6B4320 are set up (func_1FEB08 (0x1FEB08)); the same for 0x6CBCF0 and 0x6CBCF8; then func_10E3B0
// (0x10E3B0)(obj) and func_1FF188 (0x1FF188)(obj, x) finishes; returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0010c0a0 {
PS2X_DECOMP(0x10C0A0, Construct_10C0A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    static const uint32_t kSounds[] = {0x6B4328u, 0x6B4330u, 0x6B4338u, 0x6B4340u, 0x6B4348u, 0x6B4350u, 0x6B4358u};
    g.st32(obj + 4, 0x68A198u);
    for (const uint32_t m : {0x6F8880u, 0x6F8898u, 0x6BF8B8u, 0x6BF8C0u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, m});
    for (const uint32_t h : kSounds)
        call(rdram, ctx, runtime, 0x1FEC30u, {obj, h});
    for (const uint32_t h : kSounds)
        call(rdram, ctx, runtime, 0x1FEB08u, {h});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B4318u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6B4320u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6CBCF0u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj, 0x6CBCF8u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBCF0u});
    call(rdram, ctx, runtime, 0x1FEB08u, {0x6CBCF8u});
    call(rdram, ctx, runtime, 0x10E3B0u, {obj});
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF188u, {obj, x})), retVoid(ctx));
}
} // namespace fn_0010c0a0

// ===== 0x10C278 StopAll_10C278 (was 0010c278_StopAll_10C278.cpp) =====
// 0x10C278 StopAll_10C278(obj): when +0xC is set, each of the 64 voices (0x2C bytes from +0x20, with a 0x1C byte
// state from +0xB20) is reset: its state to 0s and 1.0f; when it has a sound s and *0x3382F4 is set: func_2E1E70
// (0x2E1E70)(s, 0), s->+0x58 = 0.0f, func_2D9D48 (0x2D9D48)(s->+0x48, 5, 1) with 0.0f when that is set and
// func_1D97A8 (0x1D97A8)(s), then the voice's fields to 0 / 1.0f; func_2DC608 (0x2DC608) for every voice; then
// func_1D9940 (0x1D9940)() and +0xC = 0
#include "ps2x_decomp.h"
namespace fn_0010c278 {
PS2X_DECOMP(0x10C278, StopAll_10C278, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0xC));
    if (g.ld32(obj + 0xC) == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + i * 0x2C, state = obj + 0xB20 + i * 0x1C;
        g.st32(state + 0, 0);
        g.st32(state + 4, 0);
        g.st32(state + 0x10, 0);
        g.st32(state + 0xC, 0);
        g.st32(state + 8, 0);
        g.stf(state + 0x14, 1.0f);
        const uint32_t sound = g.ld32(voice);
        setReg(ctx, 4, sound);
        if (sound != 0 && g.ld32(0x3382F4u) != 0)
        {
            call(rdram, ctx, runtime, 0x2E1E70u, {sound, 0});
            g.stf(g.ld32(voice) + 0x58, 0.0f);
            const uint32_t channel = g.ld32(g.ld32(voice) + 0x48);
            setReg(ctx, 5, 5);
            if (channel != 0)
            {
                ctx->f[12] = 0.0f;
                call(rdram, ctx, runtime, 0x2D9D48u, {channel, 5, 1});
            }
            call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(voice)});
            g.st32(voice + 4, 0);
            g.st32(voice + 8, 0);
            g.st32(voice + 0, 0);
            g.stf(voice + 0xC, 0.0f);
            g.stf(voice + 0x10, 0.0f);
            g.stf(voice + 0x14, 1.0f);
            g.st32(voice + 0x18, 0);
            g.stf(voice + 0x1C, 1.0f);
            g.stf(voice + 0x20, 0.0f);
            g.st32(voice + 0x28, 0);
            g.st32(voice + 0x24, 0);
        }
        call(rdram, ctx, runtime, 0x2DC608u); // a0 is whatever is left in it (the voice's old sound)
    }
    call(rdram, ctx, runtime, 0x1D9940u);
    g.st32(obj + 0xC, 0);
    retVoid(ctx);
}
} // namespace fn_0010c278

// ===== 0x10C3A0 StopBankChannels_10C3A0 (was 0010c3a0_StopBankChannels_10C3A0.cpp) =====
// 0x10C3A0 StopBankChannels_10C3A0(voices, bank): each of the 64 channels (+0x20, 0x2C each) of that bank (+8) with
// a cue (+0x24) and a sound (+0), while sound is on (*0x3382F4), either fades (when 0 < the fade *0x3382F8 and its
// +0xC is
// at most 0: +0xC = +0x10 = fade) or is stopped: func_2E1E70 (0x2E1E70)(sound, 0), +0x58 = 0, func_2D9D48
// (0x2D9D48)(+0x48, 5, 1), func_1D97A8 (0x1D97A8), and the channel is cleared.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010c3a0 {
PS2X_DECOMP(0x10C3A0, StopBankChannels_10C3A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voices = arg(ctx, 0), bank = arg(ctx, 1);
    uint32_t channel = voices + 0x20;
    for (uint32_t i = 0; i < 0x40; ++i, channel += 0x2C)
    {
        if (g.ld32(channel + 8) != bank || g.ld32(channel + 0x24) == 0)
            continue;
        const uint32_t sound = g.ld32(channel);
        setReg(ctx, 4, sound);
        ctx->f[1] = g.ldf(0x3382F8u);
        if (sound == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        const float zero = 0.0f;
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[1])))
        {
            ctx->f[0] = g.ldf(channel + 0xC);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
            {
                g.stf(channel + 0xC, ctx->f[1]);
                g.stf(channel + 0x10, ctx->f[1]);
            }
            continue;
        }
        call(rdram, ctx, runtime, 0x2E1E70u, {sound, 0});
        g.stf(g.ld32(channel) + 0x58, zero);
        const uint32_t node = g.ld32(g.ld32(channel) + 0x48);
        if (node != 0)
        {
            ctx->f[12] = zero;
            call(rdram, ctx, runtime, 0x2D9D48u, {node, 5, 1});
        }
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(channel)});
        g.stf(channel + 0x20, zero);
        g.st32(channel + 0x4, 0);
        g.st32(channel + 0x8, 0);
        g.st32(channel + 0x0, 0);
        g.stf(channel + 0xC, zero);
        g.stf(channel + 0x10, zero);
        g.stf(channel + 0x14, 1.0f);
        g.st32(channel + 0x18, 0);
        g.stf(channel + 0x1C, 1.0f);
        g.st32(channel + 0x28, 0);
        g.st32(channel + 0x24, 0);
    }
    ret(ctx, 0);
}
} // namespace fn_0010c3a0

// ===== 0x10C500 Play_10C500 (was 0010c500_Play_10C500.cpp) =====
// 0x10C500 Play_10C500(obj, cue, owner, pos): with all three set: unless *0x3382F4 is set while +0x13F0 is
// 0, a cue without a 3D voice (cue->+0x24 = 0) is first tried as a plain one (func_10E880 (0x10E880)(obj, &{cue,
// owner, .., 1.0f}) after func_10E278 (0x10E278)); otherwise a free voice v = func_10E880(obj, &{0, 0, .., 1.0f})
// gets
// {cue, owner, pos (12 bytes), cue->+0x10}; returns 1. Otherwise a 3D cue, or a plain one that func_10E810
// (0x10E810)(obj, &request) does not take, goes to func_10D460 (0x10D460)(obj, cue, owner, pos) with 1.0f and
// cue->+0x10 and its answer is returned
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0010c500 {
PS2X_DECOMP(0x10C500, Play_10C500, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cue = arg(ctx, 1), owner = arg(ctx, 2), pos = arg(ctx, 3);
    const Frame frame(ctx, 0xA0);
    const uint32_t req = frame.at(0), req2 = frame.at(0x20);
    if (cue == 0 || owner == 0 || pos == 0)
    {
        ret(ctx, 0);
        return;
    }
    // the voice path unless *0x3382F4 is set while +0x13F0 is 0 (beql skips the +0x13F0 test when it is 0)
    const bool live = g.ld32(0x3382F4u) == 0 || g.ld32(obj + 0x13F0) != 0;
    const uint32_t voice3d = g.ld32(cue + 0x24);
    if (live)
    {
        if (voice3d == 0)
        {
            call(rdram, ctx, runtime, 0x10E278u, {req});
            ctx->f[0] = 1.0f;
            g.st32(req + 0, cue);
            g.st32(req + 4, owner);
            g.stf(req + 0x14, ctx->f[0]);
            if (call(rdram, ctx, runtime, 0x10E880u, {obj, req}) != 0)
            {
                ret(ctx, 1);
                return;
            }
        }
        call(rdram, ctx, runtime, 0x10E278u, {req2});
        ctx->f[0] = 1.0f;
        g.st32(req2 + 0, 0);
        g.st32(req2 + 4, 0);
        g.stf(req2 + 0x14, ctx->f[0]);
        const uint32_t v = call(rdram, ctx, runtime, 0x10E880u, {obj, req2});
        if (v != 0)
        {
            g.st32(v + 4, owner);
            g.st32(v + 0, cue);
            g.stu64(v + 8, g.ldu64(pos));
            g.st32(v + 0x10, g.ld32(pos + 8));
            ctx->f[0] = g.ldf(cue + 0x10);
            g.stf(v + 0x18, ctx->f[0]);
        }
        ret(ctx, 1);
        return;
    }
    // *0x3382F4 set and +0x13F0 not set
    if (voice3d == 0)
    {
        ctx->f[0] = 1.0f;
        g.st32(req + 0, 0);
        g.stf(req + 0x1C, ctx->f[0]);
        g.st32(req + 4, cue);
        g.st32(req + 8, owner);
        g.st32(req + 0xC, 0);
        g.st32(req + 0x10, 0);
        g.stf(req + 0x14, ctx->f[0]);
        g.st32(req + 0x18, 0);
        g.st32(req + 0x20, 0);
        g.st32(req + 0x28, 0);
        g.st32(req + 0x24, 0);
        if (call(rdram, ctx, runtime, 0x10E810u, {obj, req}) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    ctx->f[12] = 1.0f;
    ctx->f[13] = g.ldf(cue + 0x10);
    (static_cast<void>(call(rdram, ctx, runtime, 0x10D460u, {obj, cue, owner, pos})), retVoid(ctx));
}
} // namespace fn_0010c500

// ===== 0x10C690 StopCue_10C690 (was 0010c690_StopCue_10C690.cpp) =====
// 0x10C690 StopCue_10C690(bank, id, sub): with an id and a sub id, frees every one of the 64 slots at +0xB20
// (0x1C bytes each) holding that pair (cleared, +0x14 = 1) and stops every one of the 64 voices at +0x20 (0x2C bytes)
// playing it. A voice with a sound (+0) is faded out over the time at 0x3382F8 when sound is on (0x3382F4) and the
// time is
// above 0 (+0xC and +0x10 = time, unless +0xC is above 0 already); with no fade time the sound is stopped at once
// (func_2E1E70 (0x2E1E70)(sound, 0), its +0x58 = 0, func_2D9D48 (0x2D9D48)(+0x48, 5, 1, 0) when it has one,
// func_1D97A8 (0x1D97A8)(sound)) and the voice reset. func_10E278 (0x10E278) builds the template record on the stack.
// Returns 1 when anything matched, else 0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010c690 {
PS2X_DECOMP(0x10C690, StopCue_10C690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0), id = arg(ctx, 1), sub = arg(ctx, 2);
    if (id == 0 || sub == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0xE0);
    const uint32_t key = frame.at(0), voiceKey = frame.at(0x20);
    uint32_t found = 0;
    call(rdram, ctx, runtime, 0x10E278u, {key});
    const float one = 1.0f, zero = 0.0f;
    ctx->f[0] = one;
    g.st32(key + 0, id);
    g.st32(key + 4, sub);
    g.st32(voiceKey + 4, id);
    g.st32(voiceKey + 8, sub);
    g.stf(key + 0x14, one);
    g.st32(voiceKey + 0, 0);
    g.st32(voiceKey + 0xC, 0);
    g.st32(voiceKey + 0x10, 0);
    g.stf(voiceKey + 0x14, one);
    g.st32(voiceKey + 0x18, 0);
    g.stf(voiceKey + 0x1C, one);
    g.st32(voiceKey + 0x20, 0);
    g.st32(voiceKey + 0x28, 0);
    g.st32(voiceKey + 0x24, 0);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t slot = bank + 0xB20 + 0x1C * i;
        if (g.ld32(slot + 0) == g.ld32(key + 0) && g.ld32(slot + 4) == g.ld32(key + 4))
        {
            g.st32(slot + 0, 0);
            found = 1;
            g.st32(slot + 4, 0);
            g.st32(slot + 0x10, 0);
            g.st32(slot + 0xC, 0);
            g.st32(slot + 8, 0);
            g.stf(slot + 0x14, one);
        }
        const uint32_t voice = bank + 0x20 + 0x2C * i;
        setReg(ctx, 4, 0x2C); // a0: the record size, set in a branch's delay slot
        const bool match = g.ld32(voice + 4) == g.ld32(voiceKey + 4) && g.ld32(voice + 8) == g.ld32(voiceKey + 8);
        if (!match)
            continue;
        const uint32_t sound = g.ld32(voice + 0);
        setReg(ctx, 4, sound);
        ctx->f[1] = g.ldf(0x3382F8u);
        found = 1;
        if (sound == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[1])))
        {
            ctx->f[0] = g.ldf(voice + 0xC);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
            {
                g.stf(voice + 0xC, ctx->f[1]);
                g.stf(voice + 0x10, ctx->f[1]);
            }
            continue;
        }
        setReg(ctx, 6, 1); // a2: left from the match test
        call(rdram, ctx, runtime, 0x2E1E70u, {sound, 0});
        g.stf(g.ld32(voice + 0) + 0x58, zero);
        const uint32_t handler = g.ld32(g.ld32(voice + 0) + 0x48);
        if (handler != 0)
        {
            ctx->f[12] = zero;
            call(rdram, ctx, runtime, 0x2D9D48u, {handler, 5, 1});
        }
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(voice + 0)});
        g.stf(voice + 0x20, zero);
        g.st32(voice + 0x24, 0);
        g.st32(voice + 4, 0);
        g.st32(voice + 8, 0);
        g.st32(voice + 0, 0);
        g.stf(voice + 0xC, zero);
        g.stf(voice + 0x10, zero);
        g.stf(voice + 0x14, one);
        g.st32(voice + 0x18, 0);
        g.stf(voice + 0x1C, one);
        g.st32(voice + 0x28, 0);
    }
    ret(ctx, found);
}
} // namespace fn_0010c690

// ===== 0x10C8C8 MoveSound_10C8C8 (was 0010c8c8_MoveSound_10C8C8.cpp) =====
// 0x10C8C8 MoveSound_10C8C8(obj, cue, owner, pos): with all three set, a request {cue, owner, .., 1.0f}
// is built (func_10E278 (0x10E278)) and each of the 64 slots is checked: a plain voice (0x1C bytes from +0xB20)
// playing
// cue for owner gets pos (12 bytes) at +8; a 3D voice (0x2C bytes from +0x20) playing them gets pos at its sound
// v->+0 + 0x70 while sounds are on (*0x3382F4), and its emitter v->+0->+0x48 gets func_2D9BE8 (0x2D9BE8)(emitter, 0,
// 1, pos); returns 1 when any slot matched, else 0
#include "ps2x_decomp.h"
namespace fn_0010c8c8 {
PS2X_DECOMP(0x10C8C8, MoveSound_10C8C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cue = arg(ctx, 1), owner = arg(ctx, 2), pos = arg(ctx, 3);
    const Frame frame(ctx, 0xF0);
    const uint32_t req = frame.at(0), req3d = frame.at(0x20);
    if (cue == 0 || owner == 0 || pos == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x10E278u, {req});
    ctx->f[0] = 1.0f;
    g.st32(req + 0, cue);
    g.st32(req + 4, owner);
    g.st32(req3d + 4, cue);
    g.st32(req3d + 8, owner);
    g.stf(req + 0x14, ctx->f[0]);
    g.st32(req3d + 0, 0);
    g.st32(req3d + 0xC, 0);
    g.st32(req3d + 0x10, 0);
    g.stf(req3d + 0x14, ctx->f[0]);
    g.st32(req3d + 0x18, 0);
    g.stf(req3d + 0x1C, ctx->f[0]);
    g.st32(req3d + 0x20, 0);
    g.st32(req3d + 0x28, 0);
    g.st32(req3d + 0x24, 0);
    uint32_t moved = 0;
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t plain = obj + 0xB20 + i * 0x1C;
        if (g.ld32(plain) == g.ld32(req) && g.ld32(plain + 4) == g.ld32(req + 4))
        {
            g.stu64(plain + 8, g.ldu64(pos));
            g.st32(plain + 0x10, g.ld32(pos + 8));
            moved = 1;
        }
        const uint32_t voice = obj + 0x20 + i * 0x2C;
        if (g.ld32(voice + 4) == g.ld32(req3d + 4) && g.ld32(voice + 8) == g.ld32(req3d + 8))
        {
            moved = 1;
            const uint32_t sound = g.ld32(voice);
            if (sound != 0 && g.ld32(0x3382F4u) != 0)
            {
                g.stu64(sound + 0x70, g.ldu64(pos));
                g.st32(sound + 0x78, g.ld32(pos + 8));
                const uint32_t emitter = g.ld32(g.ld32(voice) + 0x48);
                if (emitter != 0)
                    call(rdram, ctx, runtime, 0x2D9BE8u, {emitter, 0, 1, pos});
            }
        }
    }
    ret(ctx, moved);
}
} // namespace fn_0010c8c8

// ===== 0x10CA90 SetCuePitch_10CA90 (was 0010ca90_SetCuePitch_10CA90.cpp) =====
// 0x10CA90 SetCuePitch_10CA90(voice, bank, cue, f12 pitch): with a bank and a cue, a queued request (func_10E278
// (0x10E278) / func_10E880 (0x10E880)) takes the pitch at +0x14; a playing channel (func_10E810 (0x10E810)) gives its
// sound
// (+0) the rate pitch * channel +0x14, kept within 500..100000, at +0x54, sent to func_2D9D48 (0x2D9D48)(+0x48, 4, 1)
// while sound is on (*0x3382F4). Returns 1 when either was found.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010ca90 {
PS2X_DECOMP(0x10CA90, SetCuePitch_10CA90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = arg(ctx, 0), bank = arg(ctx, 1), cue = arg(ctx, 2);
    const float pitch = ctx->f[12];
    const Frame frame(ctx, 0xB0);
    const uint32_t queued = frame.at(0), request = frame.at(0x20);
    if (bank == 0 || cue == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x10E278u, {queued});
    g.st32(queued + 0x0, bank);
    g.st32(queued + 0x4, cue);
    g.stf(queued + 0x14, 1.0f);
    uint32_t found = 0;
    const uint32_t slot = call(rdram, ctx, runtime, 0x10E880u, {voice, queued});
    if (slot != 0)
    {
        g.stf(slot + 0x14, pitch);
        found = 1;
    }
    g.st32(request + 0x4, bank);
    g.st32(request + 0x8, cue);
    g.st32(request + 0x0, 0);
    g.st32(request + 0xC, 0);
    g.st32(request + 0x10, 0);
    g.stf(request + 0x14, 1.0f);
    g.st32(request + 0x18, 0);
    g.stf(request + 0x1C, 1.0f);
    g.st32(request + 0x20, 0);
    g.st32(request + 0x28, 0);
    g.st32(request + 0x24, 0);
    const uint32_t channel = call(rdram, ctx, runtime, 0x10E810u, {voice, request});
    setReg(ctx, 4, channel);
    if (channel == 0)
    {
        ret(ctx, found);
        return;
    }
    ctx->f[0] = g.ldf(channel + 0x14);
    const uint32_t sound = g.ld32(channel);
    setReg(ctx, 5, sound);
    ctx->f[12] = FPU_MUL_S(pitch, ctx->f[0]);
    if (sound == 0 || g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    ctx->f[0] = 100000.0f;
    ctx->f[1] = 500.0f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[12])))
        ctx->f[12] = ctx->f[0];
    else if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], ctx->f[1])))
        ctx->f[12] = ctx->f[1];
    g.stf(sound + 0x54, ctx->f[12]);
    const uint32_t node = g.ld32(g.ld32(channel) + 0x48);
    setReg(ctx, 4, node);
    setReg(ctx, 5, 4); // a1: set in the branch's delay slot
    if (node != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {node, 4, 1});
    ret(ctx, 1);
}
} // namespace fn_0010ca90

// ===== 0x10CBF8 OnMessage_10CBF8 (was 0010cbf8_OnMessage_10CBF8.cpp) =====
// 0x10CBF8 OnMessage_10CBF8(obj, msg): the sound manager's messages: *0x6F8880 / *0x6F8898 count +0x13F4, run
// func_2DC608 (0x2DC608), with +8 set func_2736B8 (0x2736B8) and func_10DB38 (0x10DB38)(obj, type is *0x6F8898, f12 =
// msg->+4->+8), and with +0xC set func_10D1D8 (0x10D1D8)(obj, f12); *0x6B4328 pauses (func_10CF80 (0x10CF80)(obj, 1),
// *0x3382EC = 1, func_2E9D80 (0x2E9D80)(+0x1244, 3) when func_10E8E0 (0x10E8E0) says yes); *0x6B4330 resumes
// (func_10E6C0 (0x10E6C0)(obj, 1), *0x3382EC = 0, func_2E9D80(+0x1244, 2) and func_2E9C60 (0x2E9C60)(+0x1244, 0));
// *0x6B4338 / 48 run func_10D0A8 (0x10D0A8)(obj, 0 / 1), *0x6B4340 / 50 func_10E760 (0x10E760)(obj, 0 / 1), *0x6B4358
// func_10CE40 (0x10CE40)(obj, f12 = 0); *0x6BF8B8 sets +0x13F0 = 1, *0x6BF8C0 clears it and sets +0xC = 1. Returns
// what
// the code leaves in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0010cbf8 {
PS2X_DECOMP(0x10CBF8, OnMessage_10CBF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const uint32_t type = g.ld32(msg);
    if (type == g.ld32(0x6F8880u) || type == g.ld32(0x6F8898u))
    {
        const uint32_t count = g.ld32(obj + 0x13F4) + 1;
        const uint32_t data = g.ld32(msg + 4);
        g.st32(obj + 0x13F4, count);
        call(rdram, ctx, runtime, 0x2DC608u);
        if (g.ld32(obj + 0x8) != 0)
        {
            call(rdram, ctx, runtime, 0x2736B8u);
            ctx->f[12] = g.ldf(data + 8);
            const uint32_t frameMsg = g.ld32(msg) == g.ld32(0x6F8898u) ? 1u : 0u;
            call(rdram, ctx, runtime, 0x10DB38u, {obj, frameMsg});
        }
        if (g.ld32(obj + 0xC) == 0)
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[12] = g.ldf(data + 8);
        (static_cast<void>(call(rdram, ctx, runtime, 0x10D1D8u, {obj})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4328u))
    {
        call(rdram, ctx, runtime, 0x10CF80u, {obj, 1});
        g.st32(0x3382ECu, 1);
        const uint32_t on = call(rdram, ctx, runtime, 0x10E8E0u, {obj});
        if (on == 0 || g.ld32(obj + 0x1244) == 0)
        {
            ret(ctx, on);
            return;
        }
        (static_cast<void>(call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x1244), 3})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4330u))
    {
        call(rdram, ctx, runtime, 0x10E6C0u, {obj, 1});
        g.st32(0x3382ECu, 0);
        const uint32_t on = call(rdram, ctx, runtime, 0x10E8E0u, {obj});
        const uint32_t stream = g.ld32(obj + 0x1244);
        if (on == 0 || stream == 0)
        {
            ret(ctx, on);
            return;
        }
        call(rdram, ctx, runtime, 0x2E9D80u, {stream, 2});
        (static_cast<void>(call(rdram, ctx, runtime, 0x2E9C60u, {stream, 0})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4338u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x10D0A8u, {obj, 0})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4340u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x10E760u, {obj, 0})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4348u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x10D0A8u, {obj, 1})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4350u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x10E760u, {obj, 1})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6B4358u))
    {
        ctx->f[12] = 0.0f;
        (static_cast<void>(call(rdram, ctx, runtime, 0x10CE40u, {obj})), retVoid(ctx));
        return;
    }
    if (type == g.ld32(0x6BF8B8u))
    {
        g.st32(obj + 0x13F0, 1);
        ret(ctx, 1);
        return;
    }
    if (g.ld32(msg) != g.ld32(0x6BF8C0u))
    {
        ret(ctx, 0x6C0000u);
        return;
    }
    uint32_t v0 = g.ld32(obj + 0xC);
    g.st32(obj + 0x13F0, 0);
    if (v0 == 0)
    {
        v0 = 1;
        g.st32(obj + 0xC, 1);
    }
    ret(ctx, v0);
}
} // namespace fn_0010cbf8

// ===== 0x10CE40 ResetChannels_10CE40 (was 0010ce40_ResetChannels_10CE40.cpp) =====
// 0x10CE40 ResetChannels_10CE40(voices, f12 fade): for each of the 64 channels (+0x20, 0x2C each) the fade
// record (+0xB20, 0x1C each) is cleared (gain 1). A channel with a sound, while sound is on (*0x3382F4), either fades
// (when 0 < fade and its +0xC is at most 0: +0x10 = +0xC = fade, as the game reads the just-cleared +0x10) or is
// stopped: func_2E1E70 (0x2E1E70)(sound, 0), +0x58 = 0, func_2D9D48 (0x2D9D48)(+0x48, 5, 1) and func_1D97A8
// (0x1D97A8),
// then the channel is cleared.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010ce40 {
PS2X_DECOMP(0x10CE40, ResetChannels_10CE40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voices = arg(ctx, 0);
    const float fade = ctx->f[12];
    uint32_t channel = voices + 0x20, record = voices + 0xB20;
    for (uint32_t i = 0; i < 0x40; ++i, channel += 0x2C, record += 0x1C)
    {
        g.st32(record + 0x0, 0);
        g.st32(record + 0x4, 0);
        g.st32(record + 0x10, 0);
        g.st32(record + 0xC, 0);
        g.st32(record + 0x8, 0);
        g.stf(record + 0x14, 1.0f);
        const uint32_t sound = g.ld32(channel);
        setReg(ctx, 4, sound);
        if (sound == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        const float level = g.ldf(record + 0x10);
        if (setCC(ctx, FPU_C_OLT_S(level, fade)))
        {
            ctx->f[0] = g.ldf(channel + 0xC);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], level)))
            {
                g.stf(channel + 0x10, fade);
                g.stf(channel + 0xC, fade);
            }
            continue;
        }
        call(rdram, ctx, runtime, 0x2E1E70u, {sound, 0});
        g.stf(g.ld32(channel) + 0x58, level);
        const uint32_t node = g.ld32(g.ld32(channel) + 0x48);
        if (node != 0)
        {
            ctx->f[12] = level;
            call(rdram, ctx, runtime, 0x2D9D48u, {node, 5, 1});
        }
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(channel)});
        g.stf(channel + 0x20, level);
        g.st32(channel + 0x4, 0);
        g.st32(channel + 0x8, 0);
        g.st32(channel + 0x0, 0);
        g.stf(channel + 0xC, level);
        g.stf(channel + 0x10, level);
        g.stf(channel + 0x14, 1.0f);
        g.st32(channel + 0x18, 0);
        g.stf(channel + 0x1C, 1.0f);
        g.st32(channel + 0x28, 0);
        g.st32(channel + 0x24, 0);
    }
    ret(ctx, 0);
}
} // namespace fn_0010ce40

// ===== 0x10CF80 Resume_10CF80 (was 0010cf80_Resume_10CF80.cpp) =====
// 0x10CF80 Resume_10CF80(obj, id): each of the 64 voices (0x2C bytes from +0x20) whose cue (+4) has id at +4,
// with a sound s, not yet resumed (+0x28 = 0) and with *0x3382F4 set: s->+0x60 = func_2D9E38 (0x2D9E38)
// (s->+0x48, 7, 2, 0) when s->+0x48 is set and s->+0x4C has bit 2; that value also goes to +0x18, s->+0x54 to +0x1C,
// s->+0x58 = 0, func_2D9D48 (0x2D9D48)(s->+0x48, 5, 1) with s->+0x58 when s->+0x48 is set, func_2E1E70 (0x2E1E70)(s,
// 0)
// and +0x28 = 1
#include "ps2x_decomp.h"
namespace fn_0010cf80 {
PS2X_DECOMP(0x10CF80, Resume_10CF80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), id = arg(ctx, 1);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + i * 0x2C;
        const uint32_t cue = g.ld32(voice + 4);
        if (cue == 0 || g.ld32(cue + 4) != id)
            continue;
        const uint32_t sound = g.ld32(voice);
        if (sound == 0 || g.ld32(voice + 0x28) != 0 || g.ld32(0x3382F4u) == 0)
            continue;
        const uint32_t channel = g.ld32(sound + 0x48);
        uint32_t level;
        if (channel != 0 && (g.ld32(sound + 0x4C) & 2) != 0)
            level = call(rdram, ctx, runtime, 0x2D9E38u, {channel, 7, 2, 0});
        else
        {
            if (channel != 0)
                setReg(ctx, 5, 7);
            level = g.ld32(g.ld32(voice) + 0x60);
        }
        g.st32(sound + 0x60, level);
        g.st32(voice + 0x18, level);
        const uint32_t s = g.ld32(voice);
        ctx->f[0] = g.ldf(s + 0x54);
        g.stf(voice + 0x1C, ctx->f[0]);
        g.st32(s + 0x58, 0);
        const uint32_t channel2 = g.ld32(g.ld32(voice) + 0x48);
        setReg(ctx, 5, 5);
        if (channel2 != 0)
        {
            ctx->f[12] = g.ldf(s + 0x58);
            call(rdram, ctx, runtime, 0x2D9D48u, {channel2, 5, 1});
        }
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(voice), 0});
        g.st32(voice + 0x28, 1);
    }
    ret(ctx, 0);
}
} // namespace fn_0010cf80

// ===== 0x10D0A8 ResumeAll_10D0A8 (was 0010d0a8_ResumeAll_10D0A8.cpp) =====
// 0x10D0A8 ResumeAll_10D0A8(obj, onlyIdle): Resume_10CF80 for every voice instead of one cue's (with onlyIdle set:
// only voices that have a cue whose +0x28 is 0): each of the 64 voices (0x2C bytes from +0x20) with a sound s, not
// yet resumed (+0x28 = 0) and with *0x3382F4 set: s->+0x60 = func_2D9E38 (0x2D9E38)(s->+0x48, 7, 2, 0) when
// s->+0x48 is set and s->+0x4C has bit 2; that value also goes to +0x18, s->+0x54 to +0x1C, s->+0x58 = 0, func_2D9D48
// (0x2D9D48)(s->+0x48, 5, 1) with s->+0x58 when s->+0x48 is set, func_2E1E70 (0x2E1E70)(s, 0) and +0x28 = 1
#include "ps2x_decomp.h"
namespace fn_0010d0a8 {
PS2X_DECOMP(0x10D0A8, ResumeAll_10D0A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), onlyIdle = arg(ctx, 1);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + i * 0x2C;
        if (onlyIdle != 0)
        {
            const uint32_t cue = g.ld32(voice + 4);
            if (cue == 0 || g.ld32(cue + 0x28) != 0)
                continue;
        }
        const uint32_t sound = g.ld32(voice);
        if (sound == 0 || g.ld32(voice + 0x28) != 0 || g.ld32(0x3382F4u) == 0)
            continue;
        const uint32_t channel = g.ld32(sound + 0x48);
        uint32_t level;
        if (channel != 0 && (g.ld32(sound + 0x4C) & 2) != 0)
            level = call(rdram, ctx, runtime, 0x2D9E38u, {channel, 7, 2, 0});
        else
        {
            if (channel != 0)
                setReg(ctx, 5, 7);
            level = g.ld32(g.ld32(voice) + 0x60);
        }
        g.st32(sound + 0x60, level);
        g.st32(voice + 0x18, level);
        const uint32_t s = g.ld32(voice);
        ctx->f[0] = g.ldf(s + 0x54);
        g.stf(voice + 0x1C, ctx->f[0]);
        g.st32(s + 0x58, 0);
        const uint32_t channel2 = g.ld32(g.ld32(voice) + 0x48);
        setReg(ctx, 5, 5);
        if (channel2 != 0)
        {
            ctx->f[12] = g.ldf(s + 0x58);
            call(rdram, ctx, runtime, 0x2D9D48u, {channel2, 5, 1});
        }
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(voice), 0});
        g.st32(voice + 0x28, 1);
    }
    ret(ctx, 0);
}
} // namespace fn_0010d0a8

// ===== 0x10D1D8 UpdateVoices_10D1D8 (was 0010d1d8_UpdateVoices_10D1D8.cpp) =====
// 0x10D1D8 UpdateVoices_10D1D8(bank, dt): with sound on (0x3382F4) goes over the 64 slots and voices. A slot
// with a cue (+0xB20 + 0x1C * i) is started (func_10D460 (0x10D460)(bank, cue, sub, slot + 8, its +0x14 / +0x18)) and
// freed. A voice (+0x20 + 0x2C * i) whose sound has ended (its +0x4C bit 2 clear, unless +0x28 keeps it) is stopped:
// func_2E1E70 (0x2E1E70)(sound, 0), +0x58 = 0, func_2D9D48 (0x2D9D48)(+0x48, 5, 1, 0), func_1D97A8 (0x1D97A8)(sound),
// the
// voice reset. A voice fading out (+0xC above 0) loses dt; at 0 or less it is stopped the same way, otherwise its
// sound's
// volume +0x58 becomes the bank level +0x10 * the kind's level (func_10ECA8 (0x10ECA8)(bank, cue +4)) * the voice
// level
// +0x20 * the fade left (+0xC / +0x10), passed on with func_2D9D48 as well.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010d1d8 {
PS2X_DECOMP(0x10D1D8, UpdateVoices_10D1D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    if (g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 0x340000u); // the lui of the flag's address, left in v0
        return;
    }
    const float one = 1.0f, zero = 0.0f;
    auto stopSound = [&](uint32_t voice) {
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(voice + 0), 0});
        g.stf(g.ld32(voice + 0) + 0x58, zero);
        const uint32_t handler = g.ld32(g.ld32(voice + 0) + 0x48);
        setReg(ctx, 5, 5); // a1: set in the branch's delay slot
        if (handler != 0)
        {
            ctx->f[12] = zero;
            call(rdram, ctx, runtime, 0x2D9D48u, {handler, 5, 1});
        }
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(voice + 0)});
    };
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t slot = bank + 0xB20 + 0x1C * i;
        setReg(ctx, 4, bank); // a0: set in the branch's delay slot
        if (g.ld32(slot + 0) != 0)
        {
            ctx->f[12] = g.ldf(slot + 0x14);
            ctx->f[13] = g.ldf(slot + 0x18);
            call(rdram, ctx, runtime, 0x10D460u, {bank, g.ld32(slot + 0), g.ld32(slot + 4), slot + 8});
            g.stf(slot + 0x14, one);
            g.st32(slot + 0, 0);
            g.st32(slot + 4, 0);
            g.st32(slot + 0x10, 0);
            g.st32(slot + 0xC, 0);
            g.st32(slot + 8, 0);
        }
        const uint32_t voice = bank + 0x20 + 0x2C * i;
        const uint32_t sound = g.ld32(voice + 0);
        setReg(ctx, 4, sound);
        if (sound == 0)
            continue;
        if (g.ld32(voice + 0x28) == 0 && g.ld32(0x3382F4u) != 0 && (g.ld32(sound + 0x4C) & 2) == 0)
        {
            // the sound has ended
            stopSound(voice);
            g.stf(voice + 0x20, zero);
            g.st32(voice + 4, 0);
            g.st32(voice + 8, 0);
            g.st32(voice + 0, 0);
            g.stf(voice + 0xC, zero);
            g.stf(voice + 0x10, zero);
            g.stf(voice + 0x14, one);
            g.st32(voice + 0x18, 0);
            g.stf(voice + 0x1C, one);
            g.st32(voice + 0x28, 0);
            g.st32(voice + 0x24, 0);
        }
        ctx->f[0] = g.ldf(voice + 0xC);
        if (!setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])))
            continue;
        ctx->f[0] = FPU_SUB_S(ctx->f[0], dt);
        g.stf(voice + 0xC, ctx->f[0]);
        if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
        {
            setReg(ctx, 4, g.ld32(voice + 0));
            stopSound(voice);
            g.stf(voice + 0x20, zero);
            g.st32(voice + 0x24, 0);
            g.st32(voice + 4, 0);
            g.st32(voice + 8, 0);
            g.st32(voice + 0, 0);
            g.stf(voice + 0xC, zero);
            g.stf(voice + 0x10, zero);
            g.stf(voice + 0x14, one);
            g.st32(voice + 0x18, 0);
            g.stf(voice + 0x1C, one);
            g.st32(voice + 0x28, 0);
            continue;
        }
        call(rdram, ctx, runtime, 0x10ECA8u, {bank, g.ld32(g.ld32(voice + 4) + 4)});
        const float kindLevel = ctx->f[0];
        const float fade = g.ldf(voice + 0xC), length = g.ldf(voice + 0x10);
        ctx->f[0] = g.ldf(voice + 0x20);
        if (length == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        const float left = FPU_DIV_S(fade, length);
        ctx->f[12] = FPU_MUL_S(FPU_MUL_S(FPU_MUL_S(g.ldf(bank + 0x10), kindLevel), ctx->f[0]), left);
        const uint32_t now = g.ld32(voice + 0);
        if (now == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        g.stf(now + 0x58, ctx->f[12]);
        const uint32_t handler = g.ld32(g.ld32(voice + 0) + 0x48);
        setReg(ctx, 5, 5); // a1: set in the branch's delay slot
        if (handler != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {handler, 5, 1});
    }
    ret(ctx, 0x1C); // the slot size, set in the loop branch's delay slot
}
} // namespace fn_0010d1d8

// ===== 0x10D460 PlaySound_10D460 (was 0010d460_PlaySound_10D460.cpp) =====
// 0x10D460 PlaySound_10D460(player, def, owner, pos, f12 = pitch, f13 = volume): starts sound def for owner at
// pos on the sound player. Needs all three, the player's +0xC and the sound system (0x3382F4); returns 0 without
// them.
// Takes the first of the player's 64 voices (+0x20, 0x2C bytes) with no def, no owner and +0xC = 0.0 and a free
// channel
// (TakeFreeSlot6F8A68_1D9760 (0x1D9760), voice +0) and records def / owner in it; picks one of def's +0x30 samples at
// random (rand_316030 (0x316030); FindInList6F89E0_1D9638 (0x1D9638)), and without one gives the channel back
// (ReleaseSlot6F8A68_1D97A8 (0x1D97A8)) and clears the voice. Otherwise: voice +0x14 = the sample rate times def
// +0x14,
// +0x20 = volume, +0x24 = def +0x20 (the channel's loop flag 4); the channel gets the volume player +0x10 * the
// kind's
// gain (GetFloatByKind_10ECA8 (0x10ECA8)) * volume, def +8 / +0xC, the rate * pitch held to 500..100000, and either
// the
// 3D position with def's min / max distances (+0x18 / +0x1C, when above 0) or def's pan +0x2C; each also goes to the
// channel's handler +0x48 when it has one (CallHandlerEntryByRef_2D9C40 (0x2D9C40), CallHandlerEntryFloatRef_2D9D48
// (0x2D9D48), CallHandlerEntry_2D9BE8 (0x2D9BE8)). Then SetSoundSource_2E1EC0 (0x2E1EC0), SetActiveNow_2E1E70
// (0x2E1E70)(channel, 1); returns 1.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010d460 {
PS2X_DECOMP(0x10D460, PlaySound_10D460, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), def = arg(ctx, 1), owner = arg(ctx, 2), pos = arg(ctx, 3);
    const float pitch = ctx->f[12], volume = ctx->f[13];
    const Frame frame(ctx, 0xB0);
    const uint32_t blank = frame.at(0), sample = frame.at(0);
    if (def == 0 || owner == 0 || pos == 0 || g.ld32(player + 0xC) == 0 || g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    // a blank voice on the stack (only its +8 is compared with)
    ctx->f[0] = 1.0f;
    for (uint32_t o = 0; o < 0x2C; o += 4)
        g.st32(blank + o, 0);
    g.stf(blank + 0x14, 1.0f);
    g.stf(blank + 0x1C, 1.0f);
    uint32_t voice = 0;
    for (uint32_t k = 0; k < 64; ++k)
    {
        const uint32_t v = player + 0x20 + 0x2C * k;
        if (g.ld32(v + 4) != 0 || g.ld32(v + 8) != g.ld32(blank + 8))
            continue;
        ctx->f[0] = g.ldf(v + 0xC);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], 0.0f)))
        {
            voice = v;
            setReg(ctx, 4, 1); // the search's registers, as the original leaves them
            setReg(ctx, 5, v);
            setReg(ctx, 6, 0x2C * k);
            setReg(ctx, 7, k + 1);
            setReg(ctx, 8, frame.at(0));
            setReg(ctx, 9, 1);
            setReg(ctx, 10, 0);
            break;
        }
    }
    if (voice == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t channel = call(rdram, ctx, runtime, 0x1D9760u);
    g.st32(voice + 0x0, channel);
    if (channel == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(voice + 0x8, owner);
    g.st32(voice + 0x4, def);
    const int32_t r = static_cast<int32_t>(call(rdram, ctx, runtime, 0x316030u));
    const int32_t samples = static_cast<int32_t>(g.ld32(def + 0x30));
    const int32_t pick = static_cast<int32_t>(static_cast<int64_t>(r) % samples);
    const uint32_t pickAt = g.ld32(def + 0x34) + 4 * static_cast<uint32_t>(pick);
    setReg(ctx, 5, pickAt); // a1: left
    const uint32_t source = call(rdram, ctx, runtime, 0x1D9638u, {g.ld32(pickAt)});
    if (source == 0)
    {
        call(rdram, ctx, runtime, 0x1D97A8u, {g.ld32(voice + 0x0)});
        ctx->f[0] = 1.0f;
        for (uint32_t o = 0; o < 0x2C; o += 4)
            g.st32(voice + o, 0);
        g.stf(voice + 0x1C, 1.0f);
        g.stf(voice + 0x14, 1.0f);
        ret(ctx, 0);
        return;
    }
    for (uint32_t o = 0; o < 0x1C; o += 4)
        g.st32(sample + o, g.ld32(source + 0x2C + o));
    // the sample rate (unsigned) as a float
    const uint32_t rate = g.ld32(sample + 0);
    float rateF;
    if (static_cast<int32_t>(rate) < 0)
    {
        const float half = FPU_CVT_S_W((rate >> 1) | (rate & 1));
        rateF = FPU_ADD_S(half, half);
    }
    else
    {
        rateF = FPU_CVT_S_W(rate);
    }
    g.stf(voice + 0x14, FPU_MUL_S(rateF, g.ldf(def + 0x14)));
    g.stf(voice + 0x20, volume);
    g.st32(voice + 0x24, g.ld32(def + 0x20));
    const uint32_t ch = g.ld32(voice + 0x0);
    if (g.ld32(def + 0x20) != 0)
        g.st32(ch + 0x4C, g.ld32(ch + 0x4C) | 4);
    else
        g.st32(ch + 0x4C, g.ld32(ch + 0x4C) & 0xFFFFFFFBu);
    // tells the channel's handler (when it has one) setting `what`
    auto handler = [&]() { return g.ld32(g.ld32(voice + 0x0) + 0x48); };
    auto tellFloat = [&](uint32_t what, float value) {
        setReg(ctx, 5, what);
        if (const uint32_t h = handler())
        {
            ctx->f[12] = value;
            call(rdram, ctx, runtime, 0x2D9D48u, {h, what, 1});
        }
    };
    setReg(ctx, 5, 8);
    if (const uint32_t h = handler())
        call(rdram, ctx, runtime, 0x2D9C40u, {h, 8, 1, g.ld32(def + 0x20)});
    call(rdram, ctx, runtime, 0x10ECA8u, {player, g.ld32(def + 4)});
    const float gain = ctx->f[0];
    const float loud = FPU_MUL_S(FPU_MUL_S(g.ldf(player + 0x10), gain), volume);
    g.stf(g.ld32(voice + 0x0) + 0x58, loud);
    tellFloat(5, loud);
    g.stf(g.ld32(voice + 0x0) + 0x90, g.ldf(def + 0x8));
    g.stf(g.ld32(voice + 0x0) + 0x94, g.ldf(def + 0xC));
    float speed = FPU_MUL_S(g.ldf(voice + 0x14), pitch);
    const float kFastest = asFloat(0x47C35000u), kSlowest = 500.0f;
    if (setCC(ctx, FPU_C_LT_S(kFastest, speed)))
        speed = kFastest;
    else if (setCC(ctx, FPU_C_LT_S(speed, kSlowest)))
        speed = kSlowest;
    ctx->f[12] = speed; // f12 holds it from here on in the original
    g.stf(g.ld32(voice + 0x0) + 0x54, speed);
    tellFloat(4, speed);
    if (g.ld32(source + 0x54) & 2) // 3D
    {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(g.ld32(voice + 0x0) + 0x70 + o, g.ld32(pos + o));
        setReg64(ctx, 6, g.ld64(pos)); // a2 / a3: left
        setReg(ctx, 7, pos);
        if (const uint32_t h = handler())
            call(rdram, ctx, runtime, 0x2D9BE8u, {h, 0, 1, pos});
        const float nearest = FPU_CVT_S_W(g.ld32(def + 0x18));
        if (setCC(ctx, FPU_C_LT_S(0.0f, nearest)))
        {
            g.stf(g.ld32(voice + 0x0) + 0x88, nearest);
            tellFloat(2, FPU_CVT_S_W(g.ld32(def + 0x18)));
        }
        const float farthest = FPU_CVT_S_W(g.ld32(def + 0x1C));
        if (setCC(ctx, FPU_C_LT_S(0.0f, farthest)))
        {
            g.stf(g.ld32(voice + 0x0) + 0x8C, farthest);
            tellFloat(3, FPU_CVT_S_W(g.ld32(def + 0x1C)));
        }
    }
    else
    {
        g.stf(g.ld32(voice + 0x0) + 0x5C, g.ldf(def + 0x2C));
        tellFloat(0xA, g.ldf(def + 0x2C));
    }
    call(rdram, ctx, runtime, 0x2E1EC0u, {g.ld32(voice + 0x0), source});
    call(rdram, ctx, runtime, 0x2E1E70u, {g.ld32(voice + 0x0), 1});
    ret(ctx, 1);
}
} // namespace fn_0010d460

// ===== 0x10D908 StartStream_10D908 (was 0010d908_StartStream_10D908.cpp) =====
// 0x10D908 StartStream_10D908(voice, name, fade, find): with no name the stream is stopped (+0x1358 = "",
// +0x13D8 = +0x1350 = 1, +0x13DC = 0). A name already playing (+0x12D0, func_317258 (0x317258)) does nothing. With
// find,
// the file name is built (func_313F10 (0x313F10) from "0x68A130" with the name's first letter and "0x68A138" with
// func_205D68 (0x205D68)(1)), lower-cased (func_3175B0 (0x3175B0)) and looked up (func_205E08 (0x205E08)); when it is
// missing, func_107A18 (0x107A18) reports it. Otherwise the name is copied to +0x1358 (func_3129C8 (0x3129C8)),
// +0x13DC =
// !find, +0x1350 = 1, +0x13D8 = 0. With fade the level +0x13E0 becomes 1 from 0, at most 1 otherwise; without it, 0.
// Returns 1 when started (the lookup's answer with find), else 0.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010d908 {
PS2X_DECOMP(0x10D908, StartStream_10D908, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = arg(ctx, 0), name = arg(ctx, 1), fade = arg(ctx, 2), find = arg(ctx, 3);
    const Frame frame(ctx, 0x100);
    const uint32_t path = frame.at(0), letter = frame.at(0x80);
    auto setLevel = [&](uint32_t one) {
        if (fade == 0)
        {
            g.st32(voice + 0x13E0, 0);
            return;
        }
        ctx->f[1] = g.ldf(voice + 0x13E0);
        ctx->f[0] = 0.0f;
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[1], ctx->f[0])))
        {
            ctx->f[0] = 1.0f;
            g.stf(voice + 0x13E0, ctx->f[0]);
            return;
        }
        ctx->f[0] = 1.0f;
        g.stf(one, ctx->f[0]);
        ctx->f[0] = setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])) ? g.ldf(one) : g.ldf(voice + 0x13E0);
        g.stf(voice + 0x13E0, ctx->f[0]);
    };
    if (name == 0)
    {
        g.st8(voice + 0x1358, 0);
        g.st32(voice + 0x13DC, 0);
        g.st32(voice + 0x13D8, 0);
        g.st32(voice + 0x13D8, 1);
        g.st32(voice + 0x1350, 1);
        setLevel(frame.at(0x90));
        ret(ctx, 0);
        return;
    }
    if (static_cast<int8_t>(g.ld8(name)) == 0)
    {
        setReg(ctx, 4, voice + 0x12D0); // a0: set in the branch's delay slot
        ret(ctx, 0);
        return;
    }
    if (static_cast<int8_t>(g.ld8(voice + 0x12D0)) != 0 &&
        call(rdram, ctx, runtime, 0x317258u, {voice + 0x12D0, name}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t started = 1;
    if (find != 0)
    {
        const uint8_t sep = g.ld8(0x68A128u);
        g.st8(path, sep);
        call(rdram, ctx, runtime, 0x3124F4u, {path + 1, 0, 0x7F});
        g.st8(letter, sep);
        call(rdram, ctx, runtime, 0x3124F4u, {letter + 1, 0, 7});
        call(rdram, ctx, runtime, 0x313F10u,
             {letter, 0x68A130u, static_cast<uint32_t>(static_cast<int8_t>(g.ld8(name)))});
        const uint32_t disc = call(rdram, ctx, runtime, 0x205D68u, {1});
        call(rdram, ctx, runtime, 0x313F10u, {path, 0x68A138u, disc, letter, name});
        call(rdram, ctx, runtime, 0x3175B0u, {path});
        started = call(rdram, ctx, runtime, 0x205E08u, {path, path, 1, 1});
        if (started == 0)
        {
            call(rdram, ctx, runtime, 0x107A18u, {0x68A158u, path});
            ret(ctx, 0);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x3129C8u, {voice + 0x1358, name});
    g.st32(voice + 0x13DC, find ^ 1);
    g.st32(voice + 0x1350, 1);
    g.st32(voice + 0x13D8, 0);
    setLevel(frame.at(0x94));
    ret(ctx, started);
}
} // namespace fn_0010d908

// ===== 0x10DB38 UpdateMusicStream_10DB38 (was 0010db38_UpdateMusicStream_10DB38.cpp) =====
// 0x10DB38 UpdateMusicStream_10DB38(music, f12 = dt): the music stream's state machine. The fade time +0x13E0 counts
// down
// (not below 0) and +0x13E4 keeps the stream's state (StreamState2E9DA0 (0x2E9DA0) of +0x1244). By +0x13E8 (jump
// table
// 0x68A180): 0 waits for a queued name (+0x1358; then 10 tries); 1 opens it: an "IStream:" name as it is, else
// "dvd:" + the music folder (GetOrDefault_702D28_205D68 (0x205D68, 1)) + "/" + its first letter + "\" + the name,
// upper
// case, with "/" turned to "\" (sprintf_313F10, strupr_3175B0, strncmp_312DE0, strcpy_3129C8, memset_3124F4), set on
// the stream (SetStreamInfo2E9C80 (0x2E9C80) with +0x1220 = the path; 0x2E9D80 2, 0x2E9C60 0); 2 when ready (state 6)
// moves playing (+0x12D0) to +0x1248 and the queued name to playing, else on a failure (9 or 3) retries, and after 10
// re-makes the stream (0x2E9D80 1, DetachSoundChannel_2DA708 (0x2DA708), Global6F8A64_1D9908 (0x1D9908),
// Send70E400_2E9B80 (0x2E9B80)); 3 plays (pausing it, 0x2E9D80 3, with 0x3382EC and no +0x1354), ends when it stops
// (3)
// and with a stop request (+0x1350) fades (4) or stops (5, 0x2E9D80 1); 4 waits out the fade; 5 waits for the stop.
// Then a playing stream gets the volume +0x10 * +0x14 (times the fade when stopping) held to 0..1
// (SetFixedVector_2E9DD8
// (0x2E9DD8), {-1, -1, -1, volume}).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN
// never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010db38 {
PS2X_DECOMP(0x10DB38, UpdateMusicStream_10DB38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t music = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x190);
    const uint32_t path = frame.at(0), folder = frame.at(0x80), letter = frame.at(0x100);
    const uint32_t playing = music + 0x12D0, queued = music + 0x1358, state = music + 0x13E8;
    const uint32_t streamAt = music + 0x1244;
    const uint32_t status = call(rdram, ctx, runtime, 0x2E9DA0u, {g.ld32(streamAt)});
    // the fade time counts down, not below 0 (through the stack)
    {
        const uint32_t left = frame.at(0x110), zero = frame.at(0x114);
        const float t = FPU_SUB_S(g.ldf(music + 0x13E0), dt);
        g.st32(music + 0x13E4, status);
        g.stf(zero, 0.0f);
        g.stf(left, t);
        g.st32(music + 0x13E0, g.ld32(setCC(ctx, FPU_C_LT_S(t, 0.0f)) ? zero : left));
    }
    auto command = [&](uint32_t what) { call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(streamAt), what}); };
    auto stopped = [&]() {
        g.st8(playing, 0);
        g.st32(playing + 0x80, 0);
        g.st32(playing + 0x84, 0);
    };
    auto toStop = [&]() {
        if (g.ld32(streamAt) != 0)
            command(1);
        g.st32(state, 5);
    };
    switch (g.ld32(state))
    {
    case 0: // waiting for a name
        if (static_cast<int8_t>(g.ld8(queued)) != 0)
        {
            g.st32(music + 0x13EC, 10);
            g.st32(state, 1);
        }
        break;
    case 1: // open it
    {
        g.st8(folder, g.ld8(0x68A128u));
        call(rdram, ctx, runtime, 0x3124F4u, {folder + 1, 0, 0x7F});
        if (call(rdram, ctx, runtime, 0x312DE0u, {queued, 0x68A140u, 8}) == 0) // "IStream:"
            call(rdram, ctx, runtime, 0x3129C8u, {path, queued});
        else
        {
            g.st8(letter, g.ld8(0x68A128u));
            call(rdram, ctx, runtime, 0x3124F4u, {letter + 1, 0, 7});
            const uint32_t first = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(g.ld8(queued))));
            call(rdram, ctx, runtime, 0x313F10u, {letter, 0x68A130u, first}); // "/%c"
            const uint32_t dir = call(rdram, ctx, runtime, 0x205D68u, {1});
            call(rdram, ctx, runtime, 0x313F10u, {folder, 0x68A138u, dir, letter, queued}); // "%s%s\%s"
            call(rdram, ctx, runtime, 0x3175B0u, {folder});
            call(rdram, ctx, runtime, 0x3175B0u, {folder});
            call(rdram, ctx, runtime, 0x313F10u, {path, 0x68A150u, folder}); // "dvd:%s"
            if (static_cast<int8_t>(g.ld8(path)) != 0)
            {
                for (uint32_t c = path; static_cast<int8_t>(g.ld8(c)) != 0; ++c)
                    if (static_cast<int8_t>(g.ld8(c)) == '/')
                        g.st8(c, '\\');
                setReg(ctx, 6, '\\'); // a2 / a3: left by the loop
                setReg(ctx, 7, '/');
            }
        }
        g.st32(music + 0x1220, path);
        call(rdram, ctx, runtime, 0x2E9C80u, {g.ld32(streamAt), music + 0x1220});
        const uint32_t stream = g.ld32(streamAt);
        if (stream != 0)
        {
            call(rdram, ctx, runtime, 0x2E9D80u, {stream, 2});
            call(rdram, ctx, runtime, 0x2E9C60u, {stream, 0});
        }
        g.st32(state, 2);
        break;
    }
    case 2: // opening
    {
        const uint32_t now = g.ld32(music + 0x13E4);
        if (now == 6)
        {
            // ready: playing moves to +0x1248, the queued name becomes playing
            for (uint32_t o = 0; o < 0x88; o += 8)
                g.st64(music + 0x1248 + o, g.ld64(playing + o));
            for (uint32_t o = 0; o < 0x88; o += 8)
                g.st64(playing + o, g.ld64(queued + o));
            g.st8(queued, 0);
            g.st32(queued + 0x84, 0);
            g.st32(queued + 0x80, 0);
            g.st32(state, 3);
            break;
        }
        if (now != 9 && now != 3)
            break;
        // failed: try again, or after 10 tries make a new stream
        const uint32_t tries = g.ld32(music + 0x13EC) - 1;
        g.st32(music + 0x13EC, tries);
        if (tries != 0)
        {
            g.st32(state, 1);
            break;
        }
        if (g.ld32(music + 8) != 0)
        {
            const uint32_t stream = g.ld32(streamAt);
            if (stream != 0)
            {
                call(rdram, ctx, runtime, 0x2E9D80u, {stream, 1});
                call(rdram, ctx, runtime, 0x2DA708u, {stream, 0, 0});
            }
            g.st32(streamAt, 0);
            stopped();
            g.st8(queued, 0);
            g.st32(queued + 0x84, 0);
            g.st32(queued + 0x80, 0);
            g.st32(music + 0x13E0, 0);
            g.st32(music + 0x13E4, 0);
            g.st32(state, 0);
            g.st32(music + 8, 0);
        }
        const uint32_t audio = call(rdram, ctx, runtime, 0x1D9908u);
        g.st32(streamAt, call(rdram, ctx, runtime, 0x2E9B80u, {audio, 0, 0, 0, 0}));
        g.st32(music + 8, 1);
        break;
    }
    case 3: // playing
    {
        const bool pause = g.ld32(0x3382ECu) != 0 && g.ld32(music + 0x1354) == 0;
        if (g.ld32(music + 0x13E4) == 6 && pause && g.ld32(streamAt) != 0)
            command(3);
        if (g.ld32(music + 0x13E4) == 3)
        {
            // it ended
            if (g.ld32(streamAt) != 0)
                command(1);
            g.st32(state, 0);
            stopped();
            break;
        }
        if (g.ld32(playing + 0x80) == 0)
            break;
        // asked to stop: fade first when there is a fade time
        if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(music + 0x13E0))))
            g.st32(state, 4);
        else
            toStop();
        break;
    }
    case 4: // fading
        if (setCC(ctx, FPU_C_EQ_S(g.ldf(music + 0x13E0), 0.0f)))
            toStop();
        break;
    case 5: // stopping
        if (g.ld32(music + 0x13E4) == 3)
        {
            g.st32(state, 0);
            stopped();
        }
        break;
    default:
        break;
    }
    // the volume
    ctx->f[0] = g.ldf(music + 0x14);
    float volume = FPU_MUL_S(g.ldf(music + 0x10), ctx->f[0]);
    const uint32_t stopping = g.ld32(playing + 0x80);
    if (stopping != 0)
    {
        ctx->f[0] = g.ldf(music + 0x13E0);
        volume = FPU_MUL_S(volume, ctx->f[0]);
    }
    const uint32_t stream = g.ld32(streamAt);
    if (stream == 0)
    {
        ret(ctx, stopping);
        return;
    }
    if (call(rdram, ctx, runtime, 0x2E9DA0u, {stream}) != 6)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t vec = frame.at(0);
    g.st32(vec + 4, 0xFFFFFFFFu);
    g.st32(vec + 0, 0xFFFFFFFFu);
    g.st32(vec + 8, 0xFFFFFFFFu);
    float v = 1.0f;
    if (!setCC(ctx, FPU_C_LT_S(1.0f, volume)))
        v = setCC(ctx, FPU_C_LT_S(volume, 0.0f)) ? 0.0f : volume;
    g.stf(vec + 0xC, v);
    call(rdram, ctx, runtime, 0x2E9DD8u, {stream, vec});
    retVoid(ctx);
}
} // namespace fn_0010db38

// ===== 0x10E140 StaticInit_10E140 (was 0010e140_StaticInit_10E140.cpp) =====
// 0x10E140 StaticInit_10E140(init, priority): the file's statics, for priority 0xFFFF only: on init *0x6B4310 =
// func_1FC9A8 (0x1FC9A8)(0x68A1B8) and func_1FEF98 (0x1FEF98) for the nine ids 0x6B4318 to 0x6B4358; on exit
// func_1FEFB0 (0x1FEFB0)(id, 2) for them in reverse
#include "ps2x_decomp.h"
namespace fn_0010e140 {
PS2X_DECOMP(0x10E140, StaticInit_10E140, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t init = arg(ctx, 0), priority = arg(ctx, 1);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (init != 0)
    {
        g.st32(0x6B4310u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68A1B8u}));
        for (uint32_t id = 0x6B4318u; id <= 0x6B4358u; id += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {id});
    }
    else
    {
        for (uint32_t id = 0x6B4358u; id >= 0x6B4318u; id -= 8)
            call(rdram, ctx, runtime, 0x1FEFB0u, {id, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0010e140

// ===== 0x10E278 ResetTransform18 (was 0010e278_ResetTransform18.cpp) =====
// 0x10E278 ResetTransform18(obj): obj = {0, 0, 0.0, 0.0, 0.0, 1.0} (words +0, +4; floats +8..+0x14).
#include "ps2x_decomp.h"
namespace fn_0010e278 {
PS2X_DECOMP(0x10E278, ResetTransform18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 8, 0.0f);
    g.stf(obj + 0x14, 1.0f);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.stf(obj + 0x10, 0.0f);
    g.stf(obj + 0xC, 0.0f);
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_0010e278

// ===== 0x10E340 Open_10E340 (was 0010e340_Open_10E340.cpp) =====
// 0x10E340 Open_10E340(obj): the first time (obj->+8 is 0): obj->+0x1244 = func_2E9B80 (0x2E9B80)(func_1D9908
// (0x1D9908)(), 0, 0, 0, 0) and obj->+8 = 1
#include "ps2x_decomp.h"
namespace fn_0010e340 {
PS2X_DECOMP(0x10E340, Open_10E340, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 8));
    if (g.ld32(obj + 8) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x1D9908u);
    setReg(ctx, 8, 0);
    const uint32_t h = call(rdram, ctx, runtime, 0x2E9B80u, {r, 0, 0, 0});
    g.st32(obj + 0x1244, h);
    g.st32(obj + 8, 1);
    retVoid(ctx);
}
} // namespace fn_0010e340

// ===== 0x10E398 SetFieldCOnce (was 0010e398_SetFieldCOnce.cpp) =====
// 0x10E398 SetFieldCOnce(obj): obj+0xC = 1 if it was 0; returns 1.
#include "ps2x_decomp.h"
namespace fn_0010e398 {
PS2X_DECOMP(0x10E398, SetFieldCOnce, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0xC) == 0)
        g.st32(obj + 0xC, 1);
    ret(ctx, 1);
}
} // namespace fn_0010e398

// ===== 0x10E3B0 Clear_10E3B0 (was 0010e3b0_Clear_10E3B0.cpp) =====
// 0x10E3B0 Clear_10E3B0(obj): when obj->+8 is set: the handle h = obj->+0x1244 is closed when set
// (func_2E9D80 (0x2E9D80)(h, 1), func_2DA708 (0x2DA708)(h, 0, 0)) and +0x1244 = 0; the two names at +0x12D0 and
// +0x1358
// emptied (first byte 0, and the words 0x80 and 0x84 after them = 0), +8, +0x13E0, +0x13E4, +0x13E8 = 0
#include "ps2x_decomp.h"
namespace fn_0010e3b0 {
PS2X_DECOMP(0x10E3B0, Clear_10E3B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 8));
    if (g.ld32(obj + 8) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t h = g.ld32(obj + 0x1244);
    if (h != 0)
    {
        call(rdram, ctx, runtime, 0x2E9D80u, {h, 1});
        call(rdram, ctx, runtime, 0x2DA708u, {h, 0, 0});
    }
    g.st32(obj + 0x1244, 0);
    for (const uint32_t name : {obj + 0x12D0, obj + 0x1358})
    {
        g.st8(name, 0);
        g.st32(name + 0x84, 0);
        g.st32(name + 0x80, 0);
    }
    g.st32(obj + 8, 0);
    g.st32(obj + 0x13E0, 0);
    g.st32(obj + 0x13E4, 0);
    g.st32(obj + 0x13E8, 0);
    setReg(ctx, 3, obj + 0x1358);
    ret(ctx, obj + 0x12D0);
}
} // namespace fn_0010e3b0

// ===== 0x10E440 Enter_10E440 (was 0010e440_Enter_10E440.cpp) =====
// 0x10E440 Enter_10E440(obj, on): func_10CF80 (0x10CF80)(obj, 1); when on: the word at 0x3382EC = 1, and when
// func_10E8E0 (0x10E8E0)(obj) says so and obj->+0x1244 is set, func_2E9D80 (0x2E9D80)(it, 3)
#include "ps2x_decomp.h"
namespace fn_0010e440 {
PS2X_DECOMP(0x10E440, Enter_10E440, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x10CF80u, {obj, 1});
    if (on != 0)
    {
        g.st32(0x3382ECu, 1);
        if (call(rdram, ctx, runtime, 0x10E8E0u, {obj}) != 0 && g.ld32(obj + 0x1244) != 0)
            call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x1244), 3});
    }
    retVoid(ctx);
}
} // namespace fn_0010e440

// ===== 0x10E4A8 Refresh_10E4A8 (was 0010e4a8_Refresh_10E4A8.cpp) =====
// 0x10E4A8 Refresh_10E4A8(obj, x): func_10E6C0 (0x10E6C0)(obj, 1); unless x is 0 and the flag *0x3382EC is
// 0: the flag = 0 and, when func_10E8E0 (0x10E8E0)(obj) and h = obj->+0x1244 are set, func_2E9D80 (0x2E9D80)(h, 2)
// and func_2E9C60 (0x2E9C60)(h, 0)
#include "ps2x_decomp.h"
namespace fn_0010e4a8 {
PS2X_DECOMP(0x10E4A8, Refresh_10E4A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x10E6C0u, {obj, 1});
    if (x == 0)
    {
        setReg(ctx, 2, g.ld32(0x3382ECu));
        if (g.ld32(0x3382ECu) == 0)
        {
            retVoid(ctx);
            return;
        }
    }
    g.st32(0x3382ECu, 0);
    if (call(rdram, ctx, runtime, 0x10E8E0u, {obj}) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t h = g.ld32(obj + 0x1244);
    if (h != 0)
    {
        call(rdram, ctx, runtime, 0x2E9D80u, {h, 2});
        call(rdram, ctx, runtime, 0x2E9C60u, {h, 0});
    }
    retVoid(ctx);
}
} // namespace fn_0010e4a8

// ===== 0x10E528 ResetEntriesB20ById (was 0010e528_ResetEntriesB20ById.cpp) =====
// 0x10E528 ResetEntriesB20ById(obj, id): every one of the 64 0x1C-byte entries from obj+0xB20 whose +4 is id (whole
// register compared) gets +0..+0x10 = 0 and the float +0x14 = 1.0. Returns 0 (f0 = 1.0).
#include "ps2x_decomp.h"
namespace fn_0010e528 {
PS2X_DECOMP(0x10E528, ResetEntriesB20ById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t e = arg(ctx, 0) + 0xB20;
    ctx->f[0] = 1.0f;
    for (int i = 0; i < 64; ++i, e += 0x1C)
    {
        if (sext(g.ld32(e + 4)) != reg64(ctx, 5))
            continue;
        g.st32(e, 0);
        g.st32(e + 4, 0);
        g.st32(e + 0x10, 0);
        g.st32(e + 0xC, 0);
        g.st32(e + 8, 0);
        g.stf(e + 0x14, 1.0f);
    }
    ret(ctx, 0);
}
} // namespace fn_0010e528

// ===== 0x10E570 StartVoice_10E570 (was 0010e570_StartVoice_10E570.cpp) =====
// 0x10E570 StartVoice_10E570(voice, bank, cue, f12 volume): with no bank or cue it does nothing (0).
// A request (bank, cue, pitch 1, gain 1) is looked up with func_10E810 (0x10E810); a playing channel takes the volume
// (+0x20), and its sound (+0) gets voice +0x10 * func_10ECA8 (0x10ECA8)(voice, bank->+4) * volume at +0x58 and sent
// to
// func_2D9D48 (0x2D9D48)(+0x48, 5, 1) when sound is on (*0x3382F4). With no channel, func_10E278 (0x10E278) clears
// the
// request and func_10E880 (0x10E880) queues it; a queued slot takes the volume at +0x18. Returns 1 once started or
// queued.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010e570 {
PS2X_DECOMP(0x10E570, StartVoice_10E570, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = arg(ctx, 0), bank = arg(ctx, 1), cue = arg(ctx, 2);
    const float volume = ctx->f[12];
    const Frame frame(ctx, 0xA0);
    const uint32_t request = frame.at(0);
    if (bank == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (cue == 0)
    {
        setReg(ctx, 5, request); // a1: set in the branch's delay slot
        ret(ctx, 0);
        return;
    }
    g.st32(request + 0x0, 0);
    g.st32(request + 0x4, bank);
    g.st32(request + 0x8, cue);
    g.st32(request + 0xC, 0);
    g.st32(request + 0x10, 0);
    g.stf(request + 0x14, 1.0f);
    g.st32(request + 0x18, 0);
    g.stf(request + 0x1C, 1.0f);
    g.st32(request + 0x20, 0);
    g.st32(request + 0x28, 0);
    g.st32(request + 0x24, 0);
    const uint32_t channel = call(rdram, ctx, runtime, 0x10E810u, {voice, request});
    if (channel == 0)
    {
        call(rdram, ctx, runtime, 0x10E278u, {request});
        g.st32(request + 0x0, bank);
        g.st32(request + 0x4, cue);
        g.stf(request + 0x14, 1.0f);
        const uint32_t queued = call(rdram, ctx, runtime, 0x10E880u, {voice, request});
        if (queued == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.stf(queued + 0x18, volume);
        ret(ctx, 1);
        return;
    }
    g.stf(channel + 0x20, volume);
    call(rdram, ctx, runtime, 0x10ECA8u, {voice, g.ld32(bank + 4)});
    ctx->f[1] = FPU_MUL_S(g.ldf(voice + 0x10), ctx->f[0]);
    const uint32_t sound = g.ld32(channel);
    setReg(ctx, 4, sound);
    ctx->f[12] = FPU_MUL_S(ctx->f[1], volume);
    if (sound == 0 || g.ld32(0x3382F4u) == 0)
    {
        ret(ctx, 1);
        return;
    }
    g.stf(sound + 0x58, ctx->f[12]);
    const uint32_t node = g.ld32(g.ld32(channel) + 0x48);
    if (node != 0)
        call(rdram, ctx, runtime, 0x2D9D48u, {node, 5, 1});
    else
    {
        setReg(ctx, 4, 0);
        setReg(ctx, 5, 5); // a1: set in the branch's delay slot
    }
    ret(ctx, 1);
}
} // namespace fn_0010e570

// ===== 0x10E6C0 SetVolumeFor_10E6C0 (was 0010e6c0_SetVolumeFor_10E6C0.cpp) =====
// 0x10E6C0 SetVolumeFor_10E6C0(obj, key): for each of the 0x40 voices (0x2C bytes from obj + 0x20) whose sound
// +4 has +4 = key: f12 = obj->+0x10 (float) times func_10ECA8 (0x10ECA8)(obj, key)'s float times the voice's +0x20
// (float), and func_10BB88 (0x10BB88)(voice, f12); returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010e6c0 {
PS2X_DECOMP(0x10E6C0, SetVolumeFor_10E6C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i, sound = g.ld32(voice + 4);
        if (sound == 0 || g.ld32(sound + 4) != key)
            continue;
        call(rdram, ctx, runtime, 0x10ECA8u, {obj, key});
        ctx->f[12] = g.ldf(obj + 0x10);
        ctx->f[1] = g.ldf(voice + 0x20);
        ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
        ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[1]);
        call(rdram, ctx, runtime, 0x10BB88u, {voice});
    }
    ret(ctx, 0);
}
} // namespace fn_0010e6c0

// ===== 0x10E760 SetVolumeAll_10E760 (was 0010e760_SetVolumeAll_10E760.cpp) =====
// 0x10E760 SetVolumeAll_10E760(obj, all): for each of the 0x40 voices (0x2C bytes from obj + 0x20) with a sound +4
// (and, unless all is 0, whose sound has +0x28 = 0): f12 = obj->+0x10 (float) times func_10ECA8 (0x10ECA8)(obj,
// sound->+4)'s float times the voice's +0x20 (float), and func_10BB88 (0x10BB88)(voice, f12); returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010e760 {
PS2X_DECOMP(0x10E760, SetVolumeAll_10E760, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), all = arg(ctx, 1);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i, sound = g.ld32(voice + 4);
        if (sound == 0 || (all != 0 && g.ld32(sound + 0x28) != 0))
            continue;
        call(rdram, ctx, runtime, 0x10ECA8u, {obj, g.ld32(sound + 4)});
        ctx->f[12] = g.ldf(obj + 0x10);
        ctx->f[1] = g.ldf(voice + 0x20);
        ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
        ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[1]);
        call(rdram, ctx, runtime, 0x10BB88u, {voice});
    }
    ret(ctx, 0);
}
} // namespace fn_0010e760

// ===== 0x10E810 FindEntry20ByPairUnset (was 0010e810_FindEntry20ByPairUnset.cpp) =====
// 0x10E810 FindEntry20ByPairUnset(obj, key): the first of the 64 0x2C-byte entries from obj+0x20 whose +4 and +8 are
// key->+4 and +8 and whose float +0xC is 0, or 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010e810 {
PS2X_DECOMP(0x10E810, FindEntry20ByPairUnset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    const uint32_t k1 = g.ld32(key + 4);
    uint32_t e = arg(ctx, 0) + 0x20;
    ctx->f[1] = 0.0f;
    for (int i = 0; i < 64; ++i, e += 0x2C)
    {
        if (g.ld32(e + 4) != k1 || g.ld32(e + 8) != g.ld32(key + 8))
            continue;
        ctx->f[0] = g.ldf(e + 0xC);
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[1])))
            return ret(ctx, e);
    }
    ret(ctx, 0);
}
} // namespace fn_0010e810

// ===== 0x10E880 FindEntryB20ByPair (was 0010e880_FindEntryB20ByPair.cpp) =====
// 0x10E880 FindEntryB20ByPair(obj, key): the first of the 64 0x1C-byte entries from obj+0xB20 whose +0 and +4 are
// key[0] and key[1], or 0.
#include "ps2x_decomp.h"
namespace fn_0010e880 {
PS2X_DECOMP(0x10E880, FindEntryB20ByPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t key = arg(ctx, 1);
    const uint32_t k0 = g.ld32(key);
    uint32_t e = arg(ctx, 0) + 0xB20;
    for (int i = 0; i < 64; ++i, e += 0x1C)
        if (g.ld32(e) == k0 && g.ld32(e + 4) == g.ld32(key + 4))
            return ret(ctx, e);
    ret(ctx, 0);
}
} // namespace fn_0010e880

// ===== 0x10E8E0 IsIdle13E8 (was 0010e8e0_IsIdle13E8.cpp) =====
// 0x10E8E0 IsIdle13E8(obj): 1 when obj's +0x13E8 is set and +0x1354 is 0, else 0.
#include "ps2x_decomp.h"
namespace fn_0010e8e0 {
PS2X_DECOMP(0x10E8E0, IsIdle13E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x13E8) != 0 && g.ld32(obj + 0x1354) == 0 ? 1u : 0u);
}
} // namespace fn_0010e8e0

// ===== 0x10E900 GetFloat10_10E900 (was 0010e900_GetFloat10_10E900.cpp) =====
// 0x10E900 GetFloat10_10E900(obj): the float at +0x10 of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_0010e900 {
PS2X_DECOMP(0x10E900, GetFloat10_10E900, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x10);
    retVoid(ctx);
}
} // namespace fn_0010e900

// ===== 0x10E908 GetFloat14_10E908 (was 0010e908_GetFloat14_10E908.cpp) =====
// 0x10E908 GetFloat14_10E908(obj): the float at +0x14 of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_0010e908 {
PS2X_DECOMP(0x10E908, GetFloat14_10E908, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x14);
    retVoid(ctx);
}
} // namespace fn_0010e908

// ===== 0x10E910 GetFloat18_10E910 (was 0010e910_GetFloat18_10E910.cpp) =====
// 0x10E910 GetFloat18_10E910(obj): the float at +0x18 of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_0010e910 {
PS2X_DECOMP(0x10E910, GetFloat18_10E910, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x18);
    retVoid(ctx);
}
} // namespace fn_0010e910

// ===== 0x10E918 GetFloat1C_10E918 (was 0010e918_GetFloat1C_10E918.cpp) =====
// 0x10E918 GetFloat1C_10E918(obj): the float at +0x1C of the object (in f0).
#include "ps2x_decomp.h"
namespace fn_0010e918 {
PS2X_DECOMP(0x10E918, GetFloat1C_10E918, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x1C);
    retVoid(ctx);
}
} // namespace fn_0010e918

// ===== 0x10E920 SetVolume_10E920 (was 0010e920_SetVolume_10E920.cpp) =====
// 0x10E920 SetVolume_10E920(obj, f12): the volume +0x10 = f12 clamped to 0..1; then every one of the 0x40
// voices (0x2C bytes from obj + 0x20) with a sound +4 gets f12 = obj->+0x10 (float) times func_10ECA8 (0x10ECA8)(obj,
// sound->+4)'s float times the voice's +0x20 (float), which goes to its channel +0->+0x58 while *0x3382F4 is set,
// with
// func_2D9D48 (0x2D9D48)(channel->+0x48, 5, 1) when that is set; returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010e920 {
PS2X_DECOMP(0x10E920, SetVolume_10E920, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[12])))
        ctx->f[12] = ctx->f[1];
    else if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], ctx->f[0])))
        ctx->f[12] = ctx->f[0];
    g.stf(obj + 0x10, ctx->f[12]);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i, sound = g.ld32(voice + 4);
        if (sound == 0)
            continue;
        call(rdram, ctx, runtime, 0x10ECA8u, {obj, g.ld32(sound + 4)});
        ctx->f[1] = g.ldf(obj + 0x10);
        ctx->f[2] = g.ldf(voice + 0x20);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
        ctx->f[12] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
        const uint32_t channel = g.ld32(voice);
        if (channel == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        g.stf(channel + 0x58, ctx->f[12]);
        const uint32_t stream = g.ld32(g.ld32(voice) + 0x48);
        setReg(ctx, 5, 5);
        if (stream != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {stream, 5, 1});
    }
    ret(ctx, 0);
}
} // namespace fn_0010e920

// ===== 0x10EA00 SetMusic_10EA00 (was 0010ea00_SetMusic_10EA00.cpp) =====
// 0x10EA00 SetMusic_10EA00(obj, f12): the music +0x14 = f12 clamped to 0..1; then every one of the 0x40
// voices (0x2C bytes from obj + 0x20) with a sound +4 gets f12 = obj->+0x10 (float) times func_10ECA8 (0x10ECA8)(obj,
// sound->+4)'s float times the voice's +0x20 (float), which goes to its channel +0->+0x58 while *0x3382F4 is set,
// with
// func_2D9D48 (0x2D9D48)(channel->+0x48, 5, 1) when that is set; returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010ea00 {
PS2X_DECOMP(0x10EA00, SetMusic_10EA00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[12])))
        ctx->f[12] = ctx->f[1];
    else if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], ctx->f[0])))
        ctx->f[12] = ctx->f[0];
    g.stf(obj + 0x14, ctx->f[12]);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i, sound = g.ld32(voice + 4);
        if (sound == 0)
            continue;
        call(rdram, ctx, runtime, 0x10ECA8u, {obj, g.ld32(sound + 4)});
        ctx->f[1] = g.ldf(obj + 0x10);
        ctx->f[2] = g.ldf(voice + 0x20);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
        ctx->f[12] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
        const uint32_t channel = g.ld32(voice);
        if (channel == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        g.stf(channel + 0x58, ctx->f[12]);
        const uint32_t stream = g.ld32(g.ld32(voice) + 0x48);
        setReg(ctx, 5, 5);
        if (stream != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {stream, 5, 1});
    }
    ret(ctx, 0);
}
} // namespace fn_0010ea00

// ===== 0x10EAE0 SetSpeech_10EAE0 (was 0010eae0_SetSpeech_10EAE0.cpp) =====
// 0x10EAE0 SetSpeech_10EAE0(obj, f12): +0x18 = f12 clamped to 0..1 and func_180DA8 (0x180DA8)(obj, f12 = it);
// then every one of the 0x40 voices (0x2C bytes from obj + 0x20) with a sound +4 gets f12 = obj->+0x10 (float) times
// func_10ECA8 (0x10ECA8)(obj, sound->+4)'s float times the voice's +0x20, which goes to its channel +0->+0x58 while
// *0x3382F4 is set, with func_2D9D48 (0x2D9D48)(channel->+0x48, 5, 1) when that is set; returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010eae0 {
PS2X_DECOMP(0x10EAE0, SetSpeech_10EAE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = 1.0f;
    ctx->f[1] = 0.0f;
    if (!setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[12])))
    {
        const bool below = setCC(ctx, FPU_C_OLT_S(ctx->f[12], ctx->f[1]));
        ctx->f[0] = below ? ctx->f[1] : ctx->f[12];
    }
    ctx->f[12] = ctx->f[0];
    g.stf(obj + 0x18, ctx->f[0]);
    call(rdram, ctx, runtime, 0x180DA8u, {obj});
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i, sound = g.ld32(voice + 4);
        if (sound == 0)
            continue;
        call(rdram, ctx, runtime, 0x10ECA8u, {obj, g.ld32(sound + 4)});
        ctx->f[1] = g.ldf(obj + 0x10);
        ctx->f[2] = g.ldf(voice + 0x20);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
        ctx->f[12] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
        const uint32_t channel = g.ld32(voice);
        if (channel == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        g.stf(channel + 0x58, ctx->f[12]);
        const uint32_t stream = g.ld32(g.ld32(voice) + 0x48);
        setReg(ctx, 5, 5);
        if (stream != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {stream, 5, 1});
    }
    ret(ctx, 0);
}
} // namespace fn_0010eae0

// ===== 0x10EBC8 SetEffects_10EBC8 (was 0010ebc8_SetEffects_10EBC8.cpp) =====
// 0x10EBC8 SetEffects_10EBC8(obj, f12): the effects +0x1C = f12 clamped to 0..1; then every one of the 0x40
// voices (0x2C bytes from obj + 0x20) with a sound +4 gets f12 = obj->+0x10 (float) times func_10ECA8 (0x10ECA8)(obj,
// sound->+4)'s float times the voice's +0x20 (float), which goes to its channel +0->+0x58 while *0x3382F4 is set,
// with
// func_2D9D48 (0x2D9D48)(channel->+0x48, 5, 1) when that is set; returns 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0010ebc8 {
PS2X_DECOMP(0x10EBC8, SetEffects_10EBC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[12])))
        ctx->f[12] = ctx->f[1];
    else if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], ctx->f[0])))
        ctx->f[12] = ctx->f[0];
    g.stf(obj + 0x1C, ctx->f[12]);
    for (uint32_t i = 0; i < 0x40; ++i)
    {
        const uint32_t voice = obj + 0x20 + 0x2C * i, sound = g.ld32(voice + 4);
        if (sound == 0)
            continue;
        call(rdram, ctx, runtime, 0x10ECA8u, {obj, g.ld32(sound + 4)});
        ctx->f[1] = g.ldf(obj + 0x10);
        ctx->f[2] = g.ldf(voice + 0x20);
        ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
        ctx->f[12] = FPU_MUL_S(ctx->f[1], ctx->f[2]);
        const uint32_t channel = g.ld32(voice);
        if (channel == 0 || g.ld32(0x3382F4u) == 0)
            continue;
        g.stf(channel + 0x58, ctx->f[12]);
        const uint32_t stream = g.ld32(g.ld32(voice) + 0x48);
        setReg(ctx, 5, 5);
        if (stream != 0)
            call(rdram, ctx, runtime, 0x2D9D48u, {stream, 5, 1});
    }
    ret(ctx, 0);
}
} // namespace fn_0010ebc8

// ===== 0x10ECA8 GetFloatByKind (was 0010eca8_GetFloatByKind.cpp) =====
// 0x10ECA8 GetFloatByKind(obj, kind): f0 = obj+0x14 for kind 1, +0x18 for 0, +0x1C for 2, else 1.0 (kind is the whole
// register, signed). Returns 2 for kinds of 2 and up, else 1.
#include "ps2x_decomp.h"
namespace fn_0010eca8 {
PS2X_DECOMP(0x10ECA8, GetFloatByKind, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int64_t k = static_cast<int64_t>(reg64(ctx, 5));
    if (k == 1)
    {
        ctx->f[0] = g.ldf(obj + 0x14);
        return ret(ctx, 1);
    }
    if (k >= 2)
    {
        ctx->f[0] = k == 2 ? g.ldf(obj + 0x1C) : 1.0f;
        return ret(ctx, 2);
    }
    ctx->f[0] = k == 0 ? g.ldf(obj + 0x18) : 1.0f;
    ret(ctx, 1);
}
} // namespace fn_0010eca8

// ===== 0x10ED08 StaticConstructors_10ED08 (was 0010ed08_StaticConstructors_10ED08.cpp) =====
// 0x10ED08 StaticConstructors_10ED08(): runs the static constructors of one source file: func_10E140 (0x10E140)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010ed08 {
PS2X_DECOMP(0x10ED08, StaticConstructors_10ED08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10E140u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010ed08

// ===== 0x10ED28 StaticDestructors_10ED28 (was 0010ed28_StaticDestructors_10ED28.cpp) =====
// 0x10ED28 StaticDestructors_10ED28(): runs the static destructors of one source file: func_10E140 (0x10E140)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010ed28 {
PS2X_DECOMP(0x10ED28, StaticDestructors_10ED28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10E140u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010ed28

// ===== 0x10ED48 ReadRecords_10ED48 (was 0010ed48_ReadRecords_10ED48.cpp) =====
// 0x10ED48 ReadRecords_10ED48(obj, x): the base reader func_13BF68 (0x13BF68)(obj, x), then for each record r of x
// found by func_1FC700 (0x1FC700)(&cursor, x, *0x6B4360): a kind k = r->+4 below 17 (a switch through the jump table
// at
// 0x68A1E0, every case picks the slot 2k) sets the slot +0x4C + 4k = func_10F398 (0x10F398)(obj + 0x44, r + 8)
#include "ps2x_decomp.h"
namespace fn_0010ed48 {
PS2X_DECOMP(0x10ED48, ReadRecords_10ED48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4360u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            setReg(ctx, 5, r);
            if (kind < 17)
                g.st32(obj + 0x4C + kind * 4, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x44, r + 8}));
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0010ed48

// ===== 0x10EEA8 FileStatics_10EEA8 (was 0010eea8_FileStatics_10EEA8.cpp) =====
// 0x10EEA8 FileStatics_10EEA8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4360 = func_1FC9A8 (0x1FC9A8)(0x68A2A8) and the
// pool
// at 0x6B4368 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x68A2A8, New10EF78_10EF20 (0x10EF20), 0x90));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0010eea8 {
PS2X_DECOMP(0x10EEA8, FileStatics_10EEA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4360u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x68A2A8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4368u, 0x68A2A8u, 0x10EF20u, 0x90});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4368u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0010eea8

// ===== 0x10EF20 New10EF78_10EF20 (was 0010ef20_New10EF78_10EF20.cpp) =====
// 0x10EF20 New10EF78_10EF20(owner): allocates 0x90 bytes (func_2023C0 (0x2023C0)(0x90, 2)),
// constructs it with func_10EF78 (0x10EF78)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0010ef20 {
PS2X_DECOMP(0x10EF20, New10EF78_10EF20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x90, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x10EF78u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0010ef20

// ===== 0x10EF68 Global338300_10EF68 (was 0010ef68_Global338300_10EF68.cpp) =====
// 0x10EF68 Global338300_10EF68(): the word at 0x338300.
#include "ps2x_decomp.h"
namespace fn_0010ef68 {
PS2X_DECOMP(0x10EF68, Global338300_10EF68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338300u));
}
} // namespace fn_0010ef68

// ===== 0x10EF78 Construct_10EF78 (was 0010ef78_Construct_10EF78.cpp) =====
// 0x10EF78 Construct_10EF78(obj, x): a constructor: the base constructor func_13C168 (0x13C168)(obj, x), the
// member at +0x44 set up (func_10F140 (0x10F140)), vtables +0x3C = 0x68A240, +0x34 = 0x68A260, +0x48 = 0x68A228,
// *0x338300 = obj, the 0x44 bytes at +0x4C cleared (memset 0x3124F4), the message *0x6BF880 registered on obj + 0x38
// (func_1FF260 (0x1FF260)(.., 0, 0x8000)), then func_10F1C8 (0x10F1C8)(obj + 0x44, func_1FE338 (0x1FE338)(x,
// 0x68A1D0)); returns obj
#include "ps2x_decomp.h"
namespace fn_0010ef78 {
PS2X_DECOMP(0x10EF78, Construct_10EF78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C168u);
    call(rdram, ctx, runtime, 0x10F140u, {o + 0x44});
    g.st32(o + 0x3C, 0x68A240u);
    g.st32(o + 0x34, 0x68A260u);
    g.st32(o + 0x48, 0x68A228u);
    g.st32(0x338300u, o);
    call(rdram, ctx, runtime, 0x3124F4u, {o + 0x4C, 0, 0x44});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF880u, 0, 0x8000});
    const uint32_t r = call(rdram, ctx, runtime, 0x1FE338u, {x, 0x68A1D0u});
    call(rdram, ctx, runtime, 0x10F1C8u, {o + 0x44, r});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0010ef78

// ===== 0x10F030 Destroy_10F030 (was 0010f030_Destroy_10F030.cpp) =====
// 0x10F030 Destroy_10F030(obj, flags): a destructor: vtables +0x48 = 0x68A228, +0x34 = 0x68A260, +0x3C =
// 0x68A240, func_1FEC30 (0x1FEC30)(obj + 0x38, 0x6BF880), *0x338300 = 0, the member destructor func_10F158 (0x10F158)
// (obj + 0x44, 0), then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0010f030 {
PS2X_DECOMP(0x10F030, Destroy_10F030, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x48, 0x68A228u);
    g.st32(obj + 0x34, 0x68A260u);
    g.st32(obj + 0x3C, 0x68A240u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6BF880u});
    g.st32(0x338300u, 0);
    call(rdram, ctx, runtime, 0x10F158u, {obj + 0x44, 0});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_0010f030

// ===== 0x10F0B0 DoNothing_10F0B0 (was 0010f0b0_DoNothing_10F0B0.cpp) =====
// 0x10F0B0 DoNothing_10F0B0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0010f0b0 {
PS2X_DECOMP(0x10F0B0, DoNothing_10F0B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0010f0b0

// ===== 0x10F0B8 CallForPair_10F0B8 (was 0010f0b8_CallForPair_10F0B8.cpp) =====
// 0x10F0B8 CallForPair_10F0B8(obj, x, n): for n under 0x22: CallOnMain3_10F1F0 (0x10F1F0)(obj + 0x44,
// obj->+0x4C[n / 2], x) and returns what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_0010f0b8 {
PS2X_DECOMP(0x10F0B8, CallForPair_10F0B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t n = reg64(ctx, 6);
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg64(ctx, 2, 0);
    if (n < 0x22u)
    {
        const uint32_t pair = static_cast<uint32_t>(n) / 2;
        setReg(ctx, 4, obj + 0x44);
        setReg64(ctx, 6, reg64(ctx, 5));
        setReg(ctx, 5, g.ld32(obj + 0x4C + pair * 4));
        call(rdram, ctx, runtime, 0x10F1F0u);
    }
    retVoid(ctx);
}
} // namespace fn_0010f0b8

// ===== 0x10F100 StaticConstructors_10F100 (was 0010f100_StaticConstructors_10F100.cpp) =====
// 0x10F100 StaticConstructors_10F100(): runs the static constructors of one source file: func_10EEA8 (0x10EEA8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010f100 {
PS2X_DECOMP(0x10F100, StaticConstructors_10F100, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10EEA8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010f100

// ===== 0x10F120 StaticDestructors_10F120 (was 0010f120_StaticDestructors_10F120.cpp) =====
// 0x10F120 StaticDestructors_10F120(): runs the static destructors of one source file: func_10EEA8 (0x10EEA8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0010f120 {
PS2X_DECOMP(0x10F120, StaticDestructors_10F120, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x10EEA8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0010f120
