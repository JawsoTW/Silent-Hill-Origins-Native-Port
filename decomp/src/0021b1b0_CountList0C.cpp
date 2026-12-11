// 0x21B1B0 CountList0C(list): the number of nodes from *list, linked by +0xC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B1B0, CountList0C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t count = 0;
    for (uint32_t node = g.ld32(arg(ctx, 0)); node != 0; node = g.ld32(node + 0xCu))
        ++count;
    ret(ctx, count);
}
