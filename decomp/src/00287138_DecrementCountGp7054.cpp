// 0x287138 DecrementCountGp7054(object): adds -1 to the global count at gp - 0x7054; returns object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x287138, DecrementCountGp7054, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t counter = reg(ctx, 28) - 0x7054u;
    const uint32_t count = g.ld32(counter) + static_cast<uint32_t>(-1);
    setReg(ctx, 3, count);
    g.st32(counter, count);
    setReg64(ctx, 2, reg64(ctx, 4));
    return retVoid(ctx);
}
