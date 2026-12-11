// 0x1882E0 Return1_1882E0(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1882E0, Return1_1882E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
