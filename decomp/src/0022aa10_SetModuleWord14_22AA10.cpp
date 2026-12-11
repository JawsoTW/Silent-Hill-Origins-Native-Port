// 0x22AA10 SetModuleWord14_22AA10(value): stores value at +0x14 of the module block at engine globals
// (0x730FC8) + *0x6B3EA0. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22AA10, SetModuleWord14_22AA10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(g.ld32(0x6B3EA0u) + 0x730FC8u + 0x14u, reg(ctx, 4));
    return ret(ctx, 1);
}
