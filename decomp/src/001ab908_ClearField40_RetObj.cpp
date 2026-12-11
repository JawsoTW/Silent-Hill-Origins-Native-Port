// 0x1AB908 ClearField40_RetObj(obj): obj+0x40 = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB908, ClearField40_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x40, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
