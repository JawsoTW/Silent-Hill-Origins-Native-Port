// 0x3217A0 ClearGlobal687540(): the word at 0x687540 = 0 (v0 keeps the upper half of that address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3217A0, ClearGlobal687540, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x687540u, 0);
    ret(ctx, 0x680000u);
}
