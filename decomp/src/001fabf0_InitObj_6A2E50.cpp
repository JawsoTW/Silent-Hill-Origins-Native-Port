// 0x1FABF0 InitObj_6A2E50(p, a, b, c): when p is not 0: p {+0 a, +4 vtable 0x6A2E50, +8 b, +C c}. v0 is left as
// 0x6A2E50, or 0x6A0000 when p is 0, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FABF0, InitObj_6A2E50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0x6A0000u);
        return;
    }
    g.st32(p + 0xCu, arg(ctx, 3));
    g.st32(p, arg(ctx, 1));
    g.st32(p + 4u, 0x6A2E50u);
    g.st32(p + 8u, arg(ctx, 2));
    ret(ctx, 0x6A2E50u);
}
