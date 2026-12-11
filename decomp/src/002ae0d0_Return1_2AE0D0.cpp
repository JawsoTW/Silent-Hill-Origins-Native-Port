// 0x2AE0D0 Return1_2AE0D0 (): returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2AE0D0, Return1_2AE0D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
