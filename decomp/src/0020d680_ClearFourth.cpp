// 0x20D680 ClearFourth(a, b, c, out): *out = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D680, ClearFourth, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 3), 0);
    retVoid(ctx);
}
