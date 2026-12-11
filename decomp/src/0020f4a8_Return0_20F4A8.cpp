// 0x20F4A8 Return0_20F4A8(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20F4A8, Return0_20F4A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
