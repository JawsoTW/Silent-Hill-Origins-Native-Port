// 0x2A8ED0 SweepSphereHit (shape, from, to, hit): hit->+0 = shape; sweeps the shape's sphere (radius +0x4C) centred at from along
// to - from against the origin with IntersectRaySphere (0x2AA9B8); on a hit: +0x1C = the fraction t, +4 the point, +0x10
// the normal (point / radius when outside, else normalised by 0x2B4830); returns 1, else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8ED0, SweepSphereHit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t shape = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    g.st32(hit, shape);
    const uint32_t d = frame.at(0), res = frame.at(0x10), origin = frame.at(0x20);
    const float tx = g.ldf(to), tz = g.ldf(to + 8), fx = g.ldf(from), ty = g.ldf(to + 4), fy = g.ldf(from + 4);
    const float dx = sub_s(tx, fx);
    const float fz = g.ldf(from + 8);
    const float dy = sub_s(ty, fy), dz = sub_s(tz, fz);
    g.stf(d, dx);
    g.stf(d + 4, dy);
    g.stf(d + 8, dz);
    const float r = g.ldf(shape + 0x4C);
    g.st32(origin + 8, 0);
    g.st32(origin + 4, 0);
    g.st32(origin, 0);
    setReg(ctx, 4, res);
    setReg(ctx, 6, d);
    setReg(ctx, 7, origin);
    ctx->f[12] = r;
    jal(rdram, ctx, runtime, 0x2AA9B8u);
    const float near = g.ldf(res);
    if (static_cast<int32_t>(static_cast<uint32_t>(reg64(ctx, 2))) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    const float t = div_s(near, g.ldf(res + 4));
    g.stf(hit + 0x1C, t);
    const float ex = mul_s(g.ldf(d), t);
    const float px = add_s(g.ldf(from), ex);
    const float ey = mul_s(g.ldf(d + 4), t), ez = mul_s(g.ldf(d + 8), t);
    g.stf(hit + 4, px);
    const float py = add_s(g.ldf(from + 4), ey);
    g.stf(hit + 8, py);
    const float pz = add_s(g.ldf(from + 8), ez);
    g.stf(hit + 0xC, pz);
    const float nx = sub_s(px, g.ldf(origin)), ny = sub_s(py, g.ldf(origin + 4)), nz = sub_s(pz, g.ldf(origin + 8));
    g.stf(hit + 0x10, nx);
    g.stf(hit + 0x14, ny);
    g.stf(hit + 0x18, nz);
    if (lt_s(0.0f, near))
    {
        const float k = div_s(fbits(0x3F800000u), r);
        g.stf(hit + 0x18, mul_s(nz, k));
        g.stf(hit + 0x10, mul_s(nx, k));
        ctx->f[0] = mul_s(ny, k);
        g.stf(hit + 0x14, ctx->f[0]);
    }
    else
    {
        setReg(ctx, 4, hit + 0x10);
        setReg(ctx, 5, hit + 0x10);
        jal(rdram, ctx, runtime, 0x2B4830u);
    }
    ret(ctx, 1);
}
