// 0x116A10 FollowRail_116A10(rail, out, target): moves a rail camera along its spline (+0x22C, sampled by
// _2859C0 with 10 segments) to keep its distance +0x90 from the target. From the current place +0x230 (clamped to
// 0..1; looping rails +0x2B8 wrap round) the way to go is set by which side of the tangent the target is (and
// whether it is nearer or further than +0x90); the step is +0x21C * +0x270 / +0x234 scaled by the spline's
// length there. Ten halving steps then search for the place whose distance to the target is nearest +0x90 (with
// +0x258 only where the target is on the side +0x104 says; elsewhere, before such a place is seen, the one most
// square to it). The place found is kept at +0x230, its point given in out and the spline's unit tangent there
// at +0xF8 (Vec3Normalize_24EA20; Vec3Length_24EAA0 for the distances).PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x116A10, FollowRail_116A10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rail = arg(ctx, 0), out = arg(ctx, 1), target = arg(ctx, 2);
    const Frame frame(ctx, 0x140);
    const uint32_t here = frame.at(0), ahead = frame.at(0x10), toTarget = frame.at(0x20), next = frame.at(0x30);
    const uint32_t gap = frame.at(0x40), at = frame.at(0x40), tangent = frame.at(0x50), off = frame.at(0x60);
    const float kDelta = asFloat(0x3A83126Fu); // 0.001
    auto point = [&](float t, uint32_t to) {
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(rail + 0x22C), 10, to, 0});
    };
    // the spline's direction at t into `to` (from a point 0.001 further on, or back near the end), from `base`
    auto tangentAt = [&](float t, uint32_t base, uint32_t to) {
        if (setCC(ctx, FPU_C_LT_S(t, asFloat(0x3F666666u)))) // 0.9
        {
            point(FPU_ADD_S(t, kDelta), to);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(to + o, FPU_SUB_S(g.ldf(to + o), g.ldf(base + o)));
        }
        else
        {
            point(FPU_SUB_S(t, kDelta), to);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(to + o, FPU_SUB_S(g.ldf(base + o), g.ldf(to + o)));
        }
    };
    auto wrap = [&](float t) {
        if (setCC(ctx, FPU_C_LT_S(1.0f, t)))
        {
            t = FPU_SUB_S(t, 1.0f);
            while (setCC(ctx, FPU_C_LT_S(1.0f, t)))
                t = FPU_SUB_S(t, 1.0f);
        }
        if (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
        {
            t = FPU_ADD_S(t, 1.0f);
            while (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
                t = FPU_ADD_S(t, 1.0f);
        }
        return t;
    };
    auto clampLow = [&](float t) { return setCC(ctx, FPU_C_LT_S(t, 0.0f)) ? 0.0f : t; };
    auto clampHigh = [&](float t) { return setCC(ctx, FPU_C_LT_S(1.0f, t)) ? 1.0f : t; };
    auto dot3 = [&](uint32_t a, uint32_t b) {
        const float x = FPU_MUL_S(g.ldf(a), g.ldf(b)), y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
        return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    const bool looping = g.ld32(rail + 0x2B8) != 0;

    // where the target is from the current place
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(toTarget + o, FPU_SUB_S(g.ldf(out + o), g.ldf(target + o)));
    call(rdram, ctx, runtime, 0x24EAA0u, {toTarget});
    float bestError = ctx->f[0]; // the distance for now
    const float distance = bestError;
    const float now = clampHigh(clampLow(g.ldf(rail + 0x230)));
    point(now, here);
    tangentAt(now, here, ahead);
    call(rdram, ctx, runtime, 0x24EA20u, {ahead, ahead});
    const float side = dot3(toTarget, ahead);
    const bool behind = setCC(ctx, FPU_C_LT_S(side, 0.0f));
    float way;
    if (setCC(ctx, FPU_C_LT_S(g.ldf(rail + 0x90), distance)))
        way = behind ? 1.0f : -1.0f; // too far: go toward it
    else
        way = behind ? -1.0f : 1.0f;

    // the first step, scaled by the spline's length there
    float step = FPU_MUL_S(g.ldf(rail + 0x21C), g.ldf(rail + 0x270));
    const float scale = FPU_MUL_S(FPU_DIV_S(1.0f, g.ldf(rail + 0x234)), step);
    float t = FPU_ADD_S(g.ldf(rail + 0x230), FPU_MUL_S(scale, way));
    if (looping)
        t = wrap(t);
    t = clampHigh(clampLow(t));
    point(t, next);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(gap + o, FPU_SUB_S(g.ldf(next + o), g.ldf(here + o)));
    call(rdram, ctx, runtime, 0x24EAA0u, {gap});
    const float length = FPU_ADD_S(ctx->f[0], asFloat(0x33D6BF95u)); // + 1e-7
    bestError = FPU_ADD_S(FPU_SUB_S(distance, g.ldf(rail + 0x90)), asFloat(0x497423F0u)); // + 999999
    if (setCC(ctx, FPU_C_LT_S(bestError, 0.0f)))
        bestError = FPU_NEG_S(bestError);
    step = FPU_MUL_S(FPU_DIV_S(step, length), scale);
    float bestSquare = asFloat(0x4B18967Fu); // 9999999
    float best = g.ldf(rail + 0x230);
    step = FPU_MUL_S(step, 0.5f);
    t = FPU_ADD_S(best, FPU_MUL_S(step, way));

    // ten halving steps toward the place at distance +0x90
    bool seen = false;
    for (int i = 0; i < 10; ++i)
    {
        bool usable = true;
        if (looping)
            t = wrap(t);
        t = clampLow(clampHigh(t));
        const float u = clampHigh(clampLow(t));
        point(u, at);
        tangentAt(u, at, tangent);
        call(rdram, ctx, runtime, 0x24EA20u, {tangent, tangent});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(off + o, FPU_SUB_S(g.ldf(at + o), g.ldf(target + o)));
        call(rdram, ctx, runtime, 0x24EAA0u, {off});
        const float reach = ctx->f[0];
        float error = FPU_SUB_S(reach, g.ldf(rail + 0x90));
        if (setCC(ctx, FPU_C_LT_S(error, 0.0f)))
            error = FPU_NEG_S(error);
        const float across = dot3(off, tangent);
        if (g.ld32(rail + 0x258) != 0)
        {
            const uint32_t onBack = setCC(ctx, FPU_C_LT_S(across, 0.0f)) ? 1u : 0u;
            if ((onBack ^ g.ld32(rail + 0x104)) != 0)
                usable = false;
        }
        if (usable)
        {
            seen = true;
            if (setCC(ctx, FPU_C_LT_S(error, bestError)))
            {
                bestError = error;
                best = t;
            }
        }
        else if (!seen)
        {
            const float square = FPU_MUL_S(across, across);
            if (setCC(ctx, FPU_C_LT_S(square, bestSquare)))
            {
                bestSquare = square;
                best = t;
            }
        }
        float turn;
        if (usable)
        {
            // which way next, then half the step
            const bool back = setCC(ctx, FPU_C_LT_S(g.ldf(rail + 0x90), reach)) ? setCC(ctx, FPU_C_LT_S(across, 0.0f))
                                                                              : !setCC(ctx, FPU_C_LT_S(across, 0.0f));
            turn = back ? 1.0f : -1.0f;
            step = FPU_MUL_S(step, 0.5f);
        }
        else
            turn = g.ld32(rail + 0x104) == 0 ? 1.0f : -1.0f;
        t = FPU_ADD_S(t, FPU_MUL_S(step, turn));
    }

    // the place found, its point and tangent
    g.stf(rail + 0x230, best);
    const float place = clampHigh(clampLow(best));
    point(place, out);
    tangentAt(place, out, rail + 0xF8);
    call(rdram, ctx, runtime, 0x24EA20u, {rail + 0xF8, rail + 0xF8});
    retVoid(ctx);
}
