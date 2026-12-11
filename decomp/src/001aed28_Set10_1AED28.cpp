// 0x1AED28 Set10_1AED28(obj, value): stores value at obj +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AED28, Set10_1AED28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x10u, arg(ctx, 1));
    retVoid(ctx);
}
