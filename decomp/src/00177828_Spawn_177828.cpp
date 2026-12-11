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
