// 0x1AED68 Set20_1AED68(obj, value): stores value at obj +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AED68, Set20_1AED68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x20u, arg(ctx, 1));
    retVoid(ctx);
}
