// 0x101748 Return1_101748(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101748, Return1_101748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
