// 0x14F138 SetFieldA0AndRate(obj, value): obj+0xA0 = value, the float obj+0x138 = 0.01.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F138, SetFieldA0AndRate, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0xA0, value);
    g.stf(obj + 0x138, 0.01f);
    ctx->f[0] = 0.01f;
    retVoid(ctx);
}
