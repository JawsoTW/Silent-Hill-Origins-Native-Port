// 0x1AED70 Set24_1AED70(obj, value): stores value at obj +0x24.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AED70, Set24_1AED70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x24u, arg(ctx, 1));
    retVoid(ctx);
}
