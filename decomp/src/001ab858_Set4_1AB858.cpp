// 0x1AB858 Set4_1AB858(obj, value): stores value at obj +4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB858, Set4_1AB858, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 4u, arg(ctx, 1));
    retVoid(ctx);
}
