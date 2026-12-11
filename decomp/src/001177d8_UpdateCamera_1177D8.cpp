// 0x1177D8 UpdateCamera_1177D8(camera, target, f12 = dt): the camera's update toward a target (+0 position, +0xC
// facing, +0x34
// flags: bit 0 on, bit 1 look ahead by +0x9C while +0xA0, bit 5 blend the aim by +0x38). The point looked at +0x210
// is the target raised by +0x48 (or +0x94 + +0x228), kept at least +0x2AC from the camera +0xD4 on the ground plane;
// its speed (with the timer +0x1E0) drives the follow speed +0x21C (by +0x1D0..+0x1D8). The field of view +0x260
// turns toward +0x268 at +0x2A8 per second (its cosine at +0x264, or both from +0x294 / +0x298 while +0x284). On a
// reset (+0x20C) the smoothed target +0x1F4 snaps (to the plane +0x1E8 for mode 0, PlaceOnSpline_115360 for mode
// 2), otherwise it eases in by Powf_26CFB0. By the mode +0x1E4 the camera moves (SlideAlongPlane_1158D0,
// FollowTarget_1163D8, FollowRail_116A10), the eye +0xE0 steps toward it by +0x21C per second (snapping, and
// resetting when over 100 away) and the look point +0xEC eases after it (until still for 5 frames, +0x10C). A
// fixed cut (+0x284) waits inside its faces (InsideByFaces_116230) for the target to be +0x90 x +0x290 away,
// then jumps to +0x274 (+0x288), and with +0x2A4 the camera +0xD4 moves off along +0x130 by +0x2A0. The aim by
// +0x25C (0 GetAimDirection_1172B0, 1 the fixed axes +0x110.., 2 toward the target kept within the view cone,
// 3 / 4 along +0xF8 facing the target) builds the matrix at *+0x40's +0x10 (right, up +0x120, at, position
// +0xEC), which falls back to the last good one +0x190 when InLimits2B4740 says no. Returns +0x20C (then
// cleared).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals
// not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1177D8, UpdateCamera_1177D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0), target = arg(ctx, 1);
    const float dt = ctx->f[12];
    if (target == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t flags = g.ld8(target + 0x34);
    if ((flags & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x120);
    const uint32_t aimed = frame.at(0), toAimed = frame.at(0x10), v20 = frame.at(0x20), v30 = frame.at(0x30);
    const uint32_t v40 = frame.at(0x40), v50 = frame.at(0x50), v60 = frame.at(0x60), v70 = frame.at(0x70);
    const uint32_t eye = self + 0xE0, look = self + 0xEC, camera = self + 0xD4, smoothed = self + 0x1F4;
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto sub3 = [&](uint32_t dst, uint32_t a, uint32_t b) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + o, FPU_SUB_S(g.ldf(a + o), g.ldf(b + o)));
    };
    auto addScaled = [&](uint32_t dst, uint32_t v, float k) { // dst += v * k
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + o, FPU_ADD_S(g.ldf(dst + o), FPU_MUL_S(g.ldf(v + o), k)));
    };
    auto dot = [&](uint32_t a, uint32_t b) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(a), g.ldf(b)), FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4))),
                         FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    // dst = a x b
    auto cross = [&](uint32_t dst, uint32_t a, uint32_t b) {
        const float ax = g.ldf(a), ay = g.ldf(a + 4), az = g.ldf(a + 8);
        const float bx = g.ldf(b), by = g.ldf(b + 4), bz = g.ldf(b + 8);
        g.stf(dst, FPU_SUB_S(FPU_MUL_S(ay, bz), FPU_MUL_S(az, by)));
        g.stf(dst + 8, FPU_SUB_S(FPU_MUL_S(ax, by), FPU_MUL_S(ay, bx)));
        g.stf(dst + 4, FPU_SUB_S(FPU_MUL_S(az, bx), FPU_MUL_S(ax, bz)));
    };
    auto length = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x24EAA0u, {v});
        return ctx->f[0];
    };
    auto normalize = [&](uint32_t dst, uint32_t src) { call(rdram, ctx, runtime, 0x24EA20u, {dst, src}); };
    auto power = [&](float x, float y) {
        ctx->f[12] = x;
        ctx->f[13] = y;
        call(rdram, ctx, runtime, 0x26CFB0u, {});
        return ctx->f[0];
    };
    auto tangent = [&](float x) {
        ctx->f[12] = x;
        call(rdram, ctx, runtime, 0x26C680u, {});
        return ctx->f[0];
    };
    auto method48 = [&] { // told the target (with dt)
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x48));
        setReg(ctx, 5, target);
        call(rdram, ctx, runtime, g.ld32(vtable + 0x4C), {self + delta});
    };
    auto mode = [&] { return static_cast<int32_t>(g.ld32(self + 0x1E4)); };

    // the point looked at: the target (looking ahead along its facing), raised
    copy3(aimed, target, 4, 5);
    if (g.ld32(self + 0xA0) != 0 && (flags & 2) != 0)
        addScaled(aimed, target + 0xC, g.ldf(self + 0x9C));
    const float raise = g.ld32(self + 0x44) != 0 ? g.ldf(self + 0x48)
                                                 : FPU_ADD_S(g.ldf(self + 0x94), g.ldf(self + 0x228));
    g.stf(aimed + 4, FPU_ADD_S(g.ldf(aimed + 4), raise));
    sub3(toAimed, aimed, self + 0x210);
    const float moved = length(toAimed);
    const float timer = FPU_SUB_S(g.ldf(self + 0x1E0), dt);
    g.stf(self + 0x1E0, timer);
    if (setCC(ctx, FPU_C_LT_S(timer, 0.0f)))
        g.st32(self + 0x1E0, 0);
    const float speed = FPU_MUL_S(moved, FPU_DIV_S(1.0f, dt));
    // kept at least +0x2AC from the camera on the ground plane
    copy3(v20, aimed, 8, 2);
    g.stf(v20 + 4, 0.0f);
    copy3(v30, camera, 5, 6);
    g.stf(v30 + 4, 0.0f);
    copy3(v40, v20, 2, 3);
    sub3(v40, v40, v30);
    {
        const float x = g.ldf(v40), y = g.ldf(v40 + 4), z = g.ldf(v40 + 8);
        const float flat = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
        if (setCC(ctx, FPU_C_LT_S(flat, g.ldf(self + 0x2AC))))
        {
            call(rdram, ctx, runtime, 0x1190B0u, {v40, v40});
            const float len = FPU_SQRT_S(ctx->f[0]);
            const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
            const float least = g.ldf(self + 0x2AC);
            const float nx = FPU_MUL_S(FPU_MUL_S(g.ldf(v40), k), least);
            const float ny = FPU_MUL_S(FPU_MUL_S(g.ldf(v40 + 4), k), least);
            const float nz = FPU_MUL_S(FPU_MUL_S(g.ldf(v40 + 8), k), least);
            g.stf(v40, nx);
            g.stf(v40 + 8, nz);
            g.stf(v40 + 4, ny);
            copy3(v50, v30, 6, 7);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(v50 + o, FPU_ADD_S(g.ldf(v50 + o), g.ldf(v40 + o)));
            g.stf(aimed, g.ldf(v50));
            g.stf(aimed + 8, g.ldf(v50 + 8));
        }
    }
    copy3(self + 0x210, aimed, 3, 4);
    g.stf(self + 0x270, dt);

    // the field of view
    if (g.ld32(self + 0x284) != 0)
    {
        g.stf(self + 0x260, g.ldf(self + 0x294));
        g.stf(self + 0x264, g.ldf(self + 0x298));
    }
    else
    {
        const float fov = g.ldf(self + 0x260), wanted = g.ldf(self + 0x268);
        if (!setCC(ctx, FPU_C_EQ_S(fov, wanted)))
        {
            const float most = FPU_MUL_S(g.ldf(self + 0x2A8), dt);
            float step = FPU_SUB_S(wanted, fov);
            if (setCC(ctx, FPU_C_LT_S(most, step)))
                step = most;
            if (setCC(ctx, FPU_C_LT_S(step, FPU_NEG_S(most))))
                step = FPU_NEG_S(most);
            const float now = FPU_ADD_S(fov, step);
            ctx->f[12] = now;
            g.stf(self + 0x260, now);
            call(rdram, ctx, runtime, 0x26C3A0u, {});
            g.stf(self + 0x264, ctx->f[0]);
        }
    }

    // a reset: the smoothed target snaps to the point looked at
    if (g.ld32(self + 0x20C) != 0)
    {
        copy3(smoothed, aimed, 7, 8);
        setReg(ctx, 6, smoothed);
        if (mode() == 0)
        {
            // onto the plane +0x1E8 through the camera matrix's position
            const uint32_t m = g.ld32(self + 0x40);
            copy3(v20, m + 0x20, 6, 7);
            call(rdram, ctx, runtime, 0x24EA20u, {self + 0x1E8, v20});
            g.stf(self + 0x200, FPU_NEG_S(dot(self + 0x1E8, m + 0x40)));
        }
        else if (mode() == 2)
            call(rdram, ctx, runtime, 0x115360u, {self, camera, smoothed, 0});
    }
    sub3(v20, aimed, smoothed);
    float gap = length(v20);
    if (g.ld32(self + 0xA0) != 0 && setCC(ctx, FPU_C_LT_S(g.ldf(self + 0xA4), gap)))
        gap = g.ldf(self + 0xA4);
    {
        const float k = g.ldf(self + 0x24C);
        const float ease = FPU_MUL_S(g.ldf(self + 0x248),
                                     FPU_DIV_S(1.0f, FPU_ADD_S(FPU_MUL_S(gap, FPU_MUL_S(FPU_MUL_S(k, k), k)), 1.0f)));
        const float rest = FPU_SUB_S(1.0f, power(FPU_MUL_S(ease, FPU_MUL_S(ease, ease)), g.ldf(self + 0x270)));
        addScaled(smoothed, v20, rest);
    }
    // the follow speed from the target's speed
    const float oldFollow = g.ldf(self + 0x21C);
    {
        const float low = g.ldf(self + 0x1D0);
        float t = FPU_DIV_S(FPU_SUB_S(speed, low), FPU_SUB_S(g.ldf(self + 0x1D4), low));
        if (setCC(ctx, FPU_C_LT_S(1.0f, t)))
            t = 1.0f;
        if (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
            t = 0.0f;
        g.stf(self + 0x21C, FPU_ADD_S(oldFollow, FPU_MUL_S(t, g.ldf(self + 0x1D8))));
    }
    // the camera moves by its mode
    if (mode() == 1)
        call(rdram, ctx, runtime, 0x1163D8u, {self, camera, aimed});
    else if (mode() == 0)
        call(rdram, ctx, runtime, 0x1158D0u, {self, camera, aimed});
    else if (mode() == 2)
        call(rdram, ctx, runtime, 0x116A10u, {self, camera, aimed});
    sub3(v30, camera, eye);
    const float away = length(v30);
    const float follow = g.ldf(self + 0x21C);
    g.stf(self + 0x21C, oldFollow); // (only for the movers above)
    const float stepLength = FPU_MUL_S(follow, g.ldf(self + 0x270));
    if (setCC(ctx, FPU_C_LT_S(100.0f, away)))
        g.st32(self + 0x20C, 1);
    // told the target when the smoothed target runs off a rail
    if (g.ld32(self + 0x2B8) != 0 && mode() == 2)
    {
        copy3(v40, smoothed, 4, 5);
        sub3(v40, v40, camera);
        const float x = g.ldf(v40), y = g.ldf(v40 + 4), z = g.ldf(v40 + 8);
        const float off = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
        const bool far = setCC(ctx, FPU_C_LT_S(g.ldf(self + 0x2BC), off));
        ctx->f[12] = dt;
        if (far)
            method48();
    }
    // the eye steps toward the camera
    if (setCC(ctx, FPU_C_LT_S(stepLength, away)) && g.ld32(self + 0x20C) == 0)
    {
        normalize(v40, v30);
        addScaled(eye, v40, stepLength);
    }
    else
        copy3(eye, camera, 8, 2);
    // the look point eases after the eye
    if (g.ld32(self + 0x20C) != 0)
    {
        copy3(look, eye, 5, 6);
        g.st32(self + 0x10C, 0);
    }
    else
    {
        sub3(v40, eye, look);
        if (setCC(ctx, FPU_C_LT_S(length(v40), asFloat(0x3D4CCCCDu)))) // 0.05
            g.st32(self + 0x10C, g.ld32(self + 0x10C) + 1);
        else
            g.st32(self + 0x10C, 0);
        if (static_cast<int32_t>(g.ld32(self + 0x10C)) < 5)
        {
            const float k = g.ldf(self + 0x244);
            addScaled(look, v40, FPU_SUB_S(1.0f, power(FPU_MUL_S(FPU_MUL_S(k, k), k), g.ldf(self + 0x270))));
        }
    }

    // a fixed cut
    if (g.ld32(self + 0x284) != 0)
    {
        if (call(rdram, ctx, runtime, 0x116230u, {self, camera}) != 0)
        {
            sub3(v40, self + 0x210, camera);
            const float d = length(v40);
            setReg(ctx, 2, 1);
            if (setCC(ctx, FPU_C_LE_S(FPU_MUL_S(g.ldf(self + 0x90), g.ldf(self + 0x290)), d)))
            {
                g.st32(self + 0x284, 0);
                g.st32(self + 0x288, 1);
                copy3(eye, self + 0x274, 2, 3);
                copy3(look, eye, 6, 7);
            }
        }
        if (g.ld32(self + 0x284) != 0)
        {
            if (g.ld32(self + 0x28C) != 0)
            {
                const float facing = dot(target + 0xC, self + 0x130);
                const bool behind = setCC(ctx, FPU_C_LT_S(facing, asFloat(0xBE4CCCCDu))); // -0.2
                ctx->f[12] = dt;
                if (behind)
                    method48();
            }
            copy3(eye, self + 0x274, 3, 4);
            copy3(look, eye, 7, 8);
        }
        if (g.ld32(self + 0x2A4) != 0 && g.ld32(self + 0x284) != 0)
        {
            sub3(v40, self + 0x210, self + 0x274);
            if (setCC(ctx, FPU_C_LT_S(g.ldf(self + 0x29C), length(v40))))
            {
                copy3(camera, self + 0x274, 4, 5);
                addScaled(camera, self + 0x130, g.ldf(self + 0x2A0));
            }
            copy3(eye, self + 0x274, 8, 2);
            copy3(look, eye, 5, 6);
        }
    }

    // the aim
    const uint32_t matrix = g.ld32(self + 0x40) + 0x10; // right +0, up +0x10, at +0x20, position +0x30
    copy3(matrix + 0x30, look, 2, 4);
    bool blend = false;
    uint32_t aim = g.ld32(self + 0x25C);
    if ((flags & 0x20) != 0)
        blend = static_cast<int32_t>(aim) > 0;
    if (blend && setCC(ctx, FPU_C_EQ_S(g.ldf(target + 0x38), 1.0f)))
    {
        blend = false;
        aim = 0;
    }
    const uint32_t dir = v40;
    switch (aim) // the jump table at 0x68AC80
    {
    case 0:
        call(rdram, ctx, runtime, 0x1172B0u, {self, dir});
        break;
    case 1: // the fixed axes
        copy3(matrix + 0x20, self + 0x130, 7, 8);
        copy3(dir, matrix + 0x20, 4, 5);
        copy3(matrix + 0x10, self + 0x120, 8, 2);
        copy3(matrix, self + 0x110, 5, 6);
        break;
    case 2: // toward the smoothed target, flattened against +0x110 and kept inside the view cone
    {
        sub3(dir, smoothed, look);
        normalize(dir, dir);
        {
            const float d = FPU_NEG_S(dot(dir, self + 0x110));
            const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
            g.stf(dir + 8, FPU_ADD_S(z, FPU_MUL_S(g.ldf(self + 0x118), d)));
            g.stf(dir, FPU_ADD_S(x, FPU_MUL_S(g.ldf(self + 0x110), d)));
            g.stf(dir + 4, FPU_ADD_S(y, FPU_MUL_S(g.ldf(self + 0x114), d)));
        }
        normalize(dir, dir);
        call(rdram, ctx, runtime, 0x24EC28u, {dir, dir, self + 0x150});
        copy3(v50, dir, 2, 3);
        g.st32(v50 + 4, 0);
        normalize(v50, v50);
        const float y = g.ldf(dir + 4);
        if (setCC(ctx, FPU_C_LT_S(dot(v50, dir), g.ldf(self + 0x264))))
        {
            const bool upward = setCC(ctx, FPU_C_LT_S(0.0f, y));
            const float t = tangent(g.ldf(self + 0x260));
            g.stf(v50 + 4, upward ? t : FPU_NEG_S(t));
            normalize(dir, v50);
        }
        call(rdram, ctx, runtime, 0x24EC28u, {dir, dir, self + 0x110});
        break;
    }
    case 3: // along +0xF8, turned to face the smoothed target
        sub3(dir, smoothed, look);
        if (setCC(ctx, FPU_C_LT_S(dot(self + 0xF8, dir), 0.0f)))
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(dir + o, FPU_NEG_S(g.ldf(self + 0xF8 + o)));
        else
            copy3(dir, self + 0xF8, 7, 8);
        break;
    case 4: // along +0xF8 turned to face the smoothed target, then toward it within the view cone
    {
        sub3(dir, smoothed, look);
        if (setCC(ctx, FPU_C_LT_S(dot(self + 0xF8, dir), 0.0f)))
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(v50 + o, FPU_NEG_S(g.ldf(self + 0xF8 + o)));
        else
            copy3(v50, self + 0xF8, 4, 5);
        cross(v60, self + 0x120, v50);
        {
            const float d = FPU_NEG_S(dot(dir, v60));
            const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
            g.stf(dir + 8, FPU_ADD_S(z, FPU_MUL_S(g.ldf(v60 + 8), d)));
            g.stf(dir, FPU_ADD_S(x, FPU_MUL_S(g.ldf(v60), d)));
            g.stf(dir + 4, FPU_ADD_S(y, FPU_MUL_S(g.ldf(v60 + 4), d)));
        }
        normalize(dir, dir);
        if (setCC(ctx, FPU_C_LT_S(dot(v50, dir), g.ldf(self + 0x264))))
        {
            cross(v70, v50, v60);
            normalize(v70, v70);
            float t = tangent(g.ldf(self + 0x260));
            if (!setCC(ctx, FPU_C_LT_S(0.0f, dot(dir, v70))))
                t = FPU_NEG_S(t);
            copy3(dir, v50, 8, 2);
            addScaled(dir, v70, t);
            normalize(dir, dir);
        }
        break;
    }
    default:
        break;
    }
    if (blend)
    {
        // toward the aim direction by the target's +0x38
        call(rdram, ctx, runtime, 0x1172B0u, {self, v50});
        sub3(v60, v50, dir);
        const float k = g.ldf(target + 0x38);
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        g.stf(dir + 8, FPU_ADD_S(z, FPU_MUL_S(g.ldf(v60 + 8), k)));
        g.stf(dir, FPU_ADD_S(x, FPU_MUL_S(g.ldf(v60), k)));
        g.stf(dir + 4, FPU_ADD_S(y, FPU_MUL_S(g.ldf(v60 + 4), k)));
        normalize(dir, dir);
    }
    if (blend || aim != 1)
    {
        // the matrix: up +0x120, at the aim, right = up x at, then up = at x right
        copy3(matrix + 0x10, self + 0x120, 5, 6);
        copy3(matrix + 0x20, dir, 2, 3);
        cross(matrix, matrix + 0x10, matrix + 0x20);
        normalize(matrix, matrix);
        cross(matrix + 0x10, matrix + 0x20, matrix);
    }
    call(rdram, ctx, runtime, 0x24B650u, {matrix});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(self + 0x40)});
    if (call(rdram, ctx, runtime, 0x2B4740u, {matrix}) == 0)
        for (uint32_t o = 0; o < 0x40; o += 8) // back to the last good matrix
            g.stu64(matrix + o, g.ldu64(self + 0x190 + o));
    for (uint32_t o = 0; o < 0x40; o += 8)
        g.stu64(self + 0x190 + o, g.ldu64(matrix + o));
    const uint32_t reset = g.ld32(self + 0x20C);
    if (reset != 0)
        g.st32(self + 0x20C, 0);
    ret(ctx, reset);
}
