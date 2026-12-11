// 0x1E4928 ReturnArg0_1E4928(): returns its argument 0 unchanged.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E4928, ReturnArg0_1E4928, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
