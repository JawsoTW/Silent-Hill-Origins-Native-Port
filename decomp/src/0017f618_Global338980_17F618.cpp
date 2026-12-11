// 0x17F618 Global338980_17F618(): the word at 0x338980.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F618, Global338980_17F618, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338980u));
}
