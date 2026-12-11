// 0x2542C0 DecrementCount6B3F94(object): a for-each callback that takes one off the count at 0x6B3F94 and returns
// object (all of a0) to go on.
// Reached only through a pointer; its funcs2 entry 0x2542B0 starts with four dead instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2542C0, DecrementCount6B3F94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6B3F94u, g.ld32(0x6B3F94u) - 1u);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
