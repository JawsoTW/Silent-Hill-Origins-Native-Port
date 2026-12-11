// 0x1C26C0 SyncParts_1C26C0(obj): +0x20 = 0; +0x268 = the first word of the part at +0x264 (0 without one); the
// floats at +0x2D8 / +0x2DC go to +4 of the objects at +0x2B4 / +0x2B8. v0 is left as the +0x2B8 object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C26C0, SyncParts_1C26C0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t part = g.ld32(obj + 0x264u);
    g.st32(obj + 0x20u, 0);
    if (part != 0)
        g.st32(obj + 0x268u, g.ld32(part));
    else
        g.st32(obj + 0x268u, 0);
    const uint32_t first = g.ld32(obj + 0x2B4u);
    ctx->f[0] = g.ldf(obj + 0x2D8u);
    g.stf(first + 4u, ctx->f[0]);
    ctx->f[1] = g.ldf(obj + 0x2DCu);
    const uint32_t second = g.ld32(obj + 0x2B8u);
    g.stf(second + 4u, ctx->f[1]);
    ret(ctx, second);
}
