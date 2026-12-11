// 0x17F600 Global338974_17F600(): the word at 0x338974.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F600, Global338974_17F600, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338974u));
}
