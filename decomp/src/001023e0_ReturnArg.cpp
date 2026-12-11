// 0x1023E0 ReturnArg(x): returns x (the whole 64-bit register)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1023E0, ReturnArg, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
