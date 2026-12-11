// 0x1AB860 Set8_1AB860(obj, value): stores value at obj +8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB860, Set8_1AB860, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 8u, arg(ctx, 1));
    retVoid(ctx);
}
