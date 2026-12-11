// 0x1D9918 Global6F8A60(): the word at 0x6F8A60. (12 call sites; what it holds isn't known yet.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9918, Global6F8A60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x6F8A60u));
}
