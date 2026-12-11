// 0x238598 Return1_238598(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238598, Return1_238598, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
