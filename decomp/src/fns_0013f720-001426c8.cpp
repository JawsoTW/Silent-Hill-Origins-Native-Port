// Hand-written game functions 0x13F720 to 0x1426C8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x13F720 New13F768_13F720
//   0x13F768 Construct_13F768
//   0x13F7C0 SetVtables_13F7C0
//   0x13F810 New13F878_13F810
//   0x13F858 Call101908_13F858
//   0x13F878 Construct_13F878
//   0x13F8D0 SetVtables_13F8D0
//   0x13F920 CallThenVirtual40_13F920
//   0x13F968 Call13B510_13F968
//   0x13F988 CallThenVirtual40_13F988
//   0x13F9D0 Call13B510_13F9D0
//   0x13F9F0 StaticConstructors_13F9F0
//   0x13FA10 StaticDestructors_13FA10
//   0x13FA30 ReadRecords_13FA30
//   0x13FB08 FileStatics_13FB08
//   0x13FB88 New13FBD0_13FB88
//   0x13FBD0 Construct_13FBD0
//   0x13FC30 SetVtables_13FC30
//   0x13FC80 StaticConstructors_13FC80
//   0x13FCA0 StaticDestructors_13FCA0
//   0x13FCC0 MakeLight_13FCC0
//   0x13FDE0 SetModel_13FDE0
//   0x13FF18 ReadDoor_13FF18
//   0x1400D8 FileStatics_1400D8
//   0x140110 Construct_140110
//   0x140168 Destroy_140168
//   0x1401E0 Call140238_1401E0
//   0x140200 ReleaseField44_140200
//   0x140238 Check25E8F8Else17BAA8
//   0x140288 DetachAndRemove_140288
//   0x1402D0 SetField50AndByte
//   0x1402F8 StaticConstructors_1402F8
//   0x140318 ReadRecords_140318
//   0x140570 FileStatics_140570
//   0x1405E8 New140630_1405E8
//   0x140630 Construct_140630
//   0x140688 Destroy_140688
//   0x140768 HandleMessage_140768
//   0x140808 StaticConstructors_140808
//   0x140828 StaticDestructors_140828
//   0x140848 Construct_140848
//   0x140A28 GatherLights_140A28
//   0x140D98 MakeGlowTexture_140D98
//   0x140F40 Destroy_140F40
//   0x140FF8 SetFloat2C_140FF8
//   0x141000 SetField34ClearField3C
//   0x141010 AddIfFlag20_141010
//   0x141060 NewGroup_141060
//   0x1410C0 QueueIfByte1Is1
//   0x141108 RemoveFromTable734FE0
//   0x1411D0 SetField38IfState1
//   0x1411F0 Construct_1411F0
//   0x141328 Destruct_141328
//   0x141480 ReadRecords_141480
//   0x1416D0 FileStatics_1416D0
//   0x141748 New1411F0_141748
//   0x141790 HandleMessage_141790
//   0x141818 SwingLights_141818
//   0x141928 StaticConstructors_141928
//   0x141948 StaticDestructors_141948
//   0x141968 HandleMessage_141968
//   0x141B50 ReadRecords_141B50
//   0x141C40 FileStatics_141C40
//   0x141CB8 New141D00_141CB8
//   0x141D00 Construct_141D00
//   0x141E08 Destroy_141E08
//   0x141ED0 Enter_141ED0
//   0x141F80 Refresh_141F80
//   0x142048 Start_142048
//   0x1420B8 Call1402D0Mode9C
//   0x1420F0 StaticConstructors_1420F0
//   0x142110 StaticDestructors_142110
//   0x142130 Construct_142130
//   0x1424B0 Destruct_1424B0
//   0x1426C8 OnEvent1426C8

// ===== 0x13F720 New13F768_13F720 (was 0013f720_New13F768_13F720.cpp) =====
// 0x13F720 New13F768_13F720(owner): allocates 0xD8 bytes (func_2023C0 (0x2023C0)(0xD8, 2)),
// constructs it with func_13F768 (0x13F768)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013f720 {
PS2X_DECOMP(0x13F720, New13F768_13F720, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xD8, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x13F768u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013f720

// ===== 0x13F768 Construct_13F768 (was 0013f768_Construct_13F768.cpp) =====
// 0x13F768 Construct_13F768(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), then
// its vtables +0x3C = 0x690698, +0x48 = 0x690578, +0x84 = 0x6906B8, +0x34 = 0x6906F8; returns obj
#include "ps2x_decomp.h"
namespace fn_0013f768 {
PS2X_DECOMP(0x13F768, Construct_13F768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690698u);
    g.st32(o + 0x48, 0x690578u);
    g.st32(o + 0x84, 0x6906B8u);
    g.st32(o + 0x34, 0x6906F8u);
    setReg(ctx, 4, 0x690578u);
    setReg(ctx, 5, 0x6906B8u);
    setReg(ctx, 6, 0x6906F8u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013f768

// ===== 0x13F7C0 SetVtables_13F7C0 (was 0013f7c0_SetVtables_13F7C0.cpp) =====
// 0x13F7C0 SetVtables_13F7C0(obj): part of a destructor: sets its vtables, +0x3C = 0x690698, +0x48 = 0x690578,
// +0x84 = 0x6906B8 and +0x34 = 0x6906F8, then hands over to func_13B858 (0x13B858)(obj)
#include "ps2x_decomp.h"
namespace fn_0013f7c0 {
PS2X_DECOMP(0x13F7C0, SetVtables_13F7C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, 0x690698u);
    setReg(ctx, 6, 0x690578u);
    setReg(ctx, 7, 0x6906B8u);
    setReg(ctx, 8, 0x6906F8u);
    g.st32(obj + 0x3C, 0x690698u);
    g.st32(obj + 0x48, 0x690578u);
    g.st32(obj + 0x84, 0x6906B8u);
    g.st32(obj + 0x34, 0x6906F8u);
    call(rdram, ctx, runtime, 0x13B858u);
    retVoid(ctx);
}
} // namespace fn_0013f7c0

// ===== 0x13F810 New13F878_13F810 (was 0013f810_New13F878_13F810.cpp) =====
// 0x13F810 New13F878_13F810(owner): allocates 0x310 bytes (func_2023C0 (0x2023C0)(0x310, 2)),
// constructs it with func_13F878 (0x13F878)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013f810 {
PS2X_DECOMP(0x13F810, New13F878_13F810, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x310, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x13F878u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013f810

// ===== 0x13F858 Call101908_13F858 (was 0013f858_Call101908_13F858.cpp) =====
// 0x13F858 Call101908_13F858(a0, a1, a2, a3): func_101908 (0x101908) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0013f858 {
PS2X_DECOMP(0x13F858, Call101908_13F858, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x101908u);
    retVoid(ctx);
}
} // namespace fn_0013f858

// ===== 0x13F878 Construct_13F878 (was 0013f878_Construct_13F878.cpp) =====
// 0x13F878 Construct_13F878(obj): a constructor: the base constructor func_100000 (0x100000)(obj), then
// its vtables +0x3C = 0x690460, +0x48 = 0x690340, +0x84 = 0x690480, +0x34 = 0x6904C0; returns obj
#include "ps2x_decomp.h"
namespace fn_0013f878 {
PS2X_DECOMP(0x13F878, Construct_13F878, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x100000u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690460u);
    g.st32(o + 0x48, 0x690340u);
    g.st32(o + 0x84, 0x690480u);
    g.st32(o + 0x34, 0x6904C0u);
    setReg(ctx, 4, 0x690340u);
    setReg(ctx, 5, 0x690480u);
    setReg(ctx, 6, 0x6904C0u);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013f878

// ===== 0x13F8D0 SetVtables_13F8D0 (was 0013f8d0_SetVtables_13F8D0.cpp) =====
// 0x13F8D0 SetVtables_13F8D0(obj): part of a destructor: sets its vtables, +0x3C = 0x690460, +0x48 = 0x690340,
// +0x84 = 0x690480 and +0x34 = 0x6904C0, then hands over to func_100340 (0x100340)(obj)
#include "ps2x_decomp.h"
namespace fn_0013f8d0 {
PS2X_DECOMP(0x13F8D0, SetVtables_13F8D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, 0x690460u);
    setReg(ctx, 6, 0x690340u);
    setReg(ctx, 7, 0x690480u);
    setReg(ctx, 8, 0x6904C0u);
    g.st32(obj + 0x3C, 0x690460u);
    g.st32(obj + 0x48, 0x690340u);
    g.st32(obj + 0x84, 0x690480u);
    g.st32(obj + 0x34, 0x6904C0u);
    call(rdram, ctx, runtime, 0x100340u);
    retVoid(ctx);
}
} // namespace fn_0013f8d0

// ===== 0x13F920 CallThenVirtual40_13F920 (was 0013f920_CallThenVirtual40_13F920.cpp) =====
// 0x13F920 CallThenVirtual40_13F920(obj, x): func_13B438 (0x13B438)(obj, x), then the virtual call at
// slot +0x40 of obj's vtable (obj->+0x34) with x; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013f920 {
PS2X_DECOMP(0x13F920, CallThenVirtual40_13F920, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x13B438u);
    setReg64(ctx, 5, x);
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
        const uint32_t method = g.ld32(vtable + 0x44);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, obj + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
} // namespace fn_0013f920

// ===== 0x13F968 Call13B510_13F968 (was 0013f968_Call13B510_13F968.cpp) =====
// 0x13F968 Call13B510_13F968(a0, a1, a2, a3): func_13B510 (0x13B510) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0013f968 {
PS2X_DECOMP(0x13F968, Call13B510_13F968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13B510u);
    retVoid(ctx);
}
} // namespace fn_0013f968

// ===== 0x13F988 CallThenVirtual40_13F988 (was 0013f988_CallThenVirtual40_13F988.cpp) =====
// 0x13F988 CallThenVirtual40_13F988(obj, x): func_1004C8 (0x1004C8)(obj, x), then the virtual call at
// slot +0x40 of obj's vtable (obj->+0x34) with x; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013f988 {
PS2X_DECOMP(0x13F988, CallThenVirtual40_13F988, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1004C8u);
    setReg64(ctx, 5, x);
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
        const uint32_t method = g.ld32(vtable + 0x44);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        setReg(ctx, 4, obj + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, method);
    }
    retVoid(ctx);
}
} // namespace fn_0013f988

// ===== 0x13F9D0 Call13B510_13F9D0 (was 0013f9d0_Call13B510_13F9D0.cpp) =====
// 0x13F9D0 Call13B510_13F9D0(a0, a1, a2, a3): func_13B510 (0x13B510) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_0013f9d0 {
PS2X_DECOMP(0x13F9D0, Call13B510_13F9D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13B510u);
    retVoid(ctx);
}
} // namespace fn_0013f9d0

// ===== 0x13F9F0 StaticConstructors_13F9F0 (was 0013f9f0_StaticConstructors_13F9F0.cpp) =====
// 0x13F9F0 StaticConstructors_13F9F0(): runs the static constructors of one source file: func_13F660 (0x13F660)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013f9f0 {
PS2X_DECOMP(0x13F9F0, StaticConstructors_13F9F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13F660u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013f9f0

// ===== 0x13FA10 StaticDestructors_13FA10 (was 0013fa10_StaticDestructors_13FA10.cpp) =====
// 0x13FA10 StaticDestructors_13FA10(): runs the static destructors of one source file: func_13F660 (0x13F660)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013fa10 {
PS2X_DECOMP(0x13FA10, StaticDestructors_13FA10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13F660u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013fa10

// ===== 0x13FA30 ReadRecords_13FA30 (was 0013fa30_ReadRecords_13FA30.cpp) =====
// 0x13FA30 ReadRecords_13FA30(obj, x): the base call func_13B438 (0x13B438)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B4828) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 0 gives func_107C30 (0x107C30)(obj + 0x4C, mode)
// with mode 0 or 1 for r->+8 = 0 or 1, else 2
#include "ps2x_decomp.h"
namespace fn_0013fa30 {
PS2X_DECOMP(0x13FA30, ReadRecords_13FA30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4828u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                const uint32_t mode = g.ld32(r + 8);
                call(rdram, ctx, runtime, 0x107C30u, {obj + 0x4C, mode == 0 ? 0u : mode == 1 ? 1u : 2u});
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_0013fa30

// ===== 0x13FB08 FileStatics_13FB08 (was 0013fb08_FileStatics_13FB08.cpp) =====
// 0x13FB08 FileStatics_13FB08(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4828 = func_1FC9A8 (0x1FC9A8)(0x6909B0) and the
// pool
// at 0x6B4830 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6909B0, New13FBD0_13FB88 (0x13FB88), 0xD8));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0013fb08 {
PS2X_DECOMP(0x13FB08, FileStatics_13FB08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4828u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6909B0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4830u, 0x6909B0u, 0x13FB88u, 0xD8});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4830u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0013fb08

// ===== 0x13FB88 New13FBD0_13FB88 (was 0013fb88_New13FBD0_13FB88.cpp) =====
// 0x13FB88 New13FBD0_13FB88(owner): allocates 0xD8 bytes (func_2023C0 (0x2023C0)(0xD8, 2)),
// constructs it with func_13FBD0 (0x13FBD0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0013fb88 {
PS2X_DECOMP(0x13FB88, New13FBD0_13FB88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xD8, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x13FBD0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0013fb88

// ===== 0x13FBD0 Construct_13FBD0 (was 0013fbd0_Construct_13FBD0.cpp) =====
// 0x13FBD0 Construct_13FBD0(obj): a constructor: the base constructor func_13B6A8 (0x13B6A8)(obj), vtables
// +0x3C = 0x690908, +0x48 = 0x6907E8, +0x84 = 0x6907A8, +0x34 = 0x690928; then func_107C40 (0x107C40)(obj + 0x4C);
// returns obj
#include "ps2x_decomp.h"
namespace fn_0013fbd0 {
PS2X_DECOMP(0x13FBD0, Construct_13FBD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13B6A8u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690908u);
    g.st32(o + 0x48, 0x6907E8u);
    g.st32(o + 0x84, 0x6907A8u);
    g.st32(o + 0x34, 0x690928u);
    setReg(ctx, 5, 0x6907A8u);
    setReg(ctx, 6, 0x690928u);
    call(rdram, ctx, runtime, 0x107C40u, {o + 0x4C});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0013fbd0

// ===== 0x13FC30 SetVtables_13FC30 (was 0013fc30_SetVtables_13FC30.cpp) =====
// 0x13FC30 SetVtables_13FC30(obj): part of a destructor: sets its vtables, +0x3C = 0x690908, +0x48 = 0x6907E8,
// +0x84 = 0x6907A8 and +0x34 = 0x690928, then hands over to func_13B858 (0x13B858)(obj)
#include "ps2x_decomp.h"
namespace fn_0013fc30 {
PS2X_DECOMP(0x13FC30, SetVtables_13FC30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, 0x690908u);
    setReg(ctx, 6, 0x6907E8u);
    setReg(ctx, 7, 0x6907A8u);
    setReg(ctx, 8, 0x690928u);
    g.st32(obj + 0x3C, 0x690908u);
    g.st32(obj + 0x48, 0x6907E8u);
    g.st32(obj + 0x84, 0x6907A8u);
    g.st32(obj + 0x34, 0x690928u);
    call(rdram, ctx, runtime, 0x13B858u);
    retVoid(ctx);
}
} // namespace fn_0013fc30

// ===== 0x13FC80 StaticConstructors_13FC80 (was 0013fc80_StaticConstructors_13FC80.cpp) =====
// 0x13FC80 StaticConstructors_13FC80(): runs the static constructors of one source file: func_13FB08 (0x13FB08)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013fc80 {
PS2X_DECOMP(0x13FC80, StaticConstructors_13FC80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13FB08u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013fc80

// ===== 0x13FCA0 StaticDestructors_13FCA0 (was 0013fca0_StaticDestructors_13FCA0.cpp) =====
// 0x13FCA0 StaticDestructors_13FCA0(): runs the static destructors of one source file: func_13FB08 (0x13FB08)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0013fca0 {
PS2X_DECOMP(0x13FCA0, StaticDestructors_13FCA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13FB08u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0013fca0

// ===== 0x13FCC0 MakeLight_13FCC0 (was 0013fcc0_MakeLight_13FCC0.cpp) =====
// 0x13FCC0 MakeLight_13FCC0(obj): l = func_257830 (0x257830)(obj->+0x48) replaces +0x44 (the old one released with
// func_1DAB38 (0x1DAB38) when set and different); when +0x44 is set and func_226248 (0x226248)() gives a frame f:
// func_226810 (0x226810)(f), func_22B5A8 (0x22B5A8)(l, f), func_257550 (0x257550)(l) with pi / 4 and the 16 bytes at
// 0x6909E0 copied to the stack, func_2570E8 (0x2570E8)(l) with 1000.0f, func_257128 (0x257128)(l, &copy), +0x4C = 3
// (its low byte also to byte 2 of l), func_17BAA8 (0x17BAA8)(*0x33870C, l, obj->+0xC) when +0x48 is set; then
// func_1410C0 (0x1410C0)(+0x44)
#include "ps2x_decomp.h"
namespace fn_0013fcc0 {
PS2X_DECOMP(0x13FCC0, MakeLight_13FCC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t light = call(rdram, ctx, runtime, 0x257830u, {g.ld32(obj + 0x48)});
    const uint32_t old = g.ld32(obj + 0x44);
    setReg(ctx, 4, old);
    if (old != light)
    {
        if (old != 0)
            call(rdram, ctx, runtime, 0x1DAB38u, {old});
        g.st32(obj + 0x44, light);
    }
    if (g.ld32(obj + 0x44) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t frm = call(rdram, ctx, runtime, 0x226248u);
    if (frm != 0)
    {
        call(rdram, ctx, runtime, 0x226810u, {frm});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x44), frm});
        ctx->f[12] = 0.785398185f; // 0x3F490FDB, pi / 4
        g.stu64(frame.at(0), g.ldu64(0x6909E0u));
        g.stu64(frame.at(8), g.ldu64(0x6909E8u));
        setReg64(ctx, 3, g.ldu64(0x6909E0u));
        setReg64(ctx, 5, g.ldu64(0x6909E8u));
        setReg(ctx, 7, 0x6909E0u);
        call(rdram, ctx, runtime, 0x257550u, {g.ld32(obj + 0x44)});
        ctx->f[12] = 1000.0f;
        call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x44)});
        call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x44), frame.at(0)});
        g.st32(obj + 0x4C, 3);
        g.st8(g.ld32(obj + 0x44) + 2, g.ld8(obj + 0x4C));
        if (g.ld32(obj + 0x48) != 0)
            call(rdram, ctx, runtime, 0x17BAA8u, {g.ld32(0x33870Cu), g.ld32(obj + 0x44), g.ld32(obj + 0xC)});
    }
    call(rdram, ctx, runtime, 0x1410C0u, {g.ld32(obj + 0x44)});
    retVoid(ctx);
}
} // namespace fn_0013fcc0

// ===== 0x13FDE0 SetModel_13FDE0 (was 0013fde0_SetModel_13FDE0.cpp) =====
// 0x13FDE0 SetModel_13FDE0(obj, model): +0x48 = model; without a model func_140288 (0x140288)(obj); otherwise the
// light l = func_257830 (0x257830)(model) takes over from the old one at +0x44: its owner o = func_25E8F8 (0x25E8F8)
// (old) lets go of it (func_25E898 (0x25E898)(o, old)), the frame moves from old to l (func_22B5A8 (0x22B5A8)), l
// gets
// old's range (func_2570E8 (0x2570E8) with old->+0x14), colour (func_257128 (0x257128)(l, old + 0x18)), angle
// (func_257550
// (0x257550) with func_257188 (0x257188)(old)) and byte 2, o takes l (func_25E7F8 (0x25E7F8)), func_141108
// (0x141108)(old),
// func_1DABC8 (0x1DABC8)(obj + 0x44), old is released (func_1DAB38 (0x1DAB38)) and +0x44 = l; then func_1410C0
// (0x1410C0)
// (l)
#include "ps2x_decomp.h"
namespace fn_0013fde0 {
PS2X_DECOMP(0x13FDE0, SetModel_13FDE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), model = arg(ctx, 1);
    g.st32(obj + 0x48, model);
    if (model == 0)
    {
        call(rdram, ctx, runtime, 0x140288u, {obj});
        retVoid(ctx);
        return;
    }
    const uint32_t light = call(rdram, ctx, runtime, 0x257830u, {model});
    if (light == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t owner = call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x44)});
    const uint32_t frame = g.ld32(g.ld32(obj + 0x44) + 4);
    setReg(ctx, 5, g.ld32(obj + 0x44));
    if (owner != 0)
        call(rdram, ctx, runtime, 0x25E898u, {owner, g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x44), 0});
    call(rdram, ctx, runtime, 0x22B5A8u, {light, frame});
    ctx->f[12] = g.ldf(g.ld32(obj + 0x44) + 0x14);
    call(rdram, ctx, runtime, 0x2570E8u, {light});
    call(rdram, ctx, runtime, 0x257128u, {light, g.ld32(obj + 0x44) + 0x18});
    call(rdram, ctx, runtime, 0x257188u, {g.ld32(obj + 0x44)});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x257550u, {light});
    g.st8(light + 2, g.ld8(g.ld32(obj + 0x44) + 2));
    if (owner != 0)
        call(rdram, ctx, runtime, 0x25E7F8u, {owner, light});
    call(rdram, ctx, runtime, 0x141108u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x1DABC8u, {obj + 0x44});
    const uint32_t old = g.ld32(obj + 0x44);
    setReg(ctx, 4, old);
    if (old != light)
    {
        if (old != 0)
            call(rdram, ctx, runtime, 0x1DAB38u, {old});
        g.st32(obj + 0x44, light);
    }
    call(rdram, ctx, runtime, 0x1410C0u, {g.ld32(obj + 0x44)});
    retVoid(ctx);
}
} // namespace fn_0013fde0

// ===== 0x13FF18 ReadDoor_13FF18 (was 0013ff18_ReadDoor_13FF18.cpp) =====
// 0x13FF18 ReadDoor_13FF18(obj, x): func_13BF68 (0x13BF68)(obj, x) and func_1DAC68 (0x1DAC68)(+0x44, x) when
// +0x44 is set; then for each record func_1FC700 (0x1FC700)(&c, x, *0x6B4838) finds: kind 0 sets the mode func_13FDE0
// (0x13FDE0)(obj, m) with r->+8 = 0..5 meaning 0, 1, 2, 0x80, 0x81, 0x82 (jump table 0x690A00; other values pass
// through); kind 1 the angle func_257550 (0x257550)(+0x44, f12 = r->+8 degrees in radians); kind 2 func_2570E8
// (0x2570E8)(+0x44, f12 = r->+8); kind 3 +0x4C = the 3-word table 0x6909F0 at r->+8, its low byte also to
// (+0x44)->+2;
// last the method +0x34/+0x40 (obj, +0x50) runs and its result is returned.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_0013ff18 {
PS2X_DECOMP(0x13FF18, ReadDoor_13FF18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0), local = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    if (g.ld32(obj + 0x44) != 0)
        call(rdram, ctx, runtime, 0x1DAC68u, {g.ld32(obj + 0x44), x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4838u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        const uint32_t kind = g.ld32(r + 4);
        if (kind == 1)
        {
            ctx->f[0] = g.ldf(r + 8);
            ctx->f[12] = FPU_MUL_S(ctx->f[0], asFloat(0x3C8EFA35u)); // pi / 180
            call(rdram, ctx, runtime, 0x257550u, {g.ld32(obj + 0x44)});
        }
        else if (kind == 0)
        {
            uint32_t mode = g.ld32(r + 8);
            if (mode < 6)
            {
                // jump table 0x690A00: 0x13FFC8 + 8 * mode
                switch (g.ld32(0x690A00u + 4 * mode))
                {
                case 0x13FFC8u: mode = 0; break;
                case 0x13FFD0u: mode = 1; break;
                case 0x13FFD8u: mode = 2; break;
                case 0x13FFE0u: mode = 0x80; break;
                case 0x13FFE8u: mode = 0x81; break;
                default: mode = 0x82; break;
                }
            }
            call(rdram, ctx, runtime, 0x13FDE0u, {obj, mode});
        }
        else if (kind == 2)
        {
            ctx->f[12] = g.ldf(r + 8);
            call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x44)});
        }
        else if (kind == 3)
        {
            const uint32_t door = g.ld32(obj + 0x44);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(local + i, g.ld32(0x6909F0u + i));
            setReg(ctx, 7, 0x6909F0u);
            g.st32(obj + 0x4C, g.ld32(local + 4 * g.ld32(g.ld32(cursor) + 8)));
            g.st8(door + 2, g.ld8(obj + 0x4C));
        }
        const uint32_t cur = g.ld32(cursor);
        g.st32(cursor, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    (static_cast<void>(call(rdram, ctx, runtime, method, {obj + delta, g.ld32(obj + 0x50)})), retVoid(ctx));
}
} // namespace fn_0013ff18

// ===== 0x1400D8 FileStatics_1400D8 (was 001400d8_FileStatics_1400D8.cpp) =====
// 0x1400D8 FileStatics_1400D8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6B4838 = func_1FC9A8 (0x1FC9A8)(0x690A88); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_001400d8 {
PS2X_DECOMP(0x1400D8, FileStatics_1400D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x690A88u});
        g.st32(0x6B4838u, made);
    }
    retVoid(ctx);
}
} // namespace fn_001400d8

// ===== 0x140110 Construct_140110 (was 00140110_Construct_140110.cpp) =====
// 0x140110 Construct_140110(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// +0x44, +0x48 = 0, vtables +0x3C = 0x690A18 and +0x34 = 0x690A38; then func_13FCC0 (0x13FCC0)(obj), +0x50 = 1;
// returns obj
#include "ps2x_decomp.h"
namespace fn_00140110 {
PS2X_DECOMP(0x140110, Construct_140110, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    // port 5531: +0x44 / +0x48 are cleared BEFORE func_13FCC0, as the game does (0x140134 / 0x14013C): 0x13FCC0 sets
    // them, and clearing them after it lost what it made (a destroyed object's links were then freed twice: the
    // EntryUnlinkAndFree hang after Continue, found by find_partner_25d308 12-03)
    g.st32(o + 0x44, 0);
    g.st32(o + 0x48, 0);
    g.st32(o + 0x3C, 0x690A18u);
    g.st32(o + 0x34, 0x690A38u);
    call(rdram, ctx, runtime, 0x13FCC0u, {o});
    g.st32(o + 0x50, 1);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00140110

// ===== 0x140168 Destroy_140168 (was 00140168_Destroy_140168.cpp) =====
// 0x140168 Destroy_140168(obj, flags): a destructor: vtables +0x3C = 0x690A18 and +0x34 = 0x690A38,
// func_141108 (0x141108)(obj->+0x44), func_140200 (0x140200)(obj), func_1DAB38 (0x1DAB38)(obj->+0x44) when it is
// set, then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00140168 {
PS2X_DECOMP(0x140168, Destroy_140168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t first = g.ld32(obj + 0x44);
    g.st32(obj + 0x3C, 0x690A18u);
    g.st32(obj + 0x34, 0x690A38u);
    call(rdram, ctx, runtime, 0x141108u, {first});
    call(rdram, ctx, runtime, 0x140200u, {obj});
    if (g.ld32(obj + 0x44) != 0)
        call(rdram, ctx, runtime, 0x1DAB38u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00140168

// ===== 0x1401E0 Call140238_1401E0 (was 001401e0_Call140238_1401E0.cpp) =====
// 0x1401E0 Call140238_1401E0(): 0x140238(a0 as it came); returns what that returns
#include "ps2x_decomp.h"
namespace fn_001401e0 {
PS2X_DECOMP(0x1401E0, Call140238_1401E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x140238u);
    retVoid(ctx);
}
} // namespace fn_001401e0

// ===== 0x140200 ReleaseField44_140200 (was 00140200_ReleaseField44_140200.cpp) =====
// 0x140200 ReleaseField44_140200(obj): when obj->+0x44 is set, func_1DAB38 (0x1DAB38)(it) and obj->+0x44 =
// 0; returns what the call returned (v0 is left as it was when there was nothing)
#include "ps2x_decomp.h"
namespace fn_00140200 {
PS2X_DECOMP(0x140200, ReleaseField44_140200, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0x44);
    setReg(ctx, 4, held);
    if (held != 0)
    {
        call(rdram, ctx, runtime, 0x1DAB38u);
        g.st32(obj + 0x44, 0);
    }
    retVoid(ctx);
}
} // namespace fn_00140200

// ===== 0x140238 Check25E8F8Else17BAA8 (was 00140238_Check25E8F8Else17BAA8.cpp) =====
// 0x140238 Check25E8F8Else17BAA8(obj): 0 when obj->+0x48 is 0; r = 0x25E8F8(obj->+0x44): non-zero (all 64 bits):
// returns r; else returns 0x17BAA8(the word at 0x33870C, obj->+0x44, obj->+0xC)
#include "ps2x_decomp.h"
namespace fn_00140238 {
PS2X_DECOMP(0x140238, Check25E8F8Else17BAA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x48) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x44)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x17BAA8u, {g.ld32(0x33870Cu), g.ld32(obj + 0x44), g.ld32(obj + 0xC)});
    retVoid(ctx);
}
} // namespace fn_00140238

// ===== 0x140288 DetachAndRemove_140288 (was 00140288_DetachAndRemove_140288.cpp) =====
// 0x140288 DetachAndRemove_140288(obj): owner = GetAtGpOffset_25E8F8 (0x25E8F8)(obj->+0x44); when set,
// func_25E898 (0x25E898)(owner, obj->+0x44) and RemoveFromTable734FE0_141108 (0x141108)(obj->+0x44); returns what the
// last call returned, else 0
#include "ps2x_decomp.h"
namespace fn_00140288 {
PS2X_DECOMP(0x140288, DetachAndRemove_140288, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x44)});
    const uint64_t owner = reg64(ctx, 2);
    if (owner != 0)
    {
        setReg(ctx, 5, g.ld32(obj + 0x44));
        setReg64(ctx, 4, owner);
        call(rdram, ctx, runtime, 0x25E898u);
        call(rdram, ctx, runtime, 0x141108u, {g.ld32(obj + 0x44)});
    }
    retVoid(ctx);
}
} // namespace fn_00140288

// ===== 0x1402D0 SetField50AndByte (was 001402d0_SetField50AndByte.cpp) =====
// 0x1402D0 SetField50AndByte(obj, value): obj+0x50 = value; byte +2 of obj->+0x44 = the byte obj+0x4C, or 0 when
// value is 0 (whole register). Returns obj->+0x44.
#include "ps2x_decomp.h"
namespace fn_001402d0 {
PS2X_DECOMP(0x1402D0, SetField50AndByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, arg(ctx, 1));
    const uint8_t b = reg64(ctx, 5) == 0 ? 0 : g.ld8(obj + 0x4C);
    const uint32_t p = g.ld32(obj + 0x44);
    g.st8(p + 2, b);
    ret(ctx, p);
}
} // namespace fn_001402d0

// ===== 0x1402F8 StaticConstructors_1402F8 (was 001402f8_StaticConstructors_1402F8.cpp) =====
// 0x1402F8 StaticConstructors_1402F8(): runs the static constructors of one source file: func_1400D8 (0x1400D8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001402f8 {
PS2X_DECOMP(0x1402F8, StaticConstructors_1402F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1400D8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001402f8

// ===== 0x140318 ReadRecords_140318 (was 00140318_ReadRecords_140318.cpp) =====
// 0x140318 ReadRecords_140318(obj, x): the base reader ReadDoor_13FF18 (0x13FF18), then the walk over x's records
// with the key at 0x6B4840 (func_1FC700 (0x1FC700), func_1FC320 (0x1FC320)), switching on the kind (a jump table at
// 0x690AA0): 0 is a colour (four bytes, each / 255) given to func_257128 (0x257128)(+0x44, colour), 1 calls method
// 0x40 of
// the vtable +0x34 with the flag (value != 0), 2 / 3 / 4 set the references +0x54 / +0x5C / +0x64 (func_1FF3D0
// (0x1FF3D0)). Returns the cursor (0 with no records).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00140318 {
PS2X_DECOMP(0x140318, ReadRecords_140318, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0), bytes = frame.at(0x10), colour = frame.at(0x20);
    call(rdram, ctx, runtime, 0x13FF18u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4840u)});
    uint32_t v0 = 0; // the cursor, as the loop test leaves it
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        switch (g.ld32(r + 4)) // the jump table at 0x690AA0
        {
        case 0:
        {
            // the four bytes are copied through the stack one at a time (the game's byte inserts, the same bytes again)
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(colour + i, g.ld8(r + 8 + i));
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(bytes + i, g.ld8(colour + i));
            const float inv255 = asFloat(0x3B808081u);
            for (uint32_t i = 0; i < 4; ++i)
                g.stf(colour + 4 * i, FPU_MUL_S(FPU_CVT_S_W(static_cast<int32_t>(g.ld8(bytes + i))), inv255));
            // a2 / a3 / t0: the masks the byte inserts left
            setReg64(ctx, 6, 0xFFFFFFFFFFFF00FFull);
            setReg64(ctx, 7, 0xFFFFFFFFFF00FFFFull);
            setReg64(ctx, 8, 0xFFFFFFFF00FFFFFFull);
            call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x44), colour});
            break;
        }
        case 1:
        {
            const uint32_t on = g.ld32(r + 8) != 0 ? 1u : 0u;
            const uint32_t vtable = g.ld32(obj + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
            const uint32_t method = g.ld32(vtable + 0x44);
            setReg(ctx, 2, vtable);
            setReg(ctx, 3, method);
            call(rdram, ctx, runtime, method, {obj + delta, on});
            break;
        }
        case 2:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x54, r + 8, 0});
            break;
        case 3:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x5C, r + 8, 0});
            break;
        case 4:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x64, r + 8, 0});
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_00140318

// ===== 0x140570 FileStatics_140570 (was 00140570_FileStatics_140570.cpp) =====
// 0x140570 FileStatics_140570(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4840 = func_1FC9A8 (0x1FC9A8)(0x690B28) and the
// pool
// at 0x6B4848 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x690B28, New140630_1405E8 (0x1405E8), 0x6C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00140570 {
PS2X_DECOMP(0x140570, FileStatics_140570, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4840u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690B28u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4848u, 0x690B28u, 0x1405E8u, 0x6C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4848u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00140570

// ===== 0x1405E8 New140630_1405E8 (was 001405e8_New140630_1405E8.cpp) =====
// 0x1405E8 New140630_1405E8(owner): allocates 0x6C bytes (func_2023C0 (0x2023C0)(0x6C, 2)),
// constructs it with func_140630 (0x140630)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_001405e8 {
PS2X_DECOMP(0x1405E8, New140630_1405E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x140630u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_001405e8

// ===== 0x140630 Construct_140630 (was 00140630_Construct_140630.cpp) =====
// 0x140630 Construct_140630(obj): a constructor: the base constructor func_140110 (0x140110)(obj),
// vtables +0x3C = 0x690AB8 and +0x34 = 0x690AD8, each member at 0x54, 0x5C, 0x64 set up with func_1FEF98 (0x1FEF98);
// returns obj
#include "ps2x_decomp.h"
namespace fn_00140630 {
PS2X_DECOMP(0x140630, Construct_140630, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x140110u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690AB8u);
    g.st32(o + 0x34, 0x690AD8u);
    for (uint32_t at : {0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00140630

// ===== 0x140688 Destroy_140688 (was 00140688_Destroy_140688.cpp) =====
// 0x140688 Destroy_140688(obj, flags): a destructor: vtables +0x3C = 0x690AB8 and +0x34 = 0x690AD8,
// func_1FEC30 (0x1FEC30)(obj + 0x38, member) for the members at +0x54, +0x5C, +0x64, func_1FEB08 (0x1FEB08) on each,
// the member destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse order, then the base destructor func_140168
// (0x140168)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00140688 {
PS2X_DECOMP(0x140688, Destroy_140688, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690AB8u);
    g.st32(obj + 0x34, 0x690AD8u);
    for (const uint32_t at : {0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + at});
    for (const uint32_t at : {0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + at});
    for (const uint32_t at : {0x64u, 0x5Cu, 0x54u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + at, 2});
    call(rdram, ctx, runtime, 0x140168u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00140688

// ===== 0x140768 HandleMessage_140768 (was 00140768_HandleMessage_140768.cpp) =====
// 0x140768 HandleMessage_140768(obj, msg): the base handler func_13C2F0 (0x13C2F0)(obj, msg); then method
// 0x40 of obj's vtable at +0x34 with (1) for the message obj->+0x54, (0) for obj->+0x5C, and for obj->+0x64 (0) when
// obj->+0x50 is set, else (1)
#include "ps2x_decomp.h"
namespace fn_00140768 {
PS2X_DECOMP(0x140768, HandleMessage_140768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    uint32_t on;
    if (id == g.ld32(obj + 0x54))
        on = 1;
    else if (id == g.ld32(obj + 0x5C))
        on = 0;
    else if (id == g.ld32(obj + 0x64))
        on = g.ld32(obj + 0x50) != 0 ? 0u : 1u;
    else
    {
        ret(ctx, g.ld32(obj + 0x64));
        return;
    }
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, on});
    retVoid(ctx);
}
} // namespace fn_00140768

// ===== 0x140808 StaticConstructors_140808 (was 00140808_StaticConstructors_140808.cpp) =====
// 0x140808 StaticConstructors_140808(): runs the static constructors of one source file: func_140570 (0x140570)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00140808 {
PS2X_DECOMP(0x140808, StaticConstructors_140808, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x140570u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00140808

// ===== 0x140828 StaticDestructors_140828 (was 00140828_StaticDestructors_140828.cpp) =====
// 0x140828 StaticDestructors_140828(): runs the static destructors of one source file: func_140570 (0x140570)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00140828 {
PS2X_DECOMP(0x140828, StaticDestructors_140828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x140570u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00140828

// ===== 0x140848 Construct_140848 (was 00140848_Construct_140848.cpp) =====
// 0x140848 Construct_140848(obj, desc): +0 = the count desc->+0 (at most 10) and +8 = a table of that many
// words copied from desc + 4 (func_202490 (0x202490)(n * 4, 2)); the fields +0xC..+0x40 cleared but +0x10 = 1.0f and
// +0x28 = 1; +0x44 = a marker func_257830 (0x257830)(1), +0x48 = a frame f = func_226248 (0x226248) with +0x4C = f +
// 0x10,
// func_226810 (0x226810)(f), func_22B5A8 (0x22B5A8)(marker, f), func_2570E8 (0x2570E8)(marker) with 50.0f,
// func_17BAA8
// (0x17BAA8)(*0x33870C, marker, *0x33870C->+0xC); +4 = the first free slot 2..7 of the table 0x338448 (which then
// holds obj), the marker's byte +2 = 1 << +4, and each table entry gets func_25EC78 (0x25EC78)(entry, 1 << +4 | 1);
// returns obj
#include "ps2x_decomp.h"
namespace fn_00140848 {
PS2X_DECOMP(0x140848, Construct_140848, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), desc = arg(ctx, 1);
    g.st32(obj, g.ld32(desc));
    if (static_cast<int32_t>(g.ld32(desc)) >= 11)
        g.st32(obj, 10);
    g.st32(obj + 8, call(rdram, ctx, runtime, 0x202490u, {g.ld32(obj) * 4, 2}));
    int32_t i = 0;
    for (; i < static_cast<int32_t>(g.ld32(obj)); ++i)
        g.st32(g.ld32(obj + 8) + 4 * i, g.ld32(desc + 4 + 4 * i));
    if (i > 0)
        setReg(ctx, 5, desc + 4 + 4 * i); // a1 / a2 are left as the copy loop has them
    setReg(ctx, 6, static_cast<uint32_t>(i));
    ctx->f[0] = 1.0f;
    for (const uint32_t at : {0x18u, 0x1Cu, 0x20u, 0x24u, 0x2Cu, 0x30u, 0x14u, 0x38u, 0x40u, 0x34u, 0x3Cu, 0xCu})
        g.st32(obj + at, 0);
    g.stf(obj + 0x10, ctx->f[0]);
    g.st32(obj + 0x28, 1);
    const uint32_t marker = call(rdram, ctx, runtime, 0x257830u, {1});
    g.st32(obj + 0x44, marker);
    const uint32_t frameObj = call(rdram, ctx, runtime, 0x226248u); // a0 is still 1
    g.st32(obj + 0x4C, frameObj + 0x10);
    g.st32(obj + 0x48, frameObj);
    call(rdram, ctx, runtime, 0x226810u, {frameObj});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x44), g.ld32(obj + 0x48)});
    const uint32_t view = g.ld32(g.ld32(0x33870Cu) + 0xC);
    ctx->f[12] = 50.0f;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x17BAA8u, {g.ld32(0x33870Cu), g.ld32(obj + 0x44), view});
    g.st32(obj + 4, 0);
    for (uint32_t slot = 2; slot < 8; ++slot)
    {
        if (g.ld32(0x338448u + 4 * slot) == 0)
        {
            g.st32(0x338448u + 4 * slot, obj);
            g.st32(obj + 4, slot);
            break;
        }
    }
    g.st8(g.ld32(obj + 0x44) + 2, static_cast<uint8_t>(1u << (g.ld32(obj + 4) & 31)));
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(obj)); ++k)
        call(rdram, ctx, runtime, 0x25EC78u, {g.ld32(g.ld32(obj + 8) + 4 * k), (1u << (g.ld32(obj + 4) & 31)) | 1});
    ret(ctx, obj);
}
} // namespace fn_00140848

// ===== 0x140A28 GatherLights_140A28 (was 00140a28_GatherLights_140A28.cpp) =====
// 0x140A28 GatherLights_140A28(obj, pos): sums the point lights (the list at 0x338468, linked by +0xB4, on when +0xD0
// is
// set) that reach pos: inside a light's reach (+0x48, squared) its weight is (1 - distance / +0x44) * +0xB0, which
// scales its colour (+0xA0..+0xA8) into the sum and, times +0xAC, the direction from the light into the summed
// direction. With no light (or no direction) obj's light (+0x44) is turned off (+2 = 0). Otherwise the colour, each
// part
// up to 1, goes to it (SetRangeAllSame_257128 (0x257128)) with its +2 = 1 << +4, and obj's frame +0x4C is aimed down
// the direction (rows made from up (0, 1, 0), Vec3Normalize_24EA20 (0x24EA20)) and marked changed
// (LinkIntoList731084_2264B8 (0x2264B8)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00140a28 {
PS2X_DECOMP(0x140A28, GatherLights_140A28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), pos = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const uint32_t colour = frame.at(0), dir = frame.at(0x10), d = frame.at(0x20);
    const float one = 1.0f, zero = 0.0f;
    uint32_t light = g.ld32(0x338468u);
    uint32_t count = 0;
    g.st32(colour + 0xC, 0);
    for (uint32_t k = 0; k < 0xC; k += 4)
    {
        g.st32(colour + k, 0);
        g.st32(dir + k, 0);
    }
    for (; light != 0; light = g.ld32(light + 0xB4))
    {
        if (g.ld32(light + 0xD0) == 0)
            continue;
        const float dx = FPU_SUB_S(g.ldf(pos + 0), g.ldf(light + 0x4C));
        g.stf(d + 0, dx);
        const float dy = FPU_SUB_S(g.ldf(pos + 4), g.ldf(light + 0x50));
        g.stf(d + 4, dy);
        const float dz = FPU_SUB_S(g.ldf(pos + 8), g.ldf(light + 0x54));
        g.stf(d + 8, dz);
        ctx->f[12] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
        ctx->f[0] = g.ldf(light + 0x48);
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[12], ctx->f[0])))
            continue;
        float dist = FPU_SQRT_S(ctx->f[12]);
        if (!setCC(ctx, FPU_C_EQ_S(dist, dist)))
        {
            call(rdram, ctx, runtime, 0x26D4B8u); // sqrtf, for what sqrt.s gave as NaN
            dist = ctx->f[0];
        }
        const float weight = FPU_MUL_S(FPU_SUB_S(one, FPU_DIV_S(dist, g.ldf(light + 0x44))), g.ldf(light + 0xB0));
        const float pull = FPU_MUL_S(weight, g.ldf(light + 0xAC));
        for (uint32_t k = 0; k < 0xC; k += 4)
            g.stf(dir + k, FPU_ADD_S(g.ldf(dir + k), FPU_MUL_S(g.ldf(d + k), pull)));
        ++count;
        for (uint32_t k = 0; k < 0xC; k += 4)
        {
            ctx->f[0] = FPU_MUL_S(g.ldf(light + 0xA0 + k), weight);
            g.stf(colour + k, FPU_ADD_S(g.ldf(colour + k), ctx->f[0]));
        }
    }
    bool off = count == 0;
    if (!off)
    {
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        off = setCC(ctx, FPU_C_EQ_S(ctx->f[0], zero));
        ctx->f[0] = g.ldf(colour);
    }
    if (off)
    {
        const uint32_t lamp = g.ld32(obj + 0x44);
        g.st8(lamp + 2, 0);
        ret(ctx, lamp);
        return;
    }
    for (uint32_t k = 0; k < 0xC; k += 4)
    {
        ctx->f[0] = g.ldf(colour + k);
        if (setCC(ctx, FPU_C_LT_S(one, ctx->f[0])))
            g.stf(colour + k, one);
    }
    g.st8(g.ld32(obj + 0x44) + 2, static_cast<uint8_t>(1u << (g.ld32(obj + 4) & 31)));
    call(rdram, ctx, runtime, 0x257128u, {g.ld32(obj + 0x44), colour});
    uint32_t m = g.ld32(obj + 0x4C);
    g.stf(m + 0x10, zero);
    g.stf(g.ld32(obj + 0x4C) + 0x14, one);
    g.stf(g.ld32(obj + 0x4C) + 0x18, zero);
    m = g.ld32(obj + 0x4C);
    g.stu64(m + 0x20, g.ldu64(dir));
    g.st32(m + 0x28, g.ld32(dir + 8));
    // row 0 = up x at, then up = at x row 0, each part as the game works it out
    auto cross = [&](uint32_t out, uint32_t a, uint32_t b) {
        m = g.ld32(obj + 0x4C);
        const float ax = g.ldf(m + a), ay = g.ldf(m + a + 4), az = g.ldf(m + a + 8);
        const float bx = g.ldf(m + b), by = g.ldf(m + b + 4), bz = g.ldf(m + b + 8);
        g.stf(m + out + 0, FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by)));
        g.stf(m + out + 4, FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz)));
        g.stf(m + out + 8, FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx)));
    };
    cross(0, 0x10, 0x20);
    call(rdram, ctx, runtime, 0x24EA20u, {g.ld32(obj + 0x4C), g.ld32(obj + 0x4C)});
    cross(0x10, 0x20, 0);
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x48)});
    retVoid(ctx);
}
} // namespace fn_00140a28

// ===== 0x140D98 MakeGlowTexture_140D98 (was 00140d98_MakeGlowTexture_140D98.cpp) =====
// 0x140D98 MakeGlowTexture_140D98(): once (*0x33842C), a 32 x 32 texture (func_2286C0 (0x2286C0)(32, 32, 32,
// 0x504), locked with func_2287C8 (0x2287C8)) is filled with grey levels 255 * cos(pi * min(r, 1))^3, r the distance
// from
// the centre (1 at the edges, sqrtf as the game inlines it, with func_26D4B8 (0x26D4B8) for a NaN); then func_2282C0
// (0x2282C0) and *0x338430 = func_22AD40 (0x22AD40). Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00140d98 {
PS2X_DECOMP(0x140D98, MakeGlowTexture_140D98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t v0 = g.ld32(0x33842Cu);
    setReg(ctx, 3, 0x340000u);
    if (v0 != 0)
    {
        ret(ctx, v0);
        return;
    }
    const float step = 0.03125f, one = 1.0f, pi = asFloat(0x40490FD0u), full = 255.0f;
    const uint32_t texture = call(rdram, ctx, runtime, 0x2286C0u, {0x20, 0x20, 0x20, 0x504});
    g.st32(0x33842Cu, texture);
    uint32_t pixel = call(rdram, ctx, runtime, 0x2287C8u, {texture, 0, 1});
    for (int32_t row = 0; row < 0x20; ++row)
    {
        ctx->f[0] = FPU_MUL_S(FPU_CVT_S_W(row), step);
        ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[0]);
        ctx->f[0] = FPU_SUB_S(ctx->f[0], one);
        const float yy = FPU_MUL_S(ctx->f[0], ctx->f[0]);
        for (int32_t col = 0; col < 0x20; ++col, pixel += 4)
        {
            ctx->f[0] = FPU_MUL_S(FPU_CVT_S_W(col), step);
            ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[0]);
            ctx->f[0] = FPU_SUB_S(ctx->f[0], one);
            ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
            ctx->f[12] = FPU_ADD_S(ctx->f[0], yy);
            ctx->f[0] = FPU_SQRT_S(ctx->f[12]);
            if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[0])))
                call(rdram, ctx, runtime, 0x26D4B8u);
            if (setCC(ctx, FPU_C_OLT_S(one, ctx->f[0])))
                ctx->f[0] = one;
            ctx->f[12] = FPU_MUL_S(ctx->f[0], pi);
            call(rdram, ctx, runtime, 0x26C590u);
            ctx->f[1] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
            ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[0]);
            ctx->f[1] = FPU_MUL_S(ctx->f[1], full);
            const int32_t level = cvtWS(ctx->f[1]);
            ctx->f[0] = asFloat(static_cast<uint32_t>(level));
            for (const uint32_t at : {2u, 3u, 0u, 1u})
                g.st8(pixel + at, static_cast<uint8_t>(level));
        }
    }
    call(rdram, ctx, runtime, 0x2282C0u, {g.ld32(0x33842Cu)});
    v0 = call(rdram, ctx, runtime, 0x22AD40u, {g.ld32(0x33842Cu)});
    setReg(ctx, 3, 0x340000u);
    g.st32(0x338430u, v0);
    ret(ctx, v0);
}
} // namespace fn_00140d98

// ===== 0x140F40 Destroy_140F40 (was 00140f40_Destroy_140F40.cpp) =====
// 0x140F40 Destroy_140F40(obj, flags): a destructor: first a busy wait of obj->+0 empty loop turns (kept
// as in the game: it only burns time), then frees obj->+8 (func_2022E0 (0x2022E0)), clears slot obj->+4 of the table
// at 0x338448, func_17BAD0 (0x17BAD0)(the player object at *0x33870C, obj->+0x44), func_22B5A8 (0x22B5A8)(obj->+0x44,
// 0), func_226348 (0x226348)(obj->+0x48), func_2577D0 (0x2577D0)(obj->+0x44), and frees obj when flags & 1
#include "ps2x_decomp.h"
namespace fn_00140f40 {
PS2X_DECOMP(0x140F40, Destroy_140F40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    // the game's busy wait, kept as it is: obj->+0 turns of an empty loop (5 nops each);
    // volatile so the compiler keeps it
    const int32_t turns = static_cast<int32_t>(g.ld32(obj));
    for (volatile int32_t i = 0; i < turns; i = i + 1)
    {
    }
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 8)});
    g.st32(0x338448u + g.ld32(obj + 4) * 4, 0);
    call(rdram, ctx, runtime, 0x17BAD0u, {g.ld32(0x33870Cu), g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x44), 0});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x48)});
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x44)});
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00140f40

// ===== 0x140FF8 SetFloat2C_140FF8 (was 00140ff8_SetFloat2C_140FF8.cpp) =====
// 0x140FF8 SetFloat2C_140FF8(obj, f12): the float at +0x2C of the object = the float argument (f12).
#include "ps2x_decomp.h"
namespace fn_00140ff8 {
PS2X_DECOMP(0x140FF8, SetFloat2C_140FF8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x2C, farg(ctx, 0));
    retVoid(ctx);
}
} // namespace fn_00140ff8

// ===== 0x141000 SetField34ClearField3C (was 00141000_SetField34ClearField3C.cpp) =====
// 0x141000 SetField34ClearField3C(obj, value): obj+0x34 = value, obj+0x3C = 0.
#include "ps2x_decomp.h"
namespace fn_00141000 {
PS2X_DECOMP(0x141000, SetField34ClearField3C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x34, value);
    g.st32(obj + 0x3C, 0);
    retVoid(ctx);
}
} // namespace fn_00141000

// ===== 0x141010 AddIfFlag20_141010 (was 00141010_AddIfFlag20_141010.cpp) =====
// 0x141010 AddIfFlag20_141010(item, list): when item->+0x18 is set and has bit 0x20 in its +8, item goes into
// the next slot of list (a count at +0 and up to 10 slots from +4; the count goes up even when the slots are full);
// returns item
#include "ps2x_decomp.h"
namespace fn_00141010 {
PS2X_DECOMP(0x141010, AddIfFlag20_141010, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), list = arg(ctx, 1);
    const uint32_t part = g.ld32(item + 0x18);
    if (part != 0 && (g.ld32(part + 8) & 0x20) != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(list));
        if (n < 10)
            g.st32(list + 4 + 4 * n, item);
        g.st32(list, g.ld32(list) + 1);
    }
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_00141010

// ===== 0x141060 NewGroup_141060 (was 00141060_NewGroup_141060.cpp) =====
// 0x141060 NewGroup_141060(obj): collects up to 10 of obj's children with bit 0x20 (func_255168 (0x255168)(obj,
// AddIfFlag20_141010, &list)); when there are any, returns a new group (func_140848 (0x140848)(func_2023C0
// (0x2023C0)(0x54,
// 2), &list)) whose +0x40 is obj; else 0
#include "ps2x_decomp.h"
namespace fn_00141060 {
PS2X_DECOMP(0x141060, NewGroup_141060, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t list = frame.at(0); // +0 count, +4.. up to 10 children
    g.st32(list, 0);
    call(rdram, ctx, runtime, 0x255168u, {obj, 0x141010u, list});
    if (static_cast<int32_t>(g.ld32(list)) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x54, 2});
    const uint32_t group = call(rdram, ctx, runtime, 0x140848u, {mem, list});
    g.st32(group + 0x40, obj);
    retVoid(ctx);
}
} // namespace fn_00141060

// ===== 0x1410C0 QueueIfByte1Is1 (was 001410c0_QueueIfByte1Is1.cpp) =====
// 0x1410C0 QueueIfByte1Is1(obj): when byte +1 of obj is 1 and the count at 0x338428 is below 5 (signed), stores obj
// in the next 20-byte slot of 0x734FE0 and returns the new count; else returns 0 (count full) or that byte.
#include "ps2x_decomp.h"
namespace fn_001410c0 {
PS2X_DECOMP(0x1410C0, QueueIfByte1Is1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint8_t b = g.ld8(obj + 1);
    if (b != 1)
        return ret(ctx, b);
    const uint32_t n = g.ld32(0x338428u);
    if (!(static_cast<int32_t>(n) < 5))
        return ret(ctx, 0);
    g.st32(0x338428u, n + 1);
    g.st32(n * 20u + 0x734FE0u, obj);
    ret(ctx, n + 1);
}
} // namespace fn_001410c0

// ===== 0x141108 RemoveFromTable734FE0 (was 00141108_RemoveFromTable734FE0.cpp) =====
// 0x141108 RemoveFromTable734FE0(item): only when item->+1 (byte) is 1: removes the first entry for item from
// the table at 0x734FE0 (0x14 bytes each, the item at +0, compared as whole 64-bit registers; the count at 0x338428)
// by moving the ones after it down; returns 0 after a walk, else the byte or the count (0 or less)
#include "ps2x_decomp.h"
namespace fn_00141108 {
PS2X_DECOMP(0x141108, RemoveFromTable734FE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    const uint64_t item64 = reg64(ctx, 4);
    const uint8_t kind = g.ld8(item + 1);
    if (kind != 1)
    {
        ret(ctx, kind);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(0x338428u));
    if (count <= 0)
    {
        ret(ctx, static_cast<uint32_t>(count));
        return;
    }
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(0x338428u)); ++i)
    {
        if (sext(g.ld32(0x734FE0u + i * 0x14)) != item64)
            continue;
        const int32_t left = static_cast<int32_t>(g.ld32(0x338428u)) - 1;
        g.st32(0x338428u, static_cast<uint32_t>(left));
        for (int32_t k = i; k < left; ++k)
        {
            const uint32_t e = 0x734FE0u + k * 0x14;
            const uint64_t w0 = g.ldu64(e + 0x14), w1 = g.ldu64(e + 0x1C);
            const uint32_t w2 = g.ld32(e + 0x24);
            g.stu64(e + 0, w0);
            g.stu64(e + 8, w1);
            g.st32(e + 0x10, w2);
        }
        break;
    }
    ret(ctx, 0);
}
} // namespace fn_00141108

// ===== 0x1411D0 SetField38IfState1 (was 001411d0_SetField38IfState1.cpp) =====
// 0x1411D0 SetField38IfState1(obj, value): obj+0x38 = value when obj+0 is 1, else 0; returns 1.
#include "ps2x_decomp.h"
namespace fn_001411d0 {
PS2X_DECOMP(0x1411D0, SetField38IfState1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x38, g.ld32(obj) == 1 ? arg(ctx, 1) : 0);
    ret(ctx, 1);
}
} // namespace fn_001411d0

// ===== 0x1411F0 Construct_1411F0 (was 001411f0_Construct_1411F0.cpp) =====
// 0x1411F0 Construct_1411F0(obj): the base constructor func_13C168 (0x13C168)(obj), the vtables 0x690BD0 (+0x3C)
// and 0x690B88 (+0x34), func_1FEF98 (0x1FEF98) for +0xB8, +0xC0 and +0xC8, the defaults (5.0f, 25.0f, 1, the scales
// 1.0f, the matrix at +0x60 to identity-like 1.0f / 0.0f, +0x6C |= 0x20003), obj goes on the front of the list
// *0x338468
// (next at +0xB4, count *0x338470); the first one (*0x33846C) also listens with func_1FF260 (0x1FF260)(obj + 0x38,
// 0x6F8880, 0, 0x8000); returns obj
#include "ps2x_decomp.h"
namespace fn_001411f0 {
PS2X_DECOMP(0x1411F0, Construct_1411F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3C, 0x690BD0u);
    g.st32(obj + 0x34, 0x690B88u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC0});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xC8});
    ctx->f[1] = 1.0f;
    ctx->f[0] = 5.0f;
    ctx->f[2] = 25.0f;
    g.stf(obj + 0x44, ctx->f[0]);
    g.stf(obj + 0x48, ctx->f[2]);
    g.st32(obj + 0xD0, 1);
    g.stf(obj + 0xA0, 1.0f);
    g.stf(obj + 0xA4, 1.0f);
    g.stf(obj + 0xA8, 1.0f);
    g.st32(obj + 0xD4, 0);
    g.st32(obj + 0xD8, 0);
    g.st32(obj + 0xDC, 0);
    g.stf(obj + 0xAC, 1.0f);
    g.stf(obj + 0xB0, 1.0f);
    ctx->f[0] = 0.0f;
    const uint32_t m = obj + 0x60;
    g.stf(m + 0x28, 1.0f);
    g.stf(m + 0x14, 1.0f);
    g.stf(m + 0x00, 1.0f);
    g.stf(m + 0x10, 0.0f);
    g.stf(m + 0x08, 0.0f);
    g.stf(m + 0x04, 0.0f);
    g.stf(m + 0x24, 0.0f);
    g.stf(m + 0x20, 0.0f);
    g.stf(m + 0x18, 0.0f);
    g.stf(m + 0x34, 0.0f);
    g.stf(m + 0x38, 0.0f);
    g.stf(m + 0x30, 0.0f);
    g.st32(obj + 0x6C, g.ld32(obj + 0x6C) | 0x20003u);
    g.st32(obj + 0xB4, g.ld32(0x338468u));
    g.st32(0x338468u, obj);
    g.st32(0x338470u, g.ld32(0x338470u) + 1);
    setReg(ctx, 4, 0x340000u);
    setReg(ctx, 6, 0x340000u);
    if (g.ld32(0x33846Cu) == 0)
    {
        g.st32(0x33846Cu, obj);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    }
    ret(ctx, obj);
}
} // namespace fn_001411f0

// ===== 0x141328 Destruct_141328 (was 00141328_Destruct_141328.cpp) =====
// 0x141328 Destruct_141328(obj, x): the destructor body: the vtables 0x690BD0 (+0x3C) and 0x690B88 (+0x34) go
// back in, the list *0x338468 (next at +0xB4) is rebuilt without obj (in reverse order), the count *0x338470 goes UP
// by
// one (as the game has it), +0xB8/+0xC0/+0xC8 are taken off the listener list +0x38 (func_1FEC30 (0x1FEC30)) and
// freed
// (func_1FEB08 (0x1FEB08)); when obj is the first one (*0x33846C) that is cleared and 0x6F8880 taken off too; then
// func_1FEFB0 (0x1FEFB0)(id, 2) for +0xC8, +0xC0, +0xB8 and the base destructor func_13C210 (0x13C210)(obj, x)
#include "ps2x_decomp.h"
namespace fn_00141328 {
PS2X_DECOMP(0x141328, Destruct_141328, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690BD0u);
    g.st32(obj + 0x34, 0x690B88u);
    uint32_t node = g.ld32(0x338468u);
    g.st32(0x338468u, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0xB4);
        if (node != obj)
        {
            g.st32(node + 0xB4, g.ld32(0x338468u));
            g.st32(0x338468u, node);
        }
        node = next;
    }
    g.st32(0x338470u, g.ld32(0x338470u) + 1); // the game adds one here
    const uint32_t list = obj + 0x38;
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xC0});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xC8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xB8});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xC0});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xC8});
    if (g.ld32(0x33846Cu) == obj)
    {
        g.st32(0x33846Cu, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xC8, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xC0, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xB8, 2});
    call(rdram, ctx, runtime, 0x13C210u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_00141328

// ===== 0x141480 ReadRecords_141480 (was 00141480_ReadRecords_141480.cpp) =====
// 0x141480 ReadRecords_141480(obj, x): the base reader ReadRecords_13BF68 (0x13BF68), then two record walks
// (func_1FC700 (0x1FC700)(&cursor, x, key), func_1FC320 (0x1FC320)(&cursor, 1) to step). With the key at 0x701A68 the
// first record of kind 1 sets the point +0x4C..+0x54 from func_13C330 (0x13C330)(obj). With the key at 0x6B4850 the
// kinds
// (a jump table at 0x690B60) set: 0 +0x44, 1 +0xA0, 2 +0xA4, 3 +0xA8, 5 +0xD8 (floats), 4 +0xD4 and 6 +0xD0 (flags),
// 7 / 8 /
// 9 the references +0xB8 / +0xC0 / +0xC8 (func_1FF3D0 (0x1FF3D0)). Then +0x48 = +0x44 squared, +0xAC = +0xA0 + +0xA4
// +
// +0xA8, and the counter at 0x338470 goes up by one (returned).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00141480 {
PS2X_DECOMP(0x141480, ReadRecords_141480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 1)
        {
            const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {obj});
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(obj + 0x4C + i, g.ld32(pos + i));
            break;
        }
        g.st32(cursor, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, x, g.ld32(0x6B4850u)});
    while (g.ld32(g.ld32(cursor2)) != 0)
    {
        const uint32_t r = g.ld32(cursor2);
        switch (g.ld32(r + 4)) // the jump table at 0x690B60
        {
        case 0:
            g.stf(obj + 0x44, ctx->f[0] = g.ldf(r + 8));
            break;
        case 1:
            g.stf(obj + 0xA0, ctx->f[0] = g.ldf(r + 8));
            break;
        case 2:
            g.stf(obj + 0xA4, ctx->f[0] = g.ldf(r + 8));
            break;
        case 3:
            g.stf(obj + 0xA8, ctx->f[0] = g.ldf(r + 8));
            break;
        case 4:
            g.st32(obj + 0xD4, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        case 5:
            g.stf(obj + 0xD8, ctx->f[0] = g.ldf(r + 8));
            break;
        case 6:
            g.st32(obj + 0xD0, g.ld32(r + 8) != 0 ? 1u : 0u);
            break;
        case 7:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xB8, r + 8, 0});
            break;
        case 8:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xC0, r + 8, 0});
            break;
        case 9:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xC8, r + 8, 0});
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(cursor2);
        g.st32(cursor2, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
    }
    const float sum = FPU_ADD_S(FPU_ADD_S(g.ldf(obj + 0xA0), g.ldf(obj + 0xA4)), g.ldf(obj + 0xA8));
    ctx->f[0] = FPU_MUL_S(g.ldf(obj + 0x44), g.ldf(obj + 0x44));
    g.stf(obj + 0x48, ctx->f[0]);
    g.stf(obj + 0xAC, sum);
    const uint32_t count = g.ld32(0x338470u) + 1;
    g.st32(0x338470u, count);
    ret(ctx, count);
}
} // namespace fn_00141480

// ===== 0x1416D0 FileStatics_1416D0 (was 001416d0_FileStatics_1416D0.cpp) =====
// 0x1416D0 FileStatics_1416D0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4850 = func_1FC9A8 (0x1FC9A8)(0x690BF0) and the
// pool
// at 0x6B4858 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x690BF0, New1411F0_141748 (0x141748), 0xE0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_001416d0 {
PS2X_DECOMP(0x1416D0, FileStatics_1416D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4850u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690BF0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4858u, 0x690BF0u, 0x141748u, 0xE0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4858u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_001416d0

// ===== 0x141748 New1411F0_141748 (was 00141748_New1411F0_141748.cpp) =====
// 0x141748 New1411F0_141748(owner): allocates 0xE0 bytes (func_2023C0 (0x2023C0)(0xE0, 2)),
// constructs it with func_1411F0 (0x1411F0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00141748 {
PS2X_DECOMP(0x141748, New1411F0_141748, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xE0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x1411F0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00141748

// ===== 0x141790 HandleMessage_141790 (was 00141790_HandleMessage_141790.cpp) =====
// 0x141790 HandleMessage_141790(obj, msg): for the message at *0x6F8880 first func_141818 (0x141818)(obj,
// msg) with the float at msg->+4->+8; then by the id *msg: obj->+0xB8 -> +0xD0 = 1, obj->+0xC0 -> +0xD0 = 0,
// obj->+0xC8 -> +0xD0 flips between 0 and 1 (returns 1)
#include "ps2x_decomp.h"
namespace fn_00141790 {
PS2X_DECOMP(0x141790, HandleMessage_141790, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        call(rdram, ctx, runtime, 0x141818u, {obj, msg});
    }
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0xB8))
    {
        g.st32(obj + 0xD0, 1);
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0xC0));
    if (id == g.ld32(obj + 0xC0))
    {
        g.st32(obj + 0xD0, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(obj + 0xC8));
    if (id != g.ld32(obj + 0xC8))
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0xD0, g.ld32(obj + 0xD0) == 0 ? 1u : 0u);
    ret(ctx, 1);
}
} // namespace fn_00141790

// ===== 0x141818 SwingLights_141818 (was 00141818_SwingLights_141818.cpp) =====
// 0x141818 SwingLights_141818(f12): every light on the list *0x338468 (next +0xB4) with +0xD0 and +0xD4 set
// moves its phase +0xDC by +0xD8 * f12 (back to 0 past 200) and its level +0xB0 = (sin-like func_26C590
// (0x26C590)(phase *
// 3.19712) times func_26C590(phase * 3.31720) + 1) * 0.5. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00141818 {
PS2X_DECOMP(0x141818, SwingLights_141818, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float step = ctx->f[12];
    uint32_t node = g.ld32(0x338468u);
    if (node == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const float limit = 200.0f, rateA = asFloat(0x404C9D49u), rateB = asFloat(0x40544D01u);
    uint32_t v0 = 0;
    do
    {
        v0 = g.ld32(node + 0xD0);
        if (v0 != 0)
            v0 = g.ld32(node + 0xD4);
        if (v0 != 0)
        {
            ctx->f[0] = FPU_MUL_S(g.ldf(node + 0xD8), step);
            ctx->f[1] = FPU_ADD_S(g.ldf(node + 0xDC), ctx->f[0]);
            const bool wrap = setCC(ctx, FPU_C_OLT_S(limit, ctx->f[1]));
            g.stf(node + 0xDC, ctx->f[1]);
            if (wrap)
                g.st32(node + 0xDC, 0);
            ctx->f[12] = FPU_MUL_S(g.ldf(node + 0xDC), rateA);
            call(rdram, ctx, runtime, 0x26C590u);
            float level = ctx->f[0];
            ctx->f[12] = FPU_MUL_S(g.ldf(node + 0xDC), rateB);
            v0 = call(rdram, ctx, runtime, 0x26C590u);
            level = FPU_MUL_S(level, ctx->f[0]);
            level = FPU_ADD_S(level, 1.0f);
            level = FPU_MUL_S(level, 0.5f);
            g.stf(node + 0xB0, level);
        }
        node = g.ld32(node + 0xB4);
    } while (node != 0);
    ret(ctx, v0);
}
} // namespace fn_00141818

// ===== 0x141928 StaticConstructors_141928 (was 00141928_StaticConstructors_141928.cpp) =====
// 0x141928 StaticConstructors_141928(): runs the static constructors of one source file: func_1416D0 (0x1416D0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00141928 {
PS2X_DECOMP(0x141928, StaticConstructors_141928, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1416D0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00141928

// ===== 0x141948 StaticDestructors_141948 (was 00141948_StaticDestructors_141948.cpp) =====
// 0x141948 StaticDestructors_141948(): runs the static destructors of one source file: func_1416D0 (0x1416D0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00141948 {
PS2X_DECOMP(0x141948, StaticDestructors_141948, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1416D0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00141948

// ===== 0x141968 HandleMessage_141968 (was 00141968_HandleMessage_141968.cpp) =====
// 0x141968 HandleMessage_141968(obj, msg): the base handler func_140768 (0x140768)(obj, msg); the message
// obj->+0x6C carries a matrix (msg->+4, 64 bytes) that goes to obj->+0x40 + 0x10, is turned by func_24BCD0
// (0x24BCD0)(it,
// obj + 0x8C, 1) and is copied on to the frame +0x44->+4 (+0x10), which func_2264B8 (0x2264B8) updates; *0x6B46A0 and
// *0x6BF880 give func_141F80 (0x141F80)(obj); *0x6B4500 gives func_142048 (0x142048)(obj) when msg->+4->+0x2C is 0;
// *0x6B4508 gives func_141F80(obj) when +0x98 is set
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00141968 {
PS2X_DECOMP(0x141968, HandleMessage_141968, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x140768u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x6C))
    {
        const uint32_t from = g.ld32(msg + 4), model = g.ld32(obj + 0x40);
        for (uint32_t i = 0; i < 0x40; i += 8)
            g.stu64(model + 0x10 + i, g.ldu64(from + i));
        for (int k = 0; k < 4; ++k) // a3, t0-t2 still hold the last words copied
            setReg64(ctx, 7 + k, g.ldu64(from + 0x20 + 8 * k));
        call(rdram, ctx, runtime, 0x24BCD0u, {model + 0x10, obj + 0x8C, 1});
        const uint32_t frameObj = g.ld32(g.ld32(obj + 0x44) + 4), src = g.ld32(obj + 0x40);
        for (uint32_t i = 0; i < 0x40; i += 8)
            g.stu64(frameObj + 0x10 + i, g.ldu64(src + 0x10 + i));
        setReg(ctx, 5, src);
        for (int k = 0; k < 3; ++k) // a2, a3, t0 likewise
            setReg64(ctx, 6 + k, g.ldu64(src + 0x38 + 8 * k));
        (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {frameObj})), retVoid(ctx));
        return;
    }
    if (id == g.ld32(0x6B46A0u) || id == g.ld32(0x6BF880u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x141F80u, {obj})), retVoid(ctx));
        return;
    }
    if (id == g.ld32(0x6B4500u))
    {
        if (g.ld32(g.ld32(msg + 4) + 0x2C) != 0)
        {
            ret(ctx, g.ld32(msg + 4) /* v0 is left as msg->+4 */);
            return;
        }
        (static_cast<void>(call(rdram, ctx, runtime, 0x142048u, {obj})), retVoid(ctx));
        return;
    }
    if (id != g.ld32(0x6B4508u))
    {
        ret(ctx, 0x6B0000u); // the lui of the message's address
        return;
    }
    if (g.ld32(obj + 0x98) == 0)
    {
        ret(ctx, 0);
        return;
    }
    (static_cast<void>(call(rdram, ctx, runtime, 0x141F80u, {obj})), retVoid(ctx));
}
} // namespace fn_00141968

// ===== 0x141B50 ReadRecords_141B50 (was 00141b50_ReadRecords_141B50.cpp) =====
// 0x141B50 ReadRecords_141B50(obj, x): the base call func_140318 (0x140318)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B4860) finds x's records; for
// each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record
// of kind 0 gives func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x6C, r + 8, 0); one of kind 1 copies its 12
// bytes at +8 to +0x74 and from there to +0x8C
#include "ps2x_decomp.h"
namespace fn_00141b50 {
PS2X_DECOMP(0x141B50, ReadRecords_141B50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x140318u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4860u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 0)
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x6C, r + 8, 0});
            else if (kind == 1)
            {
                g.stu64(obj + 0x74, g.ldu64(r + 8));
                g.st32(obj + 0x7C, g.ld32(r + 0x10));
                g.stu64(obj + 0x8C, g.ldu64(obj + 0x74));
                g.st32(obj + 0x94, g.ld32(obj + 0x7C));
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_00141b50

// ===== 0x141C40 FileStatics_141C40 (was 00141c40_FileStatics_141C40.cpp) =====
// 0x141C40 FileStatics_141C40(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6B4860 = func_1FC9A8 (0x1FC9A8)(0x690CE0) and the
// pool
// at 0x6B4868 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x690CE0, New141D00_141CB8 (0x141CB8), 0xA0));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00141c40 {
PS2X_DECOMP(0x141C40, FileStatics_141C40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6B4860u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x690CE0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6B4868u, 0x690CE0u, 0x141CB8u, 0xA0});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6B4868u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00141c40

// ===== 0x141CB8 New141D00_141CB8 (was 00141cb8_New141D00_141CB8.cpp) =====
// 0x141CB8 New141D00_141CB8(owner): allocates 0xA0 bytes (func_2023C0 (0x2023C0)(0xA0, 2)),
// constructs it with func_141D00 (0x141D00)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00141cb8 {
PS2X_DECOMP(0x141CB8, New141D00_141CB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xA0, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x141D00u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00141cb8

// ===== 0x141D00 Construct_141D00 (was 00141d00_Construct_141D00.cpp) =====
// 0x141D00 Construct_141D00(obj): a constructor: the base constructor func_140110 (0x140110)(obj), vtables
// +0x3C = 0x690AB8 and +0x34 = 0x690AD8, the members at +0x54, +0x5C, +0x64 set up (func_1FEF98 (0x1FEF98)), then
// vtables 0x690C70 / 0x690C90, the member at +0x6C, +0x98 = +0x9C = 0, the messages 0x6B46A0, 0x6BF880, 0x6B4500,
// 0x6B4508 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)), +0x80 = +0x84 = 0 and +0x88 = 0.1f;
// returns obj
#include "ps2x_decomp.h"
namespace fn_00141d00 {
PS2X_DECOMP(0x141D00, Construct_141D00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x140110u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x690AB8u);
    g.st32(o + 0x34, 0x690AD8u);
    for (const uint32_t at : {0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEF98u, {o + at});
    g.st32(o + 0x3C, 0x690C70u);
    g.st32(o + 0x34, 0x690C90u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x6C});
    g.st32(o + 0x98, 0);
    g.st32(o + 0x9C, 0);
    for (const uint32_t msg : {0x6B46A0u, 0x6BF880u, 0x6B4500u, 0x6B4508u})
        call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, msg, 0, 0x8000});
    ctx->f[0] = 0.1f;
    g.st32(o + 0x80, 0);
    g.stf(o + 0x88, 0.1f);
    g.st32(o + 0x84, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_00141d00

// ===== 0x141E08 Destroy_141E08 (was 00141e08_Destroy_141E08.cpp) =====
// 0x141E08 Destroy_141E08(obj, flags): a destructor: vtables +0x3C = 0x690C70 and +0x34 = 0x690C90,
// func_1FEC30 (0x1FEC30)(obj + 0x38, message) for the messages 0x6BF880, 0x6B46A0, 0x6B4500, 0x6B4508 and the member
// +0x6C, func_1FEB08 (0x1FEB08) and the member destructor func_1FEFB0 (0x1FEFB0)(.., 2) on +0x6C, then the base
// destructor func_140688 (0x140688)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_00141e08 {
PS2X_DECOMP(0x141E08, Destroy_141E08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690C70u);
    g.st32(obj + 0x34, 0x690C90u);
    for (const uint32_t msg : {0x6BF880u, 0x6B46A0u, 0x6B4500u, 0x6B4508u, obj + 0x6C})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, msg});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x6C});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x6C, 2});
    call(rdram, ctx, runtime, 0x140688u, {obj, flags});
    retVoid(ctx);
}
} // namespace fn_00141e08

// ===== 0x141ED0 Enter_141ED0 (was 00141ed0_Enter_141ED0.cpp) =====
// 0x141ED0 Enter_141ED0(obj): func_1401E0 (0x1401E0)(obj); unless *0x338474 or *0x338478 is set: +0x9C =
// 1 and method 0x40 of obj's vtable at +0x34 with (0); then for the message obj->+0x54 == *0x6B46F8 the sound
// {*0x6B4708, 0} on the stack is stopped with func_1FF460 (0x1FF460) unless the handle is the "none" handle
// *0x701A70 or its word +0 is 0
#include "ps2x_decomp.h"
namespace fn_00141ed0 {
PS2X_DECOMP(0x141ED0, Enter_141ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x1401E0u, {obj});
    const bool busy = g.ld32(0x338474u) != 0 || g.ld32(0x338478u) != 0;
    if (!busy)
    {
        g.st32(obj + 0x9C, 1);
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
        const uint32_t method = g.ld32(vtable + 0x44);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0});
    }
    setReg(ctx, 2, 0x6B0000u);
    if (g.ld32(obj + 0x54) != g.ld32(0x6B46F8u))
    {
        retVoid(ctx);
        return;
    }
    const uint32_t handle = g.ld32(0x6B4708u);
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
} // namespace fn_00141ed0

// ===== 0x141F80 Refresh_141F80 (was 00141f80_Refresh_141F80.cpp) =====
// 0x141F80 Refresh_141F80(obj): when func_1D8030 (0x1D8030)()->+0x14 is set: +0x4C = 1 << func_127010
// (0x127010)(it), and its low byte goes to byte 2 of obj->+0x44 when +0x50 is set; when +0x98 is set the 12 bytes at
// +0x74 are copied to +0x8C and +0x98 = 0; then unless *0x338474 or *0x338478 is set: +0x9C = 1 and method 0x40 of
// obj's vtable at +0x34 with 0
#include "ps2x_decomp.h"
namespace fn_00141f80 {
PS2X_DECOMP(0x141F80, Refresh_141F80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t s = g.ld32(r + 0x14);
    if (s != 0)
    {
        const uint32_t k = call(rdram, ctx, runtime, 0x127010u, {s});
        g.st32(obj + 0x4C, 1u << (k & 31));
        if (g.ld32(obj + 0x50) != 0)
        {
            setReg(ctx, 2, g.ld8(obj + 0x4C));
            g.st8(g.ld32(obj + 0x44) + 2, g.ld8(obj + 0x4C));
        }
    }
    if (g.ld32(obj + 0x98) != 0)
    {
        g.stu64(obj + 0x8C, g.ldu64(obj + 0x74));
        g.st32(obj + 0x94, g.ld32(obj + 0x7C));
        g.st32(obj + 0x98, 0);
    }
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(0x338474u) != 0 || g.ld32(0x338478u) != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x9C, 1);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, method);
    setReg(ctx, 3, vtable);
    call(rdram, ctx, runtime, method, {obj + delta, 0});
    retVoid(ctx);
}
} // namespace fn_00141f80

// ===== 0x142048 Start_142048 (was 00142048_Start_142048.cpp) =====
// 0x142048 Start_142048(obj): once (obj->+0x98 set to 1): copies the 12 bytes at +0x80 to +0x8C, +0x4C =
// 0xFC and that byte into byte 2 of obj->+0x44, then method 0x40 of obj's vtable at +0x34 with (obj->+0x50, the
// vtable, obj)
#include "ps2x_decomp.h"
namespace fn_00142048 {
PS2X_DECOMP(0x142048, Start_142048, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t started = g.ld32(obj + 0x98);
    setReg(ctx, 2, started);
    if (started != 0)
    {
        retVoid(ctx);
        return;
    }
    g.st32(obj + 0x98, 1);
    g.stu64(obj + 0x8C, g.ldu64(obj + 0x80));
    g.st32(obj + 0x94, g.ld32(obj + 0x88));
    g.st32(obj + 0x4C, 0xFC);
    g.st8(g.ld32(obj + 0x44) + 2, g.ld8(obj + 0x4C));
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
    const uint32_t method = g.ld32(vtable + 0x44);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, g.ld32(obj + 0x50), vtable, obj});
    retVoid(ctx);
}
} // namespace fn_00142048

// ===== 0x1420B8 Call1402D0Mode9C (was 001420b8_Call1402D0Mode9C.cpp) =====
// 0x1420B8 Call1402D0Mode9C(obj, mode): 0x1402D0(obj, 0) when obj->+0x9C is set, else 0x1402D0(obj, mode);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_001420b8 {
PS2X_DECOMP(0x1420B8, Call1402D0Mode9C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x9C) != 0)
        setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x1402D0u); // obj (a0) as it came
    retVoid(ctx);
}
} // namespace fn_001420b8

// ===== 0x1420F0 StaticConstructors_1420F0 (was 001420f0_StaticConstructors_1420F0.cpp) =====
// 0x1420F0 StaticConstructors_1420F0(): runs the static constructors of one source file: func_141C40 (0x141C40)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001420f0 {
PS2X_DECOMP(0x1420F0, StaticConstructors_1420F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x141C40u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001420f0

// ===== 0x142110 StaticDestructors_142110 (was 00142110_StaticDestructors_142110.cpp) =====
// 0x142110 StaticDestructors_142110(): runs the static destructors of one source file: func_141C40 (0x141C40)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_00142110 {
PS2X_DECOMP(0x142110, StaticDestructors_142110, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x141C40u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_00142110

// ===== 0x142130 Construct_142130 (was 00142130_Construct_142130.cpp) =====
// 0x142130 Construct_142130(obj): builds the shadow/spot-light camera object. After the base (Construct_13C168
// (0x13C168)) it takes its vtables (0x690F60 / 0x690F80 / 0x690F48), clears four refs (+0x48..+0x60, ClearRef_1FEF98
// (0x1FEF98)) and sets +0x38 from 0x6F8880 (Call1FECD8IfNot701A70_1FF260 (0x1FF260)). It makes a spot light (+0x114)
// and
// an ambient light (+0x118) (LightCreate257830_257830 (0x257830)), a camera (+0x11C, CreateObject225270_225270
// (0x225270)) and two frames (+0x120 / +0x124, NewImageObject_226248 (0x226248), RwFrameSetIdentity_226810
// (0x226810)),
// joins them (RwObjectHasFrameSetFrame_22B5A8 (0x22B5A8)), sets the camera up (parallel projection, near clip +0x180
// =
// +0x17C = 0.25 but at least 0.1, far clip 200, the raster at 0x33848C) and the spot (cone 1 radian, radius 200),
// turns
// both lights off, and adds them to the world of the scene at 0x33870C (AttachToCAtGp7A08_25E440 (0x25E440),
// AddChild_25E7F8 (0x25E7F8); +0x108 = 1 when the scene has a 2nd world). The state words are cleared, +0x68 zeroed
// (0x80 bytes), and the four 256-entry tables at 0x6B48C0 (255 - i), 0x6B49C0 (i as 5:6:5 bits), 0x6B4DC0 (i in all
// four bytes) and 0x6B51C0 (grey i, alpha 0x80) filled. Last obj takes the first id (+0x10C) no other object in the
// list at 0x33847C has and is put at the list's head (+0xEC). Returns obj.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00142130 {
PS2X_DECOMP(0x142130, Construct_142130, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C168u, {obj});
    g.st32(obj + 0x3C, 0x690F60u);
    g.st32(obj + 0x34, 0x690F80u);
    g.st32(obj + 0x44, 0x690F48u);
    setReg(ctx, 5, 0x690F80u);
    for (uint32_t ref : {0x48u, 0x50u, 0x58u, 0x60u})
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + ref});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    g.st32(obj + 0x100, 0);
    g.st32(obj + 0x114, call(rdram, ctx, runtime, 0x257830u, {0x82}));
    g.st32(obj + 0x118, call(rdram, ctx, runtime, 0x257830u, {2}));
    g.st32(obj + 0x11C, call(rdram, ctx, runtime, 0x225270u));
    ctx->f[0] = asFloat(0x3E800000u); // 0.25
    g.stf(obj + 0x17C, ctx->f[0]);
    g.st32(obj + 0x120, call(rdram, ctx, runtime, 0x226248u));
    g.st32(obj + 0x124, call(rdram, ctx, runtime, 0x226248u));
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(obj + 0x124)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x114), g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x11C), g.ld32(obj + 0x124)});
    call(rdram, ctx, runtime, 0x2250D8u, {g.ld32(obj + 0x11C), 1});
    const float nearest = asFloat(0x3DCCCCCDu); // 0.1
    g.stf(obj + 0x180, g.ldf(obj + 0x17C));
    if (setCC(ctx, FPU_C_LT_S(g.ldf(obj + 0x17C), nearest)))
        g.stf(obj + 0x180, nearest);
    const float range = 200.0f, one = 1.0f;
    ctx->f[12] = g.ldf(obj + 0x180);
    call(rdram, ctx, runtime, 0x224EF0u, {g.ld32(obj + 0x11C)});
    ctx->f[12] = range;
    call(rdram, ctx, runtime, 0x224F30u, {g.ld32(obj + 0x11C)});
    call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t camera = g.ld32(obj + 0x11C);
    g.st32(camera + 0x60, g.ld32(0x33848Cu));
    g.st32(obj + 0x128, g.ld32(obj + 0x120) + 0x10);
    g.st32(obj + 0x12C, g.ld32(obj + 0x124) + 0x10);
    g.st8(g.ld32(obj + 0x114) + 2, 0);
    g.st8(g.ld32(obj + 0x118) + 2, 0);
    setReg(ctx, 5, camera);
    ctx->f[12] = one;
    call(rdram, ctx, runtime, 0x257550u, {g.ld32(obj + 0x114)});
    ctx->f[12] = range;
    call(rdram, ctx, runtime, 0x2570E8u, {g.ld32(obj + 0x114)});
    ctx->f[0] = 45.0f;
    g.stf(obj + 0x170, ctx->f[0]);
    g.stf(obj + 0x174, asFloat(0x3F490FDAu)); // pi / 4
    g.stf(obj + 0x178, one);
    g.st32(obj + 0x184, 0);
    g.st32(obj + 0x1C4, 1);
    const uint32_t world = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x58);
    g.st32(obj + 0xF4, world);
    const uint32_t second = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x5C);
    g.st32(obj + 0xF0, second);
    if (second == 0)
    {
        g.st32(obj + 0xF0, world);
        g.st32(obj + 0x108, 0);
    }
    else
    {
        g.st32(obj + 0x108, 1);
    }
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x25E440u, {g.ld32(obj + 0xF0), g.ld32(obj + 0x11C)});
    call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(obj + 0xF4), g.ld32(obj + 0x114)});
    if (g.ld32(obj + 0x108) != 0)
        call(rdram, ctx, runtime, 0x25E7F8u, {g.ld32(obj + 0xF0), g.ld32(obj + 0x118)});
    for (uint32_t o : {0x1ACu, 0x1B0u, 0x1B4u, 0x1B8u, 0x1BCu, 0x1C0u, 0xE8u, 0x18Cu, 0x190u, 0x1A0u, 0x1A4u})
        g.st32(obj + o, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x68, 0, 0x80});
    for (uint32_t i = 0; i < 0x100; ++i)
    {
        const uint32_t pair = i << 8 | i, all = i << 24 | i << 16 | i << 8 | i;
        const uint32_t rgb565 = (pair & 0x1F) << 3 | (pair << 5 & 0xFC00) | ((pair >> 11) & 0x1F) << 19;
        g.st32(0x6B4DC0u + 4 * i, all);
        g.st32(0x6B49C0u + 4 * i, rgb565);
        const uint32_t grey = 0x6B51C0u + 4 * i;
        g.st8(grey + 0, static_cast<uint8_t>(all));
        g.st8(grey + 1, static_cast<uint8_t>(all));
        g.st8(grey + 2, static_cast<uint8_t>(all));
        g.st8(grey + 3, 0x80);
        g.st8(0x6B48C0u + i, static_cast<uint8_t>(~i));
    }
    // the first id no other object in the list has
    g.st32(obj + 0x10C, 0);
    for (;;)
    {
        bool unique = true;
        const uint32_t id = g.ld32(obj + 0x10C);
        for (uint32_t other = g.ld32(0x33847Cu); other != 0; other = g.ld32(other + 0xEC))
            if (g.ld32(other + 0x10C) == id)
                unique = false;
        if (unique)
            break;
        g.st32(obj + 0x10C, id + 1);
    }
    g.st32(obj + 0xEC, g.ld32(0x33847Cu));
    g.st32(0x33847Cu, obj);
    ret(ctx, obj);
}
} // namespace fn_00142130

// ===== 0x1424B0 Destruct_1424B0 (was 001424b0_Destruct_1424B0.cpp) =====
// 0x1424B0 Destruct_1424B0(obj, flags): the type words +0x3C = 0x690F60, +0x34 = 0x690F80, +0x44 = 0x690F48;
// the message 0x6F8880 and the handles +0x48, +0x50, +0x58, +0x60 are taken off the list +0x38 (func_1FEC30
// (0x1FEC30)) and the handles reset (func_1FEB08 (0x1FEB08)); the lights and frames are let go (func_25E898
// (0x25E898)(+0xF4, +0x114), func_25E488 (0x25E488)(+0xF0, +0x11C), func_17BA00 (0x17BA00)(*0x33870C, +0xE8),
// func_25E898(+0xF0, +0x118) when +0x108 is set, func_22B5A8 (0x22B5A8)(+0x114 / +0x11C, 0), func_255FC0
// (0x255FC0)(+0xE8,
// 0) and func_2554D0 (0x2554D0) when +0xE8 is set, func_226348 (0x226348)(+0x120 / +0x124), func_2577D0
// (0x2577D0)(+0x114
// / +0x118), func_225210 (0x225210)(+0x11C)); +0x11C = +0x104 = 0; obj leaves the list *0x33847C (linked by +0xEC,
// which
// is rebuilt in reverse order); the handles get func_1FEFB0 (0x1FEFB0)(h, 2) last to first and func_13C210 (0x13C210)
// (obj, flags) finishes; returns what that returns
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_001424b0 {
PS2X_DECOMP(0x1424B0, Destruct_1424B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690F60u);
    g.st32(obj + 0x34, 0x690F80u);
    g.st32(obj + 0x44, 0x690F48u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    for (const uint32_t h : {0x48u, 0x50u, 0x58u, 0x60u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + h});
    for (const uint32_t h : {0x48u, 0x50u, 0x58u, 0x60u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + h});
    call(rdram, ctx, runtime, 0x25E898u, {g.ld32(obj + 0xF4), g.ld32(obj + 0x114)});
    call(rdram, ctx, runtime, 0x25E488u, {g.ld32(obj + 0xF0), g.ld32(obj + 0x11C)});
    call(rdram, ctx, runtime, 0x17BA00u, {g.ld32(0x33870Cu), g.ld32(obj + 0xE8)});
    if (g.ld32(obj + 0x108) != 0)
        call(rdram, ctx, runtime, 0x25E898u, {g.ld32(obj + 0xF0), g.ld32(obj + 0x118)});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x114), 0});
    call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x11C), 0});
    if (g.ld32(obj + 0xE8) != 0)
    {
        call(rdram, ctx, runtime, 0x255FC0u, {g.ld32(obj + 0xE8), 0});
        call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj + 0xE8)});
    }
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x120)});
    call(rdram, ctx, runtime, 0x226348u, {g.ld32(obj + 0x124)});
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x114)});
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x118)});
    call(rdram, ctx, runtime, 0x225210u, {g.ld32(obj + 0x11C)});
    g.st32(obj + 0x11C, 0);
    g.st32(obj + 0x104, 0);
    uint32_t node = g.ld32(0x33847Cu);
    g.st32(0x33847Cu, 0);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node + 0xEC);
        if (node != obj)
        {
            g.st32(node + 0xEC, g.ld32(0x33847Cu));
            g.st32(0x33847Cu, node);
        }
        node = next;
    }
    for (const uint32_t h : {0x60u, 0x58u, 0x50u, 0x48u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + h, 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x13C210u, {obj, flags})), retVoid(ctx));
}
} // namespace fn_001424b0

// ===== 0x1426C8 OnEvent1426C8 (was 001426c8_OnEvent1426C8.cpp) =====
// 0x1426C8 OnEvent1426C8(obj, ev): after DoNothing_13C2F0 (0x13C2F0), by the event id ev->+0: the global
// event 0x6F8880 hands (ev->+4)->+8 to DoNothing_146878 (0x146878); obj->+0x48 copies the 0x40-byte matrix at ev->+4
// to (obj->+0x40)->+0x10 and from there to obj->+0x128 and obj->+0x12C, moves the second one back by obj->+0x17C
// along its z axis, relinks obj->+0x120 and obj->+0x124 (LinkIntoList731084 (0x2264B8)) and clears obj->+0xF8;
// obj->+0x50 / +0x58 / +0x60 turn the flag obj->+0x100 on (UpdateFlag100 (0x1467D0)), off (ResetField114
// (0x146850)) or over; returns the game's leftover value

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001426c8 {
PS2X_DECOMP(0x1426C8, OnEvent1426C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0), ev = arg(ctx, 1);
    // 0x20 bytes, read in full before any is written (as the game's four 64-bit loads and stores)
    auto copy20 = [&](uint32_t dst, uint32_t src) {
        uint64_t w[4];
        for (uint32_t i = 0; i < 4; ++i)
            w[i] = g.ldu64(src + i * 8);
        for (uint32_t i = 0; i < 4; ++i)
            g.stu64(dst + i * 8, w[i]);
    };
    auto copy40 = [&](uint32_t dst, uint32_t src) {
        copy20(dst, src);
        copy20(dst + 0x20, src + 0x20);
    };
    auto withObj = [&](uint32_t fn) {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, fn);
    };
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(ev);
    if (id == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(ev + 4) + 8);
        withObj(0x146878u);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x48))
    {
        const uint32_t src = g.ld32(ev + 4), mtx = g.ld32(obj + 0x40) + 0x10;
        copy40(mtx, src);
        copy40(g.ld32(obj + 0x128), mtx);
        copy40(g.ld32(obj + 0x12C), mtx);
        for (uint32_t k = 0; k < 12; k += 4)
        {
            const float back = FPU_NEG_S(g.ldf(obj + 0x17C));
            const uint32_t m = g.ld32(obj + 0x12C);
            g.stf(m + 0x30 + k, FPU_ADD_S(g.ldf(m + 0x30 + k), FPU_MUL_S(g.ldf(m + 0x20 + k), back)));
        }
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x120)});
        call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x124)});
        if (g.ld32(obj + 0xF8) != 0)
            g.st32(obj + 0xF8, 0);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x50))
    {
        const uint32_t flag = g.ld32(obj + 0x100);
        if (flag == 1)
        {
            ret(ctx, flag);
            return;
        }
        g.st32(obj + 0x100, 1);
        withObj(0x1467D0u);
        retVoid(ctx);
        return;
    }
    if (id == g.ld32(obj + 0x58))
    {
        const uint32_t flag = g.ld32(obj + 0x100);
        if (flag == 0)
        {
            ret(ctx, flag);
            return;
        }
        g.st32(obj + 0x100, 0);
        withObj(0x146850u);
        retVoid(ctx);
        return;
    }
    const uint32_t toggle = g.ld32(obj + 0x60);
    if (id != toggle)
    {
        ret(ctx, toggle);
        return;
    }
    if (g.ld32(obj + 0x100) != 0)
    {
        g.st32(obj + 0x100, 0);
        withObj(0x146850u);
    }
    else
    {
        g.st32(obj + 0x100, 1);
        withObj(0x1467D0u);
    }
    retVoid(ctx);
}
} // namespace fn_001426c8
