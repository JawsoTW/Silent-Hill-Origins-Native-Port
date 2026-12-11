// 0x2EDC50 ResetFader (fader): count +4 = 1, scale +0x10 = 1.0, the rest (+0 +8 +0xC +0x14) 0; returns 1 (f0 = 1.0)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2EDC50, ResetFader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fader = arg(ctx, 0);
    const float one = fbits(0x3F800000u);
    g.st32(fader + 0x14, 0);
    g.st32(fader + 0x04, 1);
    g.stf(fader + 0x10, one);
    g.st32(fader + 0x00, 0);
    g.st32(fader + 0x08, 0);
    g.st32(fader + 0x0C, 0);
    ctx->f[0] = one;
    ret(ctx, 1);
}
