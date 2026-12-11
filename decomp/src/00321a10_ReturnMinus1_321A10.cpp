// 0x321A10 ReturnMinus1_321A10(): returns -1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x321A10, ReturnMinus1_321A10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xFFFFFFFFu);
}
