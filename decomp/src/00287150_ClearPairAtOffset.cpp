// 0x287150 ClearPairAtOffset(object, offset): zeroes the two words at object + offset; returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x287150, ClearPairAtOffset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t pair = reg(ctx, 2) + arg(ctx, 1);
    setReg(ctx, 5, pair);
    g.st32(pair + 4u, 0);
    g.st32(pair, 0);
    return retVoid(ctx);
}
