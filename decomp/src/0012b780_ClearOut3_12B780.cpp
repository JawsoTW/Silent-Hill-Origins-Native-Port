// 0x12B780 ClearOut3_12B780(obj): zeroes the three words at obj (the second argument).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B780, ClearOut3_12B780, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    g.st32(obj, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 4, 0);
    retVoid(ctx);
}
