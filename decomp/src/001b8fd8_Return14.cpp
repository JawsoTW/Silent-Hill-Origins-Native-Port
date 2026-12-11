// 0x1B8FD8 Return14(): returns 14.0f (a virtual method's constant)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B8FD8, Return14, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg(ctx, 1, 0x41600000u); // at: the constant's bits
    fret(ctx, 14.0f);
}
