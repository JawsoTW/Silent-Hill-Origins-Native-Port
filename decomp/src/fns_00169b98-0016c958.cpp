// Hand-written game functions 0x169B98 to 0x16C958 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x169B98 ReadRecords_169B98
//   0x169CB0 FileStatics_169CB0
//   0x169D28 New169D70_169D28
//   0x169D70 Construct_169D70
//   0x169DE0 Destruct_169DE0
//   0x169EB8 HandleMessage_169EB8
//   0x169F28 CallVarArgsStub16A060Ex_169F28
//   0x169F60 Step_169F60
//   0x169FB8 Stop_169FB8
//   0x16A060 VarArgsStub16A060
//   0x16A098 StaticConstructors_16A098
//   0x16A0B8 StaticDestructors_16A0B8
//   0x16A0D8 ReadRecords_16A0D8
//   0x16A1E8 FileStatics_16A1E8
//   0x16A260 New16A2A8_16A260
//   0x16A2A8 Construct_16A2A8
//   0x16A2F8 Destruct_16A2F8
//   0x16A380 HandleMessage_16A380
//   0x16A470 DoNothing_16A470
//   0x16A480 DestroyStatics_16A480
//   0x16A4A0 StaticDestructors_16A4A0
//   0x16A4C0 ReadRecords_16A4C0
//   0x16A5A0 FileStatics_16A5A0
//   0x16A618 New16A660_16A618
//   0x16A660 Construct_16A660
//   0x16A6C8 Destruct_16A6C8
//   0x16A778 HandleMessage_16A778
//   0x16A880 StaticConstructors_16A880
//   0x16A8A0 StaticDestructors_16A8A0
//   0x16A8C0 HandleMessage_16A8C0
//   0x16AB30 ReadRecords_16AB30
//   0x16AC68 FileStatics_16AC68
//   0x16ACE0 New16AD28_16ACE0
//   0x16AD28 Construct_16AD28
//   0x16ADA0 Destruct_16ADA0
//   0x16AEE0 StaticConstructors_16AEE0
//   0x16AF00 StaticDestructors_16AF00
//   0x16AF20 HandleMessage_16AF20
//   0x16B170 ReadRecords_16B170
//   0x16B298 FileStatics_16B298
//   0x16B310 New16B358_16B310
//   0x16B358 Construct_16B358
//   0x16B3B0 Destruct_16B3B0
//   0x16B478 StaticConstructors_16B478
//   0x16B498 StaticDestructors_16B498
//   0x16B4B8 HandleMessage_16B4B8
//   0x16B658 ReadRecords_16B658
//   0x16B7F0 Stop_16B7F0
//   0x16B900 FileStatics_16B900
//   0x16B978 New16B9C0_16B978
//   0x16B9C0 Construct_16B9C0
//   0x16BA58 Destruct_16BA58
//   0x16BB70 SetFade_16BB70
//   0x16BC10 Update_16BC10
//   0x16BC90 Reset_16BC90
//   0x16BCE8 PollFlags74
//   0x16BD58 StaticConstructors_16BD58
//   0x16BD78 StaticDestructors_16BD78
//   0x16BD98 HandleMessage_16BD98
//   0x16BEA0 ReadRecords_16BEA0
//   0x16BF88 FileStatics_16BF88
//   0x16C008 Create_16C008
//   0x16C050 Construct_16C050
//   0x16C0A8 Destruct_16C0A8
//   0x16C140 StaticConstructors_16C140
//   0x16C160 StaticDestructors_16C160
//   0x16C180 HandleMessage_16C180
//   0x16C3D8 ReadRecords_16C3D8
//   0x16C6D8 FileStatics_16C6D8
//   0x16C750 Create_16C750
//   0x16C798 DoNothing_16C798
//   0x16C7A0 Construct_16C7A0
//   0x16C810 Destruct_16C810
//   0x16C938 StaticConstructors_16C938
//   0x16C958 StaticDestructors_16C958

// ===== 0x169B98 ReadRecords_169B98 (was 00169b98_ReadRecords_169B98.cpp) =====
// 0x169B98 ReadRecords_169B98(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF628)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6943C0): type 0 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, data, 0), 1
// Call1FEB08Then1FE690 (0x1FF380)(obj + 0x4C, data, 0), 2 AssignRef1FECD8(obj + 0x38, obj + 0x54, data, 0), 3 / 4
// copy the first word of the data to obj+0x5C / obj+0x64. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_00169b98 {
PS2X_DECOMP(0x169B98, ReadRecords_169B98, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF628u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0}); break;
        case 1: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, record + 8, 0}); break;
        case 2: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x54, record + 8, 0}); break;
        case 3: g.st32(obj + 0x5C, g.ld32(record + 8)); break;
        case 4: g.st32(obj + 0x64, g.ld32(record + 8)); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_00169b98

// ===== 0x169CB0 FileStatics_169CB0 (was 00169cb0_FileStatics_169CB0.cpp) =====
// 0x169CB0 FileStatics_169CB0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF628 = func_1FC9A8 (0x1FC9A8)(0x6944B0) and the
// pool
// at 0x6BF630 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6944B0, New169D70_169D28 (0x169D28), 0x6C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_00169cb0 {
PS2X_DECOMP(0x169CB0, FileStatics_169CB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF628u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6944B0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF630u, 0x6944B0u, 0x169D28u, 0x6C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF630u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00169cb0

// ===== 0x169D28 New169D70_169D28 (was 00169d28_New169D70_169D28.cpp) =====
// 0x169D28 New169D70_169D28(owner): allocates 0x6C bytes (func_2023C0 (0x2023C0)(0x6C, 2)),
// constructs it with func_169D70 (0x169D70)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_00169d28 {
PS2X_DECOMP(0x169D28, New169D70_169D28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x169D70u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_00169d28

// ===== 0x169D70 Construct_169D70 (was 00169d70_Construct_169D70.cpp) =====
// 0x169D70 Construct_169D70(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x694490 and
// +0x34 = 0x694448, the refs at +0x44, +0x4C, +0x54 cleared (ClearRef (0x1FEF98)), +0x5C = 2, +0x68 = 1,
// +0x60 = +0x64 = 0; returns obj
#include "ps2x_decomp.h"
namespace fn_00169d70 {
PS2X_DECOMP(0x169D70, Construct_169D70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694490u);
    g.st32(obj + 0x34, 0x694448u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x54});
    g.st32(obj + 0x5C, 2);
    g.st32(obj + 0x68, 1);
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x64, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00169d70

// ===== 0x169DE0 Destruct_169DE0 (was 00169de0_Destruct_169DE0.cpp) =====
// 0x169DE0 Destruct_169DE0(obj, flags): puts back the vtables 0x694490 (+0x3C) and 0x694448 (+0x34), releases the
// links +0x44, +0x4C and +0x54 (ReleaseRef (0x1FEC30)(obj + 0x38, link) for +0x44 and +0x54, func_1FEB08 (0x1FEB08)
// for all three), destroys them from the back (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)) and ends in Destroy_13C210
// (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_00169de0 {
PS2X_DECOMP(0x169DE0, Destruct_169DE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x70);
    const uint32_t links = obj + 0x38, a = obj + 0x44, b = obj + 0x4C, c = obj + 0x54;
    g.st32(obj + 0x3C, 0x694490u);
    g.st32(obj + 0x34, 0x694448u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, a});
    call(rdram, ctx, runtime, 0x1FEB08u, {a});
    call(rdram, ctx, runtime, 0x1FEB08u, {b});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, c});
    call(rdram, ctx, runtime, 0x1FEB08u, {c});
    for (const uint32_t ref : {c, b, a})
        call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_00169de0

// ===== 0x169EB8 HandleMessage_169EB8 (was 00169eb8_HandleMessage_169EB8.cpp) =====
// 0x169EB8 HandleMessage_169EB8(obj, msg): the base class (func_13C2F0 (0x13C2F0)(obj, msg)); then when msg->+0 is
// obj->+0x44 and obj->+0x68 is set, Step_169F60 (0x169F60)(obj); when it is obj->+0x54, func_169F28 (0x169F28)(obj)
#include "ps2x_decomp.h"
namespace fn_00169eb8 {
PS2X_DECOMP(0x169EB8, HandleMessage_169EB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint64_t id = sext(g.ld32(msg));
    if (id == sext(g.ld32(obj + 0x44)))
    {
        setReg(ctx, 2, g.ld32(obj + 0x68));
        if (g.ld32(obj + 0x68) != 0)
            call(rdram, ctx, runtime, 0x169F60u, {obj});
    }
    else
    {
        setReg(ctx, 2, g.ld32(obj + 0x54));
        if (id == sext(g.ld32(obj + 0x54)))
            call(rdram, ctx, runtime, 0x169F28u, {obj});
    }
    retVoid(ctx);
}
} // namespace fn_00169eb8

// ===== 0x169F28 CallVarArgsStub16A060Ex_169F28 (was 00169f28_CallVarArgsStub16A060Ex_169F28.cpp) =====
// 0x169F28 CallVarArgsStub16A060Ex_169F28(obj): obj->+0x68 = 1, then obj->+0x60 = 0, then VarArgsStub16A060
// (0x16A060)(0x6943D8, 0, a2 as it came, a3 as it came, t0 as it came, t1 as it came, t2 as it came, t3 as it came);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00169f28 {
PS2X_DECOMP(0x169F28, CallVarArgsStub16A060Ex_169F28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x68, 1);
    g.st32(obj + 0x60, 0);
    call(rdram, ctx, runtime, 0x16A060u, {0x6943D8u, 0});
    retVoid(ctx);
}
} // namespace fn_00169f28

// ===== 0x169F60 Step_169F60 (was 00169f60_Step_169F60.cpp) =====
// 0x169F60 Step_169F60(obj): func_16A060 (0x16A060)(0x6943F0, 0, obj->+0x60, obj->+0x5C); then counts +0x60
// up, and when it reaches +0x5C calls func_169FB8 (0x169FB8)(obj)
#include "ps2x_decomp.h"
namespace fn_00169f60 {
PS2X_DECOMP(0x169F60, Step_169F60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x16A060u, {0x6943F0u, 0, g.ld32(obj + 0x60), g.ld32(obj + 0x5C)});
    const uint32_t n = g.ld32(obj + 0x60) + 1;
    g.st32(obj + 0x60, n);
    setReg(ctx, 2, n);
    if (!(n < g.ld32(obj + 0x5C)))
        call(rdram, ctx, runtime, 0x169FB8u, {obj});
    retVoid(ctx);
}
} // namespace fn_00169f60

// ===== 0x169FB8 Stop_169FB8 (was 00169fb8_Stop_169FB8.cpp) =====
// 0x169FB8 Stop_169FB8(obj): logs VarArgsStub16A060 (0x16A060)(0x694410, 0); when obj->+0x52 (int16) > 0 it stops
// the sound handle obj->+0x4C (func_1FF460 (0x1FF460)(&{handle, 0}); not the "none" handle 0x701A70 or when
// handle->+0 is 0) and logs VarArgsStub1691F0 (0x1691F0)(4, 0x694430, 0, handle ? handle->+0x14 : 0); then +0x60 = 0
// (and +0x68 = 0 when +0x64 is set)
#include "ps2x_decomp.h"
namespace fn_00169fb8 {
PS2X_DECOMP(0x169FB8, Stop_169FB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x16A060u, {0x694410u, 0});
    if (static_cast<int16_t>(g.ld16(obj + 0x52)) > 0)
    {
        const uint32_t handle = g.ld32(obj + 0x4C);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        {
            g.st32(frame.at(0), handle);
            g.st32(frame.at(4), 0);
            call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
        }
        const uint32_t now = g.ld32(obj + 0x4C);
        call(rdram, ctx, runtime, 0x1691F0u, {4, 0x694430u, 0, now != 0 ? g.ld32(now + 0x14) : 0u});
    }
    const uint32_t flag = g.ld32(obj + 0x64);
    if (flag != 0)
        g.st32(obj + 0x68, 0);
    g.st32(obj + 0x60, 0);
    ret(ctx, flag);
}
} // namespace fn_00169fb8

// ===== 0x16A060 VarArgsStub16A060 (was 0016a060_VarArgsStub16A060.cpp) =====
// 0x16A060 VarArgsStub16A060(a, ...): an empty varargs function: stores a1-t3 and f12/f14/f16/f18 to its frame as gcc
// does, and returns.
#include "ps2x_decomp.h"
namespace fn_0016a060 {
PS2X_DECOMP(0x16A060, VarArgsStub16A060, ps2x_decomp::Leaf)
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
} // namespace fn_0016a060

// ===== 0x16A098 StaticConstructors_16A098 (was 0016a098_StaticConstructors_16A098.cpp) =====
// 0x16A098 StaticConstructors_16A098(): runs the static constructors of one source file: func_169CB0 (0x169CB0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016a098 {
PS2X_DECOMP(0x16A098, StaticConstructors_16A098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x169CB0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016a098

// ===== 0x16A0B8 StaticDestructors_16A0B8 (was 0016a0b8_StaticDestructors_16A0B8.cpp) =====
// 0x16A0B8 StaticDestructors_16A0B8(): runs the static destructors of one source file: func_169CB0 (0x169CB0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016a0b8 {
PS2X_DECOMP(0x16A0B8, StaticDestructors_16A0B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x169CB0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016a0b8

// ===== 0x16A0D8 ReadRecords_16A0D8 (was 0016a0d8_ReadRecords_16A0D8.cpp) =====
// 0x16A0D8 ReadRecords_16A0D8(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF638)) and walks its records {size, type, data...} until a
// size of 0: type 0 is copied (DuplicateString (0x206D58)(its data, 0)) to obj+0x44, type 1 sets obj+0x48 = (its
// first word != 0), type 2 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x4C, its data, 0), type 3 sets
// obj+0x54 = (its first word != 0). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016a0d8 {
PS2X_DECOMP(0x16A0D8, ReadRecords_16A0D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF638u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 1)
            g.st32(obj + 0x48, g.ld32(record + 8) != 0 ? 1u : 0u);
        else if (type == 0)
        {
            // a2 is left as it was
            setReg(ctx, 4, record + 8);
            setReg(ctx, 5, 0);
            g.st32(obj + 0x44, call(rdram, ctx, runtime, 0x206D58u));
        }
        else
        {
            setReg(ctx, 6, record + 8);
            if (type == 2)
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, record + 8, 0});
            else if (type == 3)
                g.st32(obj + 0x54, g.ld32(record + 8) != 0 ? 1u : 0u);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016a0d8

// ===== 0x16A1E8 FileStatics_16A1E8 (was 0016a1e8_FileStatics_16A1E8.cpp) =====
// 0x16A1E8 FileStatics_16A1E8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF638 = func_1FC9A8 (0x1FC9A8)(0x6945A0) and the
// pool
// at 0x6BF640 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6945A0, New16A2A8_16A260 (0x16A260), 0x58));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016a1e8 {
PS2X_DECOMP(0x16A1E8, FileStatics_16A1E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF638u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6945A0u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF640u, 0x6945A0u, 0x16A260u, 0x58});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF640u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016a1e8

// ===== 0x16A260 New16A2A8_16A260 (was 0016a260_New16A2A8_16A260.cpp) =====
// 0x16A260 New16A2A8_16A260(owner): allocates 0x58 bytes (func_2023C0 (0x2023C0)(0x58, 2)),
// constructs it with func_16A2A8 (0x16A2A8)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016a260 {
PS2X_DECOMP(0x16A260, New16A2A8_16A260, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x58, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16A2A8u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016a260

// ===== 0x16A2A8 Construct_16A2A8 (was 0016a2a8_Construct_16A2A8.cpp) =====
// 0x16A2A8 Construct_16A2A8(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x694538 and +0x34 = 0x694558, the members at +0x4C set up (func_1FEF98 (0x1FEF98)); +0x44, +0x54 =
// 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0016a2a8 {
PS2X_DECOMP(0x16A2A8, Construct_16A2A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x694538u);
    g.st32(o + 0x34, 0x694558u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    g.st32(o + 0x44, 0);
    g.st32(o + 0x54, 0);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016a2a8

// ===== 0x16A2F8 Destruct_16A2F8 (was 0016a2f8_Destruct_16A2F8.cpp) =====
// 0x16A2F8 Destruct_16A2F8(obj, flags): vtables +0x3C = 0x694538 and +0x34 = 0x694558; frees obj->+0x44 (func_2022E0
// (0x2022E0)); func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x4C); func_1FEB08 (0x1FEB08)(obj + 0x4C); DeletingDtor_1FEFB0
// (0x1FEFB0)(obj + 0x4C, 2); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0016a2f8 {
PS2X_DECOMP(0x16A2F8, Destruct_16A2F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t member = obj + 0x4C;
    g.st32(obj + 0x3C, 0x694538u);
    g.st32(obj + 0x34, 0x694558u);
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, member});
    call(rdram, ctx, runtime, 0x1FEB08u, {member});
    call(rdram, ctx, runtime, 0x1FEFB0u, {member, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016a2f8

// ===== 0x16A380 HandleMessage_16A380 (was 0016a380_HandleMessage_16A380.cpp) =====
// 0x16A380 HandleMessage_16A380(obj, msg): after DoNothing_13C2F0 (0x13C2F0)(obj, msg), a message for obj's id +0x4C
// is logged (VarArgsStub1691F0 (0x1691F0)(2, 0x6944E8, 0, its name +0x14 or 0)); an obj with +0x54 set then goes to
// DoNothing_16A470 (0x16A470)(obj); otherwise the entry named by the word 0x3386BC in the set FindOrCreate_6B4144
// (0x1F48D0)() (FindOrAddByName (0x1F4F58)(set, name, 1)) gets Call1F5080Mode1Ref (0x1F4BB8)(entry, +0x44, +0x48),
// and it logs VarArgsStub1691F0(1, 0x694508, 0, +0x44, +0x48 ? 0x694528 : 0x694530).
#include "ps2x_decomp.h"
namespace fn_0016a380 {
PS2X_DECOMP(0x16A380, HandleMessage_16A380, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (const uint32_t mine = g.ld32(obj + 0x4C); id != mine)
        return ret(ctx, mine);
    setReg(ctx, 7, id != 0 ? g.ld32(id + 0x14) : 0u);
    setReg(ctx, 4, 2);
    setReg(ctx, 5, 0x6944E8u);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x1691F0u);
    if (g.ld32(obj + 0x54) != 0)
    {
        setReg64(ctx, 4, objWhole);
        call(rdram, ctx, runtime, 0x16A470u);
        return retVoid(ctx);
    }
    const uint32_t value = g.ld32(obj + 0x44), name = g.ld32(0x3386BCu);
    call(rdram, ctx, runtime, 0x1F48D0u);
    if (const uint64_t set = reg64(ctx, 2); set != 0)
    {
        setReg64(ctx, 4, set);
        setReg(ctx, 5, name);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x1F4F58u);
        if (const uint64_t entry = reg64(ctx, 2); entry != 0)
        {
            setReg64(ctx, 4, entry);
            setReg(ctx, 5, value);
            setReg(ctx, 6, g.ld32(obj + 0x48));
            call(rdram, ctx, runtime, 0x1F4BB8u);
        }
    }
    call(rdram, ctx, runtime, 0x1691F0u,
         {1, 0x694508u, 0, g.ld32(obj + 0x44), g.ld32(obj + 0x48) != 0 ? 0x694528u : 0x694530u});
    retVoid(ctx);
}
} // namespace fn_0016a380

// ===== 0x16A470 DoNothing_16A470 (was 0016a470_DoNothing_16A470.cpp) =====
// 0x16A470 DoNothing_16A470(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0016a470 {
PS2X_DECOMP(0x16A470, DoNothing_16A470, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0016a470

// ===== 0x16A480 DestroyStatics_16A480 (was 0016a480_DestroyStatics_16A480.cpp) =====
// 0x16A480 DestroyStatics_16A480(): the file's static destructor (called from the .dtors list): FileStatics_16A1E8(1, 0xFFFF), the
// "destroy, all priorities" call of the file's statics function.
#include "ps2x_decomp.h"
namespace fn_0016a480 {
PS2X_DECOMP(0x16A480, DestroyStatics_16A480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0xFFFFu);
    call(rdram, ctx, runtime, 0x16A1E8u, {}); // FileStatics_16A1E8(1, 0xFFFF)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0016a480

// ===== 0x16A4A0 StaticDestructors_16A4A0 (was 0016a4a0_StaticDestructors_16A4A0.cpp) =====
// 0x16A4A0 StaticDestructors_16A4A0(): runs the static destructors of one source file: func_16A1E8 (0x16A1E8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016a4a0 {
PS2X_DECOMP(0x16A4A0, StaticDestructors_16A4A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16A1E8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016a4a0

// ===== 0x16A4C0 ReadRecords_16A4C0 (was 0016a4c0_ReadRecords_16A4C0.cpp) =====
// 0x16A4C0 ReadRecords_16A4C0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF648)) and walks its records {size, type, data...} until a
// size of 0: type 0 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, its data, 0); the float data of type
// 1 and 2 goes to obj+0x4C and +0x50. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016a4c0 {
PS2X_DECOMP(0x16A4C0, ReadRecords_16A4C0, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF648u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 1 || type == 2)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + (type == 1 ? 0x4C : 0x50), ctx->f[0]);
        }
        else if (type == 0)
        {
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016a4c0

// ===== 0x16A5A0 FileStatics_16A5A0 (was 0016a5a0_FileStatics_16A5A0.cpp) =====
// 0x16A5A0 FileStatics_16A5A0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF648 = func_1FC9A8 (0x1FC9A8)(0x694618) and the
// pool
// at 0x6BF650 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694618, New16A660_16A618 (0x16A618), 0x58));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016a5a0 {
PS2X_DECOMP(0x16A5A0, FileStatics_16A5A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF648u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694618u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF650u, 0x694618u, 0x16A618u, 0x58});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF650u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016a5a0

// ===== 0x16A618 New16A660_16A618 (was 0016a618_New16A660_16A618.cpp) =====
// 0x16A618 New16A660_16A618(owner): allocates 0x58 bytes (func_2023C0 (0x2023C0)(0x58, 2)),
// constructs it with func_16A660 (0x16A660)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016a618 {
PS2X_DECOMP(0x16A618, New16A660_16A618, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x58, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16A660u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016a618

// ===== 0x16A660 Construct_16A660 (was 0016a660_Construct_16A660.cpp) =====
// 0x16A660 Construct_16A660(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6945F8 and +0x34 = 0x6945B0, the members at +0x44 set up (func_1FEF98 (0x1FEF98)); +0x54 = 0;
// +0x4C = 4.0f; +0x50 = 2.0f; returns obj
#include "ps2x_decomp.h"
namespace fn_0016a660 {
PS2X_DECOMP(0x16A660, Construct_16A660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6945F8u);
    g.st32(o + 0x34, 0x6945B0u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    ctx->f[1] = 4.0f;
    ctx->f[0] = 2.0f;
    g.st32(o + 0x54, 0);
    g.st32(o + 0x4C, 0x40800000u); // 4.0f
    g.st32(o + 0x50, 0x40000000u); // 2.0f
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016a660

// ===== 0x16A6C8 Destruct_16A6C8 (was 0016a6c8_Destruct_16A6C8.cpp) =====
// 0x16A6C8 Destruct_16A6C8(obj, flags): vtables +0x3C = 0x6945F8 and +0x34 = 0x6945B0; releases the slot +0x54
// (DtorSlotOwner (0x1EF2D8)(it, 3), +0x54 = 0) when set; func_1FEC30 (0x1FEC30)(obj + 0x38, obj + 0x44),
// func_1FEB08 (0x1FEB08)(obj + 0x44), leaves the per-frame list (func_1FEC30(obj + 0x38, 0x6F8880)), destroys the
// member +0x44 (DeletingDtor (0x1FEFB0)(obj + 0x44, 2)); then the base func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0016a6c8 {
PS2X_DECOMP(0x16A6C8, Destruct_16A6C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x6945F8u);
    const uint32_t slot = g.ld32(obj + 0x54);
    g.st32(obj + 0x34, 0x6945B0u);
    if (slot != 0)
    {
        call(rdram, ctx, runtime, 0x1EF2D8u, {slot, 3});
        g.st32(obj + 0x54, 0);
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016a6c8

// ===== 0x16A778 HandleMessage_16A778 (was 0016a778_HandleMessage_16A778.cpp) =====
// 0x16A778 HandleMessage_16A778(obj, msg): msg = {id, data}. The id +0x44 (re)starts the effect: unregisters +0x38
// (ReleaseRef 0x1FEC30), makes one (New18_1EECF8 0x1EF340) into +0x54, attaches it to GetPart40 (0x13C330)(obj)
// (Call226760Field4 0x1EF3A0), sets its +0x10 to obj+0x4C (SetFloat10_1EF3C0 0x1EF3C0) and +0x14 to 1 / obj+0x50
// (SetFloat14_1EF3C8 0x1EF3C8) and registers for 0x6F8880 (Call1FECD8IfNot701A70 0x1FF260). The id at 0x6F8880 advances
// it by data->+8 (Advance0C_1EF368 0x1EF368); when that returns 0 it is deleted (DtorSlotOwner (0x1EF2D8) with 3) and
// unregistered.

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016a778 {
PS2X_DECOMP(0x16A778, HandleMessage_16A778, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, msg);
    setReg(ctx, 5, obj + 0x44);
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38});
        const uint32_t effect = call(rdram, ctx, runtime, 0x1EF340u);
        g.st32(obj + 0x54, effect);
        if (effect == 0)
            return retVoid(ctx);
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {obj});
        call(rdram, ctx, runtime, 0x1EF3A0u, {g.ld32(obj + 0x54), part});
        ctx->f[12] = g.ldf(obj + 0x4C);
        call(rdram, ctx, runtime, 0x1EF3C0u, {g.ld32(obj + 0x54)});
        ctx->f[0] = 1.0f;
        ctx->f[12] = div_s(1.0f, g.ldf(obj + 0x50));
        call(rdram, ctx, runtime, 0x1EF3C8u, {g.ld32(obj + 0x54)});
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000u});
        return retVoid(ctx);
    }
    setReg(ctx, 3, 0x700000u);
    const uint32_t step = g.ld32(0x6F8880u);
    if (id != step)
        return ret(ctx, step);
    const uint32_t data = g.ld32(msg + 4);
    ctx->f[12] = g.ldf(data + 8);
    const uint32_t effect = g.ld32(obj + 0x54);
    if (effect == 0)
        return ret(ctx, data);
    setReg(ctx, 2, data);
    setReg(ctx, 4, effect);
    if (call(rdram, ctx, runtime, 0x1EF368u) != 0)
        return retVoid(ctx);
    if (const uint32_t again = g.ld32(obj + 0x54); again != 0)
        call(rdram, ctx, runtime, 0x1EF2D8u, {again, 3});
    g.st32(obj + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    retVoid(ctx);
}
} // namespace fn_0016a778

// ===== 0x16A880 StaticConstructors_16A880 (was 0016a880_StaticConstructors_16A880.cpp) =====
// 0x16A880 StaticConstructors_16A880(): runs the static constructors of one source file: func_16A5A0 (0x16A5A0)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016a880 {
PS2X_DECOMP(0x16A880, StaticConstructors_16A880, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16A5A0u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016a880

// ===== 0x16A8A0 StaticDestructors_16A8A0 (was 0016a8a0_StaticDestructors_16A8A0.cpp) =====
// 0x16A8A0 StaticDestructors_16A8A0(): runs the static destructors of one source file: func_16A5A0 (0x16A5A0)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016a8a0 {
PS2X_DECOMP(0x16A8A0, StaticDestructors_16A8A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16A5A0u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016a8a0

// ===== 0x16A8C0 HandleMessage_16A8C0 (was 0016a8c0_HandleMessage_16A8C0.cpp) =====
// 0x16A8C0 HandleMessage_16A8C0(obj, msg): by the message id *msg:
// - obj+0x44: with float 9 at least 1 (GetFloat6BF9A0 (0x17E428)) and the count obj+0x74 (unsigned) not above floats
//   0 + 2 + 1, selects option B (SetFloat6BF9A0 (0x17E440): 0xB = 1, 0xA = 0, 0xC = 0) and reads the ref obj+0x5C,
//   else option A (0xA = 1, 0xB = 0, 0xC = 0) and the ref obj+0x54;
// - obj+0x4C: option C (0xC = 1, 0xA = 0, 0xB = 0) and the ref obj+0x64 (NotifyAndRelease (0x1FF460) on a live one);
// - obj+0x6C: sets obj+0x78 and adds the refs 0x6F8880 / 0x6F8898 to obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260));
// - 0x6F8880 / 0x6F8898: func_1B0930 (0x1B0930)(the word 0x339168, 0xA, 0, 0, 1), clears obj+0x78 and drops both refs.
// Returns the last callee's answer or the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016a8c0 {
PS2X_DECOMP(0x16A8C0, HandleMessage_16A8C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    const auto getFloat = [&](uint32_t k) {
        call(rdram, ctx, runtime, 0x17E428u, {k});
        return ctx->f[0];
    };
    // one option on (1.0) and the other two off
    const auto choose = [&](uint32_t on, uint32_t off1, uint32_t off2) {
        ctx->f[12] = 1.0f;
        call(rdram, ctx, runtime, 0x17E440u, {on});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x17E440u, {off1});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x17E440u, {off2});
    };
    uint32_t ref;
    if (id == g.ld32(obj + 0x44))
    {
        const float level = getFloat(9);
        const float a = getFloat(0);
        const float b = getFloat(2);
        const float c = getFloat(1);
        // PS2RECOMP-QUIRK: add.s / cvt.s.w / c.le.s go through the recompiler's FPU helpers.
        const float sum = add_s(add_s(a, b), c);
        bool optionB = false;
        if (le_s(1.0f, level))
        {
            // the count as an unsigned int: halved (keeping the low bit) and doubled back when the top bit is set
            const uint32_t count = g.ld32(obj + 0x74);
            float n;
            if (int32_t(count) >= 0)
                n = cvtsw(int32_t(count));
            else
            {
                const float half = cvtsw(int32_t((count >> 1) | (count & 1)));
                n = add_s(half, half);
            }
            optionB = le_s(n, sum);
        }
        if (optionB)
        {
            choose(0xB, 0xA, 0xC);
            ref = g.ld32(obj + 0x5C);
        }
        else
        {
            choose(0xA, 0xB, 0xC);
            ref = g.ld32(obj + 0x54);
        }
    }
    else if (id == g.ld32(obj + 0x4C))
    {
        choose(0xC, 0xA, 0xB);
        ref = g.ld32(obj + 0x64);
    }
    else if (id == g.ld32(obj + 0x6C))
    {
        g.st32(obj + 0x78, 1);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8898u, 0, 0x8000})), retVoid(ctx));
    }
    else
    {
        if (id != g.ld32(0x6F8880u))
        {
            const uint32_t second = g.ld32(0x6F8898u);
            if (id != second)
                return ret(ctx, second);
        }
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0xA, 0, 0, 1});
        g.st32(obj + 0x78, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8898u})), retVoid(ctx));
    }

    if (ref == g.ld32(0x701A70u))
        return ret(ctx, 0x700000u); // the lui left in v0
    if (g.ld32(ref) == 0)
        return ret(ctx, 0);
    const uint32_t pair = frame.at(0);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {pair})), retVoid(ctx));
}
} // namespace fn_0016a8c0

// ===== 0x16AB30 ReadRecords_16AB30 (was 0016ab30_ReadRecords_16AB30.cpp) =====
// 0x16AB30 ReadRecords_16AB30(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF658)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x694650): types 0 / 1 / 6 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44 / +0x4C / +0x6C,
// data, 0), 2-4 Call1FEB08Then1FE690 (0x1FF380)(obj + 0x54 / +0x5C / +0x64, data, 0), 5 copies the word to obj+0x74.
// Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0
// without records).
#include "ps2x_decomp.h"
namespace fn_0016ab30 {
PS2X_DECOMP(0x16AB30, ReadRecords_16AB30, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF658u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0}); break;
        case 1: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, record + 8, 0}); break;
        case 2: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x54, record + 8, 0}); break;
        case 3: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x5C, record + 8, 0}); break;
        case 4: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x64, record + 8, 0}); break;
        case 5: g.st32(obj + 0x74, g.ld32(record + 8)); break;
        case 6: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x6C, record + 8, 0}); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016ab30

// ===== 0x16AC68 FileStatics_16AC68 (was 0016ac68_FileStatics_16AC68.cpp) =====
// 0x16AC68 FileStatics_16AC68(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF658 = func_1FC9A8 (0x1FC9A8)(0x6946D8) and the
// pool
// at 0x6BF660 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x6946D8, New16AD28_16ACE0 (0x16ACE0), 0x7C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016ac68 {
PS2X_DECOMP(0x16AC68, FileStatics_16AC68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF658u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x6946D8u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF660u, 0x6946D8u, 0x16ACE0u, 0x7C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF660u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016ac68

// ===== 0x16ACE0 New16AD28_16ACE0 (was 0016ace0_New16AD28_16ACE0.cpp) =====
// 0x16ACE0 New16AD28_16ACE0(owner): allocates 0x7C bytes (func_2023C0 (0x2023C0)(0x7C, 2)),
// constructs it with func_16AD28 (0x16AD28)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016ace0 {
PS2X_DECOMP(0x16ACE0, New16AD28_16ACE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x7C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16AD28u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016ace0

// ===== 0x16AD28 Construct_16AD28 (was 0016ad28_Construct_16AD28.cpp) =====
// 0x16AD28 Construct_16AD28(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x6946B8 and
// +0x34 = 0x694670, the refs at +0x44 +0x4C +0x54 +0x5C +0x64 +0x6C cleared (ClearRef (0x1FEF98)), +0x74 = +0x78 =
// 0; returns obj
#include "ps2x_decomp.h"
namespace fn_0016ad28 {
PS2X_DECOMP(0x16AD28, Construct_16AD28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x6946B8u);
    g.st32(obj + 0x34, 0x694670u);
    for (uint32_t ref = 0x44; ref <= 0x6C; ref += 8)
        call(rdram, ctx, runtime, 0x1FEF98u, {obj + ref});
    g.st32(obj + 0x74, 0);
    g.st32(obj + 0x78, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0016ad28

// ===== 0x16ADA0 Destruct_16ADA0 (was 0016ada0_Destruct_16ADA0.cpp) =====
// 0x16ADA0 Destruct_16ADA0(obj, flags): vtables 0x6946B8 (+0x3C) / 0x694670 (+0x34); unregisters +0x44, +0x4C and
// +0x6C from the list +0x38 (ReleaseRef 0x1FEC30), clears the refs +0x44..+0x6C (func_1FEB08 0x1FEB08), deletes them
// (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0016ada0 {
PS2X_DECOMP(0x16ADA0, Destruct_16ADA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    const uint32_t list = obj + 0x38;
    setReg(ctx, 2, 0x6946B8u);
    setReg(ctx, 3, 0x694670u);
    g.st32(obj + 0x3C, 0x6946B8u);
    g.st32(obj + 0x34, 0x694670u);
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x4C});
    for (uint32_t off : {0x4Cu, 0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + off});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x6C});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x6C});
    for (uint32_t off : {0x6Cu, 0x64u, 0x5Cu, 0x54u, 0x4Cu, 0x44u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016ada0

// ===== 0x16AEE0 StaticConstructors_16AEE0 (was 0016aee0_StaticConstructors_16AEE0.cpp) =====
// 0x16AEE0 StaticConstructors_16AEE0(): runs the static constructors of one source file: func_16AC68 (0x16AC68)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016aee0 {
PS2X_DECOMP(0x16AEE0, StaticConstructors_16AEE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16AC68u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016aee0

// ===== 0x16AF00 StaticDestructors_16AF00 (was 0016af00_StaticDestructors_16AF00.cpp) =====
// 0x16AF00 StaticDestructors_16AF00(): runs the static destructors of one source file: func_16AC68 (0x16AC68)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016af00 {
PS2X_DECOMP(0x16AF00, StaticDestructors_16AF00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16AC68u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016af00

// ===== 0x16AF20 HandleMessage_16AF20 (was 0016af20_HandleMessage_16AF20.cpp) =====
// 0x16AF20 HandleMessage_16AF20(obj, msg): for the id in obj+0x44 it swaps that ref for the refs 0x6F8880 and 0x6F8898
// (ReleaseRef (0x1FEC30) / Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, ref, 0, 0x8000)), sets obj+0x60 and either adds
// obj+0x54 to the list in 0x33870C (AddEntry_17B168 (0x17B168), when obj+0x68 is set) or drives the player in
// 0x6B4120 by the mode obj+0x58: modes 0 / 1 start it (func_1EFC50 (0x1EFC50)(player, mode == 0, 0, 0, 1) when obj+0x54
// is 0, else func_1EFD78 (0x1EFD78)(player, mode == 0, 0, 1); f12 = 1 / obj+0x5C), mode 2 stops it (ResetState1C
// (0x1EFC08) / ResetSend6BF8C0 (0x1EFB90)). For the id in 0x6F8898 or 0x6F8880, once HasNonZero10_6B4120 (0x1EF8E0)
// answers 0, it drops both refs and reads the ref obj+0x4C (NotifyAndRelease (0x1FF460) on a live one). Returns the
// last callee's answer or the value left in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016af20 {
PS2X_DECOMP(0x16AF20, HandleMessage_16AF20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id); // a1 = the id, as HasNonZero10_6B4120 sees it
    const uint32_t refs = obj + 0x38;
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {refs, obj + 0x44});
        call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8880u, 0, 0x8000});
        call(rdram, ctx, runtime, 0x1FF260u, {refs, 0x6F8898u, 0, 0x8000});
        const uint32_t queued = g.ld32(obj + 0x68);
        g.st32(obj + 0x60, 1);
        if (queued != 0)
            return (static_cast<void>(call(rdram, ctx, runtime, 0x17B168u, {g.ld32(0x33870Cu), obj + 0x54})), retVoid(ctx));

        const bool second = g.ld32(obj + 0x54) != 0;
        const int32_t mode = int32_t(g.ld32(obj + 0x58));
        if (mode == 2)
            return (static_cast<void>(call(rdram, ctx, runtime, second ? 0x1EFB90u : 0x1EFC08u, {g.ld32(0x6B4120u)})), retVoid(ctx));
        if (mode > 2)
            return ret(ctx, 2);
        if (mode < 0)
            return ret(ctx, 1);
        // PS2RECOMP-QUIRK: div.s goes through the recompiler's FPU helpers.
        ctx->f[0] = 1.0f;
        ctx->f[12] = div_s(1.0f, g.ldf(obj + 0x5C));
        const uint32_t player = g.ld32(0x6B4120u);
        const uint32_t first = mode == 0 ? 1 : 0;
        if (second)
            return (static_cast<void>(call(rdram, ctx, runtime, 0x1EFD78u, {player, first, 0, 1})), retVoid(ctx));
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1EFC50u, {player, first, 0, 0, 1})), retVoid(ctx));
    }

    if (id != g.ld32(0x6F8898u) && id != g.ld32(0x6F8880u))
        return ret(ctx, 0x700000u); // the lui left in v0
    const uint32_t busy = call(rdram, ctx, runtime, 0x1EF8E0u);
    if (busy != 0)
        return ret(ctx, busy);
    call(rdram, ctx, runtime, 0x1FEC30u, {refs, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {refs, 0x6F8880u});
    const uint32_t ref = g.ld32(obj + 0x4C);
    if (ref == g.ld32(0x701A70u))
        return ret(ctx, 0x700000u); // the lui left in v0
    if (g.ld32(ref) == 0)
        return ret(ctx, 0);
    const uint32_t pair = frame.at(0);
    g.st32(pair, ref);
    g.st32(pair + 4, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {pair})), retVoid(ctx));
}
} // namespace fn_0016af20

// ===== 0x16B170 ReadRecords_16B170 (was 0016b170_ReadRecords_16B170.cpp) =====
// 0x16B170 ReadRecords_16B170(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF668)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x694700): type 0 / 1 copy the first data word to obj+0x58 / obj+0x54, 2 the float to
// obj+0x5C, 3 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, data, 0), 4 Call1FEB08Then1FE690 (0x1FF380)(obj +
// 0x4C, data, 0), 5 obj+0x68 = (first data word != 0). Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016b170 {
PS2X_DECOMP(0x16B170, ReadRecords_16B170, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF668u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0: g.st32(obj + 0x58, g.ld32(record + 8)); break;
        case 1: g.st32(obj + 0x54, g.ld32(record + 8)); break;
        case 2:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x5C, ctx->f[0]);
            break;
        case 3: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0}); break;
        case 4: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, record + 8, 0}); break;
        case 5: g.st32(obj + 0x68, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016b170

// ===== 0x16B298 FileStatics_16B298 (was 0016b298_FileStatics_16B298.cpp) =====
// 0x16B298 FileStatics_16B298(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF668 = func_1FC9A8 (0x1FC9A8)(0x694780) and the
// pool
// at 0x6BF670 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694780, New16B358_16B310 (0x16B310), 0x6C));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016b298 {
PS2X_DECOMP(0x16B298, FileStatics_16B298, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF668u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694780u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF670u, 0x694780u, 0x16B310u, 0x6C});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF670u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016b298

// ===== 0x16B310 New16B358_16B310 (was 0016b310_New16B358_16B310.cpp) =====
// 0x16B310 New16B358_16B310(owner): allocates 0x6C bytes (func_2023C0 (0x2023C0)(0x6C, 2)),
// constructs it with func_16B358 (0x16B358)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016b310 {
PS2X_DECOMP(0x16B310, New16B358_16B310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16B358u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016b310

// ===== 0x16B358 Construct_16B358 (was 0016b358_Construct_16B358.cpp) =====
// 0x16B358 Construct_16B358(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x694760 and +0x34 = 0x694718, the members at +0x44, +0x4C set up (func_1FEF98 (0x1FEF98)); +0x68 =
// 1; returns obj
#include "ps2x_decomp.h"
namespace fn_0016b358 {
PS2X_DECOMP(0x16B358, Construct_16B358, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x694760u);
    g.st32(o + 0x34, 0x694718u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x4C});
    g.st32(o + 0x68, 1);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016b358

// ===== 0x16B3B0 Destruct_16B3B0 (was 0016b3b0_Destruct_16B3B0.cpp) =====
// 0x16B3B0 Destruct_16B3B0(obj, flags): puts back the vtables 0x694760 (+0x3C) and 0x694718 (+0x34), unlinks the
// lists (func_1FEC30 (0x1FEC30)(obj+0x38, obj+0x44), func_1FEB08 (0x1FEB08) on +0x44 and +0x4C, func_1FEC30 with
// 0x6F8898 and 0x6F8880), destroys the refs +0x4C and +0x44 (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)) and ends in
// Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0016b3b0 {
PS2X_DECOMP(0x16B3B0, Destruct_16B3B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x60);
    const uint32_t links = obj + 0x38, first = obj + 0x44, second = obj + 0x4C;
    g.st32(obj + 0x3C, 0x694760u);
    g.st32(obj + 0x34, 0x694718u);
    call(rdram, ctx, runtime, 0x1FEC30u, {links, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8898u});
    call(rdram, ctx, runtime, 0x1FEC30u, {links, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016b3b0

// ===== 0x16B478 StaticConstructors_16B478 (was 0016b478_StaticConstructors_16B478.cpp) =====
// 0x16B478 StaticConstructors_16B478(): runs the static constructors of one source file: func_16B298 (0x16B298)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016b478 {
PS2X_DECOMP(0x16B478, StaticConstructors_16B478, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16B298u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016b478

// ===== 0x16B498 StaticDestructors_16B498 (was 0016b498_StaticDestructors_16B498.cpp) =====
// 0x16B498 StaticDestructors_16B498(): runs the static destructors of one source file: func_16B298 (0x16B298)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016b498 {
PS2X_DECOMP(0x16B498, StaticDestructors_16B498, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16B298u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016b498

// ===== 0x16B4B8 HandleMessage_16B4B8 (was 0016b4b8_HandleMessage_16B4B8.cpp) =====
// 0x16B4B8 HandleMessage_16B4B8(obj, msg): DoNothing_13C2F0 (0x13C2F0)(obj, msg), then by the message id:
// - obj+0x44's: takes the refs 0x6F8880 / 0x6F8898 into obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)(.., 0, 0x8000)),
//   then SetFade_16BB70 (0x16BB70)(obj, 1) when +0x5C is set, else Update_16BC10 (0x16BC10)(obj).
// - 0x6F8880's or 0x6F8898's: while +0x68 is set and HasNonZero10_6B4120 (0x1EF8E0) says 0, it resets the sender
//   (ResetSend6BF8C0 (0x1EFB90)(the word 0x6B4120)); if the state 0x339168+0x150 is not 0x1B it calls SetField2C
//   (0x17BB88)(the word 0x33870C, 0) and sets +0x8C, else clears a set +0x8C (SetField2C(.., 1) first), clears
//   +0x68 and calls Update_16BC10 when +0x6C is set. Otherwise: when IsSet_180F90 (0x180F90) and +0x80 is set and
//   PollFlags74 (0x16BCE8)(obj) says so, Get_180F38 (0x180F38) and Stop_16B7F0 (0x16B7F0)(obj); when IsSet_180F90
//   says 0 (asked again) and +0x70 is set, Stop_16B7F0(obj).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0016b4b8 {
PS2X_DECOMP(0x16B4B8, HandleMessage_16B4B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8898u, 0, 0x8000});
        if (g.ld32(obj + 0x5C) != 0)
            return (static_cast<void>(call(rdram, ctx, runtime, 0x16BB70u, {obj, 1})), retVoid(ctx));
        return (static_cast<void>(call(rdram, ctx, runtime, 0x16BC10u, {obj})), retVoid(ctx));
    }
    if (id != g.ld32(0x6F8880u) && id != g.ld32(0x6F8898u))
        return ret(ctx, 0x700000u);
    if (g.ld32(obj + 0x68) != 0 && call(rdram, ctx, runtime, 0x1EF8E0u) == 0)
    {
        call(rdram, ctx, runtime, 0x1EFB90u, {g.ld32(0x6B4120u)});
        const uint32_t state = g.ld32(0x339168u);
        if (g.ld32(state + 0x150) != 0x1B)
        {
            call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 0});
            g.st32(obj + 0x8C, 1);
            return ret(ctx, 1);
        }
        if (g.ld32(obj + 0x8C) != 0)
        {
            call(rdram, ctx, runtime, 0x17BB88u, {g.ld32(0x33870Cu), 1});
            g.st32(obj + 0x8C, 0);
        }
        const uint32_t update = g.ld32(obj + 0x6C);
        g.st32(obj + 0x68, 0);
        if (update == 0)
            return ret(ctx, 0);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x16BC10u, {obj})), retVoid(ctx));
    }
    if (call(rdram, ctx, runtime, 0x180F90u) != 0)
    {
        if (g.ld32(obj + 0x80) == 0)
            return ret(ctx, 0);
        if (call(rdram, ctx, runtime, 0x16BCE8u, {obj}) == 0)
            return ret(ctx, 0);
        call(rdram, ctx, runtime, 0x180F38u);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x16B7F0u, {obj})), retVoid(ctx));
    }
    const uint32_t set = call(rdram, ctx, runtime, 0x180F90u);
    if (set != 0)
        return ret(ctx, set);
    if (g.ld32(obj + 0x70) == 0)
        return ret(ctx, 0);
    (static_cast<void>(call(rdram, ctx, runtime, 0x16B7F0u, {obj})), retVoid(ctx));
}
} // namespace fn_0016b4b8

// ===== 0x16B658 ReadRecords_16B658 (was 0016b658_ReadRecords_16B658.cpp) =====
// 0x16B658 ReadRecords_16B658(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF678)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6947D0): type 0 assigns the ref (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x44, data, 0)),
// 1 sets obj+0x4C (Call1FEB08Then1FE690 (0x1FF380)(obj+0x4C, data, 0)), 2 keeps DuplicateString (0x206D58)(data, 0)
// in obj+0x54, 4 / 5 keep the data word in obj+0x5C / +0x60, 7 / 8 the data float in obj+0x78 / +0x7C, 9 / 10
// "data word set" in obj+0x80 / +0x84 (3 and 6 do nothing). Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). Then obj+0x88 = 0x100 and a set obj+0x80 becomes 1. v0 = 1 when obj+0x80
// is set, else 0x100.
#include "ps2x_decomp.h"
namespace fn_0016b658 {
PS2X_DECOMP(0x16B658, ReadRecords_16B658, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF678u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) != 0)
    {
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            setReg(ctx, 2, 0x690000u);
            switch (type)
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, record + 8, 0});
                break;
            case 2:
                g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
                break;
            case 4:
                g.st32(obj + 0x5C, g.ld32(record + 8));
                break;
            case 5:
                g.st32(obj + 0x60, g.ld32(record + 8));
                break;
            case 7:
                ctx->f[0] = g.ldf(record + 8);
                g.stf(obj + 0x78, ctx->f[0]);
                break;
            case 8:
                ctx->f[0] = g.ldf(record + 8);
                g.stf(obj + 0x7C, ctx->f[0]);
                break;
            case 9:
                g.st32(obj + 0x80, g.ld32(record + 8) != 0 ? 1u : 0u);
                break;
            case 10:
                g.st32(obj + 0x84, g.ld32(record + 8) != 0 ? 1u : 0u);
                break;
            default:
                break;
            }
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        } while (g.ld32(g.ld32(reader)) != 0);
    }
    g.st32(obj + 0x88, 0x100);
    if (g.ld32(obj + 0x80) != 0)
    {
        g.st32(obj + 0x80, 1);
        return ret(ctx, 1);
    }
    ret(ctx, 0x100);
}
} // namespace fn_0016b658

// ===== 0x16B7F0 Stop_16B7F0 (was 0016b7f0_Stop_16B7F0.cpp) =====
// 0x16B7F0 Stop_16B7F0(obj): without +0x84 it clears +0x248 of the object at 0x339168. When running (+0x70): stops the
// sound handle +0x4C ({handle, 0} to NotifyAndRelease 0x1FF460 unless null or empty), clears +0x70, unregisters +0x38
// from 0x6F8880 and 0x6F8898 (ReleaseRef 0x1FEC30), and resets the fader 0x6B4120 (ResetState1C 0x1EFC08): with +0x60
// then Reset_16BC90 (0x16BC90)(obj); with +0x64 twice, with +0x68 = 1, +0x6C = 0, and starts it at the speed
// 1 / +0x78 (func_1EFD78 (0x1EFD78)(fader, 0, 1, 0)).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016b7f0 {
PS2X_DECOMP(0x16B7F0, Stop_16B7F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t pair = frame.at(0);
    if (g.ld32(obj + 0x84) == 0)
        g.st32(g.ld32(0x339168u) + 0x248, 0);
    if (g.ld32(obj + 0x70) == 0)
        return ret(ctx, 0u);
    const uint32_t handle = g.ld32(obj + 0x4C);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(pair, handle);
        g.st32(pair + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {pair});
    }
    g.st32(obj + 0x70, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8898u});
    if (g.ld32(obj + 0x60) != 0)
    {
        setReg(ctx, 2, 0x6B0000u);
        call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
        call(rdram, ctx, runtime, 0x16BC90u, {obj});
        return retVoid(ctx);
    }
    if (g.ld32(obj + 0x64) == 0)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
    g.st32(obj + 0x6C, 0);
    g.st32(obj + 0x68, 1);
    call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
    ctx->f[0] = g.ldf(obj + 0x78);
    ctx->f[12] = div_s(1.0f, ctx->f[0]);
    call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0, 1, 0});
    retVoid(ctx);
}
} // namespace fn_0016b7f0

// ===== 0x16B900 FileStatics_16B900 (was 0016b900_FileStatics_16B900.cpp) =====
// 0x16B900 FileStatics_16B900(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF678 = func_1FC9A8 (0x1FC9A8)(0x694868) and the
// pool
// at 0x6BF680 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694868, New16B9C0_16B978 (0x16B978), 0x90));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016b900 {
PS2X_DECOMP(0x16B900, FileStatics_16B900, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF678u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694868u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF680u, 0x694868u, 0x16B978u, 0x90});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF680u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016b900

// ===== 0x16B978 New16B9C0_16B978 (was 0016b978_New16B9C0_16B978.cpp) =====
// 0x16B978 New16B9C0_16B978(owner): allocates 0x90 bytes (func_2023C0 (0x2023C0)(0x90, 2)),
// constructs it with func_16B9C0 (0x16B9C0)(it, owner) and returns a pointer to its base part (+0x4), or 0
// when that returned 0
#include "ps2x_decomp.h"
namespace fn_0016b978 {
PS2X_DECOMP(0x16B978, New16B9C0_16B978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t owner = reg64(ctx, 4);
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0x90, 2});
    setReg64(ctx, 5, owner);
    call(rdram, ctx, runtime, 0x16B9C0u, {memory});
    const uint64_t made = reg64(ctx, 2);
    setReg64(ctx, 2, made != 0 ? static_cast<uint64_t>(sext(static_cast<uint32_t>(made) + 0x4u)) : 0);
    retVoid(ctx);
}
} // namespace fn_0016b978

// ===== 0x16B9C0 Construct_16B9C0 (was 0016b9c0_Construct_16B9C0.cpp) =====
// 0x16B9C0 Construct_16B9C0(obj): base constructor func_13C168 (0x13C168)(obj), vtables +0x3C = 0x694800 and
// +0x34 = 0x694820, the refs +0x44 and +0x4C cleared (ClearRef (0x1FEF98)), the floats +0x78 = +0x7C = 1.5, the
// words +0x5C = +0x60 = +0x64 = +0x6C = +0x84 = 1 and +0x54 = +0x68 = +0x70 = +0x74 = +0x80 = +0x88 = +0x8C = 0;
// returns obj
#include "ps2x_decomp.h"
namespace fn_0016b9c0 {
PS2X_DECOMP(0x16B9C0, Construct_16B9C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x3C, 0x694800u);
    g.st32(obj + 0x34, 0x694820u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x4C});
    const float scale = 1.5f;
    ctx->f[0] = scale;
    g.stf(obj + 0x78, scale);
    g.stf(obj + 0x7C, scale);
    for (const uint32_t one : {0x5Cu, 0x60u, 0x64u, 0x6Cu, 0x84u})
        g.st32(obj + one, 1);
    for (const uint32_t zero : {0x54u, 0x68u, 0x70u, 0x74u, 0x80u, 0x88u, 0x8Cu})
        g.st32(obj + zero, 0);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0016b9c0

// ===== 0x16BA58 Destruct_16BA58 (was 0016ba58_Destruct_16BA58.cpp) =====
// 0x16BA58 Destruct_16BA58(obj, flags): vtables 0x694800 (+0x3C) / 0x694820 (+0x34), unregisters +0x38 from its ref
// +0x44 (ReleaseRef 0x1FEC30, func_1FEB08 0x1FEB08 on +0x44 and +0x4C), deletes +0x54 (OperatorDelete 0x2022E0),
// clears +0x70, unregisters from 0x6F8880 / 0x6F8898 where it is listed (ListHasItem 0x1FF338), deletes the refs
// (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0016ba58 {
PS2X_DECOMP(0x16BA58, Destruct_16BA58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    const uint32_t listener = obj + 0x38, first = obj + 0x44, second = obj + 0x4C;
    g.st32(obj + 0x3C, 0x694800u);
    g.st32(obj + 0x34, 0x694820u);
    setReg(ctx, 2, 0x694820u);
    setReg(ctx, 3, 0x694800u);
    call(rdram, ctx, runtime, 0x1FEC30u, {listener, first});
    call(rdram, ctx, runtime, 0x1FEB08u, {first});
    call(rdram, ctx, runtime, 0x1FEB08u, {second});
    if (const uint32_t block = g.ld32(obj + 0x54); block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0x54, 0);
    }
    g.st32(obj + 0x70, 0);
    for (const uint32_t id : {0x6F8880u, 0x6F8898u})
    {
        const uint32_t listed = call(rdram, ctx, runtime, 0x1FF338u, {listener, id});
        setReg(ctx, 4, listener);
        setReg(ctx, 5, id);
        if (listed != 0)
            call(rdram, ctx, runtime, 0x1FEC30u, {listener, id});
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {second, 2});
    call(rdram, ctx, runtime, 0x1FEFB0u, {first, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016ba58

// ===== 0x16BB70 SetFade_16BB70 (was 0016bb70_SetFade_16BB70.cpp) =====
// 0x16BB70 SetFade_16BB70(obj, on): +0x6C = on, +0x68 = 1; on: func_1EFC50 (0x1EFC50)(the fader at the word 0x6B4120,
// 0, 0, 1, 0, 1 / obj->+0x7C); off: ResetState1C (0x1EFC08)(fader), then func_1EFD78 (0x1EFD78)(fader, 0, 1, 0, 1 /
// obj->+0x78)

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016bb70 {
PS2X_DECOMP(0x16BB70, SetFade_16BB70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    g.st32(obj + 0x6C, static_cast<uint32_t>(on));
    g.st32(obj + 0x68, 1);
    if (on != 0)
    {
        ctx->f[0] = 1.0f;
        ctx->f[12] = div_s(1.0f, g.ldf(obj + 0x7C));
        call(rdram, ctx, runtime, 0x1EFC50u, {g.ld32(0x6B4120u), 0, 0, 1, 0});
        return retVoid(ctx);
    }
    call(rdram, ctx, runtime, 0x1EFC08u, {g.ld32(0x6B4120u)});
    const float time = g.ldf(obj + 0x78);
    ctx->f[0] = time;
    ctx->f[12] = div_s(1.0f, time);
    call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0, 1, 0});
    retVoid(ctx);
}
} // namespace fn_0016bb70

// ===== 0x16BC10 Update_16BC10 (was 0016bc10_Update_16BC10.cpp) =====
// 0x16BC10 Update_16BC10(obj): when the object at the word 0x339168 has +0x150 set: AddClamp01_1C (0x1EFB30)(the word
// 0x6B4120), obj->+0x70 = Call1807D8On6BFA38 (0x180DF8)(obj->+0x54, 0), and (when obj->+0x84 is 0) that object's
// +0x248 = 1. Then func_16B7F0 (0x16B7F0)(obj) when obj->+0x70 is 0. Returns obj->+0x70.
#include "ps2x_decomp.h"
namespace fn_0016bc10 {
PS2X_DECOMP(0x16BC10, Update_16BC10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const uint32_t world = g.ld32(0x339168u);
    if (g.ld32(world + 0x150) != 0)
    {
        call(rdram, ctx, runtime, 0x1EFB30u, {g.ld32(0x6B4120u)});
        const uint32_t result = call(rdram, ctx, runtime, 0x180DF8u, {g.ld32(obj + 0x54), 0});
        const uint32_t flag = g.ld32(obj + 0x84);
        g.st32(obj + 0x70, result);
        if (flag == 0)
            g.st32(g.ld32(0x339168u) + 0x248, 1);
        if (g.ld32(obj + 0x70) == 0)
        {
            setReg64(ctx, 4, objWhole);
            call(rdram, ctx, runtime, 0x16B7F0u);
        }
    }
    ret(ctx, g.ld32(obj + 0x70));
}
} // namespace fn_0016bc10

// ===== 0x16BC90 Reset_16BC90 (was 0016bc90_Reset_16BC90.cpp) =====
// 0x16BC90 Reset_16BC90(): func_17B250 (0x17B250)(the object at 0x33870C, 1), func_10D908 (0x10D908)(the
// object at 0x3382F0, 0, 1, 1), func_1B0930 (0x1B0930)(the object at 0x339168, 0, 0, 1, 1)
#include "ps2x_decomp.h"
namespace fn_0016bc90 {
PS2X_DECOMP(0x16BC90, Reset_16BC90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x17B250u, {g.ld32(0x33870Cu), 1});
    call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
    setReg(ctx, 8, 1);
    call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0, 0, 1});
    retVoid(ctx);
}
} // namespace fn_0016bc90

// ===== 0x16BCE8 PollFlags74 (was 0016bce8_PollFlags74.cpp) =====
// 0x16BCE8 PollFlags74(obj): asks the sound handle at the word 0x6CBDA8 for its current flags (func_1FF460
// (0x1FF460)(&{handle, 0}) fills in the second word; skipped for the "none" handle at 0x701A70 or when handle->+0
// is 0, then the flags are 0). Stores them at obj->+0x74 and returns 1 when a flag that was not set before is set
// now and also in the mask obj->+0x88.
#include "ps2x_decomp.h"
namespace fn_0016bce8 {
PS2X_DECOMP(0x16BCE8, PollFlags74, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t handle = g.ld32(0x6CBDA8u);
    g.st32(frame.at(0), handle);
    g.st32(frame.at(4), 0);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    const uint32_t before = g.ld32(obj + 0x74);
    const uint32_t now = g.ld32(frame.at(4));
    const uint32_t mask = g.ld32(obj + 0x88);
    g.st32(obj + 0x74, now);
    setReg(ctx, 3, ~before);
    ret(ctx, (now & ~before & mask) != 0 ? 1u : 0u);
}
} // namespace fn_0016bce8

// ===== 0x16BD58 StaticConstructors_16BD58 (was 0016bd58_StaticConstructors_16BD58.cpp) =====
// 0x16BD58 StaticConstructors_16BD58(): runs the static constructors of one source file: func_16B900 (0x16B900)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016bd58 {
PS2X_DECOMP(0x16BD58, StaticConstructors_16BD58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16B900u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016bd58

// ===== 0x16BD78 StaticDestructors_16BD78 (was 0016bd78_StaticDestructors_16BD78.cpp) =====
// 0x16BD78 StaticDestructors_16BD78(): runs the static destructors of one source file: func_16B900 (0x16B900)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016bd78 {
PS2X_DECOMP(0x16BD78, StaticDestructors_16BD78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16B900u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016bd78

// ===== 0x16BD98 HandleMessage_16BD98 (was 0016bd98_HandleMessage_16BD98.cpp) =====
// 0x16BD98 HandleMessage_16BD98(obj, msg): after DoNothing_13C2F0 (0x13C2F0), for the id +0x44: logs it
// (VarArgsStub1691F0 (0x1691F0)(2, 0x6948B0, 0, id ? id->+0x14 : 0)), formats the name 0x6948D0 with obj+0x4C
// (sprintf 0x313F10 into a cleared 0x80-byte buffer), finds the entry 0x3386C0 by name (FindOrCreate_6B4144 0x1F48D0,
// FindOrAddByName (0x1F4F58)(.., 0x3386C0, 1)) and sets it from the buffer (Call1F5080Mode1Ref (0x1F4BB8)(.., buf,
// 1)), tells 0x339168 (func_1B0930 (0x1B0930)(it, 2, obj+0x4C, 1, 1)) when +0x50 is set, and adds 1 to counter 3
// (GetFloat6BF9A0 0x17E428 / SetFloat6BF9A0 0x17E440, through an int).

// PS2RECOMP-QUIRK: cvt.s.w rounds to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so a big count can come out 1 ulp different (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016bd98 {
PS2X_DECOMP(0x16BD98, HandleMessage_16BD98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t buf = frame.at(0);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id != g.ld32(obj + 0x44))
        return ret(ctx, g.ld32(obj + 0x44));
    call(rdram, ctx, runtime, 0x1691F0u, {2, 0x6948B0u, 0, id != 0 ? g.ld32(id + 0x14) : 0u});
    call(rdram, ctx, runtime, 0x3124F4u, {buf, 0, 0x80});
    call(rdram, ctx, runtime, 0x313F10u, {buf, 0x6948D0u, g.ld32(obj + 0x4C)});
    const uint32_t name = g.ld32(0x3386C0u);
    setReg(ctx, 3, 0x340000u);
    if (const uint32_t table = call(rdram, ctx, runtime, 0x1F48D0u); table != 0)
        if (const uint32_t entry = call(rdram, ctx, runtime, 0x1F4F58u, {table, name, 1}); entry != 0)
            call(rdram, ctx, runtime, 0x1F4BB8u, {entry, buf, 1});
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(obj + 0x50) != 0)
    {
        const uint32_t target = g.ld32(0x339168u);
        setReg(ctx, 5, 2);
        if (target != 0)
            call(rdram, ctx, runtime, 0x1B0930u, {target, 2, g.ld32(obj + 0x4C), 1, 1});
    }
    call(rdram, ctx, runtime, 0x17E428u, {3});
    const int32_t count = cvtws(ctx->f[0]);
    std::memcpy(&ctx->f[1], &count, 4);
    setReg(ctx, 2, static_cast<uint32_t>(count + 1));
    ctx->f[12] = cvtsw(count + 1);
    call(rdram, ctx, runtime, 0x17E440u, {3});
    retVoid(ctx);
}
} // namespace fn_0016bd98

// ===== 0x16BEA0 ReadRecords_16BEA0 (was 0016bea0_ReadRecords_16BEA0.cpp) =====
// 0x16BEA0 ReadRecords_16BEA0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF688)) and walks its records {size, type, data...} until a
// size of 0: type 0 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, its data, 0), type 1 is copied
// (DuplicateString (0x206D58)(its data, 0)) to obj+0x4C, and the first data word of type 2 goes to obj+0x50. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"
namespace fn_0016bea0 {
PS2X_DECOMP(0x16BEA0, ReadRecords_16BEA0, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF688u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 1)
            g.st32(obj + 0x4C, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
        else if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type == 2)
            g.st32(obj + 0x50, g.ld32(record + 8));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016bea0

// ===== 0x16BF88 FileStatics_16BF88 (was 0016bf88_FileStatics_16BF88.cpp) =====
// 0x16BF88 FileStatics_16BF88(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the word at 0x6BF688 = func_1FC9A8 (0x1FC9A8)(0x694940) and the
// pool
// at 0x6BF690 is set up for that type (func_1FE1A8 (0x1FE1A8)(pool, 0x694940, func_16C008 (0x16C008), 0x54));
// else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016bf88 {
PS2X_DECOMP(0x16BF88, FileStatics_16BF88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            g.st32(0x6BF688u, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694940u}));
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF690u, 0x694940u, 0x16C008u, 0x54});
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF690u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016bf88

// ===== 0x16C008 Create_16C008 (was 0016c008_Create_16C008.cpp) =====
// 0x16C008 Create_16C008(arg): factory: allocates 0x54 bytes (0x2023C0(0x54, 2)), builds the object in them
// (Construct_16C050(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_0016c008 {
PS2X_DECOMP(0x16C008, Create_16C008, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0x54u);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x54 bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x16C050u, {}); // Construct_16C050(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_0016c008

// ===== 0x16C050 Construct_16C050 (was 0016c050_Construct_16C050.cpp) =====
// 0x16C050 Construct_16C050(obj): a constructor: the base constructor func_13C168 (0x13C168)(obj),
// vtables +0x3C = 0x6948D8 and +0x34 = 0x6948F8, the members at +0x44 set up (func_1FEF98 (0x1FEF98)); +0x4C = 0;
// +0x50 = 1; returns obj
#include "ps2x_decomp.h"
namespace fn_0016c050 {
PS2X_DECOMP(0x16C050, Construct_16C050, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x13C168u);
    const uint32_t o = static_cast<uint32_t>(obj);
    g.st32(o + 0x3C, 0x6948D8u);
    g.st32(o + 0x34, 0x6948F8u);
    call(rdram, ctx, runtime, 0x1FEF98u, {o + 0x44});
    g.st32(o + 0x4C, 0);
    g.st32(o + 0x50, 1);
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
} // namespace fn_0016c050

// ===== 0x16C0A8 Destruct_16C0A8 (was 0016c0a8_Destruct_16C0A8.cpp) =====
// 0x16C0A8 Destruct_16C0A8(obj, flags): vtables +0x3C = 0x6948D8 and +0x34 = 0x6948F8; func_1FEC30 (0x1FEC30)(obj +
// 0x38, obj + 0x44) and func_1FEB08 (0x1FEB08)(obj + 0x44); frees obj->+0x4C when set (func_2022E0 (0x2022E0)) and
// clears it; destroys the member +0x44 (DeletingDtor (0x1FEFB0)(obj + 0x44, 2)); then the base func_13C210
// (0x13C210)(obj, flags)
#include "ps2x_decomp.h"
namespace fn_0016c0a8 {
PS2X_DECOMP(0x16C0A8, Destruct_16C0A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    g.st32(obj + 0x3C, 0x6948D8u);
    g.st32(obj + 0x34, 0x6948F8u);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    if (const uint32_t buffer = g.ld32(obj + 0x4C); buffer != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {buffer});
        g.st32(obj + 0x4C, 0);
    }
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0x44, 2});
    setReg64(ctx, 4, objWhole);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016c0a8

// ===== 0x16C140 StaticConstructors_16C140 (was 0016c140_StaticConstructors_16C140.cpp) =====
// 0x16C140 StaticConstructors_16C140(): runs the static constructors of one source file: func_16BF88 (0x16BF88)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016c140 {
PS2X_DECOMP(0x16C140, StaticConstructors_16C140, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16BF88u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016c140

// ===== 0x16C160 StaticDestructors_16C160 (was 0016c160_StaticDestructors_16C160.cpp) =====
// 0x16C160 StaticDestructors_16C160(): runs the static destructors of one source file: func_16BF88 (0x16BF88)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016c160 {
PS2X_DECOMP(0x16C160, StaticDestructors_16C160, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16BF88u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016c160

// ===== 0x16C180 HandleMessage_16C180 (was 0016c180_HandleMessage_16C180.cpp) =====
// 0x16C180 HandleMessage_16C180(obj, msg): after the base DoNothing_13C2F0 (0x13C2F0), the message id *msg turns
// obj+0xF8 on (id obj+0xFC, logging 0x694950 with VarArgsStub16A060 (0x16A060)) or off (id obj+0x104, logging
// 0x694970); the id of the object behind obj+0x44 copies the vector at msg+4 (+4..+0xF) to obj+0x58. The id obj+0x50
// with +0xF8 on logs VarArgsStub1691F0 (0x1691F0)(2, 0x694990, 0, id ? id+0x14 : 0) and, unless +0xF0 is set and the
// float msg+4 is not above 0.2, runs ModuleHookC (0x24EBE8)(sp, obj+0x58, 1, obj+0xB0); with all three answers inside
// (-0.5, 0.5) it fires the vtable entry at obj+0x34 (+0x40 offset, +0x44 function) with the ref obj+0x48, releases what
// that leaves (NotifyAndRelease (0x1FF460)), logs (4, 0x6949B8, 0, *(obj+0x48) ? its +0x14 : 0) and, with +0xF4 set
// and +0xF0 set, clears msg+4. Returns the value left in v0 (0x690000 from a lui on one path).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0016c180 {
PS2X_DECOMP(0x16C180, HandleMessage_16C180, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    call(rdram, ctx, runtime, 0x13C2F0u, {obj, msg});
    if (g.ld32(msg) == g.ld32(obj + 0xFC))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x694950u, 0});
        g.st32(obj + 0xF8, 1);
    }
    if (g.ld32(msg) == g.ld32(obj + 0x104))
    {
        call(rdram, ctx, runtime, 0x16A060u, {0x694970u, 0});
        g.st32(obj + 0xF8, 0);
    }
    const uint32_t target = g.ld32(obj + 0x44);
    if (target != 0 && g.ld32(msg) == g.ld32(target))
    {
        const uint32_t data = g.ld32(msg + 4);
        if (data != 0)
        {
            g.stu64(obj + 0x58, g.ldu64(data + 4));
            g.st32(obj + 0x60, g.ld32(data + 0xC));
        }
    }
    const uint32_t watched = g.ld32(obj + 0x50);
    const uint32_t id = g.ld32(msg);
    if (id != watched)
        return ret(ctx, watched);
    if (g.ld32(obj + 0xF8) == 0)
        return ret(ctx, 0x690000u); // the lui left in v0
    call(rdram, ctx, runtime, 0x1691F0u, {2, 0x694990u, 0, id != 0 ? g.ld32(id + 0x14) : 0});

    uint32_t clear = 0;
    const uint32_t gated = g.ld32(obj + 0xF0);
    // PS2RECOMP-QUIRK: c.lt.s goes through the recompiler's FPU helpers.
    if (gated != 0)
    {
        ctx->f[0] = fbits(0x3E4CCCCDu); // 0.2
        clear = msg + 4;
        if (!lt_s(ctx->f[0], g.ldf(msg + 4)))
            return ret(ctx, gated);
    }
    const uint32_t out = frame.at(0);
    const uint32_t hooked = call(rdram, ctx, runtime, 0x24EBE8u, {out, obj + 0x58, 1, obj + 0xB0});
    ctx->f[0] = g.ldf(out);
    if (!lt_s(ctx->f[0], 0.5f))
        return ret(ctx, hooked);
    const float x = ctx->f[0];
    ctx->f[0] = g.ldf(out + 4);
    if (!lt_s(-0.5f, x) || !lt_s(ctx->f[0], 0.5f))
        return ret(ctx, hooked);
    const float y = ctx->f[0];
    ctx->f[0] = g.ldf(out + 8);
    if (!lt_s(-0.5f, y) || !lt_s(ctx->f[0], 0.5f) || !lt_s(-0.5f, ctx->f[0]))
        return ret(ctx, hooked);

    const uint32_t slot = frame.at(0x10);
    g.st32(slot + 4, 0);
    g.st32(slot, g.ld32(obj + 0x48));
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int16_t adjust = int16_t(g.ld16(vtable + 0x40));
    call(rdram, ctx, runtime, g.ld32(vtable + 0x44), {obj + uint32_t(int32_t(adjust)), slot});
    const uint32_t left = g.ld32(slot);
    if (left != g.ld32(0x701A70u) && g.ld32(left) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {slot});
    const uint32_t named = g.ld32(obj + 0x48);
    call(rdram, ctx, runtime, 0x1691F0u, {4, 0x6949B8u, 0, named != 0 ? g.ld32(named + 0x14) : 0});
    const uint32_t once = g.ld32(obj + 0xF4);
    if (once != 0 && clear != 0)
        g.st32(clear, 0);
    ret(ctx, once);
}
} // namespace fn_0016c180

// ===== 0x16C3D8 ReadRecords_16C3D8 (was 0016c3d8_ReadRecords_16C3D8.cpp) =====
// 0x16C3D8 ReadRecords_16C3D8(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x701A68) stops at the first type 1
// record: its 0x40-byte matrix goes to obj+0x70 (MatrixOptimize24B528 (0x24B528)(m, 0)) and a copy to obj+0xB0
// (CopyMatrixFast (0x24B9F0), then optimised too). Pass 2 (tag = the word 0x6BF69C; jump table 0x6949E0): types 0 / 7
// / 8 assign the refs obj+0x50 / +0xFC / +0x104 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)), type 1 names
// the ref obj+0x48 (Call1FEB08Then1FE690 (0x1FF380)(ref, data, 0)), types 2 / 3 / 6 store "data word set" in
// obj+0xF0 / +0xF4 / +0xF8, type 5 drops the ref obj+0x44 (ReleaseRef from obj+0x38), picks 0x6BF738 / 0x6BF740 /
// 0x6BF748 by the data word 0 / 1 / 2 and subscribes obj+0x38 to it (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, ref,
// 0, 0x8000)). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the
// last cursor of pass 2 (0 without records).
#include "ps2x_decomp.h"
namespace fn_0016c3d8 {
PS2X_DECOMP(0x16C3D8, ReadRecords_16C3D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    call(rdram, ctx, runtime, 0x13BF68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };
    const uint32_t subscriber = obj + 0x38;

    // pass 1: the matrix
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            if (g.ld32(record + 4) == 1)
            {
                const uint32_t matrix = obj + 0x70, copy = obj + 0xB0;
                // copied as the game does: two halves of four doublewords, each loaded before it is stored
                uint64_t half[4];
                for (uint32_t h = 0; h < 0x40; h += 0x20)
                {
                    for (uint32_t k = 0; k < 4; ++k)
                        half[k] = g.ldu64(record + 8 + h + 8 * k);
                    for (uint32_t k = 0; k < 4; ++k)
                        g.stu64(matrix + h + 8 * k, half[k]);
                }
                setReg64(ctx, 6, half[1]); // a2 / a3 / t0 still hold the last three copied doublewords
                setReg64(ctx, 7, half[2]);
                setReg64(ctx, 8, half[3]);
                call(rdram, ctx, runtime, 0x24B528u, {matrix, 0});
                call(rdram, ctx, runtime, 0x24B9F0u, {copy, matrix});
                call(rdram, ctx, runtime, 0x24B528u, {copy, 0});
                break;
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: the refs and the flag
    const uint32_t reader2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x6BF69Cu)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF3D0u, {subscriber, obj + 0x50, data, 0});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x48, data, 0});
            break;
        case 2:
            g.st32(obj + 0xF0, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 3:
            g.st32(obj + 0xF4, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 5:
        {
            if (g.ld32(obj + 0x44) != 0)
            {
                call(rdram, ctx, runtime, 0x1FEC30u, {subscriber, g.ld32(obj + 0x44)});
                g.st32(obj + 0x44, 0);
            }
            const uint32_t which = g.ld32(data);
            if (which == 0)
                g.st32(obj + 0x44, 0x6BF738u);
            else if (which == 1)
                g.st32(obj + 0x44, 0x6BF740u);
            else if (which == 2)
                g.st32(obj + 0x44, 0x6BF748u);
            const uint32_t ref = g.ld32(obj + 0x44);
            if (ref != 0)
                call(rdram, ctx, runtime, 0x1FF260u, {subscriber, ref, 0, 0x8000});
            break;
        }
        case 6:
            g.st32(obj + 0xF8, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 7:
            call(rdram, ctx, runtime, 0x1FF3D0u, {subscriber, obj + 0xFC, data, 0});
            break;
        case 8:
            call(rdram, ctx, runtime, 0x1FF3D0u, {subscriber, obj + 0x104, data, 0});
            break;
        default: // 4 and above 8: nothing
            break;
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
} // namespace fn_0016c3d8

// ===== 0x16C6D8 FileStatics_16C6D8 (was 0016c6d8_FileStatics_16C6D8.cpp) =====
// 0x16C6D8 FileStatics_16C6D8(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file, at priority 0xFFFF: on initialize, the pool at 0x6BF698 is set up for the type 0x694A78
// (func_1FE1A8 (0x1FE1A8)(pool, 0x694A78, func_16C750 (0x16C750), 0x110)) and the word at 0x6BF69C =
// func_1FC9A8 (0x1FC9A8)(0x694A78); else the pool is destroyed (func_1FD730 (0x1FD730)(pool, 2))
#include "ps2x_decomp.h"
namespace fn_0016c6d8 {
PS2X_DECOMP(0x16C6D8, FileStatics_16C6D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu)
    {
        if (reg64(ctx, 4) != 0)
        {
            call(rdram, ctx, runtime, 0x1FE1A8u, {0x6BF698u, 0x694A78u, 0x16C750u, 0x110});
            g.st32(0x6BF69Cu, call(rdram, ctx, runtime, 0x1FC9A8u, {0x694A78u}));
        }
        else
        {
            call(rdram, ctx, runtime, 0x1FD730u, {0x6BF698u, 2});
        }
    }
    retVoid(ctx);
}
} // namespace fn_0016c6d8

// ===== 0x16C750 Create_16C750 (was 0016c750_Create_16C750.cpp) =====
// 0x16C750 Create_16C750(arg): factory: allocates 0x110 bytes (0x2023C0(0x110, 2)), builds the object in them
// (Construct_16C7A0(obj, arg)) and returns its interface at obj+0x4, or 0 when there was no memory.
#include "ps2x_decomp.h"
namespace fn_0016c750 {
PS2X_DECOMP(0x16C750, Create_16C750, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t argReg = reg64(ctx, 4);
    setReg(ctx, 5, 2u);
    setReg64(ctx, 16, argReg);
    setReg(ctx, 4, 0x110u);
    call(rdram, ctx, runtime, 0x2023C0u, {}); // allocate 0x110 bytes from pool 2
    setReg64(ctx, 5, argReg);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x16C7A0u, {}); // Construct_16C7A0(obj, arg)
    const uint64_t obj = reg64(ctx, 2);
    const uint64_t face = obj == 0 ? 0u : sext(static_cast<uint32_t>(obj) + 0x4u);
    setReg64(ctx, 3, face);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    setReg64(ctx, 2, face);
    retVoid(ctx);
}
} // namespace fn_0016c750

// ===== 0x16C798 DoNothing_16C798 (was 0016c798_DoNothing_16C798.cpp) =====
// 0x16C798 DoNothing_16C798(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_0016c798 {
PS2X_DECOMP(0x16C798, DoNothing_16C798, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_0016c798

// ===== 0x16C7A0 Construct_16C7A0 (was 0016c7a0_Construct_16C7A0.cpp) =====
// 0x16C7A0 Construct_16C7A0(obj): base constructor func_13C168 (0x13C168)(obj), +0x44 = 0, vtables +0x3C =
// 0x694A08 and +0x34 = 0x694A28, the refs at +0x48, +0x50, +0xFC, +0x104 cleared (ClearRef (0x1FEF98)),
// +0xF4 = +0xF0 = 1; returns obj
#include "ps2x_decomp.h"
namespace fn_0016c7a0 {
PS2X_DECOMP(0x16C7A0, Construct_16C7A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x13C168u);
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x3C, 0x694A08u);
    g.st32(obj + 0x34, 0x694A28u);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x50});
    g.st32(obj + 0xF4, 1);
    g.st32(obj + 0xF0, 1);
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0xFC});
    call(rdram, ctx, runtime, 0x1FEF98u, {obj + 0x104});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_0016c7a0

// ===== 0x16C810 Destruct_16C810 (was 0016c810_Destruct_16C810.cpp) =====
// 0x16C810 Destruct_16C810(obj, flags): vtables 0x694A08 (+0x3C) / 0x694A28 (+0x34); unregisters from the list at
// +0x38 (ReleaseRef 0x1FEC30) the object +0x44 (when set), +0x50, 0x6F8880, +0xFC and +0x104, clearing +0x48, +0x50,
// +0xFC, +0x104 (func_1FEB08 0x1FEB08); deletes those refs (DeletingDtor_1FEFB0 0x1FEFB0 with 2) and ends with
// Destroy_13C210 (0x13C210)(obj, flags).
#include "ps2x_decomp.h"
namespace fn_0016c810 {
PS2X_DECOMP(0x16C810, Destruct_16C810, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    const Frame frame(ctx, 0x80);
    const uint32_t list = obj + 0x38;
    setReg(ctx, 2, 0x694A08u);
    setReg(ctx, 3, 0x694A28u);
    g.st32(obj + 0x3C, 0x694A08u);
    const uint32_t owner = g.ld32(obj + 0x44);
    g.st32(obj + 0x34, 0x694A28u);
    setReg(ctx, 4, owner);
    if (owner != 0)
        call(rdram, ctx, runtime, 0x1FEC30u, {list, owner});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x48});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x50});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x50});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, 0x6F8880u});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0xFC});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xFC});
    call(rdram, ctx, runtime, 0x1FEC30u, {list, obj + 0x104});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x104});
    for (uint32_t off : {0x104u, 0xFCu, 0x50u, 0x48u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + off, 2});
    setReg(ctx, 4, obj);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0016c810

// ===== 0x16C938 StaticConstructors_16C938 (was 0016c938_StaticConstructors_16C938.cpp) =====
// 0x16C938 StaticConstructors_16C938(): runs the static constructors of one source file: func_16C6D8 (0x16C6D8)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016c938 {
PS2X_DECOMP(0x16C938, StaticConstructors_16C938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16C6D8u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016c938

// ===== 0x16C958 StaticDestructors_16C958 (was 0016c958_StaticDestructors_16C958.cpp) =====
// 0x16C958 StaticDestructors_16C958(): runs the static destructors of one source file: func_16C6D8 (0x16C6D8)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0016c958 {
PS2X_DECOMP(0x16C958, StaticDestructors_16C958, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x16C6D8u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0016c958
