// 0x204D90 ReturnOne_204D90(): returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204D90, ReturnOne_204D90, ps2x_decomp::Leaf)
{
    ps2x_decomp::ret(ctx, 1);
}
