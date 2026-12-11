// 0x2768F0 ClearWordAtOffset(object, offset): zeroes the word at object + offset; returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2768F0, ClearWordAtOffset, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, reg64(ctx, 4));
    const uint32_t slot = reg(ctx, 2) + arg(ctx, 1);
    setReg(ctx, 5, slot);
    g.st32(slot, 0);
    return retVoid(ctx);
}
