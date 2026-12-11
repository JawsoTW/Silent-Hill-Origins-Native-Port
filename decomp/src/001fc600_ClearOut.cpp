// 0x1FC600 ClearOut(a, out): *out = 0; returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC600, ClearOut, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 1), 0);
    ret(ctx, 0);
}
