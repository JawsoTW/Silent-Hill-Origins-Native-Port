// 0x1A4F00 Get44Of4_1A4F00(obj): the word at (obj+4)+0x44.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4F00, Get44Of4_1A4F00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(g.ld32(arg(ctx, 0) + 4u) + 0x44u));
}
