// 0x3110D0 CylinderSupportPoint (obj, dir, out): the point of obj's cylinder (radius +0x44, half height +0x40) farthest along dir: (0, 0, +-h) when
// dir is nearly vertical (|z| > gp-0x7CA8); else the normalised (x, y) (0x2B4830) times the radius with z = +-h, or z = 0
// when |z| is within gp-0x7CA4 (then all three are scaled); returns out
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x3110D0, CylinderSupportPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), obj = arg(ctx, 0), dir = arg(ctx, 1), out = arg(ctx, 2), gp = reg(ctx, 28);
    const uint64_t out64 = reg64(ctx, 6);
    g.stu64(sp, g.ldu64(dir));
    g.st32(sp + 8, g.ld32(dir + 8));
    const float z = g.ldf(sp + 8);
    if (!le_s(abs_s(z), g.ldf(gp - 0x7CA8)))
    {
        g.st32(sp, 0);
        ctx->f[0] = g.ldf(sp);
        const float h = g.ldf(obj + 0x40);
        g.st32(sp + 4, 0);
        g.stf(sp + 8, h);
        if (lt_s(z, ctx->f[0]))
        {
            ctx->f[0] = neg_s(h);
            g.stf(sp + 8, ctx->f[0]);
        }
    }
    else if (lt_s(g.ldf(gp - 0x7CA4), abs_s(z)))
    {
        g.st32(sp + 8, 0);
        jal(rdram, ctx, runtime, 0x2B4830u, {sp, sp});
        const float r = g.ldf(obj + 0x44);
        const float x = mul_s(g.ldf(sp), r), y = mul_s(g.ldf(sp + 4), r);
        g.stf(sp, x);
        g.stf(sp + 4, y);
        const float h = g.ldf(obj + 0x40);
        ctx->f[0] = fbits(0);
        g.stf(sp + 8, h);
        if (lt_s(z, ctx->f[0]))
        {
            ctx->f[0] = neg_s(h);
            g.stf(sp + 8, ctx->f[0]);
        }
    }
    else
    {
        g.st32(sp + 8, 0);
        jal(rdram, ctx, runtime, 0x2B4830u, {sp, sp});
        ctx->f[0] = g.ldf(obj + 0x44);
        const float x = mul_s(g.ldf(sp), ctx->f[0]), y = mul_s(g.ldf(sp + 4), ctx->f[0]), w = mul_s(g.ldf(sp + 8), ctx->f[0]);
        g.stf(sp, x);
        g.stf(sp + 4, y);
        g.stf(sp + 8, w);
    }
    g.stu64(out, g.ldu64(sp));
    g.st32(out + 8, g.ld32(sp + 8));
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
