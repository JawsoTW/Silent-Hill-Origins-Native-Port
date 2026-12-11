// 0x125640 Return5_125640(): returns 5 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125640, Return5_125640, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 5);
}
