// 0x1A8858 Get4_1A8858(obj): returns the word at obj +4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8858, Get4_1A8858, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4u));
}
