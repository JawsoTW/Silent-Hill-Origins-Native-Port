// 0x2B4250 BoxesOverlap (a, b): 1 when boxes a and b (max corner +0, min corner +0x10) overlap on all three axes (c.le.s, edges
// touching count), or when a and b are the same box; else 0. f0 = the last field read
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2B4250, BoxesOverlap, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    if (reg64(ctx, 4) == reg64(ctx, 5))
    {
        ret(ctx, 1);
        return;
    }
    for (uint32_t axis = 0; axis < 0xC; axis += 4)
    {
        ctx->f[0] = g.ldf(b + axis);
        if (!le_s(g.ldf(a + 0x10 + axis), ctx->f[0]))
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = g.ldf(a + axis);
        if (!le_s(g.ldf(b + 0x10 + axis), ctx->f[0]))
        {
            ret(ctx, 0);
            return;
        }
    }
    ret(ctx, 1);
}
