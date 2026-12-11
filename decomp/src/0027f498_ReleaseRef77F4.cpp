// 0x27F498 ReleaseRef77F4(x): counts down the reference count at gp - 0x77F4 and runs 0x27F4E0(x) when it reaches 0;
// returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F498, ReleaseRef77F4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(reg(ctx, 28) - 0x77F4u) - 1u;
    g.st32(reg(ctx, 28) - 0x77F4u, count);
    setReg(ctx, 2, count);
    if (count == 0)
        call(rdram, ctx, runtime, 0x27F4E0u);
    return ret(ctx, x);
}
