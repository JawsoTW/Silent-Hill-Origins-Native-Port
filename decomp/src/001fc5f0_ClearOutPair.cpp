// 0x1FC5F0 ClearOutPair(a, b, outA, outB): *outA = 0, *outB = 0; returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC5F0, ClearOutPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 2), 0);
    st32(rdram, arg(ctx, 3), 0);
    ret(ctx, 0);
}
