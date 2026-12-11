// 0x17F648 Global33898C_17F648(): the word at 0x33898C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F648, Global33898C_17F648, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33898Cu));
}
