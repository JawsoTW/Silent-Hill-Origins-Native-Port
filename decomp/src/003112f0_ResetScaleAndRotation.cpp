// 0x3112F0 ResetScaleAndRotation (-, scale, offset): scale = (1, 1, 1) followed by a unit quaternion (0, 0, 0, 1) at +0xC; offset = (0, 0, 0);
// returns scale + 0xC
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x3112F0, ResetScaleAndRotation, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t scale = arg(ctx, 1), offset = arg(ctx, 2), quat = scale + 0xC;
    const float one = fbits(0x3F800000u);
    g.stf(scale, one);
    g.stf(scale + 4, one);
    g.stf(scale + 8, one);
    g.stf(offset, 0.0f);
    g.stf(offset + 8, 0.0f);
    g.stf(offset + 4, 0.0f);
    g.stf(quat + 4, 0.0f);
    g.stf(quat + 8, 0.0f);
    g.stf(scale + 0x18, one);
    g.stf(scale + 0xC, 0.0f);
    ctx->f[0] = 0.0f;
    ret(ctx, quat);
}
