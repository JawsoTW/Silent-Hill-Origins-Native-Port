// 0x105568 ClearSix_RetObj(obj): zeroes obj+0x28, +0x18, +0, +0x1C, +0x24, +0x20; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105568, ClearSix_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj, 0);
    g.st32(obj + 0x1C, 0);
    g.st32(obj + 0x24, 0);
    g.st32(obj + 0x20, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
