// 0x17F8F0 Construct_17F8F0(obj): the game-settings object: the base constructor Construct_13C168 (0x13C168), the
// vtables (+0x3C = 0x697D58, +0x34 = 0x697D78), registers itself in 0x3389F4, clears the tables 0x734FC8 (0x18
// bytes), 0x735048 (0x1C), 0x6B4128 (4), 0x735080 (0x38) with memset, the words 0x3389E8..0x3389F0 and +0x44, then
// ClearTable6BF9A0 (0x17E458). Makes the message refs (func_1FE690 (0x1FE690)(ref, name, "")) for the master /
// music / sfx volume up and down (0x6BF9E8..0x6BFA10) and subscribes obj+0x38 (Call1FECD8IfNot701A70 (0x1FF260)
// (sub, ref, 0, 0x8000)) to 0x6F86C8, 0x6F86D0 and those six, then the same for MsgStartFiremanTimer (0x6BFA18) and
// MsgStopFiremanTimer (0x6BFA20). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F8F0, Construct_17F8F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t subscriber = obj + 0x38;
    const uint32_t noType = 0x697C68u; // ""
    const auto subscribe = [&](uint32_t ref) { call(rdram, ctx, runtime, 0x1FF260u, {subscriber, ref, 0, 0x8000}); };

    call(rdram, ctx, runtime, 0x13C168u); // a0 still holds obj
    g.st32(obj + 0x3C, 0x697D58u);
    g.st32(obj + 0x34, 0x697D78u);
    g.st32(0x3389F4u, obj);
    call(rdram, ctx, runtime, 0x3124F4u, {0x734FC8u, 0, 0x18});
    call(rdram, ctx, runtime, 0x3124F4u, {0x735048u, 0, 0x1C});
    call(rdram, ctx, runtime, 0x3124F4u, {0x6B4128u, 0, 4});
    call(rdram, ctx, runtime, 0x3124F4u, {0x735080u, 0, 0x38});
    g.st32(0x3389F0u, 0);
    g.st32(0x3389E8u, 0);
    g.st32(0x3389ECu, 0);
    g.st32(obj + 0x44, 0);
    call(rdram, ctx, runtime, 0x17E458u);

    static const uint32_t kVolumeRefs[6][2] = {
        {0x6BF9E8u, 0x697C50u}, // MsgIncreaseMasterVolume
        {0x6BF9F0u, 0x697C70u}, // MsgDecreaseMasterVolume
        {0x6BF9F8u, 0x697C88u}, // MsgIncreaseMusicVolume
        {0x6BFA00u, 0x697CA0u}, // MsgDecreaseMusicVolume
        {0x6BFA08u, 0x697CB8u}, // MsgIncreaseSfxVolume
        {0x6BFA10u, 0x697CD0u}, // MsgDecreaseSfxVolume
    };
    for (const auto &ref : kVolumeRefs)
        call(rdram, ctx, runtime, 0x1FE690u, {ref[0], ref[1], noType});
    subscribe(0x6F86C8u);
    subscribe(0x6F86D0u);
    for (const auto &ref : kVolumeRefs)
        subscribe(ref[0]);
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BFA18u, 0x697CE8u, noType}); // MsgStartFiremanTimer
    call(rdram, ctx, runtime, 0x1FE690u, {0x6BFA20u, 0x697D00u, noType}); // MsgStopFiremanTimer
    subscribe(0x6BFA18u);
    subscribe(0x6BFA20u);
    ret(ctx, obj);
}
