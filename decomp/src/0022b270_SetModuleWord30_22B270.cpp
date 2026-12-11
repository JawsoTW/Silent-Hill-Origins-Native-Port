// 0x22B270 SetModuleWord30_22B270(value): stores value at +0x30 of the module block at engine globals
// (0x730FC8) + *0x6B3EA0. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22B270, SetModuleWord30_22B270, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(g.ld32(0x6B3EA0u) + 0x730FC8u + 0x30u, reg(ctx, 4));
    return ret(ctx, 1);
}
