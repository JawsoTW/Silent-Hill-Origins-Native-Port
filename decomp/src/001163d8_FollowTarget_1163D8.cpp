// 0x1163D8 FollowTarget_1163D8(cam, pos, target): moves the camera at pos toward its target. The closeness
// 99 * (1 - |pos - target| / +0x90) (Vec3Length_24EAA0) pulls +0x254 down to it plus 0.01, not below +0x250; when it
// is
// above +0x254 and +0x1E0 is 0 or less the camera gets a bump instead. The height is target y + 0x220 held to
// 0x224 - 0x200. The aim point is the target at that height plus the flat way back (Vec3Normalize_24EA20) times
// sqrt(+0x90^2 - (+0x214 - height)^2) (at least 0.1; 0x26D4B8 when the quick square root is not a number). With a
// bump
// (+0x1E0 = 1) the wall (+0x204 of them at +0x208, 0x3C each) whose +0x24 point is nearest the camera pushes it back
// by -2 (its normal +0x10 . the way back) times the normal; if that point is nearer than 1, the walls whose +0x30
// (-4)
// or +0x24 (4) point is the same one and whose plane (+0, +0xC) puts the target further out push instead. The camera
// then slides there (SlideAgainstWalls_115C08, 0); else it slides to the aim point (1) and keeps the
// height.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not
// 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1163D8, FollowTarget_1163D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), pos = arg(ctx, 1), target = arg(ctx, 2);
    const Frame frame(ctx, 0xE0);
    const uint32_t away = frame.at(0), aim = frame.at(0x10), from = frame.at(0x20), flatFrom = frame.at(0x30);
    const uint32_t dir = frame.at(0x40), push = frame.at(0x50), nearest = frame.at(0x60), tmp = frame.at(0x70);
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    auto lengthSq = [&](uint32_t v) {
        const float x = g.ldf(v + 0), y = g.ldf(v + 4), z = g.ldf(v + 8);
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    };
    // how far out a wall's plane (+0 normal, +0xC) puts the target
    auto side = [&](uint32_t wall) {
        const float x = FPU_MUL_S(g.ldf(wall + 0), g.ldf(target + 0));
        const float y = FPU_MUL_S(g.ldf(wall + 4), g.ldf(target + 4));
        const float xyz = FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(wall + 8), g.ldf(target + 8)));
        return FPU_ADD_S(xyz, g.ldf(wall + 0xC));
    };
    // push = the wall's normal (+0x10) times k * (normal . the way back)
    auto pushOff = [&](uint32_t wall, float k) {
        const float x = FPU_MUL_S(g.ldf(wall + 0x10), g.ldf(away + 0));
        const float y = FPU_MUL_S(g.ldf(wall + 0x14), g.ldf(away + 4));
        const float by = FPU_MUL_S(FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(wall + 0x18), g.ldf(away + 8))), k);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(push + o, FPU_MUL_S(g.ldf(wall + 0x10 + o), by));
    };

    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(away + o, FPU_SUB_S(g.ldf(pos + o), g.ldf(target + o)));
    call(rdram, ctx, runtime, 0x24EAA0u, {away});
    const float range = g.ldf(cam + 0x90);
    if (range == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float closeness = FPU_MUL_S(FPU_SUB_S(1.0f, FPU_DIV_S(ctx->f[0], range)), 99.0f);
    bool bump = false;
    if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x254), closeness)))
        bump = setCC(ctx, FPU_C_LE_S(g.ldf(cam + 0x1E0), 0.0f));
    if (setCC(ctx, FPU_C_LT_S(closeness, g.ldf(cam + 0x254))))
        g.stf(cam + 0x254, FPU_ADD_S(closeness, asFloat(0x3C23D70Au)));
    if (setCC(ctx, FPU_C_LT_S(g.ldf(cam + 0x254), g.ldf(cam + 0x250))))
        g.stf(cam + 0x254, g.ldf(cam + 0x250));

    // the height: the target's plus +0x220, at most +0x224 - +0x200
    float height = FPU_ADD_S(g.ldf(target + 4), g.ldf(cam + 0x220));
    const float ceiling = FPU_ADD_S(FPU_NEG_S(g.ldf(cam + 0x200)), g.ldf(cam + 0x224));
    copy3(aim, target);
    copy3(from, pos);
    if (setCC(ctx, FPU_C_LT_S(ceiling, height)))
        height = ceiling;
    g.stf(from + 4, height);
    g.stf(aim + 4, height);
    copy3(flatFrom, from);
    copy3(dir, away);
    g.st32(dir + 4, 0);
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});

    // how far back along the flat: sqrt(range^2 - (+0x214 - height)^2), at least sqrt(0.1)
    const float gap = FPU_SUB_S(g.ldf(cam + 0x214), height);
    const float far = g.ldf(cam + 0x90);
    ctx->f[12] = FPU_SUB_S(FPU_MUL_S(far, far), FPU_MUL_S(gap, gap));
    if (setCC(ctx, FPU_C_LT_S(ctx->f[12], asFloat(0x3DCCCCCDu))))
        ctx->f[12] = asFloat(0x3DCCCCCDu);
    ctx->f[0] = FPU_SQRT_S(ctx->f[12]);
    if (!setCC(ctx, FPU_C_EQ_S(ctx->f[0], ctx->f[0])))
        call(rdram, ctx, runtime, 0x26D4B8u);
    const float back = ctx->f[0];
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(aim + o, FPU_ADD_S(g.ldf(aim + o), FPU_MUL_S(g.ldf(dir + o), back)));

    bool toAim = true;
    if (bump)
    {
        g.stf(cam + 0x1E0, 1.0f);
        float best = 0.0f;
        float furthest = asFloat(0xCCBEBC20u);
        for (uint32_t o = 0; o < 12; o += 4)
        {
            g.stf(push + o, 0.0f);
            g.stf(nearest + o, 0.0f);
        }
        // the wall whose +0x24 point is nearest the camera
        uint32_t wall = g.ld32(cam + 0x208);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cam + 0x204)); ++i, wall += 0x3C)
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_SUB_S(g.ldf(wall + 0x24 + o), g.ldf(flatFrom + o)));
            const float d2 = lengthSq(tmp);
            if (i != 0 && !setCC(ctx, FPU_C_LT_S(d2, best)))
                continue;
            copy3(nearest, wall + 0x24);
            best = d2;
            furthest = side(wall);
            pushOff(wall, -2.0f);
        }
        if (setCC(ctx, FPU_C_LT_S(best, 1.0f)))
        {
            // a corner: of the walls meeting at that point, the one that puts the target furthest out
            toAim = false;
            wall = g.ld32(cam + 0x208);
            for (int32_t left = static_cast<int32_t>(g.ld32(cam + 0x204)); left > 0; --left, wall += 0x3C)
                for (const uint32_t end : {0x30u, 0x24u})
                {
                    for (uint32_t o = 0; o < 12; o += 4)
                        g.stf(tmp + o, FPU_SUB_S(g.ldf(wall + end + o), g.ldf(nearest + o)));
                    if (!setCC(ctx, FPU_C_LT_S(lengthSq(tmp), asFloat(0x38D1B717u))))
                        continue;
                    const float out = side(wall);
                    if (!setCC(ctx, FPU_C_LT_S(furthest, out)))
                        continue;
                    furthest = out;
                    pushOff(wall, end == 0x30u ? -4.0f : 4.0f);
                }
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tmp + o, FPU_ADD_S(g.ldf(from + o), g.ldf(push + o)));
            call(rdram, ctx, runtime, 0x115C08u, {cam, pos, target, tmp, 0u});
        }
    }
    if (toAim)
    {
        call(rdram, ctx, runtime, 0x115C08u, {cam, pos, target, aim, 1u});
        g.stf(pos + 4, height);
    }
    retVoid(ctx);
}
