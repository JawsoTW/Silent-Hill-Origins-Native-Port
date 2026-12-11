// 0x1885F8 PickTargets_1885F8(sel, pos, dir): picks targets for the player at pos facing dir from the sel's list of
// sel+0x100 objects (pointers at sel+0). The "in view" list sel+0x110 (count, head, tail; 12-byte nodes) is emptied
// first. Each object that is active (vtable entry at +0x30: +0x40 offset, +0x44 function) and whose height above
// pos (Call188060Ex_188460 gives its position) is within sel+0x124..sel+0x120 is measured: flat distance d and the
// cosine c between dir and the flat direction to it. Lockable objects (+0x20) within their own range (+0x8) that are
// in front (c > sel+0x130) or always lockable (+0x24) compete for the largest range (-> +0x104 fallback). Objects
// within sel+0x128 + their radius (+0x28) and in view (c > sel+0x12C) are added to the view list when the +0x38
// entry says so and compete for the nearest (-> +0x108). Objects whose +0x10 entry answers 1, low (height < 0.25) or
// in view, compete for the nearest (-> +0x10C). +0x104 is the nearest-in-view one when it is lockable, else the
// fallback. Returns what is left in v0.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1885F8, PickTargets_1885F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sel = arg(ctx, 0), pos = arg(ctx, 1), dir = arg(ctx, 2);
    const Frame frame(ctx, 0x110);
    const uint32_t from = frame.at(0), toward = frame.at(0x10);
    const uint32_t view = sel + 0x110; // count, head, tail
    // a vtable entry of the object (offset at +off, function at +off + 4)
    const auto entry = [&](uint32_t object, uint32_t off) {
        const uint32_t vtable = g.ld32(object + 0x30);
        return call(rdram, ctx, runtime, g.ld32(vtable + off + 4), {object + uint32_t(int32_t(int16_t(g.ld16(vtable + off))))});
    };

    // PS2RECOMP-QUIRK: sub.s / mul.s / add.s / div.s / sqrt.s / c.lt.s / c.le.s go through the recompiler's FPU
    // helpers.
    const float far = g.ldf(0x698AA0u);
    float nearestInView = far, nearestUsable = far, widest = 0.0f;
    int32_t inViewIndex = -1, usableIndex = -1, lockIndex = -1;
    while (g.ld32(view + 4) != 0)
    {
        const uint32_t node = g.ld32(view + 4);
        const uint32_t next = g.ld32(node + 4), prev = g.ld32(node + 8);
        g.st32(prev == 0 ? view + 4 : prev + 4, next);
        const uint32_t after = g.ld32(node + 4), before = g.ld32(node + 8);
        g.st32(after == 0 ? view + 8 : after + 8, before);
        call(rdram, ctx, runtime, 0x2022E0u, {node}); // OperatorDelete
        g.st32(view, g.ld32(view) - 1);
    }

    for (int32_t k = 0; k < int32_t(g.ld32(sel + 0x100)); ++k)
    {
        const uint32_t object = g.ld32(sel + 4 * uint32_t(k));
        if (entry(object, 0x40) == 0)
            continue;
        g.stu64(from, g.ldu64(pos));
        g.st32(from + 8, g.ld32(pos + 8));
        call(rdram, ctx, runtime, 0x188460u, {toward, object, g.ld32(pos + 8)}); // Call188060Ex_188460
        ctx->f[0] = g.ldf(toward + 4);
        const float height = sub_s(ctx->f[0], g.ldf(from + 4));
        if (!le_s(g.ldf(sel + 0x124), height))
            continue;
        ctx->f[0] = g.ldf(sel + 0x120);
        if (!le_s(height, ctx->f[0]))
            continue;
        // the flat direction to it, its length and the cosine with dir
        g.st32(from + 4, 0);
        const float dx = sub_s(g.ldf(toward), g.ldf(from)), dz = sub_s(g.ldf(toward + 8), g.ldf(from + 8));
        g.stf(toward + 4, 0.0f);
        g.stf(toward, dx);
        g.stf(toward + 8, dz);
        const float distance = sqrt_s(add_s(add_s(mul_s(dx, dx), mul_s(0.0f, 0.0f)), mul_s(dz, dz)));
        call(rdram, ctx, runtime, 0x1190B0u, {toward, toward}); // Dot3
        const float length = sqrt_s(ctx->f[0]);
        float scale = length;
        if (lt_s(0.0f, length))
            scale = div_s(ctx->f[0] = fbits(0x3F800000u), length);
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(toward + 4 * c, mul_s(g.ldf(toward + 4 * c), scale));
        ctx->f[0] = add_s(mul_s(g.ldf(toward), g.ldf(dir)), mul_s(g.ldf(toward + 4), g.ldf(dir + 4)));
        const float facing = add_s(ctx->f[0], mul_s(g.ldf(toward + 8), g.ldf(dir + 8)));

        if (g.ld32(object + 0x20) != 0)
        {
            const float range = g.ldf(object + 8);
            if (le_s(distance, range))
            {
                bool lockable = true;
                ctx->f[0] = g.ldf(sel + 0x130);
                if (!lt_s(ctx->f[0], facing))
                    lockable = g.ld32(object + 0x24) != 0;
                if (lockable && lt_s(widest, range))
                {
                    widest = range;
                    lockIndex = k;
                }
            }
        }
        ctx->f[0] = add_s(g.ldf(sel + 0x128), g.ldf(object + 0x28));
        if (!lt_s(distance, ctx->f[0]))
            continue;
        ctx->f[0] = g.ldf(sel + 0x12C);
        if (lt_s(ctx->f[0], facing))
        {
            if (entry(object, 0x38) != 0)
            {
                const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
                g.st32(node, object);
                g.st32(node + 4, 0);
                g.st32(node + 8, g.ld32(view + 8));
                if (const uint32_t tail = g.ld32(view + 8); tail != 0)
                    g.st32(tail + 4, node);
                if (g.ld32(view + 4) == 0)
                    g.st32(view + 4, node);
                g.st32(view + 8, node);
                g.st32(sel + 0x110, g.ld32(sel + 0x110) + 1);
            }
            if (lt_s(distance, nearestInView))
            {
                nearestInView = distance;
                inViewIndex = k;
            }
        }
        if (entry(object, 0x10) != 1)
            continue;
        ctx->f[0] = fbits(0x3E800000u);
        if (!lt_s(height, ctx->f[0]))
        {
            ctx->f[0] = g.ldf(sel + 0x12C);
            if (!lt_s(ctx->f[0], facing))
                continue;
        }
        if (lt_s(distance, nearestUsable))
        {
            nearestUsable = distance;
            usableIndex = k;
        }
    }

    g.st32(sel + 0x108, inViewIndex >= 0 ? g.ld32(sel + 4 * uint32_t(inViewIndex)) : 0u);
    g.st32(sel + 0x10C, usableIndex >= 0 ? g.ld32(sel + 4 * uint32_t(usableIndex)) : 0u);
    const uint32_t nearest = g.ld32(sel + 0x108);
    if (nearest != 0)
    {
        if (const uint32_t lockFlag = g.ld32(nearest + 0x20); lockFlag != 0)
        {
            g.st32(sel + 0x104, nearest);
            return ret(ctx, lockFlag);
        }
    }
    if (lockIndex >= 0)
    {
        const uint32_t at = sel + 4 * uint32_t(lockIndex);
        g.st32(sel + 0x104, g.ld32(at));
        return ret(ctx, at);
    }
    g.st32(sel + 0x104, 0);
    ret(ctx, uint32_t(lockIndex) << 2);
}
