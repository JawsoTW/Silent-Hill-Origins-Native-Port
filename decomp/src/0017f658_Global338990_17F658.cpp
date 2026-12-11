// 0x17F658 Global338990_17F658(): the word at 0x338990.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F658, Global338990_17F658, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338990u));
}
