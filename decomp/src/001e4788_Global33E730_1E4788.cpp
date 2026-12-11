// 0x1E4788 Global33E730_1E4788(): the word at 0x33E730.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E4788, Global33E730_1E4788, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33E730u));
}
