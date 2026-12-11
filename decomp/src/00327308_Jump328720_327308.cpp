// 0x327308 Jump328720_327308 (...): j 0x328720 with the same arguments
#include "decomp_d.h"

PS2X_DECOMP(0x327308, Jump328720_327308, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    tailJump(ctx, 0x328720u);
}
