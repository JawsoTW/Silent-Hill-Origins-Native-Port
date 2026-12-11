// 0x2E05F0 AddToCounter (amount, &counter): *counter += amount; v0 = the old value
#include "decomp_d.h"

PS2X_DECOMP(0x2E05F0, AddToCounter, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t counter = arg(ctx, 1);
    const uint32_t old = g.ld32(counter);
    g.st32(counter, old + arg(ctx, 0));
    ret(ctx, old);
}
