// 0x254420 HasData6CB(obj): 8 when obj+0x6C is set and its +0x2C is not 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254420, HasData6CB, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x6Cu);
    setReg(ctx, 2, p);
    if (p == 0)
        return ret(ctx, 0);
    const uint32_t v = g.ld32(p + 0x2Cu);
    setReg(ctx, 3, v);
    ret(ctx, v != 0 ? 8u : 0u);
}
