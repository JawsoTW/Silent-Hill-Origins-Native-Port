// 0x302960 Jump302800With20 (a0): j 0x302800 with a1 = 0x20
#include "decomp_d.h"

PS2X_DECOMP(0x302960, Jump302800With20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 5, 0x20);
    tailJump(ctx, 0x302800u);
}
