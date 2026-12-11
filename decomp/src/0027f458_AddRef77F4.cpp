// 0x27F458 AddRef77F4(x): the first user (count at gp - 0x77F4 still 0) runs 0x27F4D8(1); then counts it up;
// returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F458, AddRef77F4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t counter = reg(ctx, 28) - 0x77F4u;
    const uint32_t before = g.ld32(counter);
    setReg(ctx, 2, before);
    if (before == 0)
        call(rdram, ctx, runtime, 0x27F4D8u, {1});
    const uint32_t count = g.ld32(counter) + 1u;
    setReg(ctx, 3, count);
    g.st32(counter, count);
    return ret(ctx, x);
}
