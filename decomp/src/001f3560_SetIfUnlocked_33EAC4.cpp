// 0x1F3560 SetIfUnlocked_33EAC4(value): when the word at 0x33EAC0 is 0, the word at 0x33EAC4 = value. v0 is left
// as 0x340000, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3560, SetIfUnlocked_33EAC4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x33EAC0u) == 0)
        g.st32(0x33EAC4u, arg(ctx, 0));
    ret(ctx, 0x340000u);
}
