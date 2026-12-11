// 0x2AB630 ReturnThirdArg2AB630 (a, b, c): returns c (a pass-through handler)
#include "decomp_d.h"

PS2X_DECOMP(0x2AB630, ReturnThirdArg2AB630, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 2));
}
