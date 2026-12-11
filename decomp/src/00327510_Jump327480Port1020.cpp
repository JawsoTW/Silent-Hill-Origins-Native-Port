// 0x327510 Jump327480Port1020 (x): j 0x327480(0xB0001020, x)
#include "decomp_d.h"

PS2X_DECOMP(0x327510, Jump327480Port1020, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0xB0001020u);
    tailJump(ctx, 0x327480u);
}
