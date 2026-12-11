// 0x1B5070 GetFloat339244(): returns the float *0x339244 (v0 keeps the address half 0x340000)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5070, GetFloat339244, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0x340000u);
    fret(ctx, g.ldf(0x339244u));
}
