// 0x1F4388 SetRange15To34(obj): float obj+0x18 = 15.0, float obj+0x1C = 34.0 (15.0 is left in f0, 34.0 in f1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4388, SetRange15To34, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = asFloat(0x41700000u); // 15.0
    ctx->f[1] = asFloat(0x42080000u); // 34.0
    stf(rdram, obj + 0x18u, ctx->f[0]);
    stf(rdram, obj + 0x1Cu, ctx->f[1]);
    retVoid(ctx);
}
