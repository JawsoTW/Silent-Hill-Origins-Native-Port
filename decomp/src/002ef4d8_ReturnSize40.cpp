// 0x2EF4D8 ReturnSize40 (): returns 0x40 (a fixed size)
#include "decomp_d.h"

PS2X_DECOMP(0x2EF4D8, ReturnSize40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0x40);
}
