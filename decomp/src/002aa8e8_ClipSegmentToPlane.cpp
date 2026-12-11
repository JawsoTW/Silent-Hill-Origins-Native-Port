// 0x2AA8E8 ClipSegmentToPlane (out, p, q, normal, d f12): side = dot(p, normal) - d. Returns 1 if p is on or behind the plane
// (side <= 0), else 0, when out is 0 (f0 = dot(p, normal)). With out: behind -> out = {0, 1.0}, returns 1 (f0 = 1.0);
// in front -> out = {side, e = -dot(q, normal)}, returns 1 if !(e < side), 0 if !(e < 0), else -1 (f0 = e)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AA8E8, ClipSegmentToPlane, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2), normal = arg(ctx, 3);
    const float zero = fbits(0u);
    const float dotP = add_s(add_s(mul_s(g.ldf(p), g.ldf(normal)), mul_s(g.ldf(p + 4), g.ldf(normal + 4))), mul_s(g.ldf(p + 8), g.ldf(normal + 8)));
    const float side = sub_s(dotP, farg(ctx, 0));
    const bool behind = le_s(side, zero);
    ctx->f[0] = dotP;
    if (out == 0)
    {
        ret(ctx, behind ? 1u : 0u);
        return;
    }
    if (behind)
    {
        g.stf(out, zero);
        ctx->f[0] = fbits(0x3F800000u);
        g.stf(out + 4, ctx->f[0]);
        ret(ctx, 1);
        return;
    }
    g.stf(out, side);
    const float e = neg_s(add_s(add_s(mul_s(g.ldf(q), g.ldf(normal)), mul_s(g.ldf(q + 4), g.ldf(normal + 4))), mul_s(g.ldf(q + 8), g.ldf(normal + 8))));
    g.stf(out + 4, e);
    ctx->f[0] = e;
    if (!lt_s(e, side))
        ret(ctx, 1);
    else if (!lt_s(e, zero))
        ret(ctx, 0);
    else
        ret(ctx, static_cast<uint32_t>(-1));
}
