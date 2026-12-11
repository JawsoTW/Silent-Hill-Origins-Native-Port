// 0x2548E0 ReturnA0_2548E0(a0): returns a0 (the whole register). The instructions before it are dead.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2548E0, ReturnA0_2548E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
