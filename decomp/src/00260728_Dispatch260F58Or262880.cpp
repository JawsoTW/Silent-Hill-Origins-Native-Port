// 0x260728 Dispatch260F58Or262880(obj): 0x262880(obj) when the first byte of obj's data (+8) is 0xFF, else
// 0x260F58(obj); returns what it gives.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x260728, Dispatch260F58Or262880, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = g.ld32(obj + 8u);
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 2, 0xFF);
    setReg(ctx, 3, data);
    const bool isFF = g.ld8(data) == 0xFFu;
    call(rdram, ctx, runtime, isFF ? 0x262880u : 0x260F58u, {obj});
    ctx->pc = reg(ctx, 31);
}
