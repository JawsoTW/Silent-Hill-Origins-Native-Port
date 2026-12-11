// 0x27F548 SetField08ReturnSelf(object, value): object->+0x08 = value; returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F548, SetField08ReturnSelf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, reg64(ctx, 4));
    g.st32(reg(ctx, 2) + 0x08u, arg(ctx, 1));
    return retVoid(ctx);
}
