// 0x20F468 ReturnArg2_20F468(): returns its argument 2 unchanged.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F468, ReturnArg2_20F468, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 6)); // returns a2 (argument 2, the whole register)
    retVoid(ctx);
}
