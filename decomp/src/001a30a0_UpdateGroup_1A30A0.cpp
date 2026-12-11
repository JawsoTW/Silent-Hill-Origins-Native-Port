// 0x1A30A0 UpdateGroup_1A30A0(group, target, f12 dt): one step of a group of AIs (+8 members from +0xC, each
// with its AI at +0x1510) against target (taken as none when its +0xBDC is not above 0). Sets the group's alert
// level +0x474: 1 when the thing at *0x33870C has a +0xC whose +0x88 is clear, else 2 when target's +0x1988 is set
// and its +0x198C clear, else 0. A member takes part when it has a cell (+0x1280 set, +0x1274 not 0xFFFF) or
// +0x2D5C, its +0x133C is set, its +0x84 object's +0xB0 / +0xB4 method answers 0 and *0x3390B0 is clear: then
// UpdateFlicker_1A1C18, and (seeing the target) a switch to mode 2 (chase: its +0xC7C, or IsInSenseRange_1A15A8
// when not already chasing or attacking) or, chasing / attacking without +0xC7C, back to mode 0 once
// InReach_1A24A8. Every member's facing is flattened and normalized (or (0, 0, 1)); taking part, its mode
// (+0x1340: 0 Choose_1A4BA0, 1 UpdateLookTarget_1A3808, 2 ChaseTarget_1A3A58, 3 UpdateAttack_1A3FC0) turns it and
// sets a speed, dropped to 0 for a turn sharper than cos(15 degrees) (worked out once into *0x6F8178). The result
// goes to the member's move block *(+0x2AA8): +0x78 1 or 0, +0x4C the speed, +0x3C / +0x44 the direction (x, z)
// twice. The debug-print calls (VarArgsNoop_1A4720) are kept.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A30A0, UpdateGroup_1A30A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0);
    uint32_t target = arg(ctx, 1);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x140);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(dst + o, g.ld32(src + o));
    };
    auto part40 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C330u, {obj}); };
    auto part30 = [&](uint32_t obj) { return call(rdram, ctx, runtime, 0x13C3C0u, {obj}); };
    // v flattened (y 0) and normalized; (0, 0, 1) (copied from fallback) when it has no length
    auto flatten = [&](uint32_t v, uint32_t fallback) {
        g.st32(fallback, 0);
        g.st32(fallback + 4, 0);
        g.stf(fallback + 8, 1.0f);
        g.st32(v + 4, 0);
        const float x = g.ldf(v), z = g.ldf(v + 8);
        if (setCC(ctx, FPU_C_EQ_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), 0.0f), FPU_MUL_S(z, z)), 0.0f)))
        {
            copy3(v, fallback);
            return;
        }
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), k));
    };
    auto debugPrint = [&](uint32_t format, uint32_t value) {
        if (g.ld32(0x3390A4u) != 0)
            call(rdram, ctx, runtime, 0x1A4720u, {format, value});
    };

    if (target != 0)
    {
        ctx->f[0] = 0.0f; // (f0 left at the 0 compared with)
        if (setCC(ctx, FPU_C_LE_S(g.ldf(target + 0xBDC), 0.0f)))
            target = 0;
    }
    g.st32(group + 0x474, 0);
    const uint32_t watcher = g.ld32(0x33870Cu), watched = watcher != 0 ? g.ld32(watcher + 0xC) : 0u;
    if (watched != 0 && g.ld32(watched + 0x88) == 0)
        g.st32(group + 0x474, 1);
    else if (target != 0 && g.ld32(target + 0x1988) != 0 && g.ld32(target + 0x198C) == 0)
        g.st32(group + 0x474, 2);
    debugPrint(0x69B0F0u, g.ld32(0x3390B8u + 4 * g.ld32(group + 0x474))); // the level's name
    for (uint32_t i = 0; i < g.ld32(group + 8); ++i)
    {
        const uint32_t member = g.ld32(group + 0xC + 4 * i), ai = member + 0x1510, body = member + 0x40;
        bool active = true;
        const bool inCell = g.ld32(ai + 0x1280) != 0 && g.ld16(ai + 0x1274) != 0xFFFF;
        if (!inCell && g.ld32(member + 0x2D5C) == 0)
        {
            debugPrint(0x69B100u, i);
            active = false;
        }
        if (g.ld32(ai + 0x133C) == 0)
            active = false;
        else
        {
            const uint32_t vtable = g.ld32(member + 0x88);
            const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
            setReg(ctx, 5, member + 0x84);
            const uint32_t busy = call(rdram, ctx, runtime, g.ld32(vtable + 0xB4), {member + 0x84 + delta});
            if (busy != 0 || g.ld32(0x3390B0u) != 0)
                active = false;
        }
        const uint32_t myPos = at(0), dir = at(0x10), facing = at(0x20), targetPos = at(0x30), speed = at(0x70);
        if (active)
        {
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x1A1C18u, {ai, member});
            const uint32_t points = ai + 0x1E0;
            if (g.ld32(0x3390ACu) != 0) // a debug draw's set-up, with nothing drawn
                for (uint32_t k = 0; k < g.ld32(points + 0x1000); ++k)
                {
                    copy3(at(0), points + 0x10 * k);
                    g.st8(at(0x10), 0);
                    g.st8(at(0x11), 0xFF);
                    g.st8(at(0x12), 0);
                    g.st8(at(0x13), 0xFF);
                }
            copy3(myPos, part40(body));
            copy3(facing, part30(body));
            if (target != 0)
            {
                copy3(targetPos, part40(target));
                const uint32_t mode = g.ld32(ai + 0x1340);
                if (mode - 2 < 2) // chasing or attacking: back to mode 0 once in reach
                {
                    if (g.ld32(body + 0xC7C) == 0 &&
                        call(rdram, ctx, runtime, 0x1A24A8u, {ai, g.ld32(group + 0x474), myPos, targetPos}) != 0)
                        call(rdram, ctx, runtime, 0x1A1768u, {ai, 0, 0});
                }
                else
                {
                    bool sees = g.ld32(body + 0xC7C) != 0;
                    if (!sees)
                    {
                        const uint32_t scaled = setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(target + 0x187C))) ? 1u : 0u;
                        sees = call(rdram, ctx, runtime, 0x1A15A8u,
                                    {ai, g.ld32(group + 0x474), myPos, facing, targetPos, scaled}) != 0;
                    }
                    if (sees)
                        call(rdram, ctx, runtime, 0x1A1768u, {ai, 2, part40(target)});
                }
            }
        }
        g.stf(speed, 0.0f);
        copy3(dir, part30(body));
        flatten(dir, facing);
        copy3(at(0), dir);
        copy3(dir, at(0));
        if (active)
        {
            const uint32_t mode = g.ld32(ai + 0x1340);
            static const uint32_t kModes[4] = {0x1A4BA0u, 0x1A3808u, 0x1A3A58u, 0x1A3FC0u};
            if (mode < 4)
            {
                ctx->f[12] = dt;
                call(rdram, ctx, runtime, kModes[mode], {group, target, member, dir, speed});
            }
            if (g.ld32(0x6F817Cu) == 0)
            {
                ctx->f[12] = asFloat(0x3E860A92u); // 15 degrees
                call(rdram, ctx, runtime, 0x26C3A0u, {});
                g.stf(0x6F8178u, ctx->f[0]);
                g.st32(0x6F817Cu, 1);
            }
            auto along = [&](uint32_t o) { return FPU_MUL_S(g.ldf(at(0) + o), g.ldf(dir + o)); };
            if (setCC(ctx, FPU_C_LT_S(FPU_ADD_S(FPU_ADD_S(along(0), along(4)), along(8)), g.ldf(0x6F8178u))))
                g.st32(speed, 0); // too sharp a turn
        }
        const uint32_t flat = at(0x50);
        copy3(flat, dir);
        flatten(flat, at(0x60));
        copy3(at(0x40), flat);
        const uint64_t firstTwo = g.ldu64(at(0x40));
        copy3(dir, at(0x40));
        g.st32(facing, g.ld32(dir));
        g.st32(facing + 4, g.ld32(dir + 8));
        const uint32_t move = g.ld32(member + 0x2AA8);
        g.stf(move + 0x78, setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(speed))) ? 1.0f : 0.0f);
        g.st32(g.ld32(member + 0x2AA8) + 0x4C, g.ld32(speed));
        for (uint32_t o : {0x3Cu, 0x44u})
        {
            const uint32_t to = g.ld32(member + 0x2AA8) + o;
            g.stu64(at(0x40), g.ldu64(facing));
            g.st32(to, g.ld32(at(0x40)));
            g.st32(to + 4, g.ld32(at(0x44)));
        }
        ctx->f[0] = g.ldf(speed);
        setReg64(ctx, 6, firstTwo); // a2 / a3 / t0: left by the copies
        setReg64(ctx, 7, g.ldu64(facing));
        setReg64(ctx, 8, g.ldu64(facing));
    }
    setReg(ctx, 2, 4 * g.ld32(group + 8)); // v0 as the game leaves it (0 with no members)
    retVoid(ctx);
}
