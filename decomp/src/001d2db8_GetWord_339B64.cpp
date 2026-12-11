// 0x1D2DB8 GetWord_339B64(): the word at 0x339B64.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2DB8, GetWord_339B64, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339B64u));
}
