// 0x306568 Return64_306568(): returns 64 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x306568, Return64_306568, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 64u);
}
