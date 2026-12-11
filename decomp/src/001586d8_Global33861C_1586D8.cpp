// 0x1586D8 Global33861C_1586D8(): the word at 0x33861C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1586D8, Global33861C_1586D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33861Cu));
}
