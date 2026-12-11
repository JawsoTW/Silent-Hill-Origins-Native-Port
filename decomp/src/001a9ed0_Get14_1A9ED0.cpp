// 0x1A9ED0 Get14_1A9ED0(obj): returns the word at obj +0x14.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9ED0, Get14_1A9ED0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x14u));
}
