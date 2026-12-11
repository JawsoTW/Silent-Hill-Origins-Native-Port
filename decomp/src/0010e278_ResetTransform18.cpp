// 0x10E278 ResetTransform18(obj): obj = {0, 0, 0.0, 0.0, 0.0, 1.0} (words +0, +4; floats +8..+0x14).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10E278, ResetTransform18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 8, 0.0f);
    g.stf(obj + 0x14, 1.0f);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.stf(obj + 0x10, 0.0f);
    g.stf(obj + 0xC, 0.0f);
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
