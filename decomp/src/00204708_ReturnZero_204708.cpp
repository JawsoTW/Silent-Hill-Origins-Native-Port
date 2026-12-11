// 0x204708 ReturnZero_204708(): returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204708, ReturnZero_204708, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 0);
}
