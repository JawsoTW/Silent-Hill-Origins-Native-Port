// 0x311208 ReturnFalse311208 (): an empty handler: returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x311208, ReturnFalse311208, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
