// 0x101810 Return1_101810(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101810, Return1_101810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
