// 0x21AF30 ClearPair_RetObj_21AF30(obj): obj+4 = 0, obj+0 = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AF30, ClearPair_RetObj_21AF30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 4, 0);
    g.st32(obj, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
