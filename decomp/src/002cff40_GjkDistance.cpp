// 0x2CFF40 GjkDistance(shapes, extra, simplex, pointOut, planeOut, distOut; f12 limit, f13 scale): the GJK-style
// search for the separation of two shapes, with the simplex handled by the VU0 helpers 0x2D4F08 / 0x2D4EE8 (VU0
// vi1 / vi2 cleared first). Constants at gp-0x7DA4.. : tolerance = f13 * gp-0x7DA4, distance bound = tolerance *
// gp-0x7DA0 + 1 + limit; the search direction starts as (0.5, gp-0x7D9C, gp-0x7D98). simplex +0x18 = 0.
// Each round: d = 0x2CFDA0(simplex, dir, -1, shapes, extra) (the new support point lands in the simplex).
//   d above the limit: separated: *pointOut = dir, dir = the closest point 0x2D4F08 gives, *planeOut =
//     dir . pointOut + d * 0.5, *distOut = d; returns 2.
//   The best d so far times gp-0x7D94 above the bound, or (with bound and d above 0 and a repeat seen already, or
//     40 rounds gone) as converged: the same with 1.
//   Otherwise (after 4 rounds) a support point within gp-0x7D90 (sum of |differences|) of one of the last two counts
//   as a repeat (six of them: 0, as do 51 rounds); the point goes into the history slot (round & 1), 0x2D4EE8(out,
//   the simplex's first two points) gives the new direction (simplex +0x18 = 15 when it returns non-0) and the
//   bound becomes its length (0x2B4830(dir, dir)); the search goes on while +0x18 < 15 and the tolerance is below
//   the bound, else *distOut = -1 and 1.
// f0 is left as the game leaves it (0 or the last repeat distance on the 0 returns).
// 0x1E0-byte frame: history +0 / +0xC, dir +0x20, closest +0x30 / +0x70 (with work +0x60 / +0xA0), the helper's
// out +0xB0 and inputs +0xC0 / +0xD0, shapes +0xF0, ra +0x100, fp +0x110, s7..s0 +0x120..+0x190, f20..f26
// +0x1A0..+0x1D0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2CFF40, GjkDistance, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t extra64 = reg64(ctx, 5);
    const uint32_t simplex = reg(ctx, 6), pointOut = reg(ctx, 7), planeOut = reg(ctx, 8), distOut = reg(ctx, 9);
    const float limit = ctx->f[12];
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x1E0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x190, 0x180, 0x170, 0x160, 0x150, 0x140, 0x130, 0x120}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x110u, saved[16]);
    g.st64(sp + 0x118u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x100u, ra);
    float fs[7]; // f20..f26
    for (int i = 0; i < 7; ++i)
    {
        fs[i] = ctx->f[20 + i];
        g.stf(sp + 0x1A0u + i * 8u, fs[i]);
    }
    float f0 = 0.0f;
    const auto finish = [&](uint32_t result) {
        ctx->f[0] = f0;
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        for (int i = 0; i < 7; ++i)
            ctx->f[20 + i] = g.ldf(sp + 0x1A0u + i * 8u);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return ctx->f[0]; };
    const uint32_t dir = sp + 0x20u;
    const float tolerance = mul_s(ctx->f[13], g.ldf(gp - 0x7DA4u));
    float bound = add_s(add_s(mul_s(tolerance, g.ldf(gp - 0x7DA0u)), 1.0f), limit);
    g.st32(sp + 0xF0u, reg(ctx, 4));
    g.stf(dir + 4u, g.ldf(gp - 0x7D9Cu));
    g.stf(dir + 8u, g.ldf(gp - 0x7D98u));
    g.st32(simplex + 0x18u, 0);
    g.stf(dir, 0.5f);
    ctx->vi[2] = 0;
    ctx->vi[1] = 0;
    const auto giveUp = [&]() {
        f0 = -1.0f;
        g.stf(distOut, f0);
        finish(1);
    };
    if (!lt_s(tolerance, bound))
        return giveUp();
    const float growth = g.ldf(gp - 0x7D94u);
    // *pointOut = dir, dir = the closest point from 0x2D4F08(work, closest), the plane value and distance
    const auto report = [&](uint32_t work, uint32_t closest, float d, bool viaT) {
        if (viaT) // (copied through t0 / t1)
        {
            setReg64(ctx, 8, g.ld64(dir));
            setReg(ctx, 9, g.ld32(dir + 8u));
        }
        const uint32_t x = g.ld32(dir), y = g.ld32(dir + 4u), z = g.ld32(dir + 8u);
        g.st32(pointOut, x);
        g.st32(pointOut + 4u, y);
        g.st32(pointOut + 8u, z);
        setReg(ctx, 4, work);
        setReg(ctx, 5, closest);
        fn(0x2D4F08u);
        const float half = mul_s(d, 0.5f);
        const float nx = g.ldf(closest), ny = g.ldf(closest + 4u), nz = g.ldf(closest + 8u);
        const float px = g.ldf(pointOut), py = g.ldf(pointOut + 4u), pz = g.ldf(pointOut + 8u);
        g.stf(dir, nx);
        g.stf(dir + 4u, ny);
        g.stf(dir + 8u, nz);
        f0 = add_s(add_s(add_s(mul_s(nx, px), mul_s(ny, py)), mul_s(nz, pz)), half);
        g.stf(planeOut, f0);
        g.stf(distOut, d);
    };
    float best = 0.0f;
    uint32_t round = 1, repeats = 0;
    for (;;)
    {
        setReg(ctx, 7, g.ld32(sp + 0xF0u));
        setReg(ctx, 4, simplex);
        setReg(ctx, 5, dir);
        setReg(ctx, 6, 0xFFFFFFFFu);
        setReg64(ctx, 8, extra64);
        const float d = fn(0x2CFDA0u);
        if (lt_s(limit, d))
        {
            report(sp + 0x60u, sp + 0x30u, d, false);
            return finish(2);
        }
        if (lt_s(best, d))
            best = d;
        bool converged = lt_s(bound, mul_s(best, growth));
        if (!converged)
        {
            f0 = 0.0f;
            if (lt_s(0.0f, bound) && lt_s(0.0f, d))
            {
                if (repeats != 0)
                    converged = true;
                else
                {
                    converged = !(static_cast<int32_t>(round) < 0x29);
                    ++round;
                }
            }
            else
                ++round;
        }
        if (converged)
        {
            report(sp + 0xA0u, sp + 0x70u, d, true);
            return finish(1);
        }
        if (!(static_cast<int32_t>(round) < 0x33))
            return finish(0);
        bool repeat = false;
        if (!(static_cast<int32_t>(round) < 4))
        {
            const float eps = g.ldf(gp - 0x7D90u);
            const float x = g.ldf(simplex), y = g.ldf(simplex + 4u), z = g.ldf(simplex + 8u);
            const auto apart = [&](uint32_t h) {
                return add_s(add_s(abs_s(sub_s(x, g.ldf(h))), abs_s(sub_s(y, g.ldf(h + 4u)))),
                             abs_s(sub_s(z, g.ldf(h + 8u))));
            };
            f0 = apart(sp);
            repeat = lt_s(f0, eps);
            if (!repeat)
            {
                f0 = apart(sp + 0xCu);
                repeat = lt_s(f0, eps);
            }
        }
        if (repeat && !(static_cast<int32_t>(++repeats) < 6))
            return finish(0);
        // the point into the history slot, then the new direction
        const uint32_t slot = sp + (round & 1u) * 12u;
        float s[6];
        for (uint32_t k = 0; k < 6; ++k)
            s[k] = g.ldf(simplex + k * 4u);
        setReg64(ctx, 7, g.ld64(simplex));
        setReg(ctx, 8, g.ld32(simplex + 8u));
        g.st32(slot, g.ld32(simplex));
        g.st32(slot + 4u, g.ld32(simplex + 4u));
        g.st32(slot + 8u, reg(ctx, 8));
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.stf(sp + 0xC0u + k * 4u, s[k]);
            g.stf(sp + 0xD0u + k * 4u, s[3 + k]);
        }
        setReg(ctx, 4, sp + 0xB0u);
        setReg(ctx, 5, sp + 0xC0u);
        setReg(ctx, 6, sp + 0xD0u);
        call(rdram, ctx, runtime, 0x2D4EE8u);
        if (reg(ctx, 2) != 0)
            g.st32(simplex + 0x18u, 0xF);
        setReg(ctx, 6, 0xF);
        const float bx = g.ldf(sp + 0xB0u), by = g.ldf(sp + 0xB4u), bz = g.ldf(sp + 0xB8u);
        g.stf(dir, bx);
        g.stf(dir + 4u, by);
        g.stf(dir + 8u, bz);
        setReg(ctx, 4, dir);
        setReg(ctx, 5, dir);
        bound = fn(0x2B4830u);
        if (!(static_cast<int32_t>(g.ld32(simplex + 0x18u)) < 0xF) || !lt_s(tolerance, bound))
            return giveUp();
    }
}
