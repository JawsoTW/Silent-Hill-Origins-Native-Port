// 0x24ECA8 DecrementNestCount(x): counts one level down in 0x6B3F84 and returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24ECA8, DecrementNestCount, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(0x6B3F84u) - 1u;
    setReg(ctx, 3, count);
    g.st32(0x6B3F84u, count);
    setReg(ctx, 1, 0x6B0000u);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
