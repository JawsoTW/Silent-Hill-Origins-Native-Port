// 0x2D6B50 InitScaleAndClear (unused, t, v): t = {1, 1, 1, 0 (as a word), 0, 0, 1} (scale, offset, last 1.0 at +0x18), then
// v = {t->+0xC, ...} three times (x, z, y order); f0 = that value (0), v0 untouched
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2D6B50, InitScaleAndClear, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = arg(ctx, 1), v = arg(ctx, 2);
    const float one = fbits(0x3F800000u);
    g.stf(t + 0, one);
    g.stf(t + 4, one);
    g.stf(t + 8, one);
    g.st32(t + 0xC, 0);
    g.stf(t + 0x18, one);
    g.st32(t + 0x10, 0);
    g.st32(t + 0x14, 0);
    const float z = g.ldf(t + 0xC);
    g.stf(v + 0, z);
    ctx->f[0] = z;
    g.stf(v + 8, z);
    g.stf(v + 4, z);
    retVoid(ctx);
}
