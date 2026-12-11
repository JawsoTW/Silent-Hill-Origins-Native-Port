// 0x206868 ReturnZero_206868(): returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206868, ReturnZero_206868, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
