// 0x1D65A8 SwapGlobal6F882C(unused, value): puts value (the 2nd argument) in the word at 0x6F882C and returns what
// was there. SwapGlobal6F8830 (0x1D65B8) is the same for the next word.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D65A8, SwapGlobal6F882C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t old = g.ld32(0x6F882Cu);
    g.st32(0x6F882Cu, arg(ctx, 1));
    ret(ctx, old);
}
