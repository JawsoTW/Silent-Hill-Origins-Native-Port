// 0x202118 ReturnZero_202118(): returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202118, ReturnZero_202118, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
