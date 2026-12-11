// 0x249A48 Return1_249A48(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249A48, Return1_249A48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
