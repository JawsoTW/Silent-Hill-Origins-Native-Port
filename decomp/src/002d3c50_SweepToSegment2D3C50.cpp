// 0x2D3C50 SweepToSegment2D3C50 (closest, from, delta, start, end; f12 radius): sweeps a sphere of the radius from `from` along `delta` against the
// segment start-end. 0x2AA350 tests it against the infinite line through start along the normalised direction
// (0x2B4830); a hit (answer > 0) at fraction t = num / den (its two out floats) gives the hit point from + delta * t,
// whose projection onto the segment is clamped: before start it hands start, past the end end, to 0x2AA9B8 (the sweep
// against that end point, 2.0 when it misses, else its own num / den); inside, the projected point goes to `closest` and
// t is returned. Returns 2.0 in f0 for a miss, the last test's answer in v0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2D3C50, SweepToSegment2D3C50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t closest = arg(ctx, 0), from = arg(ctx, 1), delta = arg(ctx, 2), start = arg(ctx, 3), end = arg(ctx, 4);
    float *const f = ctx->f;
    const float radius = f[12];
    const Frame frame(ctx, 0xC0);
    const uint32_t frac = frame.at(0), dir = frame.at(0x10), hit = frame.at(0x20), rel = frame.at(0x30);
    const float dx = sub_s(g.ldf(end + 0), g.ldf(start + 0)), dy = sub_s(g.ldf(end + 4), g.ldf(start + 4)), dz = sub_s(g.ldf(end + 8), g.ldf(start + 8));
    g.stf(dir + 0, dx);
    g.stf(dir + 4, dy);
    g.stf(dir + 8, dz);
    const float lengthSq = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
    jal(rdram, ctx, runtime, 0x2B4830u, {dir, dir});
    f[12] = radius;
    jal(rdram, ctx, runtime, 0x2AA350u, {frac, from, delta, start, dir, 0, 0});
    if (static_cast<int64_t>(reg64(ctx, 2)) <= 0)
    {
        f[0] = 2.0f;
        retVoid(ctx);
        return;
    }
    const float t = div_s(g.ldf(frac + 0), g.ldf(frac + 4));
    const float hx = add_s(g.ldf(from + 0), mul_s(g.ldf(delta + 0), t));
    const float hy = add_s(g.ldf(from + 4), mul_s(g.ldf(delta + 4), t));
    const float hz = add_s(g.ldf(from + 8), mul_s(g.ldf(delta + 8), t));
    g.stf(hit + 0, hx);
    g.stf(hit + 4, hy);
    g.stf(hit + 8, hz);
    const float sx = g.ldf(start + 0);
    const float rx = sub_s(hx, sx), ry = sub_s(hy, g.ldf(start + 4)), rz = sub_s(hz, g.ldf(start + 8));
    g.stf(rel + 0, rx);
    g.stf(rel + 4, ry);
    g.stf(rel + 8, rz);
    const float ux = g.ldf(dir + 0), uy = g.ldf(dir + 4), uz = g.ldf(dir + 8);
    const float along = add_s(add_s(mul_s(rx, ux), mul_s(ry, uy)), mul_s(rz, uz));
    uint32_t point;
    if (lt_s(along, 0.0f))
        point = start;
    else if (lt_s(lengthSq, mul_s(along, along)))
        point = end;
    else
    {
        g.stf(closest + 0, add_s(sx, mul_s(ux, along)));
        g.stf(closest + 4, add_s(g.ldf(start + 4), mul_s(uy, along)));
        g.stf(closest + 8, add_s(g.ldf(start + 8), mul_s(uz, along)));
        f[0] = t;
        retVoid(ctx); // v0 is 0x2AA350's answer
        return;
    }
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(closest + k, g.ld8(point + k));
    f[12] = radius;
    jal(rdram, ctx, runtime, 0x2AA9B8u, {frac, from, delta, closest});
    if (static_cast<int64_t>(reg64(ctx, 2)) <= 0)
        f[0] = 2.0f;
    else
        f[0] = div_s(g.ldf(frac + 0), g.ldf(frac + 4));
    retVoid(ctx);
}
