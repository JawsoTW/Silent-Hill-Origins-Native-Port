// 0x2AB638 ReturnFalse2AB638 (): an empty handler: returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2AB638, ReturnFalse2AB638, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
