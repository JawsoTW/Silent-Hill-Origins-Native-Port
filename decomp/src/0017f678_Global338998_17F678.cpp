// 0x17F678 Global338998_17F678(): the word at 0x338998.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F678, Global338998_17F678, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x338998u));
}
