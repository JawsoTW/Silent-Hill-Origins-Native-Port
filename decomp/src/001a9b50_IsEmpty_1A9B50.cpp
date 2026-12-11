// 0x1A9B50 IsEmpty_1A9B50(obj): 1 when the count at obj +0x204 is 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9B50, IsEmpty_1A9B50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x204u) == 0u ? 1u : 0u);
}
