// 0x14D788 UpdateFlyCamera_14D788(cam, f12 = dt): moves a flying camera (one thrown along a path). Its time +0x14
// counts up by dt (nothing when that does not change it); past +0x1C it ends (Finish_14E2B8, 0), past +0x18 (when
// that
// is at least 0.01) or when GetFieldE8_14F230 says so it ends hit (1). CallOnMain3_10F248 is told (+0xB4, +0x7C), the
// old position kept at +0x88; with +0xA8 it also ends when within +0xAC of its target's point +1 up (GetPart40Vec40
// _13C308 of +0xB8, Vec3Length_24EAA0). It moves by +0x130 * dt along +0x24 (the velocity kept at +0x120, with the
// fall speed +0x74 when +0x9C). With homing (+0xA0) the lock time +0xD0 runs down while it has no target (or the
// target +0xBC is -1), and when it runs out (or ReturnZero_1A4F58 says the target is gone) CallReturn0Ex_14F150 (500)
// looks for another, ending it (0) with none; while it tracks a target (+0xB8's point and twice its method 0x1A0
// velocity, or the point at +0xC0 and twice its change) +1 up, the heading turns toward it by 1 - +0x138^dt
// (Powf26CFB0;
// +0x138 scaled down when that is nearer than a step). With +0x9C it falls (9.81). The sound +0xD8 is told
// (OrHalf34_165878, 2). With no end time (+0x18 < 0.01) and a world (*0x33870C +0xC) it hits at +0x20 along the path
// when that is under 10000 and has passed, else where the segment from the old position hits the BSP
// (GetField80_178E58, QuerySegmentBsp_218558); a hit puts it there, sets its look (SetLookBasis_14DEE8 with +0xEC > 0
// and +0xDC), ends it (1) and lets go of +0xD8 (ReleaseFieldD8_14F1D0); else _14E4B0 (dt).PS2RECOMP-QUIRK: the
// compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14D788, UpdateFlyCamera_14D788, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xE0);
    const uint32_t point = frame.at(0), off = frame.at(0x10), zero = frame.at(0x20), aim = frame.at(0x30);
    const uint32_t gravity = frame.at(0x40), hitAt = frame.at(0x50), turn = frame.at(0x60);
    const uint32_t pos = cam + 0x7C, dir = cam + 0x24;
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    auto finish = [&](uint32_t hit) { call(rdram, ctx, runtime, 0x14E2B8u, {cam, hit}); };

    const float before = g.ldf(cam + 0x14);
    const float time = FPU_ADD_S(before, dt);
    g.stf(cam + 0x14, time);
    if (setCC(ctx, FPU_C_EQ_S(time, dt)))
    {
        ctx->f[0] = before;
        retVoid(ctx);
        return;
    }
    if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x1C), time)))
    {
        finish(0);
        retVoid(ctx);
        return;
    }
    const float endTime = g.ldf(cam + 0x18);
    if (setCC(ctx, FPU_C_LE_S(asFloat(0x3C23D70Au), endTime)) && setCC(ctx, FPU_C_LT_S(endTime, time)))
    {
        finish(1);
        retVoid(ctx);
        return;
    }
    if (call(rdram, ctx, runtime, 0x14F230u, {cam}) != 0)
    {
        finish(1);
        retVoid(ctx);
        return;
    }
    if (g.ld32(cam + 0xB4) != 0)
        call(rdram, ctx, runtime, 0x10F248u, {cam + 8, g.ld32(cam + 0xB4), pos});
    copy3(cam + 0x88, pos);
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(point + o, 0);
    if (g.ld32(cam + 0xA8) != 0)
    {
        // near enough to the target's point (1 up)
        if (g.ld32(cam + 0xB8) != 0)
            call(rdram, ctx, runtime, 0x13C308u, {g.ld32(cam + 0xB8), point});
        g.stf(point + 4, FPU_ADD_S(g.ldf(point + 4), 1.0f));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(off + o, FPU_SUB_S(g.ldf(point + o), g.ldf(pos + o)));
        call(rdram, ctx, runtime, 0x24EAA0u, {off});
        if (setCC(ctx, FPU_C_LE_S(ctx->f[0], g.ldf(cam + 0xAC))))
        {
            finish(1);
            retVoid(ctx);
            return;
        }
    }

    // move along the heading
    const float speed = g.ldf(cam + 0x130);
    const float step = FPU_MUL_S(speed, dt);
    const float dx = g.ldf(dir + 0), dy = g.ldf(dir + 4), dz = g.ldf(dir + 8);
    g.stf(pos + 0, FPU_ADD_S(g.ldf(pos + 0), FPU_MUL_S(dx, step)));
    g.stf(pos + 4, FPU_ADD_S(g.ldf(pos + 4), FPU_MUL_S(dy, step)));
    g.stf(pos + 8, FPU_ADD_S(g.ldf(pos + 8), FPU_MUL_S(dz, step)));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(zero + o, 0);
    g.stf(off + 0, FPU_MUL_S(dx, speed));
    g.stf(off + 8, FPU_MUL_S(dz, speed));
    g.stf(off + 4, FPU_MUL_S(dy, speed));
    if (g.ld32(cam + 0x9C) != 0)
    {
        // plus the fall speed (up is (0, 1, 0); the game takes the zero vector's z for the other two)
        g.st32(aim + 0, 0);
        g.stf(aim + 4, 1.0f);
        g.st32(aim + 8, 0);
        const float fall = g.ldf(cam + 0x74);
        const float side = FPU_MUL_S(fall, g.ldf(zero + 8));
        g.stf(off + 4, FPU_ADD_S(g.ldf(off + 4), fall));
        g.stf(off + 8, FPU_ADD_S(g.ldf(off + 8), side));
        g.stf(off + 0, FPU_ADD_S(g.ldf(off + 0), side));
    }
    copy3(cam + 0x120, off);
    g.st32(gravity + 0, 0);
    g.stf(gravity + 4, 10.0f);
    g.st32(gravity + 8, 0);
    g.stf(off + 0, FPU_ADD_S(g.ldf(off + 0), FPU_MUL_S(g.ldf(gravity + 0), dt)));
    g.stf(off + 4, FPU_ADD_S(g.ldf(off + 4), FPU_MUL_S(10.0f, dt)));
    g.stf(off + 8, FPU_ADD_S(g.ldf(off + 8), FPU_MUL_S(dt, g.ldf(gravity + 8))));

    if (g.ld32(cam + 0xA0) != 0)
    {
        // homing: the lock time runs down while there is no target to follow
        if (g.ld32(cam + 0x10) != 0 ? g.ld32(cam + 0xBC) == 0xFFFFFFFFu : g.ld32(cam + 0xB8) == 0)
            g.stf(cam + 0xD0, FPU_SUB_S(g.ldf(cam + 0xD0), dt));
        bool lost;
        if (g.ld32(cam + 0x10) != 0 || g.ld32(cam + 0xB8) == 0)
            lost = setCC(ctx, FPU_C_LE_S(g.ldf(cam + 0xD0), 0.0f));
        else
            lost = call(rdram, ctx, runtime, 0x1A4F58u) == 0 || setCC(ctx, FPU_C_LE_S(g.ldf(cam + 0xD0), 0.0f));
        if (lost && g.ld32(cam + 0x10) == 0)
        {
            ctx->f[12] = 500.0f;
            call(rdram, ctx, runtime, 0x14F150u, {cam});
            if (g.ld32(cam + 0x10) == 0 && g.ld32(cam + 0xB8) == 0)
            {
                finish(0);
                retVoid(ctx);
                return;
            }
        }
        const bool track = g.ld32(cam + 0x10) != 0 ? g.ld32(cam + 0xBC) != 0xFFFFFFFFu : g.ld32(cam + 0xB8) != 0;
        if (track)
        {
            copy3(hitAt, pos);
            float vx, vy, vz;
            if (g.ld32(cam + 0x10) == 0)
            {
                // the target's point and velocity (its method 0x1A0)
                const uint32_t target = g.ld32(cam + 0xB8);
                call(rdram, ctx, runtime, 0x13C308u, {target, point});
                const uint32_t vtable = g.ld32(target + 0x34);
                setReg(ctx, 6, target); // a2: left from finding the method
                call(rdram, ctx, runtime, g.ld32(vtable + 0x1A4),
                     {target + static_cast<int16_t>(g.ld16(vtable + 0x1A0)), turn});
                vx = g.ldf(turn + 0);
                vy = g.ldf(turn + 4);
                vz = g.ldf(turn + 8);
            }
            else
            {
                // the point's change since last time (kept at +0xC0)
                const uint32_t change = frame.at(0x80), copy = frame.at(0x70);
                for (uint32_t o = 0; o < 12; o += 4)
                    g.stf(change + o, FPU_SUB_S(g.ldf(point + o), g.ldf(cam + 0xC0 + o)));
                copy3(copy, change);
                copy3(cam + 0xC0, point);
                vx = g.ldf(copy + 0);
                vy = g.ldf(copy + 4);
                vz = g.ldf(copy + 8);
            }
            g.stf(point + 0, FPU_ADD_S(g.ldf(point + 0), FPU_ADD_S(vx, vx)));
            g.stf(point + 4, FPU_ADD_S(g.ldf(point + 4), FPU_ADD_S(vy, vy)));
            g.stf(point + 8, FPU_ADD_S(g.ldf(point + 8), FPU_ADD_S(vz, vz)));
            g.stf(point + 4, FPU_ADD_S(g.ldf(point + 4), 1.0f));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(aim + o, FPU_SUB_S(g.ldf(point + o), g.ldf(hitAt + o)));
            call(rdram, ctx, runtime, 0x24EAA0u, {aim});
            const float length = ctx->f[0];
            if (length == 0.0f)
                ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
            const float inverse = FPU_DIV_S(1.0f, length);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(aim + o, FPU_MUL_S(g.ldf(aim + o), inverse));
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(turn + o, FPU_SUB_S(g.ldf(aim + o), g.ldf(dir + o)));
            if (setCC(ctx, FPU_C_LT_S(length, step)))
            {
                if (step == 0.0f)
                    ctx->fcr31 |= 0x100000u;
                g.stf(cam + 0x138, FPU_MUL_S(g.ldf(cam + 0x138), FPU_DIV_S(length, step)));
            }
            ctx->f[12] = g.ldf(cam + 0x138);
            ctx->f[13] = dt;
            call(rdram, ctx, runtime, 0x26CFB0u);
            const float k = FPU_SUB_S(1.0f, ctx->f[0]);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(dir + o, FPU_ADD_S(g.ldf(dir + o), FPU_MUL_S(g.ldf(turn + o), k)));
        }
    }

    // falling
    if (g.ld32(cam + 0x9C) != 0)
    {
        const float fall = FPU_SUB_S(g.ldf(cam + 0x74), FPU_MUL_S(dt, asFloat(0x411CF5C3u))); // 9.81
        g.stf(cam + 0x74, fall);
        g.stf(cam + 0x80, FPU_ADD_S(g.ldf(cam + 0x80), FPU_MUL_S(fall, dt)));
    }
    if (g.ld32(cam + 0xD8) != 0)
        call(rdram, ctx, runtime, 0x165878u, {g.ld32(0x338668u), g.ld32(cam + 0xD8), 2u});

    // does it hit something?
    uint32_t hit = 0;
    if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x18), asFloat(0x3C23D70Au))))
    {
        const uint32_t world = g.ld32(g.ld32(0x33870Cu) + 0xC);
        if (world != 0)
        {
            const float at = g.ldf(cam + 0x20);
            if (setCC(ctx, FPU_C_LT_S(at, 10000.0f)))
            {
                // a set point along the path, once passed
                const float now = g.ldf(cam + 0x14);
                if (setCC(ctx, FPU_C_LE_S(at, now)))
                {
                    copy3(hitAt, pos);
                    const float back = FPU_MUL_S(g.ldf(cam + 0x130), FPU_SUB_S(at, now));
                    g.stf(hitAt + 8, FPU_ADD_S(g.ldf(hitAt + 8), FPU_MUL_S(g.ldf(dir + 8), back)));
                    g.stf(hitAt + 0, FPU_ADD_S(g.ldf(hitAt + 0), FPU_MUL_S(g.ldf(dir + 0), back)));
                    g.stf(hitAt + 4, FPU_ADD_S(g.ldf(hitAt + 4), FPU_MUL_S(g.ldf(dir + 4), back)));
                    hit = 1;
                }
            }
            else
            {
                const uint32_t bsp = call(rdram, ctx, runtime, 0x178E58u, {world});
                if (bsp != 0)
                    hit = call(rdram, ctx, runtime, 0x218558u, {bsp, cam + 0x88, pos, hitAt});
            }
        }
    }
    if (hit != 0)
    {
        copy3(pos, hitAt);
        if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(cam + 0xEC))) && g.ld32(cam + 0xDC) != 0)
            call(rdram, ctx, runtime, 0x14DEE8u, {cam, turn});
        finish(1);
        call(rdram, ctx, runtime, 0x14F1D0u, {cam});
    }
    else
    {
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, 0x14E4B0u, {cam});
    }
    retVoid(ctx);
}
