// 0x249A58 Return1_249A58(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249A58, Return1_249A58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
