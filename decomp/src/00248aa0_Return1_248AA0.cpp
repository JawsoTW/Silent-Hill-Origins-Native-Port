// 0x248AA0 Return1_248AA0(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x248AA0, Return1_248AA0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
