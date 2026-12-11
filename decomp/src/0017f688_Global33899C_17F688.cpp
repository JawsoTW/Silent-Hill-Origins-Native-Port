// 0x17F688 Global33899C_17F688(): the word at 0x33899C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F688, Global33899C_17F688, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33899Cu));
}
