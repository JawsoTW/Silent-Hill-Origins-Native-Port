// 0x1C85A0 StartFade270(obj): obj+0x284 = 0, +0x274 = 1, the float +0x288 = the one at 0x339914, +0x270 = 1; returns
// 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C85A0, StartFade270, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x284, 0);
    const float t1 = g.ldf(0x339914u);
    g.st32(obj + 0x274, 1);
    g.stf(obj + 0x288, t1);
    g.st32(obj + 0x270, 1);
    ctx->f[0] = t1;
    ret(ctx, 1);
}
