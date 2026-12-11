// 0x10EF68 Global338300_10EF68(): the word at 0x338300.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10EF68, Global338300_10EF68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338300u));
}
