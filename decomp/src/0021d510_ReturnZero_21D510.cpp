// 0x21D510 ReturnZero_21D510(): returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21D510, ReturnZero_21D510, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
