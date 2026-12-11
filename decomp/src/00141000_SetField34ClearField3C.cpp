// 0x141000 SetField34ClearField3C(obj, value): obj+0x34 = value, obj+0x3C = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141000, SetField34ClearField3C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x34, value);
    g.st32(obj + 0x3C, 0);
    retVoid(ctx);
}
