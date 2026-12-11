// 0x17D120 SetGlobal338850To1(): the word at 0x338850 = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D120, SetGlobal338850To1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x338850u, 1);
    ret(ctx, 1);
}
