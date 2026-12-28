// Hand-written game functions 0x18C918 to 0x191418 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x18C918 SetVtablesAndCall_18C918
//   0x18C950 CallSetPartC0Field2CEx_18C950
//   0x18C978 CallIfField64_18C978
//   0x18C9A0 GetField64_18C9A0
//   0x18C9A8 CallIfField68_18C9A8
//   0x18C9D0 GetField6C_18C9D0
//   0x18C9D8 StaticConstructors_18C9D8
//   0x18C9F8 StaticDestructors_18C9F8
//   0x18CA18 Construct_18CA18
//   0x18CD18 DestroyInventory_18CD18
//   0x18D238 HandleMessage_18D238
//   0x18D538 FindOrAddNamed_18D538
//   0x18D700 Release_18D700
//   0x18D858 FindOrAddNamed_18D858
//   0x18DAC0 FindItemByName40or50
//   0x18DBA8 SpawnNamed_18DBA8
//   0x18DDE8 Spawn_18DDE8
//   0x18DF60 LoadEntries_18DF60
//   0x18E088 ClearLists_18E088
//   0x18E470 PublishInventory_18E470
//   0x18E9F8 LoadInventory_18E9F8
//   0x18EEE0 LoadNames_18EEE0
//   0x18F060 FreeLists_18F060
//   0x18F138 UseItem_18F138
//   0x18F520 SelectItem_18F520
//   0x18F650 CanSpawn_18F650
//   0x18F840 ReloadWeapon_18F840
//   0x18FAE8 ToggleItem_18FAE8
//   0x18FC10 PickFieldE0FromLists
//   0x18FD30 PickNextFieldE0
//   0x18FE68 PickFieldE0
//   0x18FF58 FileStatics_18FF58
//   0x18FFE0 DestroyList_18FFE0
//   0x190090 DeleteList_190090
//   0x190140 DeleteList_190140
//   0x1901F0 CreateSingleton_1901F0
//   0x190230 CallOn699438_190230
//   0x190250 DoNothingWithFrame
//   0x190260 Reset_190260
//   0x1902B8 CallWithGlobal338B24_1902B8
//   0x1902E0 Call18D538_1902E0
//   0x190300 SetPartC0Field2C
//   0x190318 Call190338_190318
//   0x190338 SelectByName_190338
//   0x1903E8 FindAndUse_1903E8
//   0x190440 CallWithFieldsC0C4_190440
//   0x190468 Spawn_190468
//   0x1904E8 Spawn_1904E8
//   0x190560 AddEntry_190560
//   0x190648 SpawnFrom_190648
//   0x1906E0 Spawn_1906E0
//   0x190758 RemoveByName_190758
//   0x190828 RemoveByKind_190828
//   0x1908C8 RemoveEntry_1908C8
//   0x190998 RemoveEntry_190998
//   0x190A68 UseUp_190A68
//   0x190B58 RemoveKey_190B58
//   0x190C50 RemoveEntry_190C50
//   0x190D20 RemoveEntry_190D20
//   0x190DF0 HasName_190DF0
//   0x190E98 HasName20
//   0x190F28 SumScaled1F8088
//   0x190FE0 SyncName_190FE0
//   0x191080 ExportNames_191080
//   0x191148 IsTarget1B88
//   0x1911B0 SetTarget1B88
//   0x191258 HasNamed_191258
//   0x191330 GetPartE0UnlessKind11
//   0x191370 SetFieldE0
//   0x191380 ClearFieldE0E4
//   0x191390 ReleasePairE0_191390
//   0x1913D0 DoNothing_1913D0
//   0x1913D8 StaticConstructors_1913D8
//   0x1913F8 StaticDestructors_1913F8
//   0x191418 Destruct_191418

// ===== 0x18C918 SetVtablesAndCall_18C918 (was 0018c918_SetVtablesAndCall_18C918.cpp) =====
// 0x18C918 SetVtablesAndCall_18C918(obj, ...): obj->+0x3C = 0x6991E8, obj->+0x34 = 0x699208 (its two
// vtables) and obj->+0x40 = 0, then func_13C210 (0x13C210)(obj, a1, 0x699208) (a destructor handing over to its base
// class); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0018c918 {
PS2X_DECOMP(0x18C918, SetVtablesAndCall_18C918, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 3, obj);
    setReg(ctx, 2, 0x6991E8u);
    setReg(ctx, 6, 0x699208u);
    g.st32(static_cast<uint32_t>(obj) + 0x3C, 0x6991E8u);
    g.st32(static_cast<uint32_t>(obj) + 0x34, 0x699208u);
    g.st32(static_cast<uint32_t>(obj) + 0x40, 0);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
} // namespace fn_0018c918

// ===== 0x18C950 CallSetPartC0Field2CEx_18C950 (was 0018c950_CallSetPartC0Field2CEx_18C950.cpp) =====
// 0x18C950 CallSetPartC0Field2CEx_18C950(): SetPartC0Field2C (0x190300)(*0x338B2C, value); returns what that returns
#include "ps2x_decomp.h"
namespace fn_0018c950 {
PS2X_DECOMP(0x18C950, CallSetPartC0Field2CEx_18C950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t valueWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg64(ctx, 5, valueWhole);
    call(rdram, ctx, runtime, 0x190300u, {g.ld32(0x338B2Cu)});
    retVoid(ctx);
}
} // namespace fn_0018c950

// ===== 0x18C978 CallIfField64_18C978 (was 0018c978_CallIfField64_18C978.cpp) =====
// 0x18C978 CallIfField64_18C978(obj): func_255658 (0x255658)(obj->+0x64) when that is set, returning
// what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_0018c978 {
PS2X_DECOMP(0x18C978, CallIfField64_18C978, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x64);
    setReg(ctx, 4, p);
    setReg64(ctx, 2, 0);
    if (p != 0)
        call(rdram, ctx, runtime, 0x255658u);
    retVoid(ctx);
}
} // namespace fn_0018c978

// ===== 0x18C9A0 GetField64_18C9A0 (was 0018c9a0_GetField64_18C9A0.cpp) =====
// 0x18C9A0 GetField64_18C9A0(obj): the word at +0x64 of the object.
#include "ps2x_decomp.h"
namespace fn_0018c9a0 {
PS2X_DECOMP(0x18C9A0, GetField64_18C9A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x64));
}
} // namespace fn_0018c9a0

// ===== 0x18C9A8 CallIfField68_18C9A8 (was 0018c9a8_CallIfField68_18C9A8.cpp) =====
// 0x18C9A8 CallIfField68_18C9A8(obj): func_255658 (0x255658)(obj->+0x68) when that is set, returning
// what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_0018c9a8 {
PS2X_DECOMP(0x18C9A8, CallIfField68_18C9A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x68);
    setReg(ctx, 4, p);
    setReg64(ctx, 2, 0);
    if (p != 0)
        call(rdram, ctx, runtime, 0x255658u);
    retVoid(ctx);
}
} // namespace fn_0018c9a8

// ===== 0x18C9D0 GetField6C_18C9D0 (was 0018c9d0_GetField6C_18C9D0.cpp) =====
// 0x18C9D0 GetField6C_18C9D0(obj): the word at +0x6C of the object.
#include "ps2x_decomp.h"
namespace fn_0018c9d0 {
PS2X_DECOMP(0x18C9D0, GetField6C_18C9D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x6C));
}
} // namespace fn_0018c9d0

// ===== 0x18C9D8 StaticConstructors_18C9D8 (was 0018c9d8_StaticConstructors_18C9D8.cpp) =====
// 0x18C9D8 StaticConstructors_18C9D8(): runs the static constructors of one source file: func_18C730 (0x18C730)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0018c9d8 {
PS2X_DECOMP(0x18C9D8, StaticConstructors_18C9D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18C730u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0018c9d8

// ===== 0x18C9F8 StaticDestructors_18C9F8 (was 0018c9f8_StaticDestructors_18C9F8.cpp) =====
// 0x18C9F8 StaticDestructors_18C9F8(): runs the static destructors of one source file: func_18C730 (0x18C730)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_0018c9f8 {
PS2X_DECOMP(0x18C9F8, StaticDestructors_18C9F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18C730u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_0018c9f8

// ===== 0x18CA18 Construct_18CA18 (was 0018ca18_Construct_18CA18.cpp) =====
// 0x18CA18 Construct_18CA18(inv): the inventory object: +0 = 1, the vtable +4 = 0x6994B0; six empty lists of 0x10
// bytes from +0xC (vtable word +0xC = 0x699500), a seventh at +0x9C (0x6994E8) with +0xAC = 1 and an eighth at +0xB0
// (0x6994D0); the words +0x6C..+0x78, +0xC0..+0xE4 cleared except +0xD0 = 0.75. Makes the message refs
// MsgItemEquipped (0x6CBD80) / MsgWeaponBroken (0x6CBD88), both typed "SItemHandle*", and MsgGiveInitialEquip
// (0x6CBD90) (func_1FE690 (0x1FE690)(ref, name, type)), subscribes to the last (Call1FECD8IfNot701A70 (0x1FF260)
// (inv, ref, 0, 0x8000)), clears +0x7C (0x20 bytes, memset), subscribes to 0x6BF880, 0x6BF888, 0x6F86D0 and
// 0x6F86C8, makes and subscribes to PlayerTorchOn / Off (0x6B46F8 / 0x6B4700) and RadioStaticEnable / Disable
// (0x6B4720 / 0x6B4728), then CallOn699438_190230 (0x190230)(inv). Returns inv.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0018ca18 {
PS2X_DECOMP(0x18CA18, Construct_18CA18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inv = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t listVtable = 0x699500u, handleType = 0x6993A8u; // "SItemHandle*"
    const auto subscribe = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FF260u, {inv, ref, 0, 0x8000}); };
    const auto makeRef = [&](uint32_t ref, uint32_t name, uint32_t type) {
        call(rdram, ctx, runtime, 0x1FE690u, {ref, name, type});
    };
    // an empty list: three cleared words and its vtable word at +0xC
    const auto emptyList = [&](uint32_t list, uint32_t vtable) {
        g.st32(list + 0xC, vtable);
        g.st32(list, 0);
        g.st32(list + 8, 0);
        g.st32(list + 4, 0);
    };

    g.st32(inv + 4, 0x6994B0u);
    g.st32(inv, 1);
    g.st32(inv + 8, 0);
    for (uint32_t list = inv + 0xC; list <= inv + 0x5C; list += 0x10)
        emptyList(list, listVtable);
    for (uint32_t o = 0x6C; o <= 0x78; o += 4)
        g.st32(inv + o, 0);
    emptyList(inv + 0x9C, 0x6994E8u);
    g.st32(inv + 0xAC, 1);
    emptyList(inv + 0xB0, 0x6994D0u);
    for (uint32_t o = 0xC0; o <= 0xE4; o += 4)
        g.st32(inv + o, 0);
    g.stf(inv + 0xD0, fbits(0x3F400000u)); // 0.75

    // the address registers the stores above leave, as the first call sees them
    setReg(ctx, 7, listVtable);
    setReg(ctx, 8, inv + 0x4C);
    setReg(ctx, 9, inv + 0x9C);
    setReg(ctx, 10, 0x6994D0u);
    setReg(ctx, 11, 0x6994E8u);
    makeRef(0x6CBD80u, 0x699398u, handleType); // MsgItemEquipped
    makeRef(0x6CBD88u, 0x6993B8u, handleType); // MsgWeaponBroken
    makeRef(0x6CBD90u, 0x6993C8u, 0x6993E0u);  // MsgGiveInitialEquip, ""
    subscribe(0x6CBD90u);
    call(rdram, ctx, runtime, 0x3124F4u, {inv + 0x7C, 0, 0x20});
    subscribe(0x6BF880u);
    subscribe(0x6BF888u);
    subscribe(0x6F86D0u);
    subscribe(0x6F86C8u);
    makeRef(0x6B46F8u, 0x6993E8u, 0); // PlayerTorchOn
    makeRef(0x6B4700u, 0x6993F8u, 0); // PlayerTorchOff
    makeRef(0x6B4720u, 0x699408u, 0); // RadioStaticEnable
    makeRef(0x6B4728u, 0x699420u, 0); // RadioStaticDisable
    subscribe(0x6B46F8u);
    subscribe(0x6B4700u);
    subscribe(0x6B4720u);
    subscribe(0x6B4728u);
    call(rdram, ctx, runtime, 0x190230u, {inv});
    ret(ctx, inv);
}
} // namespace fn_0018ca18

// ===== 0x18CD18 DestroyInventory_18CD18 (was 0018cd18_DestroyInventory_18CD18.cpp) =====
// 0x18CD18 DestroyInventory_18CD18(inv, flags): the inventory's destructor: back to its base vtable (0x6994B0 at
// +4), its message ids cleared (func_1FEB08) and released from its ref list (ReleaseRef) as below, +0x7C..+0x9B
// cleared, its eight lists (+0xB0, +0x9C, +0x5C .. +0xC: count, head, tail, type; nodes next +4 / prev +8) given
// their list types and emptied (each node unlinked and freed), then the base destructor Dtor_6A35D0(inv, flags).
// Returns what that leaves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_0018cd18 {
PS2X_DECOMP(0x18CD18, DestroyInventory_18CD18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inv = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const auto clear = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FEB08u, {id}); };
    const auto release = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FEC30u, {inv, id}); }; // ReleaseRef
    const auto empty = [&](uint32_t list, uint32_t type) {
        g.st32(list + 0xC, type);
        while (const uint32_t node = g.ld32(list + 4))
        {
            const uint32_t prev = g.ld32(node + 8), next = g.ld32(node + 4);
            g.st32(prev == 0 ? list + 4 : prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            g.st32(after == 0 ? list + 8 : after + 8, before);
            call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
            g.st32(list, g.ld32(list) - 1);
        }
    };

    g.st32(inv + 4, 0x6994B0u);
    clear(0x6CBD80u);
    clear(0x6CBD88u);
    release(0x6CBD90u);
    clear(0x6CBD90u);
    release(0x6BF880u);
    release(0x6BF888u);
    release(0x6F86D0u);
    release(0x6F86C8u);
    release(0x6B4700u);
    release(0x6B46F8u);
    clear(0x6B46F8u);
    clear(0x6B4700u);
    release(0x6B4720u);
    release(0x6B4728u);
    clear(0x6B4720u);
    clear(0x6B4728u);
    call(rdram, ctx, runtime, 0x3124F4u, {inv + 0x7C, 0, 0x20}); // memset
    empty(inv + 0xB0, 0x6994D0u);
    empty(inv + 0x9C, 0x6994E8u);
    for (uint32_t list = inv + 0x5C; list >= inv + 0xC; list -= 0x10)
        empty(list, 0x699500u);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1FF188u, {inv, flags})), retVoid(ctx)); // Dtor_6A35D0
}
} // namespace fn_0018cd18

// ===== 0x18D238 HandleMessage_18D238 (was 0018d238_HandleMessage_18D238.cpp) =====
// 0x18D238 HandleMessage_18D238(inv, msg): the inventory's messages. 0x6BF888 marks it busy (+0xAC = 1);
// 0x6F86D0 also clears the name +0x7C and runs func_18E9F8; 0x6F86C8 exports the names (ExportNames_191080) and runs
// func_18E470; while busy, 0x6BF880 syncs the name (SyncName_190FE0) and clears +0xAC. With a pending use (+0xC4,
// on +0xC8) the tick 0x6F8880 adds the frame time ((Addr6F8948 0x1D8030)+8) to +0xCC and, past +0xD0, fires the
// object's vtable entry +0x30/+0x34 (use, object), clears both, drops the tick (ReleaseRef) and reads the ref
// 0x6B46C8. MsgGiveInitialEquip (0x6CBD90) spawns the radio / torch items +0xD8 / +0xD4 when missing
// (SpawnNamed_18DBA8 with the names 0x338B18 / 0x338B14; after a new torch also 0x338B1C / 0x338B20 and 0x338B28),
// then sets their on flags (+0x68) from the player state. PlayerTorchOff / On (0x6B4700 / 0x6B46F8) and
// RadioStaticDisable / Enable (0x6B4728 / 0x6B4720) clear / set those flags; 0x6F8908 ends the shown item +0xDC
// (func_204108(0), func_1FD0E0(0), func_2012A0, ReleaseRef). Returns the last callee's answer or what the game
// leaves in v0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0018d238 {
PS2X_DECOMP(0x18D238, HandleMessage_18D238, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inv = arg(ctx, 0);
    const uint32_t msg = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id); // a2 = the id, as the callees below see it
    const uint32_t torch = inv + 0xD4, radio = inv + 0xD8;

    if (id == g.ld32(0x6BF888u))
    {
        g.st32(inv + 0xAC, 1);
        return ret(ctx, 1);
    }
    if (id == g.ld32(0x6F86D0u))
    {
        g.st8(inv + 0x7C, 0);
        g.st32(inv + 0xAC, 1);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x18E9F8u, {inv})), retVoid(ctx));
    }
    if (id == g.ld32(0x6F86C8u))
    {
        call(rdram, ctx, runtime, 0x191080u, {inv, inv + 0x7C});
        return (static_cast<void>(call(rdram, ctx, runtime, 0x18E470u, {inv})), retVoid(ctx));
    }
    if (g.ld32(inv + 0xAC) != 0 && id == g.ld32(0x6BF880u))
    {
        const uint32_t answer = call(rdram, ctx, runtime, 0x190FE0u, {inv});
        g.st32(inv + 0xAC, 0);
        return ret(ctx, answer);
    }

    const uint32_t tick = 0x6F8880u;
    setReg(ctx, 5, id);
    if (g.ld32(inv + 0xC4) != 0 && id == g.ld32(tick))
    {
        const uint32_t timing = call(rdram, ctx, runtime, 0x1D8030u);
        // PS2RECOMP-QUIRK: add.s goes through the recompiler's FPU helper.
        ctx->f[0] = g.ldf(timing + 8);
        ctx->f[1] = add_s(g.ldf(inv + 0xCC), ctx->f[0]);
        ctx->f[2] = g.ldf(inv + 0xD0);
        g.stf(inv + 0xCC, ctx->f[1]);
        if (!lt_s(ctx->f[2], ctx->f[1]))
            return ret(ctx, timing);
        const uint32_t object = g.ld32(inv + 0xC8);
        const uint32_t use = g.ld32(inv + 0xC4);
        const uint32_t vtable = g.ld32(object + 0x30);
        const int16_t adjust = int16_t(g.ld16(vtable + 0x30));
        call(rdram, ctx, runtime, g.ld32(vtable + 0x34), {object + uint32_t(int32_t(adjust)), use, object});
        g.st32(inv + 0xC4, 0);
        g.st32(inv + 0xC8, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {inv, tick});
        // reads the ref 0x6B46C8 into {ref, &flag} with flag = 1 on the stack
        const uint32_t ref = g.ld32(0x6B46C8u);
        const uint32_t pair = frame.at(0), flag = frame.at(0x10);
        g.st32(flag, 1);
        if (ref == g.ld32(0x701A70u))
            return ret(ctx, 1);
        if (g.ld32(ref) == 0)
            return ret(ctx, 0);
        g.st32(pair, ref);
        g.st32(pair + 4, flag);
        return (static_cast<void>(call(rdram, ctx, runtime, 0x1FF460u, {pair, ref, flag})), retVoid(ctx));
    }

    if (id == g.ld32(0x6CBD90u)) // MsgGiveInitialEquip
    {
        bool newTorch = false;
        if (g.ld32(radio) == 0)
        {
            const uint32_t name = g.ld32(0x338B18u);
            setReg(ctx, 8, 1);
            g.st32(radio, call(rdram, ctx, runtime, 0x18DBA8u, {inv, name, name, 1}));
        }
        if (g.ld32(torch) == 0)
        {
            const uint32_t name = g.ld32(0x338B14u);
            setReg(ctx, 8, 1);
            newTorch = true;
            g.st32(torch, call(rdram, ctx, runtime, 0x18DBA8u, {inv, name, name, 1}));
        }
        if (newTorch)
        {
            setReg(ctx, 8, 0);
            call(rdram, ctx, runtime, 0x18DBA8u, {inv, g.ld32(0x338B1Cu), g.ld32(0x338B20u), 1});
            const uint32_t name = g.ld32(0x338B28u);
            setReg(ctx, 8, 1);
            call(rdram, ctx, runtime, 0x18DBA8u, {inv, name, name, 1});
        }
        const uint32_t player = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
        uint32_t torchOn = 0;
        if (g.ld32(player + 0x1988) != 0)
            torchOn = g.ld32(player + 0x198C) == 0 ? 1 : 0;
        g.st32(g.ld32(torch) + 0x68, torchOn);
        const uint32_t radioItem = g.ld32(radio);
        g.st32(radioItem + 0x68, g.ld32(player + 0x1524));
        return ret(ctx, radioItem);
    }
    // sets or clears an item's on flag when it exists; v0 is the lui / constant the game leaves
    const auto setOn = [&](uint32_t slot, uint32_t on) {
        const uint32_t item = g.ld32(slot);
        if (item != 0)
            g.st32(item + 0x68, on);
        return ret(ctx, on ? 1 : 0x6B0000u);
    };
    if (id == g.ld32(0x6B4700u)) // PlayerTorchOff
        return setOn(torch, 0);
    if (id == g.ld32(0x6B46F8u)) // PlayerTorchOn
        return setOn(torch, 1);
    if (id == g.ld32(0x6B4728u)) // RadioStaticDisable
        return setOn(radio, 0);
    if (id == g.ld32(0x6B4720u)) // RadioStaticEnable
        return setOn(radio, 1);
    const uint32_t endShow = 0x6F8908u;
    if (id != g.ld32(endShow))
        return ret(ctx, g.ld32(endShow));
    if (g.ld32(inv + 0xDC) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x204108u, {0});
    call(rdram, ctx, runtime, 0x1FD0E0u, {0});
    call(rdram, ctx, runtime, 0x2012A0u);
    const uint32_t answer = call(rdram, ctx, runtime, 0x1FEC30u, {inv, endShow});
    g.st32(inv + 0xDC, 0);
    ret(ctx, answer);
}
} // namespace fn_0018d238

// ===== 0x18D538 FindOrAddNamed_18D538 (was 0018d538_FindOrAddNamed_18D538.cpp) =====
// 0x18D538 FindOrAddNamed_18D538(table, name): looks for an entry with name's hash (IdHash (0x197100)(name, -1), 0
// without a name) at +0x24 and the same name (StrEqualNoCase (0x1971A0)) in the list table+0xB0 {count, head, tail;
// nodes {entry, next, prev}}. A found entry gets its use count +0x30 raised. Otherwise it makes a 0x34-byte entry
// (func_2023C0 (0x2023C0)(0x34, 2)), copies a non-empty name into it (TerminateThenHook731098 (0x206E68)(entry,
// name, 0x21)) and hashes it into +0x24, formats the file name into a stack buffer with the hook 0x73108C (fmt
// 0x699448), loads it with table+0xC0 = entry (LoadEntryContents (0x1FE088)(buf, 0), CreateFromEntry (0x1FDFC0)
// (buf, 0, 0, 0, 0, 0) -> entry+0x28), appends a node (func_202160 (0x202160)(12)), and counts the entry and table
// up. v0 = the entry's +0x2C.
#include "ps2x_decomp.h"
namespace fn_0018d538 {
PS2X_DECOMP(0x18D538, FindOrAddNamed_18D538, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t buffer = frame.at(0);
    const uint32_t hash = name != 0 ? call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu}) : 0;
    const uint32_t list = table + 0xB0;
    uint32_t found = 0;
    for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash != g.ld32(entry + 0x24))
            continue;
        if (call(rdram, ctx, runtime, 0x1971A0u, {entry, name}) != 0)
        {
            found = entry;
            break;
        }
    }
    if (found != 0)
    {
        const uint32_t uses = g.ld32(found + 0x30) + 1;
        const uint32_t result = g.ld32(found + 0x2C);
        g.st32(found + 0x30, uses);
        return ret(ctx, result);
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x34, 2});
    g.st32(entry + 0x24, 0);
    g.st32(entry + 0x28, 0);
    g.st32(entry + 0x2C, 0);
    g.st32(entry + 0x30, 0);
    if (name != 0 && g.ld8(name) != 0)
    {
        call(rdram, ctx, runtime, 0x206E68u, {entry, name, 0x21});
        g.st32(entry + 0x24, call(rdram, ctx, runtime, 0x197100u, {entry, 0xFFFFFFFFu}));
    }
    const uint32_t format = g.ld32(0x73108Cu);
    setReg(ctx, 2, format);
    setReg(ctx, 3, 0x730000u);
    call(rdram, ctx, runtime, format, {buffer, 0x699448u, name});
    g.st32(table + 0xC0, entry);
    call(rdram, ctx, runtime, 0x1FE088u, {buffer, 0});
    const uint32_t made = call(rdram, ctx, runtime, 0x1FDFC0u, {buffer, 0, 0, 0, 0, 0});
    g.st32(table + 0xC0, 0);
    g.st32(entry + 0x28, made);
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {12});
    const uint32_t tail = g.ld32(list + 8);
    g.st32(node + 0, entry);
    g.st32(node + 8, tail);
    g.st32(node + 4, 0);
    if (tail != 0)
        g.st32(tail + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    const uint32_t uses = g.ld32(entry + 0x30) + 1;
    const uint32_t count = g.ld32(table + 0xB0) + 1;
    const uint32_t result = g.ld32(entry + 0x2C);
    g.st32(entry + 0x30, uses);
    g.st32(table + 0xB0, count);
    ret(ctx, result);
}
} // namespace fn_0018d538

// ===== 0x18D700 Release_18D700 (was 0018d700_Release_18D700.cpp) =====
// 0x18D700 Release_18D700(obj, item): drops one use of item (+0x30). When none are left it unlinks item's node from
// the list obj+0xB0 (head +4, tail +8, count +0; node {item, next, prev}) and deletes it, hands item+0x2C's ring
// (+4) to AddOnce_702CF8 (0x2042F0), clears item+0x2C / +0x28, calls the function at 0x73108C(&local, 0x699448,
// item) and Chain1FD040_1FE170 (0x1FE118)(&local), deletes item and, the first time (obj+0xDC clear), calls
// Call1FECD8IfNot701A70 (0x1FF260)(obj, 0x6F8908, 0, 0) and sets obj+0xDC. item is kept in its stack slot (sp+0x40)
// and read back from there like the game does.
#include "ps2x_decomp.h"
namespace fn_0018d700 {
PS2X_DECOMP(0x18D700, Release_18D700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t slot = frame.at(0x40), local = frame.at(0);
    g.st32(slot, arg(ctx, 1));
    const uint32_t first = g.ld32(slot);
    if (first == 0)
        return retVoid(ctx);
    g.st32(first + 0x30, g.ld32(first + 0x30) - 1);
    const uint32_t item = g.ld32(slot);
    const uint32_t uses = g.ld32(item + 0x30);
    if (uses != 0)
        return ret(ctx, uses);
    const uint32_t list = obj + 0xB0;
    uint32_t node = g.ld32(list + 4);
    while (node != 0 && g.ld32(node) != item)
        node = g.ld32(node + 4);
    if (node != 0)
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
    const uint32_t ring = g.ld32(g.ld32(slot) + 0x2C);
    call(rdram, ctx, runtime, 0x2042F0u, {ring != 0 ? ring + 4 : 0});
    g.st32(g.ld32(slot) + 0x2C, 0);
    g.st32(g.ld32(slot) + 0x28, 0);
    call(rdram, ctx, runtime, g.ld32(0x73108Cu), {local, 0x699448u, g.ld32(slot)});
    call(rdram, ctx, runtime, 0x1FE118u, {local});
    if (g.ld32(slot) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(slot)});
    const uint32_t done = g.ld32(obj + 0xDC);
    if (done != 0)
        return ret(ctx, done);
    call(rdram, ctx, runtime, 0x1FF260u, {obj, 0x6F8908u, 0, 0});
    g.st32(obj + 0xDC, 1);
    ret(ctx, 1u);
}
} // namespace fn_0018d700

// ===== 0x18D858 FindOrAddNamed_18D858 (was 0018d858_FindOrAddNamed_18D858.cpp) =====
// 0x18D858 FindOrAddNamed_18D858(unused, list, name, name2, create, atFront): looks the pair (name, name2) up in the list
// (count, head, tail; node {entry, next, prev}): an entry matches by IdHash (0x197100)(name, -1) against entry+0x24 and
// StrEqualNoCase (0x1971A0)(name, entry), and, when name2 is set, by its hash against entry+0x4C and
// StrEqualNoCase(name2, entry+0x28). When it is missing and create is set, allocates a 0x6C-byte entry (func_2023C0
// (0x2023C0)(0x6C, 2)) with +0x50 = 6, +0x54 = 0x12 and +0x58..+0x68 cleared, copies in the names (TerminateThenHook731098
// (0x206E68)(dst, name, 0x21), an empty string for a missing one) with their hashes, and links it in a new 12-byte node
// (func_202160 (0x202160)(0xC)) at the front (atFront) or the back. v0 = the entry (0 when none).
#include "ps2x_decomp.h"
namespace fn_0018d858 {
PS2X_DECOMP(0x18D858, FindOrAddNamed_18D858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 1);
    const uint32_t name = arg(ctx, 2);
    const uint32_t name2 = arg(ctx, 3);
    const uint32_t create = arg(ctx, 4);
    const uint32_t atFront = arg(ctx, 5);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), atFront);
    const auto hashOf = [&](uint32_t text) { return call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}); };
    const uint32_t hash = name != 0 ? hashOf(name) : 0;
    const uint32_t hash2 = name2 != 0 ? hashOf(name2) : 0;

    uint32_t found = 0;
    for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash != g.ld32(entry + 0x24) || call(rdram, ctx, runtime, 0x1971A0u, {name, entry}) == 0)
            continue;
        bool second = true;
        if (name2 != 0)
        {
            const uint32_t e = g.ld32(node);
            second = hash2 == g.ld32(e + 0x4C) && call(rdram, ctx, runtime, 0x1971A0u, {name2, e + 0x28}) != 0;
        }
        if (second)
        {
            found = g.ld32(node);
            break;
        }
    }
    if (create == 0 || found != 0)
        return ret(ctx, found);

    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    g.st32(entry + 0x54, 0x12);
    g.st32(entry + 0x50, 6);
    g.st32(entry + 0x24, 0);
    g.st32(entry + 0x4C, 0);
    for (uint32_t off : {0x58u, 0x5Cu, 0x60u, 0x64u, 0x68u})
        g.st32(entry + off, 0);
    // a name and its hash, or an empty string
    const auto copyName = [&](uint32_t dst, uint32_t text, uint32_t hashAt) {
        if (text != 0 && int8_t(g.ld8(text)) != 0)
        {
            call(rdram, ctx, runtime, 0x206E68u, {dst, text, 0x21});
            g.st32(hashAt, hashOf(dst));
        }
        else
            g.st8(dst, 0);
    };
    copyName(entry, name, entry + 0x24);
    copyName(entry + 0x28, name2, entry + 0x4C);

    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
    g.st32(node, entry);
    if (g.ld32(frame.at(0)) != 0)
    {
        const uint32_t head = g.ld32(list + 4);
        g.st32(node + 8, 0);
        g.st32(node + 4, head);
        if (head != 0)
            g.st32(head + 8, node);
        if (g.ld32(list + 8) == 0)
            g.st32(list + 8, node);
        const uint32_t count = g.ld32(list);
        g.st32(list + 4, node);
        g.st32(list, count + 1);
    }
    else
    {
        const uint32_t tail = g.ld32(list + 8);
        g.st32(node + 8, tail);
        g.st32(node + 4, 0);
        if (tail != 0)
            g.st32(tail + 4, node);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, node);
        const uint32_t count = g.ld32(list);
        g.st32(list + 8, node);
        g.st32(list, count + 1);
    }
    ret(ctx, entry);
}
} // namespace fn_0018d858

// ===== 0x18DAC0 FindItemByName40or50 (was 0018dac0_FindItemByName40or50.cpp) =====
// 0x18DAC0 FindItemByName40or50(obj, name): h = IdHash (0x197100)(name, -1), or 0 for no name (all 64
// bits); returns the first item of the list obj->+0x40, else of obj->+0x50 (entries {item +0, next +4}), with
// item->+0x4C == h (all 64 bits) and StrEqualNoCase (0x1971A0)(name, item + 0x28) non-zero (all 64 bits); else 0
#include "ps2x_decomp.h"
namespace fn_0018dac0 {
PS2X_DECOMP(0x18DAC0, FindItemByName40or50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t nameWhole = reg64(ctx, 5);
    uint64_t h = 0;
    if (nameWhole != 0)
    {
        setReg64(ctx, 4, nameWhole);
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x197100u);
        h = reg64(ctx, 2);
    }
    uint32_t found = 0;
    for (uint32_t list : {0x40u, 0x50u})
    {
        if (list == 0x50u && found != 0)
            break;
        for (uint32_t e = g.ld32(obj + list); e != 0; e = g.ld32(e + 4))
        {
            const uint32_t item = g.ld32(e);
            if (h != sext(g.ld32(item + 0x4C)))
                continue;
            setReg64(ctx, 4, nameWhole);
            setReg(ctx, 5, item + 0x28);
            call(rdram, ctx, runtime, 0x1971A0u);
            if (reg64(ctx, 2) != 0)
            {
                found = g.ld32(e);
                break;
            }
        }
    }
    ret(ctx, found);
}
} // namespace fn_0018dac0

// ===== 0x18DBA8 SpawnNamed_18DBA8 (was 0018dba8_SpawnNamed_18DBA8.cpp) =====
// 0x18DBA8 SpawnNamed_18DBA8(mgr, name, path, known, extra): finds or adds the named entry (FindOrAddNamed_18D538
// (0x18D538), all five arguments) and spawns by its kind +0x44 (jump table 0x699460): 0 Spawn_1904E8, 1
// AddEntry_190560, 2 Spawn_18DDE8, 3 SpawnFrom_190648, 4 Spawn_1906E0, 5 Spawn_190468 (mgr, name, path, entry,
// extra); other kinds spawn nothing. Without known it records the path: a {copy, IdHash (0x197100)(copy, -1)} pair
// (func_2023C0 (0x2023C0)(8, 2), the copy from func_202490 (0x202490)(length + 1, 2) and TerminateThenHook731098
// (0x206E68), the length from the hook in 0x7310BC) appended to the list at mgr+0x9C (count, head, tail; nodes
// {pair, next, prev} from func_202160 (0x202160)(0xC)). Then it looks for the name in the list at mgr+0xB4 (nodes
// {obj, next}; obj+0x24 = IdHash(name, -1), StrEqualNoCase (0x1971A0)) and hands the match (or 0) to Release_18D700
// (0x18D700)(mgr, match). Returns the spawned object.
#include "ps2x_decomp.h"
namespace fn_0018dba8 {
PS2X_DECOMP(0x18DBA8, SpawnNamed_18DBA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mgr = arg(ctx, 0);
    const uint32_t name = arg(ctx, 1);
    const uint32_t path = arg(ctx, 2);
    const uint32_t known = arg(ctx, 3);
    const uint32_t extra = arg(ctx, 4);
    const Frame frame(ctx, 0x80);
    const uint32_t entry = call(rdram, ctx, runtime, 0x18D538u);
    static const uint32_t kSpawn[6] = {0x1904E8u, 0x190560u, 0x18DDE8u, 0x190648u, 0x1906E0u, 0x190468u};
    const uint32_t kind = g.ld32(entry + 0x44);
    uint32_t spawned = 0;
    if (kind < 6)
        spawned = call(rdram, ctx, runtime, kSpawn[kind], {mgr, name, path, entry, extra});
    else
        setReg(ctx, 7, entry);

    if (known == 0)
    {
        const uint32_t pair = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
        const uint32_t list = mgr + 0x9C; // +0 count, +4 head, +8 tail
        const uint32_t size = call(rdram, ctx, runtime, g.ld32(0x7310BCu), {path}) + 1;
        const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {size, 2});
        g.st32(pair, copy);
        call(rdram, ctx, runtime, 0x206E68u, {copy, path, size});
        g.st32(pair + 4, call(rdram, ctx, runtime, 0x197100u, {g.ld32(pair), 0xFFFFFFFFu}));
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
        g.st32(node, pair);
        const uint32_t tail = g.ld32(list + 8);
        g.st32(node + 4, 0);
        g.st32(node + 8, tail);
        if (g.ld32(list + 8) != 0)
            g.st32(g.ld32(list + 8) + 4, node);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, node);
        g.st32(list + 8, node);
        g.st32(mgr + 0x9C, g.ld32(mgr + 0x9C) + 1);
    }

    const uint32_t hash = name != 0 ? call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu}) : 0;
    uint32_t match = 0;
    for (uint32_t node = g.ld32(mgr + 0xB4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t obj = g.ld32(node);
        if (hash == g.ld32(obj + 0x24) && call(rdram, ctx, runtime, 0x1971A0u, {obj, name}) != 0)
        {
            match = obj;
            break;
        }
    }
    call(rdram, ctx, runtime, 0x18D700u, {mgr, match});
    ret(ctx, spawned);
}
} // namespace fn_0018dba8

// ===== 0x18DDE8 Spawn_18DDE8 (was 0018dde8_Spawn_18DDE8.cpp) =====
// 0x18DDE8 Spawn_18DDE8(obj, a, b, desc, e): makes an entry with func_18D858 (0x18D858)(obj, obj+0x3C, a, b, 1, e)
// and copies desc's kind +0x44, type +0x48, scale +0x98 and value +0x9C (twice) into it (+0x50 / +0x54 / +0x5C /
// +0x58 / +0x60). Unless kind 2 with type 10, value 999999 or no spread (+0xA0), it moves the value by up to
// value * spread / 100 percent (the remainder of func_281910 (0x281910) by that + 1): down when 0x734FDC is below
// obj+0x3C, else up or down by rand (0x316030). Always ends with DoNothing_1913D0 (0x1913D0)(obj). v0 = the entry (0 if none).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0018dde8 {
PS2X_DECOMP(0x18DDE8, Spawn_18DDE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5), b = reg64(ctx, 6), e = reg64(ctx, 8);
    const uint32_t desc = arg(ctx, 3);
    const Frame frame(ctx, 0x50);
    setReg(ctx, 5, obj + 0x3C);
    setReg64(ctx, 6, a);
    setReg64(ctx, 7, b);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, e);
    const uint32_t entry = call(rdram, ctx, runtime, 0x18D858u);
    setReg(ctx, 4, 2);
    if (entry == 0)
    {
        call(rdram, ctx, runtime, 0x1913D0u, {obj});
        return ret(ctx, 0u);
    }
    const uint32_t kind = g.ld32(desc + 0x44);
    g.st32(entry + 0x50, kind);
    const uint32_t type = g.ld32(desc + 0x48);
    g.st32(entry + 0x54, type);
    ctx->f[0] = g.ldf(desc + 0x98);
    g.stf(entry + 0x5C, ctx->f[0]);
    const uint32_t value = g.ld32(desc + 0x9C);
    g.st32(entry + 0x58, value);
    g.st32(entry + 0x60, g.ld32(desc + 0x9C));
    setReg(ctx, 5, value);
    setReg(ctx, 6, type);
    const uint32_t spread = g.ld32(desc + 0xA0);
    if (!(kind == 2 && type == 10) && value != 999999u && spread != 0)
    {
        ctx->f[2] = cvtsw(static_cast<int32_t>(value));
        if (static_cast<int32_t>(spread) >= 0)
            ctx->f[1] = cvtsw(static_cast<int32_t>(spread));
        else // unsigned to float: halve (keeping the low bit), convert, double
        {
            ctx->f[1] = cvtsw(static_cast<int32_t>((spread >> 1) | (spread & 1)));
            ctx->f[1] = add_s(ctx->f[1], ctx->f[1]);
        }
        ctx->f[0] = mul_s(ctx->f[2], div_s(ctx->f[1], 100.0f));
        const int32_t range = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[1], &range, 4);
        if (range > 0)
        {
            const bool below = static_cast<int32_t>(g.ld32(0x734FDCu)) < static_cast<int32_t>(g.ld32(obj + 0x3C));
            const uint32_t step = call(rdram, ctx, runtime, 0x281910u) % (static_cast<uint32_t>(range) + 1);
            bool up = false;
            if (!below)
                up = (call(rdram, ctx, runtime, 0x316030u) & 1) != 0;
            const uint32_t current = g.ld32(entry + 0x58);
            g.st32(entry + 0x58, up ? current + step : current - step);
        }
    }
    call(rdram, ctx, runtime, 0x1913D0u, {obj});
    ret(ctx, entry);
}
} // namespace fn_0018dde8

// ===== 0x18DF60 LoadEntries_18DF60 (was 0018df60_LoadEntries_18DF60.cpp) =====
// 0x18DF60 LoadEntries_18DF60(owner, list, src): asks src how many entries of kind 0x699478 it has
// (Call1F5340Kind2 0x1F4D48 into a stack word), then for each makes a 0x6C-byte entry (Alloc 0x2023C0 with 2; byte
// +0 and +0x28 = 0, +0x50 = 6, +0x54 = 0x12, the other words +0x24 / +0x4C / +0x58..+0x68 = 0), fills it
// (Call1F53D0Kind8 0x1F4E70)(src, index, entry, &word) and appends it to list {count +0, head +4, tail +8} in a
// 12-byte link {entry, next +4, prev +8} (Alloc 0x202160). Nothing when src or list is null.
#include "ps2x_decomp.h"
namespace fn_0018df60 {
PS2X_DECOMP(0x18DF60, LoadEntries_18DF60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t list64 = reg64(ctx, 5), src64 = reg64(ctx, 6);
    const uint32_t list = arg(ctx, 1), src = arg(ctx, 2);
    const Frame frame(ctx, 0x80);
    if (src64 == 0)
        return retVoid(ctx);
    setReg(ctx, 5, 0x6A0000u);
    if (list64 == 0)
        return retVoid(ctx);
    const uint32_t count = frame.at(0), word = frame.at(4);
    g.st32(count, 0);
    call(rdram, ctx, runtime, 0x1F4D48u, {src, 0x699478u, count});
    if (g.ld32(count) == 0)
        return retVoid(ctx);
    uint32_t index = 0, length = 0;
    do
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
        g.st32(word, 0);
        g.st32(entry + 0x24, 0);
        g.st32(entry + 0x4C, 0);
        g.st32(entry + 0x50, 6);
        g.st32(entry + 0x54, 0x12);
        for (uint32_t off = 0x58; off <= 0x68; off += 4)
            g.st32(entry + off, 0);
        g.st8(entry, 0);
        g.st8(entry + 0x28, 0);
        call(rdram, ctx, runtime, 0x1F4E70u, {src, index, entry, word});
        const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xC});
        setReg(ctx, 4, link);
        const uint32_t tail = g.ld32(list + 8);
        g.st32(link, entry);
        g.st32(link + 8, tail);
        g.st32(link + 4, 0);
        if (tail != 0)
            g.st32(tail + 4, link);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, link);
        length = g.ld32(list) + 1;
        ++index;
        g.st32(list + 8, link);
        g.st32(list, length);
    } while (index < g.ld32(count));
    ret(ctx, length);
}
} // namespace fn_0018df60

// ===== 0x18E088 ClearLists_18E088 (was 0018e088_ClearLists_18E088.cpp) =====
// 0x18E088 ClearLists_18E088(obj): clears +0x6C..+0x78, +0xD4 and +0xD8, then empties the six lists {count, head,
// tail} at +0xC, +0x1C, +0x2C, +0x3C, +0x4C and +0x5C (nodes {data, next +4, prev +8}): first every node's data is
// freed, then the nodes are unlinked from the head one by one and freed, counting down (OperatorDelete 0x2022E0).
// Returns 0.
#include "ps2x_decomp.h"
namespace fn_0018e088 {
PS2X_DECOMP(0x18E088, ClearLists_18E088, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t free = 0x2022E0u; // OperatorDelete

    for (uint32_t off : {0x6Cu, 0x70u, 0x74u, 0x78u, 0xD4u, 0xD8u})
        g.st32(obj + off, 0);
    for (uint32_t list = obj + 0xC; list <= obj + 0x5C; list += 0x10)
    {
        // the data
        for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
            if (const uint32_t data = g.ld32(node); data != 0)
                call(rdram, ctx, runtime, free, {data});
        // the nodes
        while (const uint32_t node = g.ld32(list + 4))
        {
            const uint32_t prev = g.ld32(node + 8);
            const uint32_t next = g.ld32(node + 4);
            if (prev == 0)
                g.st32(list + 4, next);
            else
                g.st32(prev + 4, next);
            const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
            if (after == 0)
                g.st32(list + 8, before);
            else
                g.st32(after + 8, before);
            call(rdram, ctx, runtime, free, {node});
            g.st32(list, g.ld32(list) - 1);
        }
    }
    ret(ctx, 0);
}
} // namespace fn_0018e088

// ===== 0x18E470 PublishInventory_18E470 (was 0018e470_PublishInventory_18E470.cpp) =====
// 0x18E470 PublishInventory_18E470(inv): publishes the inventory's six lists (+0xC .. +0x5C, 16 bytes each: count,
// head +4; nodes {value, next +4}) to the menu tree. For each list it walks FindOrCreate_6B4144's root by the names
// at 0x338AE4, 0x338AE8 and the list's own name (0x338AEC + 4 * i) with FindOrAddByName(.., 1); when that node is
// there it is emptied (DeleteListItems), given the count (Call1F5080Mode2Ref(node, 0x699478, count)) and each value
// in order (Call1F50E8Mode8(node, index, value, 0x6C)). Then the root's 0x338AE4 node gets four texts
// (Call1F5080Mode7_1F4C58(node, the name at 0x338B04 + 4 * k, inv+0x6C+4k's +0x28, or 0x6993E0 without one)).
// Returns what the last call leaves.
#include "ps2x_decomp.h"
namespace fn_0018e470 {
PS2X_DECOMP(0x18E470, PublishInventory_18E470, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inv = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), inv + 0x5C);
    const auto findOrAdd = [&](uint32_t parent, uint32_t nameAt) {
        return call(rdram, ctx, runtime, 0x1F4F58u, {parent, g.ld32(nameAt), 1}); // FindOrAddByName
    };
    const auto root = [&]() { return call(rdram, ctx, runtime, 0x1F48D0u); }; // FindOrCreate_6B4144

    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t list = inv + 0xC + 0x10 * i;
        uint32_t node = findOrAdd(root(), 0x338AE4u);
        node = node != 0 ? findOrAdd(node, 0x338AE8u) : 0;
        node = node != 0 ? findOrAdd(node, 0x338AECu + 4 * i) : 0;
        if (node == 0 || list == 0)
            continue;
        call(rdram, ctx, runtime, 0x1F4B28u, {node}); // DeleteListItems
        call(rdram, ctx, runtime, 0x1F4BE0u, {node, 0x699478u, g.ld32(list)}); // Call1F5080Mode2Ref
        uint32_t index = 0;
        for (uint32_t item = g.ld32(list + 4); item != 0; item = g.ld32(item + 4), ++index)
            call(rdram, ctx, runtime, 0x1F4CF8u, {node, index, g.ld32(item), 0x6C}); // Call1F50E8Mode8
    }

    const uint32_t node = findOrAdd(root(), 0x338AE4u);
    uint32_t last = 0;
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t text = g.ld32(inv + 0x6C + 4 * k);
        last = call(rdram, ctx, runtime, 0x1F4C58u, {node, g.ld32(0x338B04u + 4 * k), text != 0 ? text + 0x28 : 0x6993E0u});
    }
    ret(ctx, last);
}
} // namespace fn_0018e470

// ===== 0x18E9F8 LoadInventory_18E9F8 (was 0018e9f8_LoadInventory_18E9F8.cpp) =====
// 0x18E9F8 LoadInventory_18E9F8(inv): reloads the inventory from the shared variable group (FindOrCreate_6B4144):
// after ClearLists_18E088, each of the six lists (inv+0xC, +0x1C .. +0x5C, 16 bytes apart) is loaded
// (LoadEntries_18DF60) from the variable named at 0x338AEC.. 0x338B00 under 0x338AE4 / 0x338AE8. Then it deselects,
// selects the item named by 0x338B04 (when that names one), and looks up the items named by 0x338B08 / 0x338B0C /
// 0x338B10 into +0x70 / +0x74 / +0x78 (FindItemByName40or50; 0 for no name). Finally +0xD4 / +0xD8 become the
// first items of the +0x1C list whose hash (+0x4C, IdHash) and name (+0x28, any case) match the names at 0x338B14 /
// 0x338B18. Returns what the last lookup leaves in v0.
#include "ps2x_decomp.h"
namespace fn_0018e9f8 {
PS2X_DECOMP(0x18E9F8, LoadInventory_18E9F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inv = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t text = frame.at(0);
    const auto named = [&](uint32_t parent, uint32_t name) { return call(rdram, ctx, runtime, 0x1F4F58u, {parent, g.ld32(name), 1}); }; // FindOrAddByName
    const auto root = [&]() { return named(call(rdram, ctx, runtime, 0x1F48D0u, {}), 0x338AE4u); }; // FindOrCreate_6B4144

    call(rdram, ctx, runtime, 0x18E088u, {inv}); // ClearLists_18E088
    for (uint32_t k = 0; k < 6; ++k)
    {
        const uint32_t top = root();
        const uint32_t section = top != 0 ? named(top, 0x338AE8u) : 0u;
        const uint32_t list = section != 0 ? named(section, 0x338AECu + 4 * k) : 0u;
        call(rdram, ctx, runtime, 0x18DF60u, {inv, inv + 0xC + 0x10 * k, list}); // LoadEntries_18DF60
    }
    g.st32(text, 0);
    const uint32_t top = root();
    call(rdram, ctx, runtime, 0x18F520u, {inv, 0}); // SelectItem_18F520
    // the text of a named variable, or 0 when missing or empty
    const auto readName = [&](uint32_t name) {
        g.st32(text, 0);
        call(rdram, ctx, runtime, 0x1F4DF8u, {top, g.ld32(name), text}); // Call1F5340Kind7b
        const uint32_t s = g.ld32(text);
        return s != 0 && g.ld8(s) != 0 ? s : 0u;
    };
    const auto findItem = [&](uint32_t s) { return call(rdram, ctx, runtime, 0x18DAC0u, {inv, s}); }; // FindItemByName40or50
    if (const uint32_t s = readName(0x338B04u); s != 0)
        call(rdram, ctx, runtime, 0x18F520u, {inv, findItem(s)});
    else
        g.st32(inv + 0x6C, 0);
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t s = readName(0x338B08u + 4 * k);
        g.st32(inv + 0x70 + 4 * k, s != 0 ? findItem(s) : 0u);
    }

    uint32_t v0 = 0;
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t name = g.ld32(0x338B14u + 4 * k);
        v0 = 0x340000u;
        const uint32_t hash = name != 0 ? (v0 = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu})) : 0u; // IdHash
        uint32_t found = 0;
        for (uint32_t node = g.ld32(inv + 0x1C + 4); node != 0; node = g.ld32(node + 4))
        {
            const uint32_t item = g.ld32(node);
            if ((v0 = g.ld32(item + 0x4C)) != hash)
                continue;
            if ((v0 = call(rdram, ctx, runtime, 0x1971A0u, {name, item + 0x28})) != 0) // StrEqualNoCase
            {
                found = g.ld32(node);
                break;
            }
        }
        g.st32(inv + 0xD4 + 4 * k, found);
    }
    ret(ctx, v0);
}
} // namespace fn_0018e9f8

// ===== 0x18EEE0 LoadNames_18EEE0 (was 0018eee0_LoadNames_18EEE0.cpp) =====
// 0x18EEE0 LoadNames_18EEE0(obj, name): finds the group named by the word 0x338AE4 under FindOrCreate_6B4144
// (0x1F48D0) and name under it (FindOrAddByName (0x1F4F58)(parent, name, 1 / 0)). For each of its kind-2 entries
// 0x699480 (Call1F5340Kind2 (0x1F4D48) gives the count, Call1F53D0Kind7 (0x1F4E48)(group, i, &text) each text) it
// makes an {copy, hash} pair (0x2023C0 (8, 2); the copy sized by the function at 0x7310BC + 1, 0x202490, filled by
// TerminateThenHook731098 (0x206E68); IdHash (0x197100)(copy, -1)) and appends it in a new 12-byte node (0x202160)
// to the list obj+0x9C (count +0, head +4, tail +8). v0 = the new count (0 when nothing was found).
#include "ps2x_decomp.h"
namespace fn_0018eee0 {
PS2X_DECOMP(0x18EEE0, LoadNames_18EEE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    const uint32_t root = call(rdram, ctx, runtime, 0x1F48D0u);
    const uint32_t parent = call(rdram, ctx, runtime, 0x1F4F58u, {root, g.ld32(0x338AE4u), 1});
    if (parent == 0)
        return ret(ctx, 0u);
    setReg(ctx, 4, parent);
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 0);
    const uint32_t group = call(rdram, ctx, runtime, 0x1F4F58u);
    if (group == 0)
        return ret(ctx, 0u);
    const uint32_t countSlot = frame.at(0), textSlot = frame.at(4), list = obj + 0x9C;
    g.st32(countSlot, 0);
    call(rdram, ctx, runtime, 0x1F4D48u, {group, 0x699480u, countSlot});
    if (g.ld32(countSlot) == 0)
        return retVoid(ctx);
    uint32_t i = 0, total;
    do
    {
        g.st32(textSlot, 0);
        call(rdram, ctx, runtime, 0x1F4E48u, {group, i, textSlot});
        const uint32_t pair = call(rdram, ctx, runtime, 0x2023C0u, {8, 2});
        const uint32_t text = g.ld32(textSlot);
        const uint32_t size = call(rdram, ctx, runtime, g.ld32(0x73108Cu + 0x30), {text}) + 1;
        const uint32_t copy = call(rdram, ctx, runtime, 0x202490u, {size, 2});
        g.st32(pair, copy);
        call(rdram, ctx, runtime, 0x206E68u, {copy, text, size});
        g.st32(pair + 4, call(rdram, ctx, runtime, 0x197100u, {g.ld32(pair), 0xFFFFFFFFu}));
        const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
        g.st32(node, pair);
        const uint32_t tail = g.ld32(list + 8);
        g.st32(node + 4, 0);
        g.st32(node + 8, tail);
        if (g.ld32(list + 8) != 0)
            g.st32(g.ld32(list + 8) + 4, node);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, node);
        g.st32(list + 8, node);
        ++i;
        total = g.ld32(obj + 0x9C) + 1;
        const uint32_t count = g.ld32(countSlot);
        g.st32(obj + 0x9C, total);
        if (!(i < count))
            break;
    } while (true);
    ret(ctx, total);
}
} // namespace fn_0018eee0

// ===== 0x18F060 FreeLists_18F060 (was 0018f060_FreeLists_18F060.cpp) =====
// 0x18F060 FreeLists_18F060(obj): the list at obj+0x9C {count, head +4, tail +8; node {data, next +4, prev +8}}: first
// every node's data is freed along with the block it points to (OperatorDelete (0x2022E0); the pointer is cleared),
// then the nodes are unlinked from the head one by one, freed, and the count lowered until the list is empty.
#include "ps2x_decomp.h"
namespace fn_0018f060 {
PS2X_DECOMP(0x18F060, FreeLists_18F060, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), list = obj + 0x9C;
    const Frame frame(ctx, 0x40);
    for (uint32_t node = g.ld32(obj + 0xA0); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t data = g.ld32(node);
        if (data == 0)
            continue;
        if (const uint32_t block = g.ld32(data); block != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {block});
            g.st32(data, 0);
        }
        call(rdram, ctx, runtime, 0x2022E0u, {data});
    }
    while (const uint32_t node = g.ld32(list + 4))
    {
        const uint32_t prev = g.ld32(node + 8);
        g.st32(prev == 0 ? list + 4 : prev + 4, g.ld32(node + 4));
        const uint32_t next = g.ld32(node + 4);
        g.st32(next == 0 ? list + 8 : next + 8, g.ld32(node + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        g.st32(list, g.ld32(list) - 1);
    }
    ret(ctx, 0u);
}
} // namespace fn_0018f060

// ===== 0x18F138 UseItem_18F138 (was 0018f138_UseItem_18F138.cpp) =====
// 0x18F138 UseItem_18F138(inventory, entry): uses the item behind entry (entry[0]) by its state (+0x50):
//  - 0 (examine): when the item's name (+0x28) has a matching child in the scene list (0x338AC0), remembers the name
//    (inventory+0xC4), notifies the "examine" ref (0x6B46C8), clears +0xCC and listens for 0x6F8880; returns 1;
//  - 1 (use): for a kind-2 item (+0x54) with uses left (+0x58) and a player (Addr6F8948 ->+0x14), heals the player by
//    +0x5C, adds the item's stats (+0x8C as a percent, +0x90 as a value; both unsigned) when +0x8C is set, releases
//    the inventory's record of it (the +0xB4 list node whose data +0x2C is it) and runs the per-kind handler
//    (+0x50 = 0..5 by the jump table at 0x699490); returns 1, or 0 when not usable;
//  - 2 (consume): unless it has 999999 uses, takes one off; when none are left, notifies 0x6CBD88 with the item,
//    deselects (SelectItem_18F520), forgets it as the current / last item (+0x74 / +0x70), unlinks and frees its node
//    in the item list (+0x3C: count, head, tail) and frees the item; returns 1.
// Any other state, or no entry, returns 0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_0018f138 {
PS2X_DECOMP(0x18F138, UseItem_18F138, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inventory = arg(ctx, 0), entry = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t refPair = frame.at(0), answer = frame.at(0x10);
    // NotifyAndRelease (0x1FF460) on a live ref, with `data` behind it
    const auto notify = [&](uint32_t ref, uint32_t data) {
        if (ref == g.ld32(0x701A70u) || g.ld32(ref) == 0)
            return;
        g.st32(refPair, ref);
        g.st32(refPair + 4, data);
        call(rdram, ctx, runtime, 0x1FF460u, {refPair});
    };
    // PS2RECOMP-QUIRK: cvt.s.w / add.s go through the recompiler's FPU helpers.
    const auto unsignedToFloat = [](uint32_t v) {
        if (int32_t(v) >= 0)
            return cvtsw(int32_t(v));
        const float half = cvtsw(int32_t((v >> 1) | (v & 1)));
        return add_s(half, half);
    };

    if (entry == 0)
        return ret(ctx, 0);
    const uint32_t item = g.ld32(entry);
    const int32_t state = int32_t(g.ld32(item + 0x50));
    if (state == 0)
    {
        if (call(rdram, ctx, runtime, 0x188C78u, {g.ld32(0x338AC0u), item + 0x28, inventory + 0xC8}) == 0) // FindMatchingChild_188C78
            return ret(ctx, 0);
        g.st32(answer, 0);
        g.st32(inventory + 0xC4, g.ld32(entry) + 0x28);
        notify(g.ld32(0x6B46C8u), answer);
        g.st32(inventory + 0xCC, 0);
        call(rdram, ctx, runtime, 0x1FF260u, {inventory, 0x6F8880u, 0, 0x8000}); // Call1FECD8IfNot701A70
        return ret(ctx, 1);
    }
    if (state == 1)
    {
        if (g.ld32(item + 0x54) != 2 || int32_t(g.ld32(item + 0x58)) <= 0)
            return ret(ctx, 0);
        const uint32_t game = call(rdram, ctx, runtime, 0x1D8030u, {}); // Addr6F8948
        if (g.ld32(game + 0x14) == 0)
            return ret(ctx, 0);
        ctx->f[12] = g.ldf(g.ld32(entry) + 0x5C);
        call(rdram, ctx, runtime, 0x126EF8u, {g.ld32(game + 0x14)}); // AddFloatBDCUpToBD8
        const uint32_t record = call(rdram, ctx, runtime, 0x18D538u, {inventory, g.ld32(entry)}); // FindOrAddNamed_18D538
        if (const uint32_t percent = g.ld32(record + 0x8C); percent != 0)
        {
            ctx->f[12] = unsignedToFloat(percent);
            call(rdram, ctx, runtime, 0x1379C8u, {g.ld32(game + 0x14)}); // AddFloat1ABCPercent
            ctx->f[12] = unsignedToFloat(g.ld32(record + 0x90));
            call(rdram, ctx, runtime, 0x137A18u, {g.ld32(game + 0x14)}); // SetFloat1AB4_137A18
        }
        uint32_t found = 0;
        for (uint32_t node = g.ld32(inventory + 0xB4); node != 0; node = g.ld32(node + 4))
        {
            if (g.ld32(g.ld32(node) + 0x2C) == record)
            {
                found = g.ld32(node);
                break;
            }
        }
        call(rdram, ctx, runtime, 0x18D700u, {inventory, found}); // Release_18D700
        switch (g.ld32(g.ld32(entry) + 0x50))
        {
        case 0: call(rdram, ctx, runtime, 0x190998u, {inventory, entry}); break; // RemoveEntry_190998
        case 1: call(rdram, ctx, runtime, 0x190A68u, {inventory, entry, 1}); break; // UseUp_190A68
        case 2: call(rdram, ctx, runtime, 0x190B58u, {inventory, entry}); break; // RemoveKey_190B58
        case 3: call(rdram, ctx, runtime, 0x190C50u, {inventory, entry}); break; // RemoveEntry_190C50
        case 4: call(rdram, ctx, runtime, 0x190D20u, {inventory, entry}); break; // RemoveEntry_190D20
        case 5: call(rdram, ctx, runtime, 0x1908C8u, {inventory, entry}); break; // RemoveEntry_1908C8
        default: break;
        }
        return ret(ctx, 1);
    }
    if (state != 2)
        return ret(ctx, 0);

    const uint32_t uses = g.ld32(item + 0x58);
    if (uses == 999999)
        return ret(ctx, 1);
    g.st32(item + 0x58, uses - 1);
    const uint32_t used = g.ld32(entry);
    if (int32_t(g.ld32(used + 0x58)) > 0)
        return ret(ctx, 1);
    notify(g.ld32(0x6CBD88u), used);
    call(rdram, ctx, runtime, 0x18F520u, {inventory, 0}); // SelectItem_18F520
    if (g.ld32(inventory + 0x74) == g.ld32(entry))
        g.st32(inventory + 0x74, 0);
    if (g.ld32(inventory + 0x70) == g.ld32(entry))
        g.st32(inventory + 0x70, 0);
    const uint32_t list = inventory + 0x3C; // count, head, tail
    uint32_t node = g.ld32(list + 4);
    if (node != 0)
    {
        const uint32_t wanted = g.ld32(entry);
        while (node != 0 && g.ld32(node) != wanted)
            node = g.ld32(node + 4);
    }
    if (node != 0)
    {
        const uint32_t next = g.ld32(node + 4), prev = g.ld32(node + 8);
        g.st32(prev == 0 ? list + 4 : prev + 4, next);
        const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
        g.st32(after == 0 ? list + 8 : after + 8, before);
        call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
        g.st32(list, g.ld32(list) - 1);
    }
    if (const uint32_t gone = g.ld32(entry); gone != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {gone}); // OperatorDelete
    g.st32(entry, 0);
    call(rdram, ctx, runtime, 0x1913D0u, {inventory}); // DoNothing_1913D0
    ret(ctx, 1);
}
} // namespace fn_0018f138

// ===== 0x18F520 SelectItem_18F520 (was 0018f520_SelectItem_18F520.cpp) =====
// 0x18F520 SelectItem_18F520(menu, item): makes item the menu's current one (+0x6C; the one before goes to +0x70) and
// keeps the last item of kind 2 / 3 (+0x50) in +0x74 / +0x78; choosing the current item again, a null item or one of
// type 0x11 (+0x54) drops the current one. Then plays the sound ref 0x6CBD80 (when not the empty ref 0x701A70 and
// live: NotifyAndRelease 0x1FF460 on the stack pair {ref, current}) and returns 1; returns 0 at once while 0x3384D8
// is 1 (not for a null item). Items of other kinds only play the sound.
#include "ps2x_decomp.h"
namespace fn_0018f520 {
PS2X_DECOMP(0x18F520, SelectItem_18F520, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), item = arg(ctx, 1);
    const int64_t item64 = static_cast<int64_t>(reg64(ctx, 5));
    const Frame frame(ctx, 0x20);
    const auto sext = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };
    // the current item becomes the previous one, item the current one
    const auto makeCurrent = [&] {
        const uint32_t before = g.ld32(menu + 0x6C);
        g.st32(menu + 0x6C, item);
        g.st32(menu + 0x70, before);
    };
    const auto dropCurrent = [&] {
        const uint32_t current = g.ld32(menu + 0x6C);
        if (current != 0 && static_cast<int32_t>(g.ld32(current + 0x50)) == 3)
            g.st32(menu + 0x78, current);
        g.st32(menu + 0x74, 0);
        g.st32(menu + 0x70, g.ld32(menu + 0x6C));
        g.st32(menu + 0x6C, 0);
    };
    if (item64 == 0 || (setReg(ctx, 4, 1), false))
        dropCurrent();
    else if (g.ld32(0x3384D8u) == 1)
        return ret(ctx, 0u);
    else if (g.ld32(item + 0x54) == 0x11)
        dropCurrent();
    else
    {
        const int32_t kind = static_cast<int32_t>(g.ld32(item + 0x50));
        if (kind == 2 || kind == 3)
        {
            const uint32_t keep = kind == 2 ? 0x74u : 0x78u, other = kind == 2 ? 0x78u : 0x74u;
            const uint32_t current = g.ld32(menu + 0x6C);
            if (sext(current) == item64)
            {
                g.st32(menu + 0x70, current);
                g.st32(menu + keep, current);
                g.st32(menu + 0x6C, 0);
            }
            else if (current == 0)
                makeCurrent();
            else
            {
                // the current item is kept in its own kind's slot
                g.st32(menu + (static_cast<int32_t>(g.ld32(current + 0x50)) == 2 ? 0x74u : 0x78u), current);
                (void)other;
                makeCurrent();
            }
        }
    }
    const uint32_t empty = g.ld32(0x701A70u), ref = g.ld32(0x6CBD80u);
    const uint32_t current = g.ld32(menu + 0x6C);
    setReg(ctx, 4, empty);
    setReg(ctx, 5, ref);
    if (ref != empty && g.ld32(ref) != 0)
    {
        g.st32(frame.at(0), ref);
        g.st32(frame.at(4), current);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), ref});
    }
    ret(ctx, 1u);
}
} // namespace fn_0018f520

// ===== 0x18F650 CanSpawn_18F650 (was 0018f650_CanSpawn_18F650.cpp) =====
// 0x18F650 CanSpawn_18F650(table, item): for an item of kind 1 (+0x50) with mode 1 (+0x54) it copies the name (the
// hook 0x7310BC gives its length; func_202490 (0x202490)(length + 1, 2), TerminateThenHook731098 (0x206E68)) with
// its last four characters cut, looks it up (func_18D858 (0x18D858)(table, table+0x4C, name, 0, 0, 0)), deletes
// the copy (OperatorDelete (0x2022E0)) and gives v0 = 1 when the entry's count +0x64 is below its limit +0x60 and
// the item's +0x58 is positive. For kind 3 (unless +0x60 is 999999) it formats the name with 0x6994A8 (the hook
// 0x73108C into a length + 5 block), looks it up in table+0x2C and gives v0 = 1 when the item's +0x64 is below its
// +0x60 and the entry's +0x58 is positive. Every other case gives 0.
#include "ps2x_decomp.h"
namespace fn_0018f650 {
PS2X_DECOMP(0x18F650, CanSpawn_18F650, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), item = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const auto length = [&]() {
        const uint32_t hook = g.ld32(0x7310BCu);
        setReg(ctx, 2, hook);
        return call(rdram, ctx, runtime, hook, {item});
    };
    const uint32_t kind = g.ld32(item + 0x50);
    if (kind == 1)
    {
        if (g.ld32(item + 0x54) != 1)
            return ret(ctx, 0);
        uint32_t name = 0;
        if (item != 0 && g.ld8(item) != 0)
        {
            setReg(ctx, 3, 0x730000u);
            const uint32_t size = length() + 1;
            name = call(rdram, ctx, runtime, 0x202490u, {size, 2});
            call(rdram, ctx, runtime, 0x206E68u, {name, item, size});
            g.st8(name + size - 5, 0);
        }
        uint32_t entry = 0;
        if (name != 0)
        {
            entry = call(rdram, ctx, runtime, 0x18D858u, {table, table + 0x4C, name, 0, 0, 0});
            call(rdram, ctx, runtime, 0x2022E0u, {name});
        }
        const bool room = entry != 0 && static_cast<int32_t>(g.ld32(entry + 0x64)) <
                                            static_cast<int32_t>(g.ld32(entry + 0x60));
        const uint32_t positive = item != 0 && static_cast<int32_t>(g.ld32(item + 0x58)) > 0 ? 1 : 0;
        return ret(ctx, room ? positive : 0);
    }
    if (kind != 3 || g.ld32(item + 0x60) == 999999)
        return ret(ctx, 0);
    uint32_t name = 0;
    if (item != 0 && g.ld8(item) != 0)
    {
        setReg(ctx, 3, 0x73108Cu);
        const uint32_t size = length() + 5;
        name = call(rdram, ctx, runtime, 0x202490u, {size, 2});
        const uint32_t format = g.ld32(0x73108Cu);
        setReg(ctx, 2, format);
        call(rdram, ctx, runtime, format, {name, 0x6994A8u, item});
    }
    uint32_t entry = 0;
    if (name != 0)
    {
        entry = call(rdram, ctx, runtime, 0x18D858u, {table, table + 0x2C, name, 0, 0, 0});
        call(rdram, ctx, runtime, 0x2022E0u, {name});
    }
    const bool room = item != 0 && static_cast<int32_t>(g.ld32(item + 0x64)) <
                                       static_cast<int32_t>(g.ld32(item + 0x60));
    const uint32_t positive = entry != 0 && static_cast<int32_t>(g.ld32(entry + 0x58)) > 0 ? 1 : 0;
    ret(ctx, room ? positive : 0);
}
} // namespace fn_0018f650

// ===== 0x18F840 ReloadWeapon_18F840 (was 0018f840_ReloadWeapon_18F840.cpp) =====
// 0x18F840 ReloadWeapon_18F840(inventory, itemRef): *itemRef is either an ammo item (kind +0x50 = 1 and +0x54 = 1)
// or a weapon (kind 3). For ammo, its name less the last 4 characters ("...Ammo") names the weapon, found in the
// weapon list inventory+0x4C; for a weapon, sprintf "%sAmmo" (0x6994A8) names the ammo, found in the ammo list
// inventory+0x2C (both by FindOrAddNamed_18D858 (0x18D858), the name copied into a scratch block from func_202490
// (0x202490)(size, 2) and freed after). With both found, the ammo count (+0x58) above 0 and the weapon not full
// (+0x64 loaded below +0x60 capacity), moves as many rounds as fit; an ammo item left empty is unlinked from the
// ammo list (count, head, tail; node {item, next, prev}) and freed with its node. Then DoNothing_1913D0 (0x1913D0)
// and returns 1; otherwise returns 0. strlen and sprintf are the hooks at 0x7310BC / 0x73108C.
#include "ps2x_decomp.h"
namespace fn_0018f840 {
PS2X_DECOMP(0x18F840, ReloadWeapon_18F840, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inventory = arg(ctx, 0);
    const uint32_t itemRef = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t ammoList = inventory + 0x2C, weaponList = inventory + 0x4C;
    const uint32_t strlenHook = 0x7310BCu, sprintfHook = 0x73108Cu;
    uint32_t ammo = 0, weapon = 0;

    const uint32_t item = g.ld32(itemRef);
    if (g.ld32(item + 0x50) == 1 && g.ld32(item + 0x54) == 1)
    {
        ammo = item;
        uint32_t name = 0;
        if (item != 0 && int8_t(g.ld8(item)) != 0)
        {
            const uint32_t size = call(rdram, ctx, runtime, g.ld32(strlenHook), {item}) + 1;
            name = call(rdram, ctx, runtime, 0x202490u, {size, 2});
            call(rdram, ctx, runtime, 0x206E68u, {name, item, size});
            g.st8(name + size - 5, 0); // drops the "Ammo"
        }
        if (name != 0)
        {
            weapon = call(rdram, ctx, runtime, 0x18D858u, {inventory, weaponList, name, 0, 0, 0});
            call(rdram, ctx, runtime, 0x2022E0u, {name});
        }
    }
    else
    {
        const uint32_t again = g.ld32(itemRef);
        setReg(ctx, 5, again); // the game reloads it into a1, which the hook calls below still see
        if (g.ld32(again + 0x50) != 3)
            return ret(ctx, 0);
        weapon = again;
        uint32_t name = 0;
        if (weapon != 0 && int8_t(g.ld8(weapon)) != 0)
        {
            const uint32_t length = call(rdram, ctx, runtime, g.ld32(strlenHook), {weapon});
            name = call(rdram, ctx, runtime, 0x202490u, {length + 5, 2});
            call(rdram, ctx, runtime, g.ld32(sprintfHook), {name, 0x6994A8u, weapon}); // "%sAmmo"
        }
        if (name != 0)
        {
            ammo = call(rdram, ctx, runtime, 0x18D858u, {inventory, ammoList, name, 0, 0, 0});
            call(rdram, ctx, runtime, 0x2022E0u, {name});
        }
    }
    if (ammo == 0 || weapon == 0)
        return ret(ctx, 0);

    const int32_t rounds = int32_t(g.ld32(ammo + 0x58));
    const int32_t loaded = int32_t(g.ld32(weapon + 0x64));
    const int32_t capacity = int32_t(g.ld32(weapon + 0x60));
    if (!(rounds > 0 && loaded < capacity))
        return ret(ctx, 0);
    int32_t moved = capacity - loaded;
    if (rounds < moved)
        moved = rounds;
    g.st32(weapon + 0x64, uint32_t(loaded + moved));
    g.st32(ammo + 0x58, g.ld32(ammo + 0x58) - uint32_t(moved));
    if (int32_t(g.ld32(ammo + 0x58)) <= 0)
    {
        // unlink the ammo's node from the ammo list and free it, then the ammo
        uint32_t node = g.ld32(ammoList + 4);
        while (node != 0 && g.ld32(node) != ammo)
            node = g.ld32(node + 4);
        if (node != 0)
        {
            const uint32_t prev = g.ld32(node + 8);
            if (prev == 0)
                g.st32(ammoList + 4, g.ld32(node + 4));
            else
                g.st32(prev + 4, g.ld32(node + 4));
            const uint32_t next = g.ld32(node + 4);
            if (next == 0)
                g.st32(ammoList + 8, g.ld32(node + 8));
            else
                g.st32(next + 8, g.ld32(node + 8));
            call(rdram, ctx, runtime, 0x2022E0u, {node});
            g.st32(ammoList, g.ld32(ammoList) - 1);
        }
        call(rdram, ctx, runtime, 0x2022E0u, {ammo});
    }
    call(rdram, ctx, runtime, 0x1913D0u, {inventory});
    ret(ctx, 1);
}
} // namespace fn_0018f840

// ===== 0x18FAE8 ToggleItem_18FAE8 (was 0018fae8_ToggleItem_18FAE8.cpp) =====
// 0x18FAE8 ToggleItem_18FAE8(menu, item): for an item of kind 0xF (+0x54, +0x50 clear) flips its flag +0x68 and passes
// it to SetHeld_137AC8 (0x137AC8)(Addr6F8948 (0x1D8030)->+0x14, flag) (returns 0 when that is null). For the items
// menu->+0xD4 / +0xD8 it plays the sound ref 0x6B46F8 / 0x6B4700 (flag clear / set), or 0x6B4720 / 0x6B4728, when it
// is not the empty ref 0x701A70 and is live (NotifyAndRelease 0x1FF460 on a stack pair). Returns 1 when handled.
#include "ps2x_decomp.h"
namespace fn_0018fae8 {
PS2X_DECOMP(0x18FAE8, ToggleItem_18FAE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0), item = arg(ctx, 1);
    const int64_t item64 = static_cast<int64_t>(reg64(ctx, 5));
    const Frame frame(ctx, 0x40);
    const auto play = [&](uint32_t holder) {
        const uint32_t ref = g.ld32(holder);
        setReg(ctx, 4, 0x700000u);
        setReg(ctx, 5, ref);
        if (ref == g.ld32(0x701A70u) || g.ld32(ref) == 0)
            return;
        g.st32(frame.at(0), ref);
        g.st32(frame.at(4), 0);
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0), ref});
    };
    const auto sext = [](uint32_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };
    if (g.ld32(item + 0x50) == 0 && g.ld32(item + 0x54) == 0xF)
    {
        const uint32_t holder = call(rdram, ctx, runtime, 0x1D8030u);
        const uint32_t target = g.ld32(holder + 0x14);
        if (target == 0)
            return ret(ctx, 0u);
        const uint32_t flag = g.ld32(item + 0x68) ^ 1u;
        g.st32(item + 0x68, flag);
        call(rdram, ctx, runtime, 0x137AC8u, {target, flag});
        return ret(ctx, 1u);
    }
    if (item64 == sext(g.ld32(menu + 0xD4)))
    {
        play(g.ld32(item + 0x68) != 0 ? 0x6B4700u : 0x6B46F8u);
        return ret(ctx, 1u);
    }
    if (item64 == sext(g.ld32(menu + 0xD8)))
    {
        play(g.ld32(item + 0x68) != 0 ? 0x6B4728u : 0x6B4720u);
        return ret(ctx, 1u);
    }
    ret(ctx, 0u);
}
} // namespace fn_0018fae8

// ===== 0x18FC10 PickFieldE0FromLists (was 0018fc10_PickFieldE0FromLists.cpp) =====
// 0x18FC10 PickFieldE0FromLists(obj): cur = obj->+0x6C, or GetPartE0UnlessKind11 (0x191330)(obj) when
// obj->+0xE4 is set; by cur's kind cur->+0x50 (2: the list obj->+0x40, 3: obj->+0x50; entries {item +0, next +4,
// +8 a pointer to the value}): for the entry of cur with a value pointer, SetFieldE0 (0x191370)(obj, *value) and
// returns 1; else 0
#include "ps2x_decomp.h"
namespace fn_0018fc10 {
PS2X_DECOMP(0x18FC10, PickFieldE0FromLists, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    uint32_t cur = g.ld32(obj + 0x6C);
    if (g.ld32(obj + 0xE4) != 0)
        cur = call(rdram, ctx, runtime, 0x191330u);
    if (cur == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t kind = g.ld32(cur + 0x50);
    if (kind != 2 && kind != 3)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t found = 0;
    for (uint32_t e = g.ld32(obj + (kind == 2 ? 0x40u : 0x50u)); e != 0; e = g.ld32(e + 4))
    {
        if (g.ld32(e) == cur)
        {
            found = e;
            break;
        }
    }
    if (found == 0 || g.ld32(found + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(g.ld32(found + 8)));
    call(rdram, ctx, runtime, 0x191370u);
    ret(ctx, 1);
}
} // namespace fn_0018fc10

// ===== 0x18FD30 PickNextFieldE0 (was 0018fd30_PickNextFieldE0.cpp) =====
// 0x18FD30 PickNextFieldE0(obj): cur = obj->+0x6C, or GetPartE0UnlessKind11 (0x191330)(obj) when obj->+0xE4
// is set; kind cur->+0x50 2 / 3: finds cur's entry in the list obj->+0x40 / obj->+0x50 (entries {item +0, next +4})
// and, when there is a next entry, SetFieldE0 (0x191370)(obj, its item) and returns 1; no cur: when obj->+0x3C is 2
// or more, SetFieldE0(obj, the first item of obj->+0x40, or the second when the first has kind +0x54 17) and returns
// 1; else 0
#include "ps2x_decomp.h"
namespace fn_0018fd30 {
PS2X_DECOMP(0x18FD30, PickNextFieldE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    uint32_t cur = g.ld32(obj + 0x6C);
    if (g.ld32(obj + 0xE4) != 0)
        cur = call(rdram, ctx, runtime, 0x191330u);
    uint32_t item;
    if (cur == 0)
    {
        if (static_cast<int32_t>(g.ld32(obj + 0x3C)) < 2)
        {
            ret(ctx, 0);
            return;
        }
        uint32_t e = g.ld32(obj + 0x40);
        if (g.ld32(g.ld32(e) + 0x54) == 0x11)
            e = g.ld32(e + 4);
        item = g.ld32(e);
    }
    else
    {
        const uint32_t kind = g.ld32(cur + 0x50);
        if (kind != 2 && kind != 3)
        {
            ret(ctx, 0);
            return;
        }
        uint32_t found = 0;
        for (uint32_t e = g.ld32(obj + (kind == 2 ? 0x40u : 0x50u)); e != 0; e = g.ld32(e + 4))
        {
            if (g.ld32(e) == cur)
            {
                found = e;
                break;
            }
        }
        if (found == 0 || g.ld32(found + 4) == 0)
        {
            ret(ctx, 0);
            return;
        }
        item = g.ld32(g.ld32(found + 4));
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, item);
    call(rdram, ctx, runtime, 0x191370u);
    ret(ctx, 1);
}
} // namespace fn_0018fd30

// ===== 0x18FE68 PickFieldE0 (was 0018fe68_PickFieldE0.cpp) =====
// 0x18FE68 PickFieldE0(obj): cur = obj->+0x6C, or GetPartE0UnlessKind11 (0x191330)(obj) when obj->+0xE4
// is set; picks v = (cur kind cur->+0x50 2, or no cur) obj->+0x78, else the first of the obj->+0x4C entries of
// obj->+0x50 when there are any; (kind 3) obj->+0x74, else *(obj->+0x40); and calls SetFieldE0 (0x191370)(obj, v),
// returning 1; returns 0 when it picks nothing (or for other kinds)
#include "ps2x_decomp.h"
namespace fn_0018fe68 {
PS2X_DECOMP(0x18FE68, PickFieldE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    uint64_t cur = sext(g.ld32(obj + 0x6C));
    if (g.ld32(obj + 0xE4) != 0)
    {
        call(rdram, ctx, runtime, 0x191330u);
        cur = reg64(ctx, 2);
    }
    uint32_t kind = 2;
    if (cur != 0)
    {
        kind = g.ld32(static_cast<uint32_t>(cur) + 0x50);
        if (kind != 2 && kind != 3)
        {
            ret(ctx, 0);
            return;
        }
    }
    uint32_t v;
    if (kind == 3)
    {
        v = g.ld32(obj + 0x74);
        if (v == 0)
            v = g.ld32(g.ld32(obj + 0x40));
    }
    else
    {
        v = g.ld32(obj + 0x78);
        if (v == 0)
        {
            if (static_cast<int32_t>(g.ld32(obj + 0x4C)) <= 0)
            {
                ret(ctx, 0);
                return;
            }
            v = g.ld32(g.ld32(obj + 0x50));
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, v);
    call(rdram, ctx, runtime, 0x191370u);
    ret(ctx, 1);
}
} // namespace fn_0018fe68

// ===== 0x18FF58 FileStatics_18FF58 (was 0018ff58_FileStatics_18FF58.cpp) =====
// 0x18FF58 FileStatics_18FF58(initialize, priority): the file's static setup and teardown, only for priority
// 0xFFFF: setup clears the refs 0x6CBD80, 0x6CBD88, 0x6CBD90 (ClearRef (0x1FEF98)); teardown destroys them in the
// other order (DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2))
#include "ps2x_decomp.h"
namespace fn_0018ff58 {
PS2X_DECOMP(0x18FF58, FileStatics_18FF58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t initialize = reg64(ctx, 4), priority = reg64(ctx, 5);
    setReg(ctx, 2, 0xFFFF);
    if (priority != 0xFFFF)
    {
        retVoid(ctx);
        return;
    }
    if (initialize != 0)
    {
        for (const uint32_t ref : {0x6CBD80u, 0x6CBD88u, 0x6CBD90u})
            call(rdram, ctx, runtime, 0x1FEF98u, {ref});
    }
    else
    {
        for (const uint32_t ref : {0x6CBD90u, 0x6CBD88u, 0x6CBD80u})
            call(rdram, ctx, runtime, 0x1FEFB0u, {ref, 2});
    }
    retVoid(ctx);
}
} // namespace fn_0018ff58

// ===== 0x18FFE0 DestroyList_18FFE0 (was 0018ffe0_DestroyList_18FFE0.cpp) =====
// 0x18FFE0 DestroyList_18FFE0(list, flags): destructor of a linked list (+0 count, +4 head, +8 tail, vtable +0xC =
// 0x699500): unlinks and deletes every node from the head (node +4 next, +8 prev), counting down, then deletes
// the list itself when flags bit 0 is set.
#include "ps2x_decomp.h"
namespace fn_0018ffe0 {
PS2X_DECOMP(0x18FFE0, DestroyList_18FFE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t listReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t list = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, listReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 2, 0x699500u);
    g.st32(list + 0xCu, 0x699500u);
    setReg(ctx, 3, g.ld32(list + 4u));
    setReg64(ctx, 17, flagsReg);
    if (g.ld32(list + 4u) != 0)
    {
        uint32_t node = g.ld32(list + 4u);
        setReg(ctx, 4, node);
        for (;;)
        {
            if (node != 0)
            {
                const uint32_t prev = g.ld32(node + 8u);
                setReg(ctx, 3, prev);
                setReg(ctx, 2, g.ld32(node + 4u));
                g.st32(prev == 0 ? list + 4u : prev + 4u, g.ld32(node + 4u));
                const uint32_t next = g.ld32(node + 4u);
                setReg(ctx, 3, next);
                setReg(ctx, 2, g.ld32(node + 8u));
                g.st32(next == 0 ? list + 8u : next + 8u, g.ld32(node + 8u));
                call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(node)
                setReg(ctx, 2, g.ld32(list) - 1u);
                g.st32(list, g.ld32(list) - 1u);
            }
            setReg(ctx, 2, g.ld32(list + 4u));
            if (g.ld32(list + 4u) == 0)
                break;
            node = g.ld32(list + 4u);
            setReg(ctx, 4, node);
        }
    }
    setReg64(ctx, 2, flagsReg & 1u);
    if ((flagsReg & 1u) != 0)
    {
        setReg64(ctx, 4, listReg);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(list)
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
} // namespace fn_0018ffe0

// ===== 0x190090 DeleteList_190090 (was 00190090_DeleteList_190090.cpp) =====
// 0x190090 DeleteList_190090(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable}: sets the vtable to 0x6994E8, then takes each node off the front (node +4 next, +8 previous), frees it
// (func_2022E0 (0x2022E0)) and counts it off; when flags bit 0 is set the list itself is freed too
#include "ps2x_decomp.h"
namespace fn_00190090 {
PS2X_DECOMP(0x190090, DeleteList_190090, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x6994E8u);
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
} // namespace fn_00190090

// ===== 0x190140 DeleteList_190140 (was 00190140_DeleteList_190140.cpp) =====
// 0x190140 DeleteList_190140(list, flags): the destructor of a linked list {+0 count, +4 head, +8 tail,
// +0xC vtable}: sets the vtable to 0x6994D0, then takes each node off the front (node +4 next, +8 previous), frees it
// (func_2022E0 (0x2022E0)) and counts it off; when flags bit 0 is set the list itself is freed too
#include "ps2x_decomp.h"
namespace fn_00190140 {
PS2X_DECOMP(0x190140, DeleteList_190140, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(list + 0xC, 0x6994D0u);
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
} // namespace fn_00190140

// ===== 0x1901F0 CreateSingleton_1901F0 (was 001901f0_CreateSingleton_1901F0.cpp) =====
// 0x1901F0 CreateSingleton_1901F0(): allocates 0xE8 bytes (func_2023C0 (0x2023C0)(0xE8, 2)),
// constructs it (func_18CA18 (0x18CA18)) and keeps it in the word at 0x338B2C; returns it
#include "ps2x_decomp.h"
namespace fn_001901f0 {
PS2X_DECOMP(0x1901F0, CreateSingleton_1901F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t memory = call(rdram, ctx, runtime, 0x2023C0u, {0xE8, 2});
    const uint32_t made = call(rdram, ctx, runtime, 0x18CA18u, {memory});
    g.st32(0x338B2Cu, made);
    retVoid(ctx);
}
} // namespace fn_001901f0

// ===== 0x190230 CallOn699438_190230 (was 00190230_CallOn699438_190230.cpp) =====
// 0x190230 CallOn699438_190230(): func_205A10 (0x205A10)(0x699438); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00190230 {
PS2X_DECOMP(0x190230, CallOn699438_190230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x205A10u, {0x699438u});
    retVoid(ctx);
}
} // namespace fn_00190230

// ===== 0x190250 DoNothingWithFrame (was 00190250_DoNothingWithFrame.cpp) =====
// 0x190250 DoNothingWithFrame(): makes a 0x100-byte stack frame and drops it again (an empty function).
#include "ps2x_decomp.h"
namespace fn_00190250 {
PS2X_DECOMP(0x190250, DoNothingWithFrame, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg(ctx, 29, reg(ctx, 29)); // sp - 0x100 + 0x100, as the two addiu leave it
    retVoid(ctx);
}
} // namespace fn_00190250

// ===== 0x190260 Reset_190260 (was 00190260_Reset_190260.cpp) =====
// 0x190260 Reset_190260(obj): func_18E088 (0x18E088)(obj), func_18F060 (0x18F060)(obj), clears 0x20
// bytes at obj + 0x7C (memset_3124F4 (0x3124F4)), then obj->+0xAC = 1; returns what memset returns
#include "ps2x_decomp.h"
namespace fn_00190260 {
PS2X_DECOMP(0x190260, Reset_190260, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x18E088u);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x18F060u);
    call(rdram, ctx, runtime, 0x3124F4u, {static_cast<uint32_t>(obj) + 0x7Cu, 0, 0x20});
    setReg(ctx, 3, 1);
    g.st32(static_cast<uint32_t>(obj) + 0xAC, 1);
    retVoid(ctx);
}
} // namespace fn_00190260

// ===== 0x1902B8 CallWithGlobal338B24_1902B8 (was 001902b8_CallWithGlobal338B24_1902B8.cpp) =====
// 0x1902B8 CallWithGlobal338B24_1902B8(a0): func_18D538 (0x18D538)(a0, the word at 0x338B24); returns what
// that returns
#include "ps2x_decomp.h"
namespace fn_001902b8 {
PS2X_DECOMP(0x1902B8, CallWithGlobal338B24_1902B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 5, g.ld32(0x338B24u));
    call(rdram, ctx, runtime, 0x18D538u);
    retVoid(ctx);
}
} // namespace fn_001902b8

// ===== 0x1902E0 Call18D538_1902E0 (was 001902e0_Call18D538_1902E0.cpp) =====
// 0x1902E0 Call18D538_1902E0(a0, a1, a2, a3): func_18D538 (0x18D538) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_001902e0 {
PS2X_DECOMP(0x1902E0, Call18D538_1902E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18D538u);
    retVoid(ctx);
}
} // namespace fn_001902e0

// ===== 0x190300 SetPartC0Field2C (was 00190300_SetPartC0Field2C.cpp) =====
// 0x190300 SetPartC0Field2C(obj, value): (obj->+0xC0)->+0x2C = value when +0xC0 is set; returns +0xC0.
#include "ps2x_decomp.h"
namespace fn_00190300 {
PS2X_DECOMP(0x190300, SetPartC0Field2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0xC0);
    if (p != 0)
        g.st32(p + 0x2C, arg(ctx, 1));
    ret(ctx, p);
}
} // namespace fn_00190300

// ===== 0x190318 Call190338_190318 (was 00190318_Call190338_190318.cpp) =====
// 0x190318 Call190338_190318(a0, a1, a2, a3): func_190338 (0x190338) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_00190318 {
PS2X_DECOMP(0x190318, Call190338_190318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x190338u);
    retVoid(ctx);
}
} // namespace fn_00190318

// ===== 0x190338 SelectByName_190338 (was 00190338_SelectByName_190338.cpp) =====
// 0x190338 SelectByName_190338(obj, name): finds the entry of the list obj->+0xB4 (nodes {entry, next}) with the
// same IdHash (0x197100)(name, -1) at +0x24 (0 for no name) and the same name (StrEqualNoCase (0x1971A0)(entry,
// name)), and passes it (or 0) to func_18D700 (0x18D700)(obj, entry)
#include "ps2x_decomp.h"
namespace fn_00190338 {
PS2X_DECOMP(0x190338, SelectByName_190338, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), name = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    uint64_t hash = 0;
    if (name != 0)
    {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x197100u);
        hash = reg64(ctx, 2);
    }
    uint32_t found = 0;
    for (uint32_t node = g.ld32(obj + 0xB4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash != sext(g.ld32(entry + 0x24)))
            continue;
        setReg(ctx, 4, entry);
        setReg64(ctx, 5, name);
        call(rdram, ctx, runtime, 0x1971A0u);
        if (reg64(ctx, 2) != 0)
        {
            found = entry;
            break;
        }
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, found);
    call(rdram, ctx, runtime, 0x18D700u);
    retVoid(ctx);
}
} // namespace fn_00190338

// ===== 0x1903E8 FindAndUse_1903E8 (was 001903e8_FindAndUse_1903E8.cpp) =====
// 0x1903E8 FindAndUse_1903E8(obj, key): finds the first node of the list at obj->+0xB4 (node +0 item, +4 next)
// whose item has +0x2C == key; returns func_18D700 (0x18D700)(obj, that item or 0)
#include "ps2x_decomp.h"
namespace fn_001903e8 {
PS2X_DECOMP(0x1903E8, FindAndUse_1903E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t key = reg64(ctx, 5);
    uint32_t found = 0;
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0xB4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t item = g.ld32(node);
        if (sext(g.ld32(item + 0x2C)) == key)
        {
            found = item;
            break;
        }
    }
    setReg(ctx, 7, found);
    call(rdram, ctx, runtime, 0x18D700u, {arg(ctx, 0), found});
    retVoid(ctx);
}
} // namespace fn_001903e8

// ===== 0x190440 CallWithFieldsC0C4_190440 (was 00190440_CallWithFieldsC0C4_190440.cpp) =====
// 0x190440 CallWithFieldsC0C4_190440(a0, obj, c): func_18DBA8 (0x18DBA8)(a0, obj->+0xC4, obj->+0xC0, c, 0);
// returns what that returns
#include "ps2x_decomp.h"
namespace fn_00190440 {
PS2X_DECOMP(0x190440, CallWithFieldsC0C4_190440, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg64(ctx, 8, 0);
    setReg(ctx, 6, g.ld32(obj + 0xC0));
    setReg(ctx, 5, g.ld32(obj + 0xC4));
    call(rdram, ctx, runtime, 0x18DBA8u);
    retVoid(ctx);
}
} // namespace fn_00190440

// ===== 0x190468 Spawn_190468 (was 00190468_Spawn_190468.cpp) =====
// 0x190468 Spawn_190468(owner, a, b, source, c): func_18D858 (0x18D858)(owner, owner + 0xC, a, b, 1, c); when that
// gives an object, copies source->+0x44, +0x48 and +0xE8 to its +0x50, +0x54 and +0x58; DoNothing_1913D0
// (0x1913D0)(owner); returns the object
#include "ps2x_decomp.h"
namespace fn_00190468 {
PS2X_DECOMP(0x190468, Spawn_190468, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 8);
    const uint32_t source = arg(ctx, 3);
    setReg(ctx, 5, static_cast<uint32_t>(owner) + 0xC);
    setReg64(ctx, 6, a);
    setReg64(ctx, 7, b);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, c);
    call(rdram, ctx, runtime, 0x18D858u);
    const uint64_t spawned = reg64(ctx, 2);
    if (spawned != 0)
    {
        const uint32_t s = static_cast<uint32_t>(spawned);
        g.st32(s + 0x50, g.ld32(source + 0x44));
        g.st32(s + 0x54, g.ld32(source + 0x48));
        g.st32(s + 0x58, g.ld32(source + 0xE8));
    }
    setReg64(ctx, 4, owner);
    call(rdram, ctx, runtime, 0x1913D0u);
    setReg64(ctx, 2, spawned);
    retVoid(ctx);
}
} // namespace fn_00190468

// ===== 0x1904E8 Spawn_1904E8 (was 001904e8_Spawn_1904E8.cpp) =====
// 0x1904E8 Spawn_1904E8(owner, a, b, source, c): func_18D858 (0x18D858)(owner, owner + 0x1C, a, b, 1, c); when
// that gives an object, copies source->+0x44 and +0x48 to its +0x50 and +0x54; then DoNothing_1913D0
// (0x1913D0)(owner); returns the object
#include "ps2x_decomp.h"
namespace fn_001904e8 {
PS2X_DECOMP(0x1904E8, Spawn_1904E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 8);
    const uint32_t source = arg(ctx, 3);
    setReg(ctx, 5, static_cast<uint32_t>(owner) + 0x1C);
    setReg64(ctx, 6, a);
    setReg64(ctx, 7, b);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, c);
    call(rdram, ctx, runtime, 0x18D858u);
    const uint64_t spawned = reg64(ctx, 2);
    if (spawned != 0)
    {
        const uint32_t s = static_cast<uint32_t>(spawned);
        g.st32(s + 0x50, g.ld32(source + 0x44));
        g.st32(s + 0x54, g.ld32(source + 0x48));
    }
    setReg64(ctx, 4, owner);
    call(rdram, ctx, runtime, 0x1913D0u);
    setReg64(ctx, 2, spawned);
    retVoid(ctx);
}
} // namespace fn_001904e8

// ===== 0x190560 AddEntry_190560 (was 00190560_AddEntry_190560.cpp) =====
// 0x190560 AddEntry_190560(obj, key, -, src, extra t0): makes or finds the entry for key (func_18D858 (0x18D858)(obj,
// obj + 0x2C, key, 0, 1, extra)); when there is one it copies src->+0x44 / +0x48 to entry +0x50 / +0x54 and by that
// kind: 1 adds src->+0x84 to entry +0x58; 2 adds 1 to +0x58 and puts the unsigned src->+0x88 as a float in +0x5C.
// Then (with or without one) DoNothing_1913D0
// (0x1913D0)(obj). Returns the entry (or 0).

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
namespace fn_00190560 {
PS2X_DECOMP(0x190560, AddEntry_190560, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 3);
    const uint64_t key = reg64(ctx, 5), extra = reg64(ctx, 8);
    const Frame frame(ctx, 0x40);
    setReg(ctx, 5, obj + 0x2C);
    setReg64(ctx, 6, key);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, extra);
    const uint32_t entry = call(rdram, ctx, runtime, 0x18D858u);
    if (entry != 0)
    {
        g.st32(entry + 0x50, g.ld32(src + 0x44));
        const uint32_t kind = g.ld32(src + 0x48);
        g.st32(entry + 0x54, kind);
        if (kind == 1)
            g.st32(entry + 0x58, g.ld32(entry + 0x58) + g.ld32(src + 0x84));
        else if (kind == 2)
        {
            g.st32(entry + 0x58, g.ld32(entry + 0x58) + 1);
            // unsigned to float: a value with the top bit set is halved (keeping the low bit), converted and doubled
            const uint32_t value = g.ld32(src + 0x88);
            if (static_cast<int32_t>(value) >= 0)
                ctx->f[0] = cvtsw(static_cast<int32_t>(value));
            else
            {
                const float half = cvtsw(static_cast<int32_t>((value >> 1) | (value & 1)));
                ctx->f[0] = add_s(half, half);
            }
            g.stf(entry + 0x5C, ctx->f[0]);
        }
    }
    call(rdram, ctx, runtime, 0x1913D0u, {obj});
    ret(ctx, entry);
}
} // namespace fn_00190560

// ===== 0x190648 SpawnFrom_190648 (was 00190648_SpawnFrom_190648.cpp) =====
// 0x190648 SpawnFrom_190648(owner, a, b, src, c): obj = func_18D858 (0x18D858)(owner, owner + 0x4C, a, b, 1, c);
// when made it copies from src: +0x50 = src->+0x44, +0x54 = src->+0x48, the float +0x5C = src->+0x98, +0x60 =
// src->+0x94 (and +0x64 too when that is 999999); then func_1913D0 (0x1913D0)(owner); returns obj
#include "ps2x_decomp.h"
namespace fn_00190648 {
PS2X_DECOMP(0x190648, SpawnFrom_190648, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 8);
    const uint32_t src = arg(ctx, 3);
    setReg(ctx, 5, static_cast<uint32_t>(owner) + 0x4C);
    setReg64(ctx, 6, a);
    setReg64(ctx, 7, b);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, c);
    call(rdram, ctx, runtime, 0x18D858u);
    const uint64_t objWhole = reg64(ctx, 2);
    if (objWhole != 0)
    {
        const uint32_t obj = static_cast<uint32_t>(objWhole);
        g.st32(obj + 0x50, g.ld32(src + 0x44));
        g.st32(obj + 0x54, g.ld32(src + 0x48));
        g.stf(obj + 0x5C, g.ldf(src + 0x98));
        const uint32_t limit = g.ld32(src + 0x94);
        setReg(ctx, 7, limit);
        g.st32(obj + 0x60, limit);
        if (limit == 999999u)
            g.st32(obj + 0x64, limit);
    }
    setReg64(ctx, 4, owner);
    call(rdram, ctx, runtime, 0x1913D0u);
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
} // namespace fn_00190648

// ===== 0x1906E0 Spawn_1906E0 (was 001906e0_Spawn_1906E0.cpp) =====
// 0x1906E0 Spawn_1906E0(owner, a, b, source, c): as Spawn_1904E8 with owner + 0x5C: func_18D858 (0x18D858)(owner,
// owner + 0x5C, a, b, 1, c), source->+0x44 / +0x48 copied to the new object's +0x50 / +0x54, DoNothing_1913D0
// (0x1913D0)(owner); returns the object
#include "ps2x_decomp.h"
namespace fn_001906e0 {
PS2X_DECOMP(0x1906E0, Spawn_1906E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t owner = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 8);
    const uint32_t source = arg(ctx, 3);
    setReg(ctx, 5, static_cast<uint32_t>(owner) + 0x5C);
    setReg64(ctx, 6, a);
    setReg64(ctx, 7, b);
    setReg(ctx, 8, 1);
    setReg64(ctx, 9, c);
    call(rdram, ctx, runtime, 0x18D858u);
    const uint64_t spawned = reg64(ctx, 2);
    if (spawned != 0)
    {
        const uint32_t s = static_cast<uint32_t>(spawned);
        g.st32(s + 0x50, g.ld32(source + 0x44));
        g.st32(s + 0x54, g.ld32(source + 0x48));
    }
    setReg64(ctx, 4, owner);
    call(rdram, ctx, runtime, 0x1913D0u);
    setReg64(ctx, 2, spawned);
    retVoid(ctx);
}
} // namespace fn_001906e0

// ===== 0x190758 RemoveByName_190758 (was 00190758_RemoveByName_190758.cpp) =====
// 0x190758 RemoveByName_190758(table, name): hashes the name (IdHash (0x197100)(name, -1), done twice by the game; 0
// for no name) and walks the list table->+0x20 {entry, next}: the first entry whose hash +0x4C matches and whose name
// +0x28 is the same ignoring case (StrEqualNoCase (0x1971A0)(name, entry + 0x28)) is put in a word on the stack and
// removed with RemoveEntry_190998 (0x190998)(table, &word). Returns 1 if one was removed, else 0.
#include "ps2x_decomp.h"
namespace fn_00190758 {
PS2X_DECOMP(0x190758, RemoveByName_190758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t tableWhole = reg64(ctx, 4), name = reg64(ctx, 5);
    const uint32_t table = static_cast<uint32_t>(tableWhole);
    const Frame frame(ctx, 0x70);
    uint64_t hash = 0;
    if (name != 0)
    {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, -1);
        call(rdram, ctx, runtime, 0x197100u);
        setReg64(ctx, 4, name);
        setReg(ctx, 5, -1);
        call(rdram, ctx, runtime, 0x197100u);
        hash = reg64(ctx, 2);
    }
    uint32_t found = 0;
    for (uint32_t link = g.ld32(table + 0x20); link != 0; link = g.ld32(link + 4))
    {
        const uint32_t entry = g.ld32(link);
        if (hash != sext(g.ld32(entry + 0x4C)))
            continue;
        setReg64(ctx, 4, name);
        setReg(ctx, 5, entry + 0x28);
        call(rdram, ctx, runtime, 0x1971A0u);
        if (reg64(ctx, 2) != 0)
        {
            found = g.ld32(link);
            break;
        }
    }
    const uint32_t word = frame.at(0);
    g.st32(word, found);
    if (found == 0)
        return ret(ctx, 0u);
    setReg64(ctx, 4, tableWhole);
    setReg(ctx, 5, word);
    call(rdram, ctx, runtime, 0x190998u);
    ret(ctx, 1u);
}
} // namespace fn_00190758

// ===== 0x190828 RemoveByKind_190828 (was 00190828_RemoveByKind_190828.cpp) =====
// 0x190828 RemoveByKind_190828(table, ref): removes *ref from the table with the remover for its kind (+0x50): 0
// RemoveEntry_190998 (0x190998), 1 func_190A68 (0x190A68), 2 func_190B58 (0x190B58), 3 RemoveEntry_190C50
// (0x190C50), 4 RemoveEntry_190D20 (0x190D20), 5 RemoveEntry_1908C8 (0x1908C8), each as remover(table, ref).
// Other kinds return 0.
#include "ps2x_decomp.h"
namespace fn_00190828 {
PS2X_DECOMP(0x190828, RemoveByKind_190828, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t table = reg64(ctx, 4);
    const Frame frame(ctx, 0x10);
    const uint32_t kind = g.ld32(g.ld32(arg(ctx, 1)) + 0x50);
    static const uint32_t kRemovers[] = {0x190998u, 0x190A68u, 0x190B58u, 0x190C50u, 0x190D20u, 0x1908C8u};
    setReg64(ctx, 7, table);
    if (kind >= 6)
        return ret(ctx, 0u);
    call(rdram, ctx, runtime, kRemovers[kind]);
    retVoid(ctx);
}
} // namespace fn_00190828

// ===== 0x1908C8 RemoveEntry_1908C8 (was 001908c8_RemoveEntry_1908C8.cpp) =====
// 0x1908C8 RemoveEntry_1908C8(obj, entry): finds the node whose +0 is *entry in the list at obj + 0xC
// ({+0 count, +4 head, +8 tail}, node +4 next, +8 previous); if found it is unlinked, freed (func_2022E0 (0x2022E0))
// and
// counted off; then *entry is freed when set and cleared; returns DoNothing_1913D0 (0x1913D0)(obj)
#include "ps2x_decomp.h"
namespace fn_001908c8 {
PS2X_DECOMP(0x1908C8, RemoveEntry_1908C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t entry = arg(ctx, 1);
    const uint32_t list = static_cast<uint32_t>(obj) + 0xC;
    uint32_t node = g.ld32(list + 4);
    if (node != 0)
    {
        const uint32_t want = g.ld32(entry);
        while (node != 0 && g.ld32(node) != want)
            node = g.ld32(node + 4);
    }
    if (node != 0)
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
    if (g.ld32(entry) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(entry)});
    g.st32(entry, 0);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1913D0u);
    retVoid(ctx);
}
} // namespace fn_001908c8

// ===== 0x190998 RemoveEntry_190998 (was 00190998_RemoveEntry_190998.cpp) =====
// 0x190998 RemoveEntry_190998(obj, entry): finds the node whose +0 is *entry in the list at obj + 0x1C
// ({+0 count, +4 head, +8 tail}, node +4 next, +8 previous); if found it is unlinked, freed (func_2022E0 (0x2022E0))
// and
// counted off; then *entry is freed when set and cleared; returns DoNothing_1913D0 (0x1913D0)(obj)
#include "ps2x_decomp.h"
namespace fn_00190998 {
PS2X_DECOMP(0x190998, RemoveEntry_190998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t entry = arg(ctx, 1);
    const uint32_t list = static_cast<uint32_t>(obj) + 0x1C;
    uint32_t node = g.ld32(list + 4);
    if (node != 0)
    {
        const uint32_t want = g.ld32(entry);
        while (node != 0 && g.ld32(node) != want)
            node = g.ld32(node + 4);
    }
    if (node != 0)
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
    if (g.ld32(entry) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(entry)});
    g.st32(entry, 0);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1913D0u);
    retVoid(ctx);
}
} // namespace fn_00190998

// ===== 0x190A68 UseUp_190A68 (was 00190a68_UseUp_190A68.cpp) =====
// 0x190A68 UseUp_190A68(obj, ref, n): takes n from the count +0x58 of the item *ref. When it is used up (<= 0) the
// node for the item is taken out of the list at obj+0x2C (count +0, head +4, tail +8; node {item, next +4, prev +8})
// and deleted (OperatorDelete 0x2022E0), the item itself is deleted, *ref = 0 and DoNothing_1913D0 (0x1913D0)(obj) is
// called. DoNothing_1913D0 is called in both cases.
#include "ps2x_decomp.h"
namespace fn_00190a68 {
PS2X_DECOMP(0x190A68, UseUp_190A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ref = arg(ctx, 1), n = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    const uint32_t first = g.ld32(ref);
    g.st32(first + 0x58, g.ld32(first + 0x58) - n);
    const uint32_t item = g.ld32(ref);
    uint32_t left = g.ld32(item + 0x58); // v0 as the game leaves it
    if (static_cast<int32_t>(left) > 0)
    {
        setReg(ctx, 2, left);
        call(rdram, ctx, runtime, 0x1913D0u, {obj});
        return retVoid(ctx);
    }
    const uint32_t list = obj + 0x2C;
    uint32_t found = 0;
    for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
    {
        left = g.ld32(node);
        if (left == item)
        {
            found = node;
            break;
        }
    }
    if (found != 0)
    {
        const uint32_t prev = g.ld32(found + 8), next = g.ld32(found + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev + 4, next);
        const uint32_t prevAgain = g.ld32(found + 8);
        if (const uint32_t after = g.ld32(found + 4); after == 0)
            g.st32(list + 8, prevAgain);
        else
            g.st32(after + 8, prevAgain);
        setReg(ctx, 2, prevAgain);
        call(rdram, ctx, runtime, 0x2022E0u, {found, ref, n});
        left = g.ld32(list) - 1;
        g.st32(list, left);
    }
    setReg(ctx, 2, left);
    if (const uint32_t block = g.ld32(ref); block != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {block, ref, n});
    g.st32(ref, 0);
    call(rdram, ctx, runtime, 0x1913D0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00190a68

// ===== 0x190B58 RemoveKey_190B58 (was 00190b58_RemoveKey_190B58.cpp) =====
// 0x190B58 RemoveKey_190B58(obj, ref): forgets the key *ref: clears obj+0x74 / obj+0x70 when they hold it, takes the
// first node with that key out of the list at obj+0x3C (count +0, head +4, tail +8; node {key, next +4, prev +8}) and
// deletes it (OperatorDelete (0x2022E0)), then deletes the key's own block (if any), sets *ref = 0 and calls
// DoNothing_1913D0 (0x1913D0)(obj).
#include "ps2x_decomp.h"
namespace fn_00190b58 {
PS2X_DECOMP(0x190B58, RemoveKey_190B58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ref = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    if (g.ld32(obj + 0x74) == g.ld32(ref))
        g.st32(obj + 0x74, 0);
    uint32_t left = g.ld32(ref); // v0 as the game leaves it
    if (g.ld32(obj + 0x70) == left)
        g.st32(obj + 0x70, 0);
    const uint32_t list = obj + 0x3C;
    uint32_t found = 0;
    if (uint32_t node = g.ld32(list + 4); node != 0)
    {
        const uint32_t key = g.ld32(ref);
        for (; node != 0; node = g.ld32(node + 4))
        {
            left = g.ld32(node);
            if (left == key)
            {
                found = node;
                break;
            }
        }
    }
    if (found != 0)
    {
        const uint32_t prev = g.ld32(found + 8), next = g.ld32(found + 4);
        if (prev == 0)
            g.st32(list + 4, next);
        else
            g.st32(prev + 4, next);
        if (const uint32_t after = g.ld32(found + 4); after == 0)
            g.st32(list + 8, g.ld32(found + 8));
        else
            g.st32(after + 8, g.ld32(found + 8));
        setReg(ctx, 2, g.ld32(found + 8));
        call(rdram, ctx, runtime, 0x2022E0u, {found, ref});
        left = g.ld32(list) - 1;
        g.st32(list, left);
    }
    setReg(ctx, 2, left);
    if (const uint32_t block = g.ld32(ref); block != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {block, ref});
    g.st32(ref, 0);
    call(rdram, ctx, runtime, 0x1913D0u, {obj});
    retVoid(ctx);
}
} // namespace fn_00190b58

// ===== 0x190C50 RemoveEntry_190C50 (was 00190c50_RemoveEntry_190C50.cpp) =====
// 0x190C50 RemoveEntry_190C50(obj, entry): finds the node whose +0 is *entry in the list at obj + 0x4C
// ({+0 count, +4 head, +8 tail}, node +4 next, +8 previous); if found it is unlinked, freed (func_2022E0 (0x2022E0))
// and
// counted off; then *entry is freed when set and cleared; returns DoNothing_1913D0 (0x1913D0)(obj)
#include "ps2x_decomp.h"
namespace fn_00190c50 {
PS2X_DECOMP(0x190C50, RemoveEntry_190C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t entry = arg(ctx, 1);
    const uint32_t list = static_cast<uint32_t>(obj) + 0x4C;
    uint32_t node = g.ld32(list + 4);
    if (node != 0)
    {
        const uint32_t want = g.ld32(entry);
        while (node != 0 && g.ld32(node) != want)
            node = g.ld32(node + 4);
    }
    if (node != 0)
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
    if (g.ld32(entry) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(entry)});
    g.st32(entry, 0);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1913D0u);
    retVoid(ctx);
}
} // namespace fn_00190c50

// ===== 0x190D20 RemoveEntry_190D20 (was 00190d20_RemoveEntry_190D20.cpp) =====
// 0x190D20 RemoveEntry_190D20(obj, entry): finds the node whose +0 is *entry in the list at obj + 0x5C
// ({+0 count, +4 head, +8 tail}, node +4 next, +8 previous); if found it is unlinked, freed (func_2022E0 (0x2022E0))
// and
// counted off; then *entry is freed when set and cleared; returns DoNothing_1913D0 (0x1913D0)(obj)
#include "ps2x_decomp.h"
namespace fn_00190d20 {
PS2X_DECOMP(0x190D20, RemoveEntry_190D20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t entry = arg(ctx, 1);
    const uint32_t list = static_cast<uint32_t>(obj) + 0x5C;
    uint32_t node = g.ld32(list + 4);
    if (node != 0)
    {
        const uint32_t want = g.ld32(entry);
        while (node != 0 && g.ld32(node) != want)
            node = g.ld32(node + 4);
    }
    if (node != 0)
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
    if (g.ld32(entry) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(entry)});
    g.st32(entry, 0);
    setReg64(ctx, 4, obj);
    call(rdram, ctx, runtime, 0x1913D0u);
    retVoid(ctx);
}
} // namespace fn_00190d20

// ===== 0x190DF0 HasName_190DF0 (was 00190df0_HasName_190DF0.cpp) =====
// 0x190DF0 HasName_190DF0(obj, name): first refreshes obj's name when +0xAC asks for it (SyncName_190FE0 (0x190FE0),
// +0xAC = 0); then looks through the list obj->+0xA0 (nodes {entry, next}, entry {name, hash}) for an entry with
// the same IdHash (0x197100)(name, -1) (0 for no name) and the same name (StrEqualNoCase (0x1971A0)); 1 if found
#include "ps2x_decomp.h"
namespace fn_00190df0 {
PS2X_DECOMP(0x190DF0, HasName_190DF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    if (g.ld32(obj + 0xAC) != 0)
    {
        call(rdram, ctx, runtime, 0x190FE0u);
        g.st32(obj + 0xAC, 0);
    }
    uint64_t hash = 0;
    setReg64(ctx, 4, name);
    if (name != 0)
    {
        setReg(ctx, 5, 0xFFFFFFFFu);
        call(rdram, ctx, runtime, 0x197100u);
        hash = reg64(ctx, 2);
    }
    for (uint32_t node = g.ld32(obj + 0xA0); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash != sext(g.ld32(entry + 4)))
            continue;
        setReg64(ctx, 4, name);
        setReg(ctx, 5, g.ld32(entry));
        call(rdram, ctx, runtime, 0x1971A0u);
        if (reg64(ctx, 2) != 0)
            return ret(ctx, 1);
    }
    ret(ctx, 0);
}
} // namespace fn_00190df0

// ===== 0x190E98 HasName20 (was 00190e98_HasName20.cpp) =====
// 0x190E98 HasName20(obj, name): h = IdHash (0x197100)(name, -1), or 0 for no name (all 64 bits); 1 when
// an item of the list obj->+0x20 (next at +4, item at +0) has item->+0x4C == h (all 64 bits) and StrEqualNoCase
// (0x1971A0)(name, item + 0x28) non-zero (all 64 bits); else 0
#include "ps2x_decomp.h"
namespace fn_00190e98 {
PS2X_DECOMP(0x190E98, HasName20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    uint64_t h = 0;
    if (reg64(ctx, 5) != 0)
    {
        call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
        h = reg64(ctx, 2);
    }
    for (uint32_t e = g.ld32(obj + 0x20); e != 0; e = g.ld32(e + 4))
    {
        const uint32_t it = g.ld32(e);
        if (h != sext(g.ld32(it + 0x4C)))
            continue;
        call(rdram, ctx, runtime, 0x1971A0u, {name, it + 0x28});
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
} // namespace fn_00190e98

// ===== 0x190F28 SumScaled1F8088 (was 00190f28_SumScaled1F8088.cpp) =====
// 0x190F28 SumScaled1F8088(obj): over the list obj->+0x30 (next at +4, item at +0): for each item with
// +0x54 == 2, adds 0x1F8088(f12 = float(item->+0x58) * item->+0x5C (float)); returns the sum

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00190f28 {
PS2X_DECOMP(0x190F28, SumScaled1F8088, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t sum = 0;
    for (uint32_t e = g.ld32(obj + 0x30); e != 0; e = g.ld32(e + 4))
    {
        const uint32_t it = g.ld32(e);
        if (it == 0 || g.ld32(it + 0x54) != 2)
            continue;
        const float n = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(it + 0x58)));
        ctx->f[12] = FPU_MUL_S(n, g.ldf(it + 0x5C));
        sum += call(rdram, ctx, runtime, 0x1F8088u);
    }
    ret(ctx, sum);
}
} // namespace fn_00190f28

// ===== 0x190FE0 SyncName_190FE0 (was 00190fe0_SyncName_190FE0.cpp) =====
// 0x190FE0 SyncName_190FE0(obj): name = the player's (word 0x33870C)->+0xC->+0x54; when it differs from obj's name
// at +0x7C (StrEqualNoCase (0x1971A0)(name, obj + 0x7C) is 0): func_191080 (0x191080)(obj, obj + 0x7C) when obj
// had a name, func_18F060 (0x18F060)(obj), copies the name in (func_206E68 (0x206E68)(obj + 0x7C, name, 0x20)),
// func_18EEE0 (0x18EEE0)(obj, obj + 0x7C) and returns 1; returns 0 when the names are equal
#include "ps2x_decomp.h"
namespace fn_00190fe0 {
PS2X_DECOMP(0x190FE0, SyncName_190FE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole), ownName = obj + 0x7C;
    const uint32_t name = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x54);
    call(rdram, ctx, runtime, 0x1971A0u, {name, ownName});
    if (reg64(ctx, 2) != 0)
        return ret(ctx, 0);
    if (static_cast<int8_t>(g.ld8(ownName)) != 0)
    {
        setReg64(ctx, 4, objWhole);
        setReg(ctx, 5, ownName);
        call(rdram, ctx, runtime, 0x191080u);
    }
    setReg64(ctx, 4, objWhole);
    call(rdram, ctx, runtime, 0x18F060u);
    call(rdram, ctx, runtime, 0x206E68u, {ownName, name, 0x20});
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, ownName);
    call(rdram, ctx, runtime, 0x18EEE0u);
    ret(ctx, 1);
}
} // namespace fn_00190fe0

// ===== 0x191080 ExportNames_191080 (was 00191080_ExportNames_191080.cpp) =====
// 0x191080 ExportNames_191080(obj, name): finds the list `name` in the table at the word 0x338AE4 (FindOrCreate_6B4144
// (0x1F48D0)(), then func_1F4F58 (0x1F4F58)(that, table, 1) and func_1F4F58(that, name, 1)); when it exists it is
// emptied (DeleteListItems (0x1F4B28)), gets the count obj->+0x9C under the key 0x699480 (Call1F5080Mode2Ref
// (0x1F4BE0)) and then every name of the list obj->+0xA0 (nodes {entry, next}, entry->+0 = the name) by index
// (Call1F50E8Mode7 (0x1F4CD0)(list, i, name))
#include "ps2x_decomp.h"
namespace fn_00191080 {
PS2X_DECOMP(0x191080, ExportNames_191080, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1F48D0u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, g.ld32(0x338AE4u));
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1F4F58u);
    if (reg64(ctx, 2) == 0)
        return retVoid(ctx);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, name);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1F4F58u);
    const uint64_t list = reg64(ctx, 2);
    if (list == 0)
        return retVoid(ctx);
    setReg64(ctx, 4, list);
    call(rdram, ctx, runtime, 0x1F4B28u);
    setReg64(ctx, 4, list);
    setReg(ctx, 5, 0x699480u);
    setReg(ctx, 6, g.ld32(obj + 0x9C));
    call(rdram, ctx, runtime, 0x1F4BE0u);
    uint32_t index = 0;
    for (uint32_t node = g.ld32(obj + 0xA0); node != 0; node = g.ld32(node + 4))
    {
        setReg64(ctx, 4, list);
        setReg(ctx, 5, index++);
        setReg(ctx, 6, g.ld32(g.ld32(node)));
        call(rdram, ctx, runtime, 0x1F4CD0u);
    }
    retVoid(ctx);
}
} // namespace fn_00191080

// ===== 0x191148 IsTarget1B88 (was 00191148_IsTarget1B88.cpp) =====
// 0x191148 IsTarget1B88(a, obj): p = 0x1D8030(the arguments as they came)->+0x14; 0 when there is no p, or unless
// obj->+0x50 == 5 and obj->+0x54 == 14; then 1 when obj->+0x58 == p->+0x1B88, else 0
#include "ps2x_decomp.h"
namespace fn_00191148 {
PS2X_DECOMP(0x191148, IsTarget1B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t p = g.ld32(r + 0x14);
    if (p == 0 || g.ld32(obj + 0x50) != 5 || g.ld32(obj + 0x54) != 14)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t want = g.ld32(p + 0x1B88);
    ret(ctx, g.ld32(obj + 0x58) == want ? 1u : 0u);
}
} // namespace fn_00191148

// ===== 0x1911B0 SetTarget1B88 (was 001911b0_SetTarget1B88.cpp) =====
// 0x1911B0 SetTarget1B88(a, obj, clear): p = 0x1D8030(the arguments as they came)->+0x14; no p: returns 0;
// p->+0x1B88 = obj->+0x58 when clear is 0, obj is set (both all 64 bits), obj->+0x50 == 5 and obj->+0x54 == 14,
// else 0; returns 1
#include "ps2x_decomp.h"
namespace fn_001911b0 {
PS2X_DECOMP(0x1911B0, SetTarget1B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 5), clear = reg64(ctx, 6);
    const uint32_t r = call(rdram, ctx, runtime, 0x1D8030u);
    const uint32_t p = g.ld32(r + 0x14);
    if (p == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (clear == 0 && objWhole != 0 && g.ld32(obj + 0x50) == 5 && g.ld32(obj + 0x54) == 14)
        g.st32(p + 0x1B88, g.ld32(obj + 0x58));
    else
        g.st32(p + 0x1B88, 0);
    ret(ctx, 1);
}
} // namespace fn_001911b0

// ===== 0x191258 HasNamed_191258 (was 00191258_HasNamed_191258.cpp) =====
// 0x191258 HasNamed_191258(obj, name): for a non-empty name, builds a string from it with the RenderWare string hooks
// (length engine +0x30 at 0x7310BC, a buffer of length + 5 from func_202490 (0x202490)(n, 2), then the sprintf hook
// at 0x73108C (buffer, the format 0x6994A8, name)) and looks it up with func_18D858 (0x18D858)(obj, obj + 0x2C,
// string, 0, 0, 0); the buffer is freed (OperatorDelete (0x2022E0)). Returns 1 when something was found and its
// count +0x58 is above 0.
#include "ps2x_decomp.h"
namespace fn_00191258 {
PS2X_DECOMP(0x191258, HasNamed_191258, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), name = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    uint64_t string = 0;
    if (name != 0 && g.ld8(static_cast<uint32_t>(name)) != 0)
    {
        setReg64(ctx, 4, name);
        call(rdram, ctx, runtime, g.ld32(0x7310BCu));
        call(rdram, ctx, runtime, 0x202490u, {reg(ctx, 2) + 5, 2});
        string = reg64(ctx, 2);
        setReg64(ctx, 4, string);
        setReg(ctx, 5, 0x6994A8u);
        setReg64(ctx, 6, name);
        call(rdram, ctx, runtime, g.ld32(0x73108Cu));
    }
    if (string == 0)
        return ret(ctx, 0u);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, static_cast<uint32_t>(objWhole) + 0x2C);
    setReg64(ctx, 6, string);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x18D858u);
    const uint64_t found = reg64(ctx, 2);
    setReg64(ctx, 4, string);
    call(rdram, ctx, runtime, 0x2022E0u);
    if (found == 0)
        return ret(ctx, 0u);
    ret(ctx, static_cast<int32_t>(g.ld32(static_cast<uint32_t>(found) + 0x58)) > 0 ? 1u : 0u);
}
} // namespace fn_00191258

// ===== 0x191330 GetPartE0UnlessKind11 (was 00191330_GetPartE0UnlessKind11.cpp) =====
// 0x191330 GetPartE0UnlessKind11(obj): obj->+0xE0 when obj+0xE4 is set and +0xE0 is set with +0x54 not 0x11, else 0.
#include "ps2x_decomp.h"
namespace fn_00191330 {
PS2X_DECOMP(0x191330, GetPartE0UnlessKind11, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0xE4) == 0)
        return ret(ctx, 0);
    const uint32_t p = g.ld32(obj + 0xE0);
    ret(ctx, p != 0 && g.ld32(p + 0x54) != 0x11u ? p : 0);
}
} // namespace fn_00191330

// ===== 0x191370 SetFieldE0 (was 00191370_SetFieldE0.cpp) =====
// 0x191370 SetFieldE0(obj, value): +0xE0 = value and +0xE4 = 1 (set); returns 1.
#include "ps2x_decomp.h"
namespace fn_00191370 {
PS2X_DECOMP(0x191370, SetFieldE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xE0, arg(ctx, 1));
    g.st32(obj + 0xE4, 1);
    ret(ctx, 1);
}
} // namespace fn_00191370

// ===== 0x191380 ClearFieldE0E4 (was 00191380_ClearFieldE0E4.cpp) =====
// 0x191380 ClearFieldE0E4(obj): obj+0xE4 = 0, obj+0xE0 = 0 (the other half of SetFieldE0).
#include "ps2x_decomp.h"
namespace fn_00191380 {
PS2X_DECOMP(0x191380, ClearFieldE0E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xE4, 0);
    g.st32(obj + 0xE0, 0);
    retVoid(ctx);
}
} // namespace fn_00191380

// ===== 0x191390 ReleasePairE0_191390 (was 00191390_ReleasePairE0_191390.cpp) =====
// 0x191390 ReleasePairE0_191390(obj): when obj->+0xE4 is set, func_18F520 (0x18F520)(obj, obj->+0xE0) and
// both are cleared; returns what the call returned, else 0
#include "ps2x_decomp.h"
namespace fn_00191390 {
PS2X_DECOMP(0x191390, ReleasePairE0_191390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0xE4);
    setReg(ctx, 2, held);
    if (held != 0)
    {
        setReg(ctx, 5, g.ld32(obj + 0xE0));
        call(rdram, ctx, runtime, 0x18F520u);
        g.st32(obj + 0xE4, 0);
        g.st32(obj + 0xE0, 0);
    }
    retVoid(ctx);
}
} // namespace fn_00191390

// ===== 0x1913D0 DoNothing_1913D0 (was 001913d0_DoNothing_1913D0.cpp) =====
// 0x1913D0 DoNothing_1913D0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001913d0 {
PS2X_DECOMP(0x1913D0, DoNothing_1913D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001913d0

// ===== 0x1913D8 StaticConstructors_1913D8 (was 001913d8_StaticConstructors_1913D8.cpp) =====
// 0x1913D8 StaticConstructors_1913D8(): runs the static constructors of one source file: func_18FF58 (0x18FF58)(1,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001913d8 {
PS2X_DECOMP(0x1913D8, StaticConstructors_1913D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18FF58u, {1, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001913d8

// ===== 0x1913F8 StaticDestructors_1913F8 (was 001913f8_StaticDestructors_1913F8.cpp) =====
// 0x1913F8 StaticDestructors_1913F8(): runs the static destructors of one source file: func_18FF58 (0x18FF58)(0,
// 0xFFFF), the
// g++ __static_initialization_and_destruction_0(initialize, priority) of that file; returns what that returns
#include "ps2x_decomp.h"
namespace fn_001913f8 {
PS2X_DECOMP(0x1913F8, StaticDestructors_1913F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18FF58u, {0, 0xFFFFu});
    retVoid(ctx);
}
} // namespace fn_001913f8

// ===== 0x191418 Destruct_191418 (was 00191418_Destruct_191418.cpp) =====
// 0x191418 Destruct_191418(obj, flags): sets the vtables obj+0x7C = 0x6995E8, +0x74 = 0x699608, +0x30 = 0x699650,
// releases the refs 0x6BF898 / 0x6BF880 from the holder obj+0x78 (ReleaseRef (0x1FEC30)), removes the clump +0xDC
// from the world +0xD8 (WorldRemoveClump25E668 (0x25E668)) when both are set and then the world's frame
// (FrameRemoveChild226668 (0x226668)(world+4)) and the world itself (func_2557E0 (0x2557E0)), drops the model +0xD4
// (+0x80 = 0, FindThenApply_17BA68 (0x17BA68)(the word 0x33870C, model), func_2557E0), deletes +0xCC / +0xD0
// (OperatorDelete (0x2022E0)), releases 0x6F8880 when +0x100 is set, stops and destroys +0xF4 (Stop_153238
// (0x153238), then its vtable +0x34: +0xC at +4 + the half +8, with 3), deletes +0xF8, deselects +0xC4 when +0xC8
// is set (SelectByName_190338 (0x190338)(the word 0x338B2C, +0xC4)), releases, destroys and runs the destructor of
// the ref obj+0xE4 (func_1FEB08 (0x1FEB08), DeletingDtor_1FEFB0 (0x1FEFB0)(ref, 2)) and ends with Destruct_189208
// (0x189208)(obj, flags). Each pointer is cleared after use. v0 = the last call's result.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00191418 {
PS2X_DECOMP(0x191418, Destruct_191418, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t holder = obj + 0x78;
    g.st32(obj + 0x7C, 0x6995E8u);
    g.st32(obj + 0x74, 0x699608u);
    g.st32(obj + 0x30, 0x699650u);
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6BF898u, 0x699650u});
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6BF880u});
    const uint32_t world = g.ld32(obj + 0xD8);
    if (world != 0)
    {
        const uint32_t clump = g.ld32(obj + 0xDC);
        if (clump != 0)
        {
            call(rdram, ctx, runtime, 0x25E668u, {clump, world});
            g.st32(obj + 0xDC, 0);
        }
        call(rdram, ctx, runtime, 0x226668u, {g.ld32(g.ld32(obj + 0xD8) + 4)});
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0xD8)});
        g.st32(obj + 0xD8, 0);
    }
    if (g.ld32(obj + 0xD4) != 0)
    {
        g.st32(obj + 0x80, 0);
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0xD4)});
        call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0xD4)});
        g.st32(obj + 0xD4, 0);
    }
    for (const uint32_t off : {0xCCu, 0xD0u})
    {
        const uint32_t block = g.ld32(obj + off);
        if (block != 0)
        {
            call(rdram, ctx, runtime, 0x2022E0u, {block});
            g.st32(obj + off, 0);
        }
    }
    if (g.ld32(obj + 0x100) != 0)
    {
        g.st32(obj + 0x100, 0);
        call(rdram, ctx, runtime, 0x1FEC30u, {holder, 0x6F8880u});
    }
    const uint32_t sound = g.ld32(obj + 0xF4);
    if (sound != 0)
    {
        call(rdram, ctx, runtime, 0x153238u, {sound});
        const uint32_t again = g.ld32(obj + 0xF4);
        if (again != 0)
        {
            const uint32_t vtable = g.ld32(again + 0x34);
            const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 8));
            const uint32_t fn = g.ld32(vtable + 0xC);
            setReg(ctx, 2, fn);
            setReg(ctx, 3, vtable);
            call(rdram, ctx, runtime, fn,
                 {again + 4 + static_cast<uint32_t>(static_cast<int32_t>(adjust)), 3, again + 4});
        }
        g.st32(obj + 0xF4, 0);
    }
    const uint32_t block = g.ld32(obj + 0xF8);
    if (block != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {block});
        g.st32(obj + 0xF8, 0);
    }
    if (g.ld32(obj + 0xC8) != 0)
    {
        call(rdram, ctx, runtime, 0x190338u, {g.ld32(0x338B2Cu), g.ld32(obj + 0xC4)});
        g.st32(obj + 0xC8, 0);
    }
    call(rdram, ctx, runtime, 0x1FEC30u, {holder, obj + 0xE4});
    call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0xE4});
    call(rdram, ctx, runtime, 0x1FEFB0u, {obj + 0xE4, 2});
    (static_cast<void>(call(rdram, ctx, runtime, 0x189208u, {obj, flags})), retVoid(ctx));
}
} // namespace fn_00191418
