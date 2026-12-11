// 0x311508 GetHeightWeights (unused, v, &above, &below): above = the float at 0x6B3DFC when v.z > the limit at gp-0x7C9C, else 0;
// below = the float at 0x6B3E00 when v.z < the limit at gp-0x7C98, else 0; returns 1, f0 = below
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x311508, GetHeightWeights, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 1);
    const uint32_t gp = reg(ctx, 28);
    const float high = g.ldf(gp - 0x7C9C);
    g.stf(arg(ctx, 2), lt_s(high, g.ldf(v + 8)) ? g.ldf(0x6B3DFCu) : 0.0f);
    const float low = g.ldf(gp - 0x7C98);
    ctx->f[0] = lt_s(g.ldf(v + 8), low) ? g.ldf(0x6B3E00u) : 0.0f;
    g.stf(arg(ctx, 3), ctx->f[0]);
    ret(ctx, 1);
}
