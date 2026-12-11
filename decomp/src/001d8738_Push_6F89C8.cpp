// 0x1D8738 Push_6F89C8(v): when the count at 0x339DA8 is below 5, v goes to the 5-word table at 0x6F89C8 at that
// count, which goes up by 1. v0 is left as 0x6F89C8, or 0 when full, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8738, Push_6F89C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t n = static_cast<int32_t>(g.ld32(0x339DA8u));
    if (n >= 5)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(0x339DA8u, static_cast<uint32_t>(n + 1));
    g.st32(0x6F89C8u + static_cast<uint32_t>(n) * 4u, arg(ctx, 0));
    ret(ctx, 0x6F89C8u);
}
