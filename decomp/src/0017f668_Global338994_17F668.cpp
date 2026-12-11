// 0x17F668 Global338994_17F668(): the word at 0x338994.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F668, Global338994_17F668, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338994u));
}
