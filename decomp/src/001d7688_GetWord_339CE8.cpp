// 0x1D7688 GetWord_339CE8(): the word at 0x339CE8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D7688, GetWord_339CE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339CE8u));
}
