// 0x310F88 ReturnTrue310F88 (): an empty handler: returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x310F88, ReturnTrue310F88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
