// 0x101780 Return0_101780(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101780, Return0_101780, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
