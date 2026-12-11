// 0x2B2FE8 SetRect30(obj, a, b, c, d): obj+0x34 = a, +0x30 = b, +0x38 = c, +0x3C = d; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2B2FE8, SetRect30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2), value3 = arg(ctx, 3);
    const uint32_t value4 = arg(ctx, 4);
    g.st32(obj + 0x34, value);
    g.st32(obj + 0x30, value2);
    g.st32(obj + 0x38, value3);
    g.st32(obj + 0x3C, value4);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
