// 0x24EE00 Return1_24EE00(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24EE00, Return1_24EE00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
