// 0x1C5220 WrapState2D8(obj): state = obj+0x2D8 (int): 5 or more goes back to 0 (returns 0); below 0 becomes 4;
// returns 4 whenever state was below 5, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C5220, WrapState2D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x2D8u));
    if (state >= 5)
    {
        g.st32(obj + 0x2D8u, 0);
        ret(ctx, 0);
        return;
    }
    if (state < 0)
        g.st32(obj + 0x2D8u, 4);
    ret(ctx, 4);
}
