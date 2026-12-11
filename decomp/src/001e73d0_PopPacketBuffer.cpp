// 0x1E73D0 PopPacketBuffer(): the word at 0x33E768 = the one at 0x33E770, then 0x33E770 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E73D0, PopPacketBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t1 = g.ld32(0x33E770u);
    g.st32(0x33E770u, 0);
    g.st32(0x33E768u, t1);
    ret(ctx, 0x340000u);
}
