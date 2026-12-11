// 0x327500 Jump327480Port1010 (x): j 0x327480(0xB0001010, x)
#include "decomp_d.h"

PS2X_DECOMP(0x327500, Jump327480Port1010, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0xB0001010u);
    tailJump(ctx, 0x327480u);
}
