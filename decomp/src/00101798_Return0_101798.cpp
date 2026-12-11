// 0x101798 Return0_101798(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101798, Return0_101798, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
