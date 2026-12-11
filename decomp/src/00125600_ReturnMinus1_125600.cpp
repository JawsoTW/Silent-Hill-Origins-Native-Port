// 0x125600 ReturnMinus1_125600(): returns -1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125600, ReturnMinus1_125600, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xFFFFFFFFu);
}
