// 0x2D7350 ReturnSelf2D7350 (obj): returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D7350, ReturnSelf2D7350, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 0));
}
