// 0x1D7628 ClearMode339CECIfIdle(): if the word at 0x3385F4 is 0, the word at 0x339CEC = 0. v0 is left as 0x340000
// (the upper half of the address, as the game's code leaves it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D7628, ClearMode339CECIfIdle, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x3385F4u) == 0)
        g.st32(0x339CECu, 0);
    ret(ctx, 0x340000u);
}
