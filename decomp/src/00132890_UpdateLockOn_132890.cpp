// 0x132890 UpdateLockOn_132890(player): keeps or switches the enemy the player is locked on to (+0x1538).
// +0x1868 drops it first. The nearest live enemy is kept at +0x1534 / +0x152C (from FLT_MAX at 0x68DE0C), and an
// enemy is a choice when it is alive (its +0x40 method 0x160), targetable (+0x2D1C), within the lock range (+0x1944,
// or +0x1948 while the scene state *0x338B2C +0x6C +0x50 is 3), not hidden from the head (its +0x30 method 0x50, then
// QuerySegmentBsp_218558 from the head GetPart40Vec40_13C308 +1.6 up to its point FollowWithinRange_188060 +0.1 up,
// in the world GetField80_178E58 of *0x33870C +0xC). While the current target is a choice it stays (+0x1530 = its
// distance); else the nearest choice is taken (+0x1530) unless lock-on is off (+0xB5C bit 13: none). With the target
// still there and a switch asked (+0x1BBC right or +0x1BC0 left, with +0xB5C bit 2 and not bit 13) the nearest
// other targetable live enemy within range in front of the player (+0x1890) on that side of the line to the
// current one becomes the target (+0x1530 its distance). The enemies come from the global list
// (IsGlobal3390A0Set_1A4760, GetGlobal_1A47B0) copied into a local list.PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x132890, UpdateLockOn_132890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const Frame frame(ctx, 0x1A0);
    const uint32_t list = frame.at(0), there = frame.at(0x30), here = frame.at(0x40), side = frame.at(0x50);
    const uint32_t aim = frame.at(0x60), head = frame.at(0x70), others = frame.at(0x80), at = frame.at(0xB0);
    const uint32_t gap = frame.at(0xC0);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // the global enemy list copied into a local one: +0 the index, +4 the count, +8 the enemies
    auto gather = [&](uint32_t to) {
        call(rdram, ctx, runtime, 0x3124F4u, {to, 0, 0x2C});
        if (call(rdram, ctx, runtime, 0x1A4760u) == 0)
            return;
        const uint32_t enemies = call(rdram, ctx, runtime, 0x1A47B0u);
        const uint32_t n = g.ld32(enemies + 8);
        g.st32(to + 4, n);
        if (n != 0)
            for (uint32_t i = 0; i < g.ld32(to + 4); ++i)
                g.st32(to + 8 + 4 * i, g.ld32(enemies + 0xC + 4 * i));
    };
    auto next = [&](uint32_t from) {
        const uint32_t index = g.ld32(from);
        if (index < g.ld32(from + 4))
            g.st32(from, index + 1);
    };
    // the distance from the player (+the gap from here, copied as the game does); f0 is left as its square
    auto distanceTo = [&](uint32_t pos, uint32_t to, uint32_t copy) {
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(to + c, FPU_SUB_S(g.ldf(pos + c), g.ldf(here + c)));
        copy3(copy, to);
        setReg64(ctx, 7, g.ldu64(to)); // a3: left from the copy
        const float x = g.ldf(copy), y = g.ldf(copy + 4), z = g.ldf(copy + 8);
        ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        return FPU_SQRT_S(ctx->f[0]);
    };

    bool keepLooking = true; // until the current target is seen
    uint32_t nearest = 0;
    if (g.ld32(player + 0x1868) != 0)
    {
        g.st32(player + 0x1538, 0);
        g.st32(player + 0x1868, 0);
    }
    g.st32(player + 0x1534, 0);
    const float far = g.ldf(0x68DE0Cu); // FLT_MAX
    float range = g.ldf(player + 0x1944);
    g.stf(player + 0x152C, far);
    g.stf(player + 0x1530, far);
    const uint32_t scene = g.ld32(g.ld32(0x338B2Cu) + 0x6C);
    if (scene != 0 && g.ld32(scene + 0x50) == 3)
        range = g.ldf(player + 0x1948);

    gather(list);
    auto enemy = [&]() { return g.ld32(list + 8 + 4 * g.ld32(list)); };
    while (g.ld32(list) != g.ld32(list + 4))
    {
        do
        {
            // alive?
            const uint32_t body = enemy() + 0x40;
            const uint32_t vtable = g.ld32(body + 0x34);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x160));
            setReg(ctx, 5, static_cast<uint32_t>(delta)); // a1: left from finding the method
            if (call(rdram, ctx, runtime, g.ld32(vtable + 0x164), {body + delta}) == 0)
                break;
            if (g.ld32(enemy() + 0x2D1C) == 0)
                break;
            copy3(there, call(rdram, ctx, runtime, 0x13C330u, {enemy() + 0x40}));
            copy3(here, call(rdram, ctx, runtime, 0x13C330u, {player}));
            const float dist = distanceTo(there, aim, frame.at(0x50));
            if (setCC(ctx, FPU_C_LT_S(dist, g.ldf(player + 0x152C))))
            {
                g.stf(player + 0x152C, dist);
                g.st32(player + 0x1534, enemy());
            }
            const bool inRange = setCC(ctx, FPU_C_LE_S(dist, range));
            // the line from the head to it
            const uint32_t world = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xC)});
            call(rdram, ctx, runtime, 0x188060u, {enemy(), aim});
            g.stf(aim + 4, FPU_ADD_S(g.ldf(aim + 4), asFloat(0x3DCCCCCDu))); // 0.1
            call(rdram, ctx, runtime, 0x13C308u, {player, head});
            ctx->f[0] = FPU_ADD_S(g.ldf(head + 4), asFloat(0x3FCCCCCDu)); // 1.6
            g.stf(head + 4, ctx->f[0]);
            if (!keepLooking || !inRange)
                break;
            const uint32_t self = enemy();
            const uint32_t vtable2 = g.ld32(self + 0x30);
            setReg(ctx, 5, self); // a1: left from finding the method
            const uint32_t check = call(rdram, ctx, runtime, g.ld32(vtable2 + 0x54),
                                        {self + static_cast<int16_t>(g.ld16(vtable2 + 0x50))});
            if (check != 0 && call(rdram, ctx, runtime, 0x218558u, {world, head, aim, 0}) != 0)
                break; // hidden
            if (enemy() == g.ld32(player + 0x1538))
            {
                g.stf(player + 0x1530, dist);
                keepLooking = false;
                break;
            }
            ctx->f[0] = g.ldf(player + 0x1530);
            if (setCC(ctx, FPU_C_LT_S(dist, ctx->f[0])))
            {
                g.stf(player + 0x1530, dist);
                nearest = enemy();
            }
        } while (false);
        next(list);
    }

    const uint32_t flags = g.ld32(player + 0xB5C);
    if (keepLooking)
    {
        // the current target is gone: the nearest choice, unless lock-on is off
        const uint32_t off = flags >> 13 & 1;
        g.st32(player + 0x1538, off == 0 ? nearest : 0u);
        setReg(ctx, 2, off);
        retVoid(ctx);
        return;
    }
    const bool right = g.ld32(player + 0x1BBC) != 0;
    if (!right && g.ld32(player + 0x1BC0) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    if ((flags >> 2 & 1) == 0 || (flags >> 13 & 1) != 0)
    {
        // v0: the flags shifted down by 13 (arithmetic), the bit test's delay slot
        setReg(ctx, 2, (flags >> 2 & 1) == 0 ? static_cast<uint32_t>(static_cast<int32_t>(flags) >> 13) : 1u);
        retVoid(ctx);
        return;
    }

    // switch: the flat way to the current target, and its side
    copy3(there, call(rdram, ctx, runtime, 0x13C330u, {g.ld32(player + 0x1538) + 0x40}));
    copy3(here, call(rdram, ctx, runtime, 0x13C330u, {player}));
    g.stf(there, FPU_SUB_S(g.ldf(there), g.ldf(here)));
    g.stf(there + 8, FPU_SUB_S(g.ldf(there + 8), g.ldf(here + 8)));
    g.st32(there + 4, 0);
    call(rdram, ctx, runtime, 0x1190B0u, {there, there});
    {
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        const float dx = FPU_MUL_S(g.ldf(there), scale), dy = FPU_MUL_S(g.ldf(there + 4), scale);
        const float dz = FPU_MUL_S(g.ldf(there + 8), scale);
        g.stf(there, dx);
        g.stf(there + 4, dy);
        g.stf(there + 8, dz);
        // side = way x up, with up (0, 1, 0)
        g.st32(side + 8, 0);
        g.st32(aim + 8, 0);
        g.stf(aim + 4, 1.0f);
        g.st32(aim, 0);
        const float zero = g.ldf(side + 8);
        const float ay = FPU_MUL_S(dy, zero), az = FPU_MUL_S(dz, zero), ax = FPU_MUL_S(dx, zero);
        g.stf(side + 8, FPU_SUB_S(ay, dx));
        g.stf(side + 0, FPU_SUB_S(dz, ay));
        g.stf(side + 4, FPU_SUB_S(ax, az));
    }
    uint32_t chosen = 0;
    float chosenDist = 0.0f, best = far;
    gather(others);
    auto other = [&]() { return g.ld32(others + 8 + 4 * g.ld32(others)); };
    const uint32_t facing = player + 0x1890;
    while (g.ld32(others) != g.ld32(others + 4))
    {
        do
        {
            const uint32_t e = other();
            ctx->f[0] = g.ldf(e + 0x40 + 0xBDC);
            if (!setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])) || g.ld32(e + 0x2D1C) == 0 || e == g.ld32(player + 0x1538))
                break;
            copy3(head, call(rdram, ctx, runtime, 0x13C330u, {e + 0x40}));
            const float dist = distanceTo(head, gap, at);
            if (!setCC(ctx, FPU_C_LT_S(dist, range)))
                break;
            g.st32(at + 4, 0);
            call(rdram, ctx, runtime, 0x1190B0u, {at, at});
            const float length = FPU_SQRT_S(ctx->f[0]);
            const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
            const float vx = FPU_MUL_S(g.ldf(at), scale), vy = FPU_MUL_S(g.ldf(at + 4), scale);
            const float vz = FPU_MUL_S(g.ldf(at + 8), scale);
            g.stf(at, vx);
            g.stf(at + 4, vy);
            g.stf(at + 8, vz);
            // in front of the player
            ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, g.ldf(facing)), FPU_MUL_S(vy, g.ldf(facing + 4))),
                                  FPU_MUL_S(vz, g.ldf(facing + 8)));
            if (!setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])))
                break;
            // on the asked side, the nearest to the line
            ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(vx, g.ldf(side)), FPU_MUL_S(vy, g.ldf(side + 4))),
                                  FPU_MUL_S(vz, g.ldf(side + 8)));
            if (g.ld32(player + 0x1BC0) != 0)
                ctx->f[0] = FPU_NEG_S(ctx->f[0]);
            if (!setCC(ctx, FPU_C_LT_S(0.0f, ctx->f[0])) || !setCC(ctx, FPU_C_LT_S(ctx->f[0], best)))
                break;
            best = ctx->f[0];
            chosenDist = dist;
            chosen = e;
        } while (false);
        next(others);
    }
    if (chosen != 0)
    {
        g.stf(player + 0x1530, chosenDist);
        g.st32(player + 0x1538, chosen);
    }
    setReg(ctx, 2, g.ld32(others + 4));
    retVoid(ctx);
}
