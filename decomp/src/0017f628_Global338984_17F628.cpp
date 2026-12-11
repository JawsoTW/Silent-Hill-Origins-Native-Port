// 0x17F628 Global338984_17F628(): the word at 0x338984.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F628, Global338984_17F628, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338984u));
}
