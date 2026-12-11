// 0x2A8D68 SetupCapsulePlane (obj, -, dir, out): out+0x50 = out+0x10; with dir.z under 0.5 and over -0.5 (and obj's radius +0x40 over 0):
// kind 2 (+0x54), +0x10 = (0, 0, -r), +0x20 = (0, 0, r), out = dir.xy scaled to unit length with z 0; otherwise kind 1,
// +0x10 = (0, 0, -r) (or (0, 0, r) when dir.z >= 0.5) and out = dir; then out.w = dot(+0x50 vector, out); returns out
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8D68, SetupCapsulePlane, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), dir = arg(ctx, 2), out = arg(ctx, 3);
    const uint64_t out64 = reg64(ctx, 7);
    const uint32_t v = out + 0x10;
    const float z = g.ldf(dir + 8);
    g.st32(out + 0x50, v);
    const float r = g.ldf(obj + 0x40);
    bool copy = true;
    if (lt_s(z, fbits(0x3F000000u)))
    {
        g.st32(out + 0x10, 0);
        g.st32(v + 4, 0);
        g.stf(v + 8, neg_s(r));
        if (lt_s(fbits(0xBF000000u), z))
        {
            const float zero = g.ldf(v + 4);
            if (lt_s(zero, r))
            {
                g.stf(v + 0x18, r);
                g.st16(out + 0x54, 2);
                g.stf(v + 0x10, zero);
                g.stf(v + 0x14, zero);
                const float inv = rsqrt_s(fbits(0x3F800000u), sub_s(fbits(0x3F800000u), mul_s(z, z)));
                g.stf(out, mul_s(inv, g.ldf(dir)));
                g.stf(out + 8, zero);
                g.stf(out + 4, mul_s(inv, g.ldf(dir + 4)));
                copy = false;
            }
        }
        if (copy)
            g.st16(out + 0x54, 1);
    }
    else
    {
        g.st32(out + 0x10, 0);
        g.stf(v + 8, r);
        g.st16(out + 0x54, 1);
        g.st32(v + 4, 0);
    }
    if (copy)
    {
        g.stu64(out, g.ldu64(dir));
        g.st32(out + 8, g.ld32(dir + 8));
    }
    const uint32_t w = g.ld32(out + 0x50);
    ctx->f[0] = add_s(add_s(mul_s(g.ldf(w), g.ldf(out)), mul_s(g.ldf(w + 4), g.ldf(out + 4))), mul_s(g.ldf(w + 8), g.ldf(out + 8)));
    g.stf(out + 0xC, ctx->f[0]);
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
