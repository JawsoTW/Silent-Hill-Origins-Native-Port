// 0x3025D8 Jump2FDD70With6B0A68 (a, ...): tail jump to 0x2FDD70 with a1 = 0x6B0A68 (a table)
#include "decomp_d.h"

PS2X_DECOMP(0x3025D8, Jump2FDD70With6B0A68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 5, 0x6B0A68u);
    tailJump(ctx, 0x2FDD70u);
}
