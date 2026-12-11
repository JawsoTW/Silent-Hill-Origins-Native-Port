// 0x19F0B8 Global339084_19F0B8(): the word at 0x339084.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19F0B8, Global339084_19F0B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339084u));
}
