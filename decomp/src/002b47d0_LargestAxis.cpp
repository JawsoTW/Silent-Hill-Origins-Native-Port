// 0x2B47D0 LargestAxis (v): which of |x|, |y|, |z| is largest: 0 = x (|y| < |x| and |x| > |z|), 1 = y (|z| < |y|), else 2
// (ties go to the later axis); f0 = |z|
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2B47D0, LargestAxis, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0);
    const float ax = abs_s(g.ldf(v)), ay = abs_s(g.ldf(v + 4)), az = abs_s(g.ldf(v + 8));
    ctx->f[0] = az;
    uint32_t axis;
    if (lt_s(ay, ax))
        axis = le_s(ax, az) ? 2 : 0;
    else
        axis = lt_s(az, ay) ? 1 : 2;
    ret(ctx, axis);
}
