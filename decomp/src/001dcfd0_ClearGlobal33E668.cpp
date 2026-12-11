// 0x1DCFD0 ClearGlobal33E668(): the word at 0x33E668 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCFD0, ClearGlobal33E668, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x33E668u, 0u);
    retVoid(ctx);
}
