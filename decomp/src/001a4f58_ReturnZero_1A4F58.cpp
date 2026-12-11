// 0x1A4F58 ReturnZero_1A4F58(): returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4F58, ReturnZero_1A4F58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
