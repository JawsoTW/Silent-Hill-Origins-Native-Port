// 0x28D288 IncrementField04(object): ++object->+0x04; returns the new count.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28D288, IncrementField04, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(arg(ctx, 0) + 4u) + 1u;
    g.st32(arg(ctx, 0) + 4u, count);
    return ret(ctx, count);
}
