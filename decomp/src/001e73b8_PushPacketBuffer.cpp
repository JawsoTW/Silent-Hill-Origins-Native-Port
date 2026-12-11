// 0x1E73B8 PushPacketBuffer(value): the word at 0x33E770 = the one at 0x33E768, then 0x33E768 = value (see
// PacketBegin).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E73B8, PushPacketBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = g.ld32(0x33E768u);
    g.st32(0x33E768u, value);
    g.st32(0x33E770u, t1);
    ret(ctx, 0x340000u);
}
