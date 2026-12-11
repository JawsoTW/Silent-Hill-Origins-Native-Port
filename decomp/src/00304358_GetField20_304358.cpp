// 0x304358 GetField20_304358(obj): the word at +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x304358, GetField20_304358, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x20));
}
