// 0x1335B8 OnAnimEvent_1335B8(player, name, f12..f14 = x, y, z): the player's animation events, by name
// (StrEqual_197160
// (0x197160), the last six StrEqualNoCase_1971A0 (0x1971A0)): SetTNFButtonPrompt / EnableTNFDisplay start / place the
// button prompt (0x6B4238, Start_108850 (0x108850), SetPositionAndNotify_108988 (0x108988)); GiveDamageNoFlinch is
// the
// player's method 0x2A0 with x; FootStep the right foot when y != 0 (Footstep_134718 (0x134718)); DoPickup sets
// +0x1A54;
// DamageEnemyTarget hits the target (+0x153C, kind 3 / 2 / 1 by x into its +0x2D80) through its method 0xD0 with
// {player, 0x14} and its +0xC18, uses up a melee weapon (kind 2, 10; UseItem_18F138 (0x18F138)), knocks it back from
// its
// height (GetFloat4C_125D68 (0x125D68), its +0x84 method 0x100) and marks the spot (Global33861C_1586D8 (0x1586D8),
// 0x157820); FireGun (0x137F08), ThrowWeapon (AimThrow_131810 (0x131810)), PlayerReload (a gun, kind 3:
// ReloadWeapon_18F840 (0x18F840)), WpnSwapNow (ReleasePairE0_191390 (0x191390) unless +0x1BB0, clears +0x1A58),
// SwitchWeapon (+0x1BB8 = 1 when +0x1BB0 is 2), Snd.Fire / Snd.Reload / Snd.Empty play the weapon's sound (+0xA8,
// +0xAC,
// +0xB0 of Call18D538_1902E0 (0x1902E0); FindEntry38ByName_10F398 (0x10F398), CallOnMain_10F220 (0x10F220) but not
// for
// reload, CallOnMain3_10F1F0 (0x10F1F0) at the weapon part (GetPartOf8_14D140 (0x14D140) +0x30, else the player),
// Call190338_190318 (0x190318)); ReduceStamina by x / 100 (DecreaseFloat1ABC_137950 (0x137950)); anything else goes
// to
// 0x124920.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1335B8, OnAnimEvent_1335B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), name = arg(ctx, 1);
    const float x = ctx->f[12], y = ctx->f[13], z = ctx->f[14];
    const Frame frame(ctx, 0xF0);
    auto is = [&](uint32_t text) { return call(rdram, ctx, runtime, 0x197160u, {name, text}) != 0; };
    auto isNoCase = [&](uint32_t text) { return call(rdram, ctx, runtime, 0x1971A0u, {name, text}) != 0; };
    const uint32_t game = 0x338B2Cu; // the game: +0x6C the weapon in hand, +0xE4 a held pair
    if (is(0x68DE18u)) // SetTNFButtonPrompt
    {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x108850u, {0x6B4238u});
        retVoid(ctx);
        return;
    }
    if (is(0x68DE30u)) // EnableTNFDisplay
    {
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = z;
        call(rdram, ctx, runtime, 0x108988u, {0x6B4238u});
        retVoid(ctx);
        return;
    }
    const bool noFlinch = is(0x68DE48u); // GiveDamageNoFlinch
    ctx->f[12] = x;
    if (noFlinch)
    {
        const uint32_t vtable = g.ld32(player + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x2A0));
        const uint32_t method = g.ld32(vtable + 0x2A4);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {player + delta});
        retVoid(ctx);
        return;
    }
    if (is(0x68DE60u)) // FootStep
    {
        ctx->f[0] = 0.0f;
        const bool right = !setCC(ctx, FPU_C_EQ_S(y, 0.0f));
        call(rdram, ctx, runtime, 0x134718u, {player, right ? 1u : 0u});
        retVoid(ctx);
        return;
    }
    if (is(0x68DE70u)) // DoPickup
    {
        g.st32(player + 0x1A54, 1);
        ret(ctx, 1);
        return;
    }
    if (is(0x68DE80u)) // DamageEnemyTarget
    {
        const uint32_t target = g.ld32(player + 0x153C);
        if (target == 0)
        {
            retVoid(ctx); // v0: StrEqual's answer
            return;
        }
        uint32_t kind = 1;
        ctx->f[0] = 3.0f;
        if (setCC(ctx, FPU_C_EQ_S(x, 3.0f)))
            kind = 3;
        else
        {
            ctx->f[0] = 2.0f;
            if (setCC(ctx, FPU_C_EQ_S(x, 2.0f)))
                kind = 2;
        }
        g.st32(target + 0x2D80, kind);
        // the hit: {player, 0x14} through the target's method 0xD0
        const uint32_t hit = frame.at(0);
        g.st32(hit + 0, player);
        g.st32(hit + 4, 0x14);
        const uint32_t body = target + 0x40, vt = g.ld32(target + 0x74);
        const uint32_t self = body + static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0xD0)));
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {body});
        const uint32_t method = g.ld32(vt + 0xD4);
        ctx->f[12] = g.ldf(g.ld32(player + 0x153C) + 0xC18);
        setReg(ctx, 9, method); // t1: the method
        call(rdram, ctx, runtime, method, {self, player, part, hit, 0});
        // a melee weapon (kind 2, 10) is used up
        const uint32_t weaponAt = frame.at(0x50);
        const uint32_t weapon = g.ld32(g.ld32(game) + 0x6C);
        g.st32(weaponAt, weapon);
        if (weapon != 0 && g.ld32(weapon + 0x50) == 2 && g.ld32(weapon + 0x54) == 10)
            call(rdram, ctx, runtime, 0x18F138u, {g.ld32(game), weaponAt});
        // knocked back from its height
        const uint32_t at = frame.at(0x10), up = frame.at(0x20), at2 = frame.at(0x30), up2 = frame.at(0x40);
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(player + 0x153C) + 0x40});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(at + o, g.ld32(where + o));
        g.st32(up + 0, 0);
        g.stf(up + 4, 1.0f);
        g.st32(up + 8, 0);
        call(rdram, ctx, runtime, 0x125D68u, {g.ld32(player + 0x153C) + 0x40});
        g.stf(at + 4, FPU_ADD_S(g.ldf(at + 4), ctx->f[0]));
        const uint32_t knock = g.ld32(player + 0x153C) + 0x84, kvt = g.ld32(g.ld32(player + 0x153C) + 0x88);
        const uint32_t kmethod = g.ld32(kvt + 0x104);
        const uint32_t kself = knock + static_cast<int32_t>(static_cast<int16_t>(g.ld16(kvt + 0x100)));
        setReg(ctx, 8, knock); // t0: left
        setReg(ctx, 3, kmethod);
        call(rdram, ctx, runtime, kmethod, {kself, at, up, 0});
        // and the spot marked
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(at2 + o, g.ld32(at + o));
        g.st32(up2 + 0, 0);
        g.stf(up2 + 4, 1.0f);
        g.st32(up2 + 8, 0);
        const uint32_t marks = call(rdram, ctx, runtime, 0x1586D8u);
        ctx->f[0] = g.ldf(g.ld32(player + 0x153C) + 0xC18);
        const int32_t power = cvtWS(ctx->f[0]);
        ctx->f[1] = asFloat(static_cast<uint32_t>(power));
        call(rdram, ctx, runtime, 0x157820u, {marks, static_cast<uint32_t>(power), at2, up2});
        retVoid(ctx);
        return;
    }
    if (is(0x68DE98u)) // FireGun
    {
        call(rdram, ctx, runtime, 0x137F08u, {player, 0});
        retVoid(ctx);
        return;
    }
    if (is(0x68DEA0u)) // ThrowWeapon
    {
        call(rdram, ctx, runtime, 0x131810u, {player});
        retVoid(ctx);
        return;
    }
    if (is(0x68DEB0u)) // PlayerReload: a gun (kind 3)
    {
        const uint32_t weaponAt = frame.at(0x54);
        const uint32_t weapon = g.ld32(g.ld32(game) + 0x6C);
        g.st32(weaponAt, weapon);
        if (weapon == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(weapon + 0x50) != 3)
        {
            ret(ctx, 3);
            return;
        }
        call(rdram, ctx, runtime, 0x18F840u, {g.ld32(game), weaponAt});
        retVoid(ctx);
        return;
    }
    if (isNoCase(0x68DEC0u)) // WpnSwapNow
    {
        uint32_t v0 = 0x340000u; // left from a lui
        if (g.ld32(player + 0x1BB0) == 0)
        {
            if (g.ld32(g.ld32(game) + 0xE4) == 0)
                v0 = 0;
            else
            {
                call(rdram, ctx, runtime, 0x191390u, {g.ld32(game)});
                v0 = reg(ctx, 2);
            }
        }
        g.st32(player + 0x1A58, 0);
        ret(ctx, v0);
        return;
    }
    if (isNoCase(0x68D918u)) // SwitchWeapon
    {
        if (g.ld32(player + 0x1BB0) != 2)
        {
            ret(ctx, 2);
            return;
        }
        g.st32(player + 0x1BB8, 1);
        ret(ctx, 1);
        return;
    }
    // the weapon's sounds, at its part (or at the player)
    auto weaponSound = [&](uint32_t slot, bool start) {
        const uint32_t parts = player + 0x16C0;
        uint32_t at;
        if (call(rdram, ctx, runtime, 0x14D140u, {parts}) != 0)
            at = call(rdram, ctx, runtime, 0x14D140u, {parts}) + 0x30;
        else
            at = call(rdram, ctx, runtime, 0x13C330u, {player});
        const uint32_t sounds = player + 0x310, weapon = g.ld32(g.ld32(game) + 0x6C);
        const uint32_t info = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(game), weapon});
        const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {sounds, g.ld32(info + slot)});
        if (start)
            call(rdram, ctx, runtime, 0x10F220u, {sounds, entry});
        call(rdram, ctx, runtime, 0x10F1F0u, {sounds, entry, at});
        call(rdram, ctx, runtime, 0x190318u, {g.ld32(game), weapon});
        retVoid(ctx);
    };
    if (isNoCase(0x68DED0u)) // Snd.Fire
    {
        weaponSound(0xA8, true);
        return;
    }
    if (isNoCase(0x68DEE0u)) // Snd.Reload
    {
        weaponSound(0xAC, false);
        return;
    }
    if (isNoCase(0x68DEF0u)) // Snd.Empty
    {
        weaponSound(0xB0, true);
        return;
    }
    if (isNoCase(0x68DF00u)) // ReduceStamina
    {
        ctx->f[12] = FPU_MUL_S(x, asFloat(0x3C23D70Au));
        call(rdram, ctx, runtime, 0x137950u, {player});
        retVoid(ctx);
        return;
    }
    ctx->f[12] = x;
    ctx->f[13] = y;
    ctx->f[14] = z;
    call(rdram, ctx, runtime, 0x124920u, {player, name});
    retVoid(ctx);
}
