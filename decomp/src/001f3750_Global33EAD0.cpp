// 0x1F3750 Global33EAD0(): the word at 0x33EAD0. (7 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3750, Global33EAD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EAD0u));
}
