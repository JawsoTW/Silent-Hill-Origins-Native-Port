// 0x1D75F8 SetGlobal339CEC(): the word at 0x339CEC = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D75F8, SetGlobal339CEC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339CECu, 1);
    ret(ctx, 1);
}
