// 0x247850 Global5C1198_247850(): the word at 0x5C1198.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x247850, Global5C1198_247850, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x5C1198u));
}
