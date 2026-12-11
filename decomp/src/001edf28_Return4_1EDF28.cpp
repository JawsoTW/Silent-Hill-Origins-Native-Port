// 0x1EDF28 Return4_1EDF28(): returns 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EDF28, Return4_1EDF28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 4u);
}
