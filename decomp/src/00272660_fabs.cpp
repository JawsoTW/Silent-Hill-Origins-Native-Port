// 0x272660 fabs(x): the double x (a 64-bit register) with its sign bit cleared. newlib's (soft-float doubles).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x272660, fabs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4) & 0x7FFFFFFFFFFFFFFFull);
    retVoid(ctx);
}
