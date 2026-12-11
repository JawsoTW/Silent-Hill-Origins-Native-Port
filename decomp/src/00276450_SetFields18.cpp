// 0x276450 SetFields18(obj, a, b): +0x1C = b, +0x18 = a.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276450, SetFields18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1C, arg(ctx, 2));
    g.st32(obj + 0x18, arg(ctx, 1));
    retVoid(ctx);
}
