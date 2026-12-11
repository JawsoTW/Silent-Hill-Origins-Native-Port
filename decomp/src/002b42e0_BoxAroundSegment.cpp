// 0x2B42E0 BoxAroundSegment (box, p, q, r f12): the box around points p and q grown by r: per axis min (+0x10) = the smaller - r and
// max (+0) = the other one (read again after the min is stored) + r. f0 = the max z
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2B42E0, BoxAroundSegment, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const float r = farg(ctx, 0);
    for (uint32_t axis = 0; axis < 0xC; axis += 4)
    {
        const float a = g.ldf(p + axis), b = g.ldf(q + axis);
        const bool pFirst = lt_s(a, b);
        g.stf(box + 0x10 + axis, sub_s(pFirst ? a : b, r));
        ctx->f[0] = add_s(g.ldf((pFirst ? q : p) + axis), r);
        g.stf(box + axis, ctx->f[0]);
    }
    retVoid(ctx);
}
