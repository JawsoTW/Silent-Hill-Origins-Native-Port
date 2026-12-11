// 0x289420 IsState2(object): 1 when the object's first word is 2, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289420, IsState2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0)) == 2u ? 1u : 0u);
}
