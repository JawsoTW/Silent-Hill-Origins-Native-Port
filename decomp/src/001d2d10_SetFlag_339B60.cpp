// 0x1D2D10 SetFlag_339B60(): the word at 0x339B60 = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2D10, SetFlag_339B60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339B60u, 1);
    ret(ctx, 1);
}
