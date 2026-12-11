// 0x1AECD8 Clear20_1AECD8(obj): clears the word at obj +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AECD8, Clear20_1AECD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x20u, 0u);
    retVoid(ctx);
}
