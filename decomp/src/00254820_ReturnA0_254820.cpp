// 0x254820 ReturnA0_254820(a0): returns a0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254820, ReturnA0_254820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
