// 0x1FAAE8 ReturnSecond_1FAAE8(a, b): returns b.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAAE8, ReturnSecond_1FAAE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
