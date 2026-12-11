// 0x12E2A0 OnPlayerMessage_12E2A0(player, message): the player's message handler. A message is its kind +0 (a named
// ref, compared with
// the refs the player constructor names) and its data +4. The frame updates *0x6F8880 / *0x6F8898, unless
// IsSet_180F90 says so or the handle *0x6CBD10 answers through +4, first run the heartbeat, lock-on and blend updates
// with the time at data +8. Then the character handler OnMessage_120F98 runs, and by kind: GetPlayer answers the
// player in the data; PlayerHeartBeat1 / 2 (while *0x33870C's +0x38 is set and the game state *0x339168's +0x150 is
// 0x1B or 1), with health +0xBDC / +0xBD8 at most +0x1AEC, play the heartbeat +0x1AF4 / +0x1AF8 at a strength from
// +0x1AF0 up to 1 and tell the rumble handles *0x6CBDB8 (and *0x6CBDC8); *0x6B4600 / *0x6B4608 start and land a fall
// (+0x1B70, the method +0x2A0 with +0x1B7C, +0x1B74 when dead); the frame update also counts the play time (and the
// timer 8 while the torch +0x1988 is on and *0x338474 or *0x338478) and, when the method +0x160 says so, falls out
// of the world below -750; RespotPlayer / FMARespotPlayer go to the method +0x1C0; Enable / DisablePlayerCombat set
// +0x1870; EnablePlayerControl sets +0x1874 from its bool (marking +0x1860 / +0x1864 when it comes on);
// EnablePlayerRender shows or hides the body (ForEachChild_13BBC0, CallOnField8_14D098 on the weapon +0x16C0,
// +0x198C); KillPlayerWithExplosion (OnHit_123F00); PlayerTorchOn / Off set +0x1988 and PlayerTorchCreated tells
// the matching one; Radio / ScreenStaticEnable / Disable set +0x1524 / +0x1528; *0x6CBD80 refreshes the weapon;
// *0x6CBD88 breaks it (its attach point, Spawn_139030 and "WeaponBreak" unless it is a kind 2 / 10 item,
// ScatterPieces_14C110 with the velocity +0x1B60 when it is fast enough); OneShotDestroyed uses up the item;
// GetPlayerAttackAnim answers the current animation entry; *0x6CBCF0 ends control and tells PlayerTorchOn;
// *0x6CBCF8 (in the "IGCState" entry) takes the facing from the quaternion of animation entry 0 into +0x1880 /
// +0x1890 / +0x18A0 and gives control back; *0x6BF8E8, *0x6BF8F0, *0x6BF8F8 and *0x6BF900 set +0xF5C (10000 or 1),
// +0xF64, +0xE80 (2 or 1) and full health; *0x6BF910 calls the method +0x2A0 with 1000; *0x6F8868 marks +0x1860 /
// +0x1864.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12E2A0, OnPlayerMessage_12E2A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), message = arg(ctx, 1);
    const Frame frame(ctx, 0x160);
    const uint32_t weapon = self + 0x16C0, entries = self + 0x310;
    auto none = [&] { return g.ld32(0x701A70u); }; // the empty handle
    auto data = [&] { return g.ld32(message + 4); };
    auto is = [&](uint32_t kindAt) { return g.ld32(message) == g.ld32(kindAt); };
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    // a method (offset, address) at the player's vtable +0x34 + slot, on the player + offset
    auto method = [&](uint32_t slot, std::initializer_list<uint32_t> more = {}) {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        uint32_t a = 5;
        for (const uint32_t v : more)
            setReg(ctx, a++, v);
        return call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {self + delta});
    };
    // tell a handle (unless it is the empty one or has nobody) a note of handle and value, at `note` on the stack;
    // returns false (and v0 as the game leaves it) when nobody was told
    auto tell = [&](uint32_t handle, uint32_t note, uint32_t value) {
        if (handle == none())
        {
            setReg(ctx, 2, handle);
            return false;
        }
        if (g.ld32(handle) == 0)
        {
            setReg(ctx, 2, 0);
            return false;
        }
        g.st32(note, handle);
        g.st32(note + 4, value);
        call(rdram, ctx, runtime, 0x1FF460u, {note});
        return true;
    };
    auto setFlags = [&] {
        g.st32(self + 0x1864, 1);
        g.st32(self + 0x1860, 1);
    };

    // updates: the heartbeat, lock-on and blend, unless held up
    if (is(0x6F8880u) || is(0x6F8898u))
    {
        if (call(rdram, ctx, runtime, 0x180F90u, {self, g.ld32(message)}) == 0)
        {
            const uint32_t answer = frame.at(0);
            const uint32_t handle = g.ld32(0x6CBD10u);
            g.st32(answer, handle);
            g.st32(answer + 4, 0);
            if (handle != none() && g.ld32(handle) != 0)
                call(rdram, ctx, runtime, 0x1FF460u, {answer});
            if (g.ld32(answer + 4) == 0)
            {
                const uint32_t time = data();
                ctx->f[12] = g.ldf(time + 8);
                call(rdram, ctx, runtime, 0x136148u, {self});
                ctx->f[12] = g.ldf(time + 8);
                call(rdram, ctx, runtime, 0x132890u, {self});
                ctx->f[12] = g.ldf(time + 8);
                call(rdram, ctx, runtime, 0x133068u, {self});
            }
        }
    }
    call(rdram, ctx, runtime, 0x120F98u, {self, message});

    const uint32_t kind = g.ld32(message);
    setReg(ctx, 5, kind);
    if (kind == g.ld32(0x6B45E0u)) // GetPlayer
    {
        g.st32(message + 4, self);
        ret(ctx, 0x6B0000u);
        return;
    }
    const uint32_t lowHealthNear = g.ld32(0x6B4710u);
    setReg(ctx, 6, lowHealthNear);
    if (kind == lowHealthNear || kind == g.ld32(0x6B4718u)) // PlayerHeartBeat1 / 2: the heartbeat
    {
        if (g.ld32(g.ld32(0x33870Cu) + 0x38) == 0)
        {
            ret(ctx, 0x340000u);
            return;
        }
        const uint32_t state = g.ld32(g.ld32(0x339168u) + 0x150);
        if (state != 0x1B && state != 1)
        {
            ret(ctx, 1);
            return;
        }
        const float full = g.ldf(self + 0xBD8);
        const float health = FPU_DIV_S(g.ldf(self + 0xBDC), full), limit = g.ldf(self + 0x1AEC);
        if (!setCC(ctx, FPU_C_LE_S(health, limit)))
        {
            ctx->f[0] = full;
            ret(ctx, 1);
            return;
        }
        const bool near = kind == lowHealthNear;
        const float least = g.ldf(self + 0x1AF0);
        const float t = FPU_DIV_S(FPU_SUB_S(health, limit), FPU_SUB_S(0.0f, limit));
        const float wanted = FPU_ADD_S(least, FPU_MUL_S(FPU_SUB_S(1.0f, least), t));
        float strength = wanted;
        if (setCC(ctx, FPU_C_LE_S(wanted, least)))
            strength = least;
        else if (setCC(ctx, FPU_C_LE_S(1.0f, wanted)))
            strength = 1.0f;
        const uint32_t effect = near ? self + 0x1AF4 : self + 0x1AF8;
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {self});
        call(rdram, ctx, runtime, 0x10F1F0u, {entries, g.ld32(effect), where});
        ctx->f[12] = strength;
        call(rdram, ctx, runtime, 0x10F2A8u, {entries, g.ld32(effect)});
        const float shake = FPU_MUL_S(strength, g.ldf(self + 0x1B0C));
        const uint32_t pad = frame.at(0), rumble = frame.at(0x10);
        if (near)
        {
            g.stf(rumble + 4, shake);
            g.stf(rumble + 8, g.ldf(self + 0x1B10));
            g.stf(rumble + 0xC, g.ldf(self + 0x1B14));
            g.st32(rumble, 0);
            ctx->f[0] = shake;
            tell(g.ld32(0x6CBDB8u), frame.at(0x20), rumble);
            retVoid(ctx);
            return;
        }
        g.stf(pad + 8, -1.0f);
        g.stf(pad + 4, shake);
        g.st32(pad, 0);
        g.st32(pad + 0xC, 0);
        tell(g.ld32(0x6CBDB8u), rumble, pad);
        const float far = g.ldf(self + 0x1B18);
        g.stf(rumble + 4, far);
        g.st32(rumble, 0);
        ctx->f[0] = far;
        const uint32_t second = g.ld32(0x6CBDC8u);
        if (second == none())
            setReg(ctx, 2, 0x6D0000u);
        else
            tell(second, frame.at(0x30), rumble);
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6B4600u)) // a fall starts
    {
        g.st32(self + 0x1874, 0);
        g.st32(self + 0x1B70, 1);
        ret(ctx, 1);
        return;
    }
    if (kind == g.ld32(0x6B4608u)) // a fall lands
    {
        if (g.ld32(self + 0x1B70) == 0)
        {
            ret(ctx, 0);
            return;
        }
        if (g.ld32(self + 0x1874) == 0)
            setFlags();
        g.st32(self + 0x1874, 1);
        g.st32(self + 0x1B70, 0);
        ctx->f[12] = g.ldf(self + 0x1B7C);
        method(0x2A0);
        const float health = g.ldf(self + 0xBDC);
        if (setCC(ctx, FPU_C_LE_S(health, 0.0f)))
            g.st32(self + 0x1B74, 1);
        g.stf(self + 0x1B7C, 0.0f);
        ctx->f[0] = health;
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6F8880u)) // the frame update: the play time, and falling out of the world
    {
        const uint32_t time = data();
        ctx->f[12] = g.ldf(time + 4);
        call(rdram, ctx, runtime, 0x136EB0u, {});
        if (g.ld32(self + 0x1988) != 0 && (g.ld32(0x338474u) != 0 || g.ld32(0x338478u) != 0))
        {
            call(rdram, ctx, runtime, 0x17E428u, {8});
            ctx->f[12] = FPU_ADD_S(ctx->f[0], g.ldf(time + 4));
            call(rdram, ctx, runtime, 0x17E440u, {8});
        }
        if (method(0x160) == 0)
        {
            retVoid(ctx);
            return;
        }
        const uint32_t body = g.ld32(self + 0x40);
        const float height = g.ldf(body + 0x44);
        if (setCC(ctx, FPU_C_LT_S(height, -750.0f)))
        {
            ctx->f[12] = 1000.0f;
            method(0x2A0);
        }
        else
        {
            ctx->f[0] = height;
            setReg(ctx, 2, body);
        }
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6BEEA8u) || kind == g.ld32(0x6BF950u)) // RespotPlayer, FMARespotPlayer
    {
        method(0x1C0, {data()});
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6B46B0u)) // EnablePlayerCombat
    {
        g.st32(self + 0x1870, 1);
        ret(ctx, 1);
        return;
    }
    if (kind == g.ld32(0x6B46B8u)) // DisablePlayerCombat
    {
        g.st32(self + 0x1870, 0);
        ret(ctx, 0x6B0000u);
        return;
    }
    setReg(ctx, 4, kind);
    if (kind == g.ld32(0x6B46C8u)) // EnablePlayerControl, from its bool
    {
        const uint32_t p = data();
        const uint32_t action = p != 0 ? g.ld32(p) : 0;
        if (action == 0)
        {
            g.st32(self + 0x1874, 0);
            ret(ctx, kind);
            return;
        }
        const uint32_t current = g.ld32(self + 0x1874);
        if (current != 0)
        {
            g.st32(self + 0x1874, action);
            ret(ctx, current);
            return;
        }
        g.st32(self + 0x1860, 1);
        g.st32(self + 0x1864, 1);
        g.st32(self + 0x1874, action);
        ret(ctx, 1);
        return;
    }
    if (kind == g.ld32(0x6BF948u))
    {
        ret(ctx, 0x6B0000u);
        return;
    }
    if (kind == g.ld32(0x6B46C0u)) // EnablePlayerRender: show or hide the body
    {
        const uint32_t children = g.ld32(self + 0xC4);
        if (children == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t p = data();
        const uint32_t shown = p != 0 ? g.ld32(p) : 0;
        call(rdram, ctx, runtime, 0x13BBC0u, {self, children, shown});
        call(rdram, ctx, runtime, 0x14D098u, {weapon, shown});
        g.st32(self + 0x198C, shown ^ 1);
        ret(ctx, shown ^ 1);
        return;
    }
    if (kind == g.ld32(0x6B46F0u)) // KillPlayerWithExplosion
    {
        const uint32_t hit = frame.at(0), at = frame.at(0x10);
        g.st32(hit, 0);
        g.st32(hit + 4, 0x110);
        copy3(at, call(rdram, ctx, runtime, 0x13C330u, {self}), 3, 5);
        const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {self});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(at + o, FPU_ADD_S(g.ldf(at + o), g.ldf(facing + o)));
        g.st32(self + 0x1980, 1);
        ctx->f[12] = asFloat(0x4B189680u); // 10000000
        call(rdram, ctx, runtime, 0x123F00u, {self, 0, at, hit, 0});
        retVoid(ctx);
        return;
    }
    setReg(ctx, 6, 0x6B46F8u);
    if (kind == g.ld32(0x6B46F8u)) // PlayerTorchOn
    {
        g.st32(self + 0x1988, 1);
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 5, 0x6B4700u);
    if (kind == g.ld32(0x6B4700u)) // PlayerTorchOff
    {
        g.st32(self + 0x1988, 0);
        ret(ctx, kind);
        return;
    }
    if (kind == g.ld32(0x6B4708u)) // PlayerTorchCreated: tell the torch ref that matches
    {
        const uint32_t handle = g.ld32(g.ld32(self + 0x1988) != 0 ? 0x6B46F8u : 0x6B4700u);
        tell(handle, frame.at(0), 0);
        retVoid(ctx);
        return;
    }
    // Radio / ScreenStaticEnable / Disable
    static const uint32_t kSwitches[][3] = {
        {0x6B4720u, 0x1524, 1}, {0x6B4728u, 0x1524, 0}, {0x6B4730u, 0x1528, 1}, {0x6B4738u, 0x1528, 0}};
    static const uint32_t kSwitchV0[] = {1, 0x6B0000u, 1, 0x6D0000u}; // v0 as each case leaves it
    for (uint32_t i = 0; i < 4; ++i)
        if (kind == g.ld32(kSwitches[i][0]))
        {
            g.st32(self + kSwitches[i][1], kSwitches[i][2]);
            ret(ctx, kSwitchV0[i]);
            return;
        }
    if (kind == g.ld32(0x6CBD80u)) // refresh the weapon
    {
        const uint32_t with = data();
        call(rdram, ctx, runtime, 0x14D308u, {weapon});
        call(rdram, ctx, runtime, 0x14D2C0u, {weapon, self, with});
        method(0xC8);
        retVoid(ctx);
        return;
    }
    const uint32_t items = 0x338B2Cu;
    if (kind == g.ld32(0x6CBD88u)) // the weapon breaks
    {
        const uint32_t item = data();
        if (item != 0 && call(rdram, ctx, runtime, 0x14D140u, {weapon}) != 0)
        {
            const uint32_t point = call(rdram, ctx, runtime, 0x14D140u, {weapon}) != 0
                                       ? call(rdram, ctx, runtime, 0x14D140u, {weapon}) + 0x30
                                       : call(rdram, ctx, runtime, 0x13C330u, {self});
            const uint32_t info = call(rdram, ctx, runtime, 0x1902E0u, {g.ld32(items), item});
            const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {entries, g.ld32(info + 0xA4)});
            call(rdram, ctx, runtime, 0x10F1F0u, {entries, entry, point});
            call(rdram, ctx, runtime, 0x190318u, {g.ld32(items), item});
        }
        const uint32_t velocity = self + 0x1B60;
        uint32_t pieces = 0;
        // (the game reads the item's +0x50 / +0x54 even with no item)
        if (g.ld32(item + 0x50) == 2 && g.ld32(item + 0x54) == 10)
        {
            const float x = g.ldf(velocity), y = g.ldf(velocity + 4), z = g.ldf(velocity + 8);
            const float speed = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
            if (setCC(ctx, FPU_C_LT_S(asFloat(0x3C23D70Au), speed))) // 0.01
                pieces = velocity;
        }
        else
        {
            call(rdram, ctx, runtime, 0x139030u, {self});
            method(0xB0, {0x68DC70u}); // "WeaponBreak"
        }
        call(rdram, ctx, runtime, 0x14C110u, {weapon, pieces});
        g.st32(velocity + 4, 0);
        g.st32(velocity + 8, 0);
        g.st32(velocity, 0);
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6B4740u)) // OneShotDestroyed: the item is used up
    {
        g.st32(self + 0x1B5C, 0);
        const uint32_t itemAt = frame.at(0xD0);
        const uint32_t list = g.ld32(items);
        g.st32(itemAt, data());
        if (g.ld32(itemAt) != 0)
        {
            const uint32_t point = call(rdram, ctx, runtime, 0x14D160u, {weapon}) != 0
                                       ? call(rdram, ctx, runtime, 0x14D160u, {weapon}) + 0x30
                                       : call(rdram, ctx, runtime, 0x13C330u, {self});
            const uint32_t info = call(rdram, ctx, runtime, 0x1902E0u, {list, g.ld32(itemAt)});
            const uint32_t entry = call(rdram, ctx, runtime, 0x10F398u, {entries, g.ld32(info + 0xA4)});
            call(rdram, ctx, runtime, 0x10F1F0u, {entries, entry, point});
            call(rdram, ctx, runtime, 0x190318u, {g.ld32(items), g.ld32(itemAt)});
        }
        call(rdram, ctx, runtime, 0x18F520u, {list, 0});
        if (g.ld32(itemAt) != 0)
            call(rdram, ctx, runtime, 0x190828u, {list, itemAt, 1});
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6B46E8u)) // GetPlayerAttackAnim: the current animation entry
    {
        const uint32_t anim = self + 0x320;
        uint32_t entry = 0xFFFFFFFFu;
        if (((g.ld32(anim + 0x83C) >> 15) & 1) == 0)
            entry = g.ld32(g.ld32(anim + 0x80C) * 4 + g.ld32(anim + 0x848));
        const uint32_t out = data();
        g.st32(out, entry);
        ret(ctx, out);
        return;
    }
    if (kind == g.ld32(0x6CBCF0u)) // control ends
    {
        const uint32_t p = data();
        if (p != 0)
            g.st32(self + 0x1878, g.ld32(p + 4));
        g.st32(self + 0x1870, 0);
        g.st32(self + 0x1874, 0);
        call(rdram, ctx, runtime, 0x18F520u, {g.ld32(items), 0});
        const uint32_t handle = g.ld32(0x6B46F8u);
        if (handle == none())
            ret(ctx, 0x700000u);
        else
        {
            tell(handle, frame.at(0), 0);
            retVoid(ctx);
        }
        return;
    }
    if (kind == g.ld32(0x6CBCF8u)) // a cutscene pose: facing from animation entry 0, then control back
    {
        const uint32_t name = call(rdram, ctx, runtime, 0x1A0860u, {self + 0x320});
        if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(0x338358u), name}) != 0) // "IGCState"
        {
            uint32_t q = 0;
            const uint32_t anim = g.ld32(self + 0x198);
            if (anim != 0)
            {
                const uint32_t index = call(rdram, ctx, runtime, 0x101A20u, {self, 0});
                if (index != 0xFFFFFFFFu)
                {
                    const uint32_t base = g.ld32(self + 0x198);
                    q = base + index * g.ld32(base + 0x24) + 0x4C;
                }
            }
            if (q != 0)
            {
                // the quaternion (x, y, z, w) at +8 as a rotation matrix at sp+0x40
                const float x = g.ldf(q + 8), y = g.ldf(q + 0xC), z = g.ldf(q + 0x10), w = g.ldf(q + 0x14);
                const float xyz = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
                const float lengthSq = FPU_ADD_S(FPU_MUL_S(w, w), xyz);
                const float s = FPU_DIV_S(2.0f, lengthSq);
                const float xs = FPU_MUL_S(x, s), ys = FPU_MUL_S(y, s), zs = FPU_MUL_S(z, s);
                const float wx = FPU_MUL_S(xs, w), wy = FPU_MUL_S(ys, w), wz = FPU_MUL_S(zs, w);
                const float xx = FPU_MUL_S(x, xs), yy = FPU_MUL_S(y, ys), zz = FPU_MUL_S(z, zs);
                const float yz = FPU_MUL_S(y, zs), xz = FPU_MUL_S(z, xs), xy = FPU_MUL_S(x, ys);
                const float kept[] = {xs, ys, zs, 0, wx, wy, wz, 0, xx, yy, zz};
                for (uint32_t i = 0; i < 11; ++i)
                    if (i != 3 && i != 7)
                        g.stf(frame.at(i * 4), kept[i]);
                g.stf(frame.at(0xC0), yz);
                g.stf(frame.at(0xC4), xz);
                g.stf(frame.at(0xC8), xy);
                const uint32_t m = frame.at(0x40);
                const float rows[] = {FPU_SUB_S(1.0f, FPU_ADD_S(yy, zz)), FPU_ADD_S(xy, wz), FPU_SUB_S(xz, wy), 0,
                                      FPU_SUB_S(xy, wz), FPU_SUB_S(1.0f, FPU_ADD_S(zz, xx)), FPU_ADD_S(yz, wx), 0,
                                      FPU_ADD_S(xz, wy), FPU_SUB_S(yz, wx), FPU_SUB_S(1.0f, FPU_ADD_S(xx, yy))};
                for (uint32_t i = 0; i < 11; ++i)
                    if (i != 3 && i != 7)
                        g.stf(m + i * 4, rows[i]);
                g.st32(m + 0xC, 3); // the matrix flags
                g.st32(m + 0x30, 0);
                g.st32(m + 0x34, 0);
                g.st32(m + 0x38, 0);
                const uint32_t product = frame.at(0x80), facing = self + 0x1880;
                const uint32_t frameAt = call(rdram, ctx, runtime, 0x101A60u, {self, g.ld32(self + 0x210)});
                call(rdram, ctx, runtime, 0x24B670u, {product, m, frameAt});
                copy3(facing, product + 0x20, 2, 3);
                g.st32(facing + 4, 0); // flat
                call(rdram, ctx, runtime, 0x1190B0u, {facing, facing});
                const float length = FPU_SQRT_S(ctx->f[0]);
                const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(facing + o, FPU_MUL_S(g.ldf(facing + o), scale));
                copy3(self + 0x1890, facing, 6, 7);
                copy3(self + 0x18A0, self + 0x1890, 4, 5);
                g.st32(self + 0x18D0, 1);
            }
        }
        const uint32_t list = g.ld32(items);
        call(rdram, ctx, runtime, 0x18F520u, {list, g.ld32(list + 0x70)});
        const uint32_t current = g.ld32(self + 0x1874);
        if (current == 0)
            setFlags();
        for (const uint32_t off : {0x1864u, 0x1874u, 0x1870u, 0x1878u, 0x1860u})
            g.st32(self + off, 1);
        ret(ctx, current);
        return;
    }
    if (kind == g.ld32(0x6BF8E8u))
    {
        const uint32_t on = data();
        ctx->f[0] = on != 0 ? 10000.0f : 1.0f;
        g.stf(self + 0xF5C, ctx->f[0]);
        ret(ctx, on);
        return;
    }
    if (kind == g.ld32(0x6BF8F0u))
    {
        g.st32(self + 0xF64, data() != 0 ? 1 : 0);
        ret(ctx, 1);
        return;
    }
    if (kind == g.ld32(0x6BF8F8u))
    {
        const uint32_t on = data();
        ctx->f[0] = on != 0 ? 2.0f : 1.0f;
        g.stf(self + 0xE80, ctx->f[0]);
        ret(ctx, on);
        return;
    }
    if (kind == g.ld32(0x6BF900u)) // full health
    {
        const uint32_t on = data();
        if (on != 0)
        {
            ctx->f[0] = g.ldf(self + 0xBD8);
            g.stf(self + 0xBDC, ctx->f[0]);
        }
        ret(ctx, on);
        return;
    }
    if (kind == g.ld32(0x6BF910u))
    {
        ctx->f[12] = 1000.0f;
        method(0x2A0);
        retVoid(ctx);
        return;
    }
    if (kind == g.ld32(0x6F8868u))
        setFlags();
    ret(ctx, kind == g.ld32(0x6F8868u) ? 1 : 0x700000u);
}
