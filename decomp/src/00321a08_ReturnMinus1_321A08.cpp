// 0x321A08 ReturnMinus1_321A08(): returns -1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x321A08, ReturnMinus1_321A08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0xFFFFFFFFu);
}
