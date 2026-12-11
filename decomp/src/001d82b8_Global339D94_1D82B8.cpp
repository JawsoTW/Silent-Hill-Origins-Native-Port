// 0x1D82B8 Global339D94_1D82B8(): the word at 0x339D94.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D82B8, Global339D94_1D82B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339D94u));
}
