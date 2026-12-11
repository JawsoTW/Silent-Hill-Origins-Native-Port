// 0x2315D8 SetWord6B3564(value): stores value at 0x6B3564. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2315D8, SetWord6B3564, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B3564u, reg(ctx, 4));
    return ret(ctx, 1);
}
