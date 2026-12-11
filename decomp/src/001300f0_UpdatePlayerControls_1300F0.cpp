// 0x1300F0 UpdatePlayerControls_1300F0(player, f12 = dt): the player's control step each frame. It adds the ground
// distance moved since +0x14F0 to the total at 6 (GetFloat6BF9A0 / SetFloat6BF9A0, under 0.01 counts 0) and keeps
// the new position, sets the flashlight tree (+0xC00's chain), and works out whether the player is in control (s6:
// +0x1874, cleared without a field or while busy). It follows the aim (+0x16C0, CallOnField8_14D098 when +0x83C bit
// 8 changes), the low-health effects (+0x14D4 through CallOnMain3_10F1F0 / 10F248 / CallOnMain_10F220, the same for
// +0xF80) and the flicker. It reads 18 input refs (+0x1630, 8 apart) into pressed flags, sets the named slots of
// +0x320 (pressed, released, held), steps 0x6B4238 (SelectSide_1087C8 / StepFloat28_108798 / Update_108720),
// toggles the torch through the named refs at 0x6B4700 / 0x6B4480 (on) or 0x6B46F8 / 0x6B4478 (off), then moves:
// GetMove_12F020, the control axes, the facing +0x1890 eased toward the stick (+0x1880 x 0.2 + +0x1890 x 0.8,
// normalized; +0x1B28 their dot, at least 0.3), the strafe +0x18B0 (+0x1890 or +0x18A0 times +0x1940) and its
// length +0x187C, the targets (PickTargets_1885F8 / NotifyListener_188C30) and the per-frame updates after it.
// Two game quirks kept: entries 13..17 are read twice when all 18 are read (the loop restarts at 13), and with no
// model node the chain reads *(0x10). The "released" test for input 3 uses input 2's flag (both share
// +0x1834).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1300F0, UpdatePlayerControls_1300F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1A0);
    const uint32_t sp = frame.at(0), v10 = frame.at(0x10), v20 = frame.at(0x20), pressed = frame.at(0x30);
    const uint32_t controls = self + 0x320, place = self + 0x14F0, facing = self + 0x1890, strafe = self + 0x18B0;
    const uint32_t aimObj = self + 0x16C0, sides = 0x6B4238u;
    auto none = [&] { return g.ld32(0x701A70u); }; // the empty handle
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto scale3 = [&](uint32_t dst, uint32_t src, float k) {
        const float x = FPU_MUL_S(g.ldf(src), k), y = FPU_MUL_S(g.ldf(src + 4), k), z = FPU_MUL_S(g.ldf(src + 8), k);
        g.stf(dst, x);
        g.stf(dst + 4, y);
        g.stf(dst + 8, z);
    };
    // v / |v| (by Dot3), or v x |v| when the length is 0
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        scale3(v, v, k);
    };
    auto slot = [&](uint32_t nameAt, uint32_t value) { // the name pointer kept in the frame
        call(rdram, ctx, runtime, 0x19FF28u, {controls, g.ld32(sp + nameAt), value});
    };
    auto word = [&](uint32_t i) { return g.ld32(pressed + 4 * i); };
    // input i: its ref answers (through NotifyAndRelease_1FF460) a value; pressed when over the threshold 0x338368
    auto query = [&](uint32_t i) {
        const uint32_t ref = g.ld32(self + 0x1630 + 8 * i);
        g.st32(sp + 4, 0);
        g.st32(sp, ref);
        if (ref != none() && g.ld32(ref) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {sp});
        if (g.ld32(sp + 4) != 0)
            g.st32(pressed + 4 * i, setCC(ctx, FPU_C_LT_S(g.ldf(0x338368u), g.ldf(sp + 4))) ? 1u : 0u);
    };
    auto send = [&](uint32_t refAt) { // a named message ref, sent when it is set
        const uint32_t ref = g.ld32(refAt);
        if (ref != none() && g.ld32(ref) != 0)
        {
            g.st32(sp, ref);
            g.st32(sp + 4, 0);
            call(rdram, ctx, runtime, 0x1FF460u, {sp});
        }
    };

    // the ground distance moved since last frame, added to the total at 6
    const float before = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(place), g.ldf(place)),
                                             FPU_MUL_S(g.ldf(place + 4), g.ldf(place + 4))),
                                   FPU_MUL_S(g.ldf(place + 8), g.ldf(place + 8)));
    if (!setCC(ctx, FPU_C_EQ_S(before, 0.0f)))
    {
        copy3(sp, call(rdram, ctx, runtime, 0x13C330u, {self}), 3, 4);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v20 + o, FPU_SUB_S(g.ldf(sp + o), g.ldf(place + o)));
        copy3(v10, v20, 2, 3);
        g.stf(v10 + 4, 0.0f);
        const float x = g.ldf(v10), z = g.ldf(v10 + 8);
        const float moved = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), 0.0f), FPU_MUL_S(z, z)));
        g.stf(self + 0x1500, moved);
        if (setCC(ctx, FPU_C_LT_S(moved, asFloat(0x3C23D70Au)))) // 0.01
            g.stf(self + 0x1500, 0.0f);
        call(rdram, ctx, runtime, 0x17E428u, {6});
        ctx->f[12] = FPU_ADD_S(ctx->f[0], g.ldf(self + 0x1500));
        call(rdram, ctx, runtime, 0x17E440u, {6});
    }
    copy3(sp, call(rdram, ctx, runtime, 0x13C330u, {self}), 6, 3);
    copy3(place, sp, 6, 2);

    // the flashlight tree
    {
        const uint32_t model = g.ld32(self + 0xC00);
        const uint32_t node = model != 0 ? g.ld32(model + 0x54) : 0;
        uint32_t tree, root = 0;
        if (node != 0)
        {
            tree = g.ld32(node + 0x10);
            root = g.ld32(tree);
        }
        else
            tree = g.ld32(0x10u); // (the game reads through a null node)
        const uint32_t lamp = g.ld32(tree + 4);
        if (root != 0)
        {
            ctx->f[12] = 0.0f;
            call(rdram, ctx, runtime, 0x2A9D58u, {root});
        }
        if (lamp != 0)
        {
            ctx->f[12] = asFloat(0x3DCCCCCDu); // 0.1
            call(rdram, ctx, runtime, 0x2AE0E0u, {lamp});
        }
    }

    // in control?
    uint32_t active = g.ld32(self + 0x1874);
    if (call(rdram, ctx, runtime, 0x113F90u, {g.ld32(0x33830Cu)}) == 0)
    {
        active = 0;
        g.st32(self + 0x1860, 1);
        g.st32(self + 0x1864, 1);
    }
    if ((g.ld32(controls + 0x83C) >> 22 & 1) != 0)
        active = 0;
    if (call(rdram, ctx, runtime, 0x1AE480u, {}) != 0)
    {
        active = 0;
        g.st32(self + 0x1860, 1);
        g.st32(self + 0x1864, 1);
    }

    // the aim follows +0x83C bit 8
    {
        const bool aiming = (g.ld32(controls + 0x83C) >> 8 & 1) != 0;
        g.st32(sp + 0x98, aimObj);
        if (g.ld32(self + 0x1BE4) == 0)
        {
            if (aiming)
                call(rdram, ctx, runtime, 0x14D098u, {aimObj, 0});
        }
        else if (!aiming)
            call(rdram, ctx, runtime, 0x14D098u, {aimObj, 1});
        g.st32(self + 0x1BE4, g.ld32(controls + 0x83C) >> 8 & 1);
        const uint32_t kind = g.ld32(g.ld32(sp + 0x98) + 0x10);
        if (kind == 1 || kind == 2 || kind == 3 || kind == 9)
        {
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x138D10u, {self});
            if (call(rdram, ctx, runtime, 0x1387D0u, {self}) != 0)
                call(rdram, ctx, runtime, 0x138EE0u, {self});
        }
    }

    // low health: the effect on while health / most is in (0, +0x14D4]
    {
        const float health = FPU_DIV_S(g.ldf(self + 0xBDC), g.ldf(self + 0xBD8));
        bool low = false;
        if (setCC(ctx, FPU_C_LT_S(0.0f, health)))
            low = setCC(ctx, FPU_C_LE_S(health, g.ldf(self + 0x14D4)));
        if (low)
        {
            const bool on = g.ld32(self + 0x14DC) != 0;
            if (!on)
                g.st32(self + 0x14DC, 1);
            const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {self});
            call(rdram, ctx, runtime, on ? 0x10F248u : 0x10F1F0u, {self + 0x310, g.ld32(self + 0x14D8), at});
        }
        else if (g.ld32(self + 0x14DC) != 0)
        {
            g.st32(self + 0x14DC, 0);
            call(rdram, ctx, runtime, 0x10F220u, {self + 0x310, g.ld32(self + 0x14D8)});
        }
    }
    // the same for the effect +0x14E0 while +0xF80
    if (g.ld32(self + 0xF80) != 0)
    {
        const bool on = g.ld32(self + 0x14E4) != 0;
        const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {self});
        call(rdram, ctx, runtime, on ? 0x10F248u : 0x10F1F0u, {self + 0x310, g.ld32(self + 0x14E0), at});
        if (!on)
            g.st32(self + 0x14E4, 1);
    }
    else if (g.ld32(self + 0x14E4) != 0)
    {
        call(rdram, ctx, runtime, 0x10F220u, {self + 0x310, g.ld32(self + 0x14E0)});
        g.st32(self + 0x14E4, 0);
    }

    // the flicker: 1.1 x the progress (at least 0) + the total + +0x1BA0, at most 1
    {
        call(rdram, ctx, runtime, 0x137508u, {self});
        float level = FPU_MUL_S(ctx->f[0], asFloat(0x3F8CCCCDu));
        if (setCC(ctx, FPU_C_LT_S(level, 0.0f)))
            level = 0.0f;
        call(rdram, ctx, runtime, 0x1689F0u, {});
        level = FPU_ADD_S(level, ctx->f[0]);
        level = FPU_ADD_S(level, g.ldf(self + 0x1BA0));
        if (setCC(ctx, FPU_C_LT_S(1.0f, level)))
            level = 1.0f;
        ctx->f[12] = level;
        ctx->f[13] = dt;
        g.st32(sp + 0x88, 0);
        call(rdram, ctx, runtime, 0x133238u, {self});
    }
    g.st32(sp + 0x8C, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {pressed, 0, 0x48});
    // the slot names, kept in the frame
    static const uint16_t kNames[][2] = {{0xA8, 0x1540}, {0xAC, 0x1548}, {0xB0, 0x1558}, {0xB4, 0x1560}, {0xB8, 0x1568},
        {0xBC, 0x1570}, {0xC0, 0x1578}, {0xE0, 0x15C0}, {0xC4, 0x1580}, {0xC8, 0x1588}, {0xCC, 0x1598}, {0xD0, 0x15A0},
        {0xD4, 0x15A8}, {0xD8, 0x15B0}, {0xDC, 0x15B8}, {0x90, 0x1620}, {0x94, 0x1628}, {0x9C, 0x1938}, {0xA0, 0x193C},
        {0xA4, 0x1940}, {0xE4, 0x15F0}, {0xE8, 0x15F8}};
    for (const auto &n : kNames)
        g.st32(sp + n[0], self + n[1]);

    // the inputs (only 8, 11 and 12 while +0x1BB0; 13..17 always, and again after all 18)
    if (active != 0)
    {
        if (g.ld32(self + 0x1BB0) == 0)
            for (uint32_t i = 0; i < 18; ++i)
                query(i);
        else
            for (uint32_t i : {8u, 11u, 12u})
                query(i);
    }
    for (uint32_t i = 13; i < 18; ++i)
        query(i);
    if (call(rdram, ctx, runtime, 0x17F658u, {}) != 0)
        g.st32(pressed + 0xC, word(3) ^ 1);
    if (active != 0 && call(rdram, ctx, runtime, 0x1377B8u, {self}) != 0 && g.ld32(self + 0x1860) != 0 && word(5) == 0)
        g.st32(self + 0x1860, 0);
    if (call(rdram, ctx, runtime, 0x1377B8u, {self}) == 0)
    {
        g.st32(pressed + 0x14, 0);
        g.st32(pressed + 0x18, 0);
    }
    if (g.ld32(self + 0x1870) == 0)
        g.st32(pressed + 0x34, 0);

    // pressed this frame
    g.st32(self + 0x1BC4, 0);
    g.st32(self + 0x1BC0, 0);
    g.st32(self + 0x1BBC, 0);
    if (word(11) != 0 && g.ld32(self + 0x1858) == 0)
        g.st32(self + 0x1BBC, 1);
    if (word(12) != 0 && g.ld32(self + 0x185C) == 0)
        g.st32(self + 0x1BC0, 1);
    if (word(8) != 0 && g.ld32(self + 0x184C) == 0)
        g.st32(self + 0x1BC4, 1);
    g.st32(self + 0x1858, word(11));
    g.st32(self + 0x185C, word(12));
    g.st32(self + 0x184C, word(8));
    if (word(7) != 0 && g.ld32(self + 0x1848) == 0)
        g.st32(self + 0x1868, 1);

    // the named slots: held, then released (was on, now off)
    slot(0xA8, word(2));
    slot(0xAC, word(3));
    slot(0xB0, word(5) != 0 || word(6) != 0 ? 1u : 0u);
    slot(0xB4, word(13));
    slot(0xB8, word(7));
    slot(0xBC, word(9));
    slot(0xC0, word(10));
    call(rdram, ctx, runtime, 0x19FFF0u, {controls, g.ld32(sp + 0xE0), g.ld32(self + 0x14C0)});
    slot(0xC4, word(2) == 0 && g.ld32(self + 0x1834) == 1 ? 1u : 0u);
    g.st32(self + 0x1834, word(2));
    slot(0xC8, word(3) == 0 && word(2) == 1 ? 1u : 0u); // (the game keeps both in +0x1834)
    g.st32(self + 0x1834, word(3));
    slot(0xCC, (word(6) == 0 && g.ld32(self + 0x1840) != 0) || (word(5) == 0 && g.ld32(self + 0x183C) != 0) ? 1u : 0u);
    if (g.ld32(self + 0x1840) == 0)
        g.st32(sp + 0x8C, word(6) != 0 ? 1u : 0u);
    if (g.ld32(self + 0x183C) == 0 && word(5) != 0)
        g.st32(sp + 0x88, g.ld32(self + 0x1860) == 0 ? 1u : 0u);
    g.st32(self + 0x1840, word(6));
    g.st32(self + 0x183C, word(5));
    const bool fresh13 = word(13) != 0 && g.ld32(self + 0x1844) == 0;
    slot(0xD0, word(13) == 0 && g.ld32(self + 0x1844) == 1 ? 1u : 0u);
    g.st32(self + 0x1844, word(13));
    slot(0xD4, word(7) == 0 && g.ld32(self + 0x1848) == 1 ? 1u : 0u);
    g.st32(self + 0x1848, word(7));
    slot(0xD8, word(9) == 0 && g.ld32(self + 0x1850) == 1 ? 1u : 0u);
    g.st32(self + 0x1850, word(9));
    slot(0xDC, word(10) == 0 && g.ld32(self + 0x1854) == 1 ? 1u : 0u);
    g.st32(self + 0x1854, word(10));
    // the two slots from the room (+0x6C of the world 0x338B2C) when it is of kind 3
    {
        uint32_t count = 0, has = 0;
        const uint32_t world = g.ld32(0x338B2Cu);
        const uint32_t room = g.ld32(world + 0x6C);
        if (room != 0 && g.ld32(room + 0x50) == 3)
        {
            count = static_cast<int32_t>(g.ld32(room + 0x64)) > 0 ? 1u : 0u;
            has = call(rdram, ctx, runtime, 0x191258u, {world, room});
        }
        slot(0x90, count);
        slot(0x94, has);
    }
    // the side inputs 14..17 step 0x6B4238
    for (uint32_t i = 14; i < 18; ++i)
    {
        setReg(ctx, 6, 0x6B0000u);
        if (word(i) != 0)
            call(rdram, ctx, runtime, 0x1087C8u, {sides, i - 14});
    }
    if (fresh13)
        call(rdram, ctx, runtime, 0x108798u, {sides});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x108720u, {sides});

    // the torch (input 4): when allowed (0x338474 or 0x338478), pressed now, and not +0x1864
    if ((g.ld32(0x338474u) != 0 || g.ld32(0x338478u) != 0) && word(4) != 0 && g.ld32(self + 0x1838) == 0 &&
        g.ld32(self + 0x1864) == 0)
    {
        if (g.ld32(self + 0x1988) != 0)
        {
            send(0x6B4700u);
            send(0x6B4480u);
        }
        else
        {
            send(0x6B46F8u);
            send(0x6B4478u);
        }
    }
    g.st32(self + 0x1838, word(4));
    if (active != 0 && g.ld32(self + 0x1864) != 0 && word(4) == 0)
        g.st32(self + 0x1864, 0);

    // the move
    call(rdram, ctx, runtime, 0x12F020u, {self, g.ld32(sp + 0x9C), g.ld32(sp + 0xA0), g.ld32(sp + 0xA4)});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x12F858u, {self});
    call(rdram, ctx, runtime, 0x134FC8u, {self});
    call(rdram, ctx, runtime, 0x137818u, {self});
    if (g.ld32(self + 0x18D0) != 0)
        g.st32(self + 0x18D0, 0);
    else
        call(rdram, ctx, runtime, 0x13C3D0u, {self, facing});
    const uint32_t wanted = self + 0x1880, fixedAt = self + 0x1A40;
    if (active != 0)
    {
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, 0x12F140u, {self});
    }
    else if (g.ld32(self + 0x1A34) != 0 || g.ld32(self + 0x1B80) != 0)
    {
        // held in place: every direction is the fixed one
        copy3(wanted, fixedAt, 6, 2);
        copy3(self + 0xCF0, fixedAt, 5, 6);
        copy3(self + 0xCE0, fixedAt, 4, 5);
        copy3(self + 0xD00, fixedAt, 3, 4);
        g.st32(strafe, 0);
        g.st32(strafe + 4, 0);
        g.st32(strafe + 8, 0);
    }
    else
        copy3(wanted, facing, 2, 3);
    if (active == 0)
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(strafe + o, 0.0f);

    float sx, sz; // the strafe as measured (y left 0)
    const uint32_t blocked = g.ld32(self + 0xE64);
    if (blocked != 0 && (g.ld32(controls + 0x83C) >> 19 & 1) == 0 && g.ld32(self + 0x18D8) == 0)
    {
        copy3(wanted, facing, 6, 2);
        sx = 0.0f;
        sz = 0.0f;
    }
    else if (g.ld32(self + 0xC8C) == 0 && blocked == 0)
    {
        sx = FPU_MUL_S(g.ldf(strafe), asFloat(0x3C23D70Au)); // 0.01
        sz = FPU_MUL_S(g.ldf(strafe + 8), asFloat(0x3C23D70Au));
    }
    else
    {
        g.st32(sp + 0x80, 0);
        call(rdram, ctx, runtime, 0x19FF10u, {controls, g.ld32(sp + 0xAC), sp + 0x80});
        // the facing eases toward the wanted direction: 0.2 of it plus 0.8 of the old
        const float k = asFloat(0x3E4CCCCDu); // 0.2
        g.stf(self + 0x18D4, k);
        copy3(sp, wanted, 5, 6);
        scale3(sp, sp, k);
        scale3(v20, facing, asFloat(0x3F4CCCCDu)); // 0.8
        copy3(v10, v20, 4, 5);
        const float x = FPU_ADD_S(g.ldf(sp), g.ldf(v10)), y = FPU_ADD_S(g.ldf(sp + 4), g.ldf(v10 + 4));
        const float z = FPU_ADD_S(g.ldf(sp + 8), g.ldf(v10 + 8));
        g.stf(sp, x);
        g.stf(sp + 4, y);
        g.stf(sp + 8, z);
        const float along = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(facing), g.ldf(wanted)),
                                                FPU_MUL_S(g.ldf(facing + 4), g.ldf(wanted + 4))),
                                      FPU_MUL_S(g.ldf(facing + 8), g.ldf(wanted + 8)));
        g.stf(sp + 0x84, asFloat(0x3E99999Au)); // 0.3
        g.stf(self + 0x1B28, along);
        g.stf(self + 0x1B28, g.ldf(setCC(ctx, FPU_C_LT_S(along, asFloat(0x3E99999Au))) ? sp + 0x84 : self + 0x1B28));
        const float n = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        if (setCC(ctx, FPU_C_LT_S(asFloat(0x38D1B717u), n))) // 0.0001
            normalize(sp);
        else
            copy3(sp, wanted, 4, 5);
        copy3(facing, sp, 3, 4);
        // the strafe: the facing (or +0x18A0 while +0x18D8) times +0x1940
        const float amount = g.ldf(self + 0x1940);
        if (active != 0 && setCC(ctx, FPU_C_LT_S(asFloat(0x3C23D70Au), amount)))
        {
            if (g.ld32(self + 0x18D8) == 0)
            {
                g.stf(v20 + 8, FPU_MUL_S(g.ldf(facing + 8), amount));
                g.stf(v20, FPU_MUL_S(g.ldf(facing), amount));
                g.stf(v20 + 4, FPU_MUL_S(g.ldf(facing + 4), amount));
                copy3(v10, v20, 2, 3);
                copy3(strafe, v10, 6, 2);
            }
            else
            {
                scale3(v20, self + 0x18A0, amount);
                copy3(v10, v20, 5, 6);
                copy3(strafe, v10, 4, 5);
            }
        }
        else
        {
            g.st32(strafe + 4, 0);
            g.st32(strafe + 8, 0);
            g.st32(strafe, 0);
            copy3(wanted, facing, 3, 4);
        }
        sx = g.ldf(strafe);
        sz = g.ldf(strafe + 8);
    }
    g.stf(sp, sx);
    g.stf(sp + 8, sz);
    g.st32(sp + 4, 0);
    call(rdram, ctx, runtime, 0x24EAA0u, {sp});
    g.stf(self + 0x187C, ctx->f[0]);
    if (setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])))
        normalize(strafe);

    // the targets
    call(rdram, ctx, runtime, 0x13C308u, {self, v10});
    {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x208));
        const uint32_t method = g.ld32(vtable + 0x20C);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, method);
        call(rdram, ctx, runtime, method, {self + delta, v20});
    }
    call(rdram, ctx, runtime, 0x1885F8u, {g.ld32(0x338AC0u), v10, v20});
    if ((g.ld32(sp + 0x88) != 0 || g.ld32(sp + 0x8C) != 0) && (g.ld32(controls + 0x83C) >> 2 & 1) == 0)
    {
        g.st32(self + 0x1A50, g.ld32(sp + 0x8C));
        call(rdram, ctx, runtime, 0x188C30u, {g.ld32(0x338AC0u), self, g.ld32(sp + 0x8C)});
    }
    call(rdram, ctx, runtime, 0x1324D8u, {self});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x14BA28u, {g.ld32(sp + 0x98)});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x1368A8u, {self});
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x135EA0u, {self});
    slot(0xE4, setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0x1ACC))) ? 1u : 0u);
    slot(0xE8, setCC(ctx, FPU_C_LE_S(FPU_DIV_S(g.ldf(self + 0xBDC), g.ldf(self + 0xBD8)), 0.25f)) ? 1u : 0u);
    ctx->f[12] = dt;
    call(rdram, ctx, runtime, 0x121458u, {self});
    retVoid(ctx);
}
