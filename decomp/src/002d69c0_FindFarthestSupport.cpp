// 0x2D69C0 FindFarthestSupport (list, dir, out): for each shape of the list (+0 array of 0x60-byte entries, count +4) asks 0x2A9890(shape, shape,
// dir, &tmp) for its support point; the one reaching farthest along dir (its dot product plus the shape's radius +0x4C,
// starting from the floor at 0x6B3B80) goes to out, pushed out by the radius; returns out, or 0 when none beat the floor
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2D69C0, FindFarthestSupport, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t list = arg(ctx, 0), dir = arg(ctx, 1), out = arg(ctx, 2);
    const uint64_t dir64 = reg64(ctx, 5), out64 = reg64(ctx, 6);
    const uint32_t tmp = frame.at(0);
    float best = g.ldf(0x6B3B80u);
    for (uint32_t i = 0, off = 0; i < g.ld32(list + 4); i++, off += 0x60)
    {
        const uint32_t shape = g.ld32(list) + off;
        setReg(ctx, 4, shape);
        setReg(ctx, 5, shape);
        setReg64(ctx, 6, dir64);
        setReg(ctx, 7, tmp);
        jal(rdram, ctx, runtime, 0x2A9890u);
        const uint32_t p = static_cast<uint32_t>(reg64(ctx, 2));
        if (reg64(ctx, 2) == 0)
            continue;
        const float dx = g.ldf(dir), px = g.ldf(p);
        const float r = g.ldf(off + g.ld32(list) + 0x4C);
        const float reach = add_s(add_s(add_s(mul_s(dx, px), mul_s(g.ldf(dir + 4), g.ldf(p + 4))), mul_s(g.ldf(dir + 8), g.ldf(p + 8))), r);
        if (lt_s(best, reach))
        {
            best = reach;
            g.stf(out, add_s(px, mul_s(dx, r)));
            g.stf(out + 4, add_s(g.ldf(p + 4), mul_s(g.ldf(dir + 4), r)));
            ctx->f[0] = add_s(g.ldf(p + 8), mul_s(g.ldf(dir + 8), r));
            g.stf(out + 8, ctx->f[0]);
        }
    }
    ctx->f[0] = g.ldf(0x6B3B80u);
    if (lt_s(ctx->f[0], best))
        setReg64(ctx, 2, out64);
    else
        setReg(ctx, 2, 0);
    retVoid(ctx);
}
