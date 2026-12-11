// 0x283940 ReturnArg0_283940(): returns its argument 0 unchanged.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283940, ReturnArg0_283940, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
