// 0x1D0C50 Return1_1D0C50(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0C50, Return1_1D0C50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
