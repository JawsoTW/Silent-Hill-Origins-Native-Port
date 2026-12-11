// 0x307100 SetChild18(obj, value): obj->+0x14->+0x18 = value and returns obj; returns 0 when obj or its +0x14 is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x307100, SetChild18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    const uint32_t child = g.ld32(arg(ctx, 0) + 0x14);
    if (child == 0)
        return ret(ctx, 0);
    g.st32(child + 0x18, arg(ctx, 1));
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
