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
