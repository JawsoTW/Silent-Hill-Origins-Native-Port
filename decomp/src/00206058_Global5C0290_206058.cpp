// 0x206058 Global5C0290_206058(): the word at 0x5C0290.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206058, Global5C0290_206058, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x5C0290u));
}
