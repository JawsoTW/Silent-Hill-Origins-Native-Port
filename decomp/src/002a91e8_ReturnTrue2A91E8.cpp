// 0x2A91E8 ReturnTrue2A91E8 (): an empty handler: returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2A91E8, ReturnTrue2A91E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
