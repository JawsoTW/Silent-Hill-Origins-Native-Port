// 0x125638 Return4_125638(): returns 4 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125638, Return4_125638, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 4);
}
