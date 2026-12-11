// 0x1D2C60 Global339B5C_1D2C60(): the word at 0x339B5C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2C60, Global339B5C_1D2C60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339B5Cu));
}
