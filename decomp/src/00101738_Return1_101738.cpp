// 0x101738 Return1_101738(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101738, Return1_101738, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
