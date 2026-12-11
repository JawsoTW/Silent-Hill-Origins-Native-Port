// 0x1AF228 SetSlot110(obj, i, value): when value is not 0, obj+0x110 + i*4 = value. v0 is left as i*4, or
// obj + i*4 when it stores, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF228, SetSlot110, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1), value = arg(ctx, 2);
    uint32_t v0 = i << 2;
    if (reg64(ctx, 6) != 0)
    {
        v0 = obj + v0;
        g.st32(v0 + 0x110u, value);
    }
    ret(ctx, v0);
}
