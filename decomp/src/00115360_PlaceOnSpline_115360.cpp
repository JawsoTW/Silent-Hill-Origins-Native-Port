// 0x115360 PlaceOnSpline_115360(cam, from, target, side): places the spline camera: walks its spline (+0x22C) from t
// = 0
// to 1 in steps of 1 / ((segments + 1) * 15) (ModeOffset_2860B8 (0x2860B8), the count also kept at +0x108), taking
// the
// point (0x2859C0, kind 0xA) whose distance to target (Vec3Length_24EAA0 (0x24EAA0)) is closest to the distance at
// +0x90;
// points behind the target as seen from "from" (with side = 0), or (with a side) points on the far side of where the
// spline
// runs, count 100 worse. The path length walked is added up at +0x234 and the best t kept at +0x230. Then two updates
// (0x116A10 on +0xD4, +0x1F4) run with +0x21C at 4x and 2x (+0x258 held at 0 meanwhile), and +0x104 tells whether the
// point at +0x210 is ahead of the camera's point along +0xF8. Returns that (and f0 = +0x100).PS2RECOMP-QUIRK: the
// compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x115360, PlaceOnSpline_115360, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), from = arg(ctx, 1), target = arg(ctx, 2), side = arg(ctx, 3);
    const Frame frame(ctx, 0x120);
    const uint32_t dir = frame.at(0), prev = frame.at(0x10), point = frame.at(0x20), tangent = frame.at(0x30);
    const uint32_t delta = frame.at(0x40), unit = frame.at(0x50), along = frame.at(0x60);
    const int32_t segments = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2860B8u, {g.ld32(cam + 0x22C)}));
    g.st32(cam + 0x108, static_cast<uint32_t>(segments));
    const float steps = FPU_MUL_S(FPU_ADD_S(FPU_CVT_S_W(segments), 1.0f), 15.0f);
    if (steps == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float step = FPU_DIV_S(1.0f, steps);
    // the way from "from" to the target, and the plane through the target across it
    g.stf(dir + 0, FPU_SUB_S(g.ldf(from + 0), g.ldf(target + 0)));
    g.stf(dir + 4, FPU_SUB_S(g.ldf(from + 4), g.ldf(target + 4)));
    g.stf(dir + 8, FPU_SUB_S(g.ldf(from + 8), g.ldf(target + 8)));
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const float tx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(target + 0));
    const float ty = FPU_MUL_S(g.ldf(dir + 4), g.ldf(target + 4));
    const float tz = FPU_MUL_S(g.ldf(dir + 8), g.ldf(target + 8));
    g.stf(cam + 0x234, 0.0f);
    g.stf(prev + 8, 0.0f);
    g.stf(prev + 4, 0.0f);
    g.stf(prev + 0, 0.0f);
    const float planeD = FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(tx, ty), tz));
    const float kNudge = asFloat(0x3A83126Fu), kWorse = 100.0f;
    float best = asFloat(0x47C34F80u), bestT = 0.0f;
    const uint32_t spline = cam + 0x22C;
    float t = 0.0f;
    do
    {
        float at = t;
        if (setCC(ctx, FPU_C_LT_S(t, 0.0f)))
            at = 0.0f;
        if (setCC(ctx, FPU_C_LT_S(1.0f, at)))
            at = 1.0f;
        ctx->f[12] = at;
        call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(spline), 0xA, point, 0});
        // which way the spline runs here
        if (setCC(ctx, FPU_C_LT_S(at, asFloat(0x3F666666u))))
        {
            ctx->f[12] = FPU_ADD_S(at, kNudge);
            call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(spline), 0xA, tangent, 0});
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tangent + o, FPU_SUB_S(g.ldf(tangent + o), g.ldf(point + o)));
        }
        else
        {
            ctx->f[12] = FPU_SUB_S(at, kNudge);
            call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(spline), 0xA, tangent, 0});
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(tangent + o, FPU_SUB_S(g.ldf(point + o), g.ldf(tangent + o)));
        }
        call(rdram, ctx, runtime, 0x24EA20u, {tangent, tangent});
        if (setCC(ctx, FPU_C_LT_S(0.0f, t)))
        {
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(delta + o, FPU_SUB_S(g.ldf(point + o), g.ldf(prev + o)));
            call(rdram, ctx, runtime, 0x24EAA0u, {delta});
            g.stf(cam + 0x234, FPU_ADD_S(g.ldf(cam + 0x234), ctx->f[0]));
        }
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(prev + o, g.ld32(point + o));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(delta + o, FPU_SUB_S(g.ldf(point + o), g.ldf(target + o)));
        call(rdram, ctx, runtime, 0x24EAA0u, {delta});
        float miss = FPU_SUB_S(ctx->f[0], g.ldf(cam + 0x90));
        if (setCC(ctx, FPU_C_LT_S(miss, 0.0f)))
            miss = FPU_NEG_S(miss);
        bool wrongSide;
        if (side == 0)
        {
            // behind the target, seen from "from"
            const float px = FPU_MUL_S(g.ldf(dir + 0), g.ldf(point + 0));
            const float py = FPU_MUL_S(g.ldf(dir + 4), g.ldf(point + 4));
            const float pz = FPU_MUL_S(g.ldf(dir + 8), g.ldf(point + 8));
            wrongSide = setCC(ctx, FPU_C_LT_S(FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(px, py), pz), planeD), 0.0f));
        }
        else
        {
            // the spline's direction turned toward the side; the target on its far side
            call(rdram, ctx, runtime, 0x24EA20u, {unit, delta});
            const float kx = g.ldf(tangent + 0), ky = g.ldf(tangent + 4), kz = g.ldf(tangent + 8);
            const float sx = FPU_MUL_S(g.ldf(side + 0), kx), sy = FPU_MUL_S(g.ldf(side + 4), ky);
            const float sz = FPU_MUL_S(g.ldf(side + 8), kz);
            if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(FPU_ADD_S(sx, sy), sz))))
            {
                for (uint32_t o = 0; o < 12; o += 4)
                    g.st32(along + o, g.ld32(tangent + o));
            }
            else
            {
                g.stf(along + 0, FPU_NEG_S(kx));
                g.stf(along + 4, FPU_NEG_S(ky));
                g.stf(along + 8, FPU_NEG_S(kz));
            }
            const float ax = FPU_MUL_S(g.ldf(delta + 0), g.ldf(along + 0));
            const float ay = FPU_MUL_S(g.ldf(delta + 4), g.ldf(along + 4));
            const float az = FPU_MUL_S(g.ldf(delta + 8), g.ldf(along + 8));
            wrongSide = setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(FPU_ADD_S(ax, ay), az)));
        }
        if (wrongSide)
            miss = FPU_ADD_S(miss, kWorse);
        if (setCC(ctx, FPU_C_LT_S(miss, best)))
        {
            best = miss;
            bestT = t;
        }
        t = FPU_ADD_S(t, step);
    } while (setCC(ctx, FPU_C_LT_S(t, 1.0f)));
    // two updates at 4x and 2x the rate, with +0x258 held at 0
    const float rate = g.ldf(cam + 0x21C);
    const uint32_t held = g.ld32(cam + 0x258);
    g.stf(cam + 0x230, bestT);
    g.st32(cam + 0x258, 0);
    g.stf(cam + 0x21C, FPU_MUL_S(rate, 4.0f));
    call(rdram, ctx, runtime, 0x116A10u, {cam, cam + 0xD4, cam + 0x1F4});
    g.stf(cam + 0x21C, FPU_ADD_S(rate, rate));
    call(rdram, ctx, runtime, 0x116A10u, {cam, cam + 0xD4, cam + 0x1F4});
    g.stf(cam + 0x21C, rate);
    // is the point at +0x210 ahead along +0xF8?
    float at = g.ldf(cam + 0x230);
    if (setCC(ctx, FPU_C_LT_S(at, 0.0f)))
        at = 0.0f;
    if (setCC(ctx, FPU_C_LT_S(1.0f, at)))
        at = 1.0f;
    ctx->f[12] = at;
    call(rdram, ctx, runtime, 0x2859C0u, {g.ld32(cam + 0x22C), 0xA, point, 0});
    const float dx = FPU_SUB_S(g.ldf(cam + 0x210), g.ldf(point + 0));
    const float dy = FPU_SUB_S(g.ldf(cam + 0x214), g.ldf(point + 4));
    const float dz = FPU_SUB_S(g.ldf(cam + 0x218), g.ldf(point + 8));
    g.stf(delta + 0, dx);
    g.stf(delta + 4, dy);
    g.stf(delta + 8, dz);
    const float fx = FPU_MUL_S(dx, g.ldf(cam + 0xF8)), fy = FPU_MUL_S(dy, g.ldf(cam + 0xFC));
    const float fz = FPU_MUL_S(dz, g.ldf(cam + 0x100));
    const uint32_t ahead = setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(FPU_ADD_S(fx, fy), fz))) ? 1u : 0u;
    g.st32(cam + 0x258, held);
    g.st32(cam + 0x104, ahead);
    ctx->f[0] = g.ldf(cam + 0x100); // f0: left
    ret(ctx, ahead);
}
