// 0x107C30 SetField14(obj, value): the word at +0x14 = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107C30, SetField14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x14, arg(ctx, 1));
    retVoid(ctx);
}
