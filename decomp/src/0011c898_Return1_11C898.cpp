// 0x11C898 Return1_11C898(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11C898, Return1_11C898, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
