// 0x18F840 ReloadWeapon_18F840(inventory, itemRef): *itemRef is either an ammo item (kind +0x50 = 1 and +0x54 = 1)
// or a weapon (kind 3). For ammo, its name less the last 4 characters ("...Ammo") names the weapon, found in the
// weapon list inventory+0x4C; for a weapon, sprintf "%sAmmo" (0x6994A8) names the ammo, found in the ammo list
// inventory+0x2C (both by FindOrAddNamed_18D858 (0x18D858), the name copied into a scratch block from func_202490
// (0x202490)(size, 2) and freed after). With both found, the ammo count (+0x58) above 0 and the weapon not full
// (+0x64 loaded below +0x60 capacity), moves as many rounds as fit; an ammo item left empty is unlinked from the
// ammo list (count, head, tail; node {item, next, prev}) and freed with its node. Then DoNothing_1913D0 (0x1913D0)
// and returns 1; otherwise returns 0. strlen and sprintf are the hooks at 0x7310BC / 0x73108C.
#include "ps2x_decomp.h"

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
