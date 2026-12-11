// 0x3274F0 Jump327480Port1000 (x): j 0x327480(0xB0001000, x)
#include "decomp_d.h"

PS2X_DECOMP(0x3274F0, Jump327480Port1000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0xB0001000u);
    tailJump(ctx, 0x327480u);
}
