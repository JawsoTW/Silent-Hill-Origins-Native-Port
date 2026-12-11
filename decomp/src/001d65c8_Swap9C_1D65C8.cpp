// 0x1D65C8 Swap9C_1D65C8(obj, value): obj+0x9C = value; returns the old value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D65C8, Swap9C_1D65C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t old = g.ld32(obj + 0x9Cu);
    g.st32(obj + 0x9Cu, arg(ctx, 1));
    ret(ctx, old);
}
