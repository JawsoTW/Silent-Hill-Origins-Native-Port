// 0x111870 Return0_111870(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111870, Return0_111870, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
