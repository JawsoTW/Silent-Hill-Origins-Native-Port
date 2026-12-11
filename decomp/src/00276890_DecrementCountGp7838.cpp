// 0x276890 DecrementCountGp7838(object): counts the global at gp - 0x7838 down by one; returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276890, DecrementCountGp7838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t counter = reg(ctx, 28) - 0x7838u;
    const uint32_t count = g.ld32(counter) - 1u;
    setReg64(ctx, 2, reg64(ctx, 4));
    setReg(ctx, 3, count);
    g.st32(counter, count);
    return retVoid(ctx);
}
