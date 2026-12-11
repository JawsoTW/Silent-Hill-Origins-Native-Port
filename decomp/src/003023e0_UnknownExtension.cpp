// 0x3023E0 UnknownExtension (dec): the error "Unknown Extension" (0x2FDD70, a tail jump)
#include "decomp_d.h"

PS2X_DECOMP(0x3023E0, UnknownExtension, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 5, 0x6B0A50u);
    tailJump(ctx, 0x2FDD70u);
}
