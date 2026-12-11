// 0x302800 Jump300600_302800 (...): j 0x300600 with the same arguments
#include "decomp_d.h"

PS2X_DECOMP(0x302800, Jump300600_302800, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    tailJump(ctx, 0x300600u);
}
