// 0x1A47B0 GetGlobal_1A47B0(): returns *0x3390A0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A47B0, GetGlobal_1A47B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 3, 0x340000u);
    ret(ctx, g.ld32(0x3390A0u));
}
