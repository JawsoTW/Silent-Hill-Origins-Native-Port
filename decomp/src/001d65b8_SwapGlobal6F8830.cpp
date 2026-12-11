// 0x1D65B8 SwapGlobal6F8830(unused, value): puts value in the word at 0x6F8830 and returns what was there.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D65B8, SwapGlobal6F8830, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t old = g.ld32(0x6F8830u);
    g.st32(0x6F8830u, arg(ctx, 1));
    ret(ctx, old);
}
