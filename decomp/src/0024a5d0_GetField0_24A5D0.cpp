// 0x24A5D0 GetField0_24A5D0(obj): the word at +0x0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A5D0, GetField0_24A5D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x0));
}
