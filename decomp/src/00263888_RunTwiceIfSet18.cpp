// 0x263888 RunTwiceIfSet18(obj, ...): if the word at obj+0x18 is 0, returns it (0); otherwise calls 0x22E120 twice
// (the second call gets the registers the first left) and returns what the second returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x263888, RunTwiceIfSet18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t value = g.ld32(arg(ctx, 0) + 0x18u);
    if (value == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, value);
    call(rdram, ctx, runtime, 0x22E120u);
    call(rdram, ctx, runtime, 0x22E120u);
    ctx->pc = reg(ctx, 31);
}
