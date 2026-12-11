// 0x238158 ReturnZero238158(): returns 0 (a device callback that always fails / has nothing).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238158, ReturnZero238158, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
