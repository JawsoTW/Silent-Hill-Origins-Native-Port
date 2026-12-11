// 0x12B748 Return1_12B748(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B748, Return1_12B748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
