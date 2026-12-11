// 0x3006D0 Jump300600_3006D0 (...): j 0x300600 with the same arguments
#include "decomp_d.h"

PS2X_DECOMP(0x3006D0, Jump300600_3006D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    tailJump(ctx, 0x300600u);
}
