// 0x272E58 copysign(x, y): the double x (a 64-bit register) with the sign bit of the double y. newlib's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x272E58, copysign, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4), y = reg64(ctx, 5);
    setReg64(ctx, 2, (x & 0x7FFFFFFFFFFFFFFFull) | (y & 0x8000000000000000ull));
    retVoid(ctx);
}
