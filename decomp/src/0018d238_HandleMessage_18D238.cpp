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
