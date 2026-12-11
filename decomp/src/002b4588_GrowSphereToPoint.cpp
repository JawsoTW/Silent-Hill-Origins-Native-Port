// 0x2B4588 GrowSphereToPoint (out, sphere, point): when point lies outside sphere (center +0, radius +0xC; distance from 0x24EAA0), out
// becomes the smallest sphere holding both (center moved toward point by (d - r) / 2d of the offset, radius (d + r) / 2);
// otherwise out = sphere
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B4588, GrowSphereToPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t out = arg(ctx, 0), sphere = arg(ctx, 1), point = arg(ctx, 2);
    const uint64_t out64 = reg64(ctx, 4), sphere64 = reg64(ctx, 5);
    const uint32_t d = frame.at(0);
    const float px = g.ldf(point), pz = g.ldf(point + 8), py = g.ldf(point + 4);
    g.stf(d, sub_s(px, g.ldf(sphere)));
    g.stf(d + 4, sub_s(py, g.ldf(sphere + 4)));
    g.stf(d + 8, sub_s(pz, g.ldf(sphere + 8)));
    setReg(ctx, 4, d);
    jal(rdram, ctx, runtime, 0x24EAA0u);
    const float len = ctx->f[0];
    ctx->f[0] = g.ldf(sphere + 0xC);
    if (lt_s(ctx->f[0], len))
    {
        const float twice = add_s(len, len);
        const float dx = g.ldf(d), dy = g.ldf(d + 4), dz = g.ldf(d + 8);
        float c = g.ldf(sphere);
        g.stf(out, add_s(c, mul_s(dx, div_s(sub_s(len, ctx->f[0]), twice))));
        float r = g.ldf(sphere + 0xC);
        c = g.ldf(sphere + 4);
        g.stf(out + 4, add_s(c, mul_s(dy, div_s(sub_s(len, r), twice))));
        r = g.ldf(sphere + 0xC);
        c = g.ldf(sphere + 8);
        g.stf(out + 8, add_s(c, mul_s(dz, div_s(sub_s(len, r), twice))));
        r = g.ldf(sphere + 0xC);
        ctx->f[0] = mul_s(add_s(len, r), fbits(0x3F000000u));
        g.stf(out + 0xC, ctx->f[0]);
    }
    else if (out64 != sphere64)
    {
        const uint64_t lo = g.ldu64(sphere), hi = g.ldu64(sphere + 8);
        g.stu64(out, lo);
        g.stu64(out + 8, hi);
        setReg64(ctx, 2, lo);
    }
    retVoid(ctx);
}
