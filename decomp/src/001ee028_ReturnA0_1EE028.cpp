// 0x1EE028 ReturnA0_1EE028(a0): returns a0 (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EE028, ReturnA0_1EE028, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
