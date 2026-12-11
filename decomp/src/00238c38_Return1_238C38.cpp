// 0x238C38 Return1_238C38(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238C38, Return1_238C38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
