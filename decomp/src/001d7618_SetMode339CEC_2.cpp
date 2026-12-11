// 0x1D7618 SetMode339CEC_2(): the word at 0x339CEC = 2 (returns 2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D7618, SetMode339CEC_2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x339CECu, 2);
    ret(ctx, 2);
}
