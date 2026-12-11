// 0x1E0468 Field8At_33E6D4(p): the word at p + (word at 0x33E6D4) + 8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E0468, Field8At_33E6D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + g.ld32(0x33E6D4u) + 8u));
}
