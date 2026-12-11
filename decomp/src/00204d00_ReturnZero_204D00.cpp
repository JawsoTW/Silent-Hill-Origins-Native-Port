// 0x204D00 ReturnZero_204D00(): returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204D00, ReturnZero_204D00, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
