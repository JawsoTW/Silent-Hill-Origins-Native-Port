// 0x249FE8 DecrementCount6B3F54_249FE8(x): the counter word at 0x6B3F54 - 1; returns x unchanged (all 64 bits).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249FE8, DecrementCount6B3F54_249FE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B3F54u, g.ld32(0x6B3F54u) - 1u);
    setReg64(ctx, 2, reg64(ctx, 4));
    ctx->pc = reg(ctx, 31);
}
