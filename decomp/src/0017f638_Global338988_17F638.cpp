// 0x17F638 Global338988_17F638(): the word at 0x338988.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F638, Global338988_17F638, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338988u));
}
