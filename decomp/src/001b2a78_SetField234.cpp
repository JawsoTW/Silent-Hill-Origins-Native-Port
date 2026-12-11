// 0x1B2A78 SetField234(obj, value): obj+0x234 = value; the float +0x230 = 1.0 when value is set (also left in f0),
// else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2A78, SetField234, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x234, arg(ctx, 1));
    if (reg64(ctx, 5) == 0)
    {
        g.st32(obj + 0x230, 0);
        return retVoid(ctx);
    }
    ctx->f[0] = 1.0f;
    g.stf(obj + 0x230, 1.0f);
    retVoid(ctx);
}
