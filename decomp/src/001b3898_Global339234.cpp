// 0x1B3898 Global339234(): the word at 0x339234. (11 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B3898, Global339234, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339234u));
}
