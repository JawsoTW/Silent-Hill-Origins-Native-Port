// 0x182B70 CountDown338A08(): the counter at 0x338A08 goes down by one; when it gets to 0 the word at
// 0x6C3B84 is set to 2; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182B70, CountDown338A08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t left = g.ld32(0x338A08u) - 1;
    g.st32(0x338A08u, left);
    if (left == 0)
        g.st32(0x6C3B84u, 2);
    ret(ctx, 1);
}
