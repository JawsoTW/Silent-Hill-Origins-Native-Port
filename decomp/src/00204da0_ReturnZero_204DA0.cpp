// 0x204DA0 ReturnZero_204DA0(): returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204DA0, ReturnZero_204DA0, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
