// 0x238A88 Return1_238A88(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238A88, Return1_238A88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
