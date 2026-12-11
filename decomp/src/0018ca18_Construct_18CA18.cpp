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
