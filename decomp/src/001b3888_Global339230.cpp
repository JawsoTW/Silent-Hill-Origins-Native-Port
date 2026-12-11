// 0x1B3888 Global339230(): the word at 0x339230. (7 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B3888, Global339230, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339230u));
}
