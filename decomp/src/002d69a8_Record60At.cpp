// 0x2D69A8 Record60At(table, i): the address of the i-th 0x60-byte record of the array at table->+0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D69A8, Record60At, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0)) + arg(ctx, 1) * 0x60u);
}
