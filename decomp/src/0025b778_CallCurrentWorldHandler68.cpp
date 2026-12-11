// 0x25B778 CallCurrentWorldHandler68(...): calls the function at +0x68 of the current world (0x730FCC) with the
// same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25B778, CallCurrentWorldHandler68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t world = g.ld32(0x730FCCu);
    setReg(ctx, 3, world);
    call(rdram, ctx, runtime, g.ld32(world + 0x68u));
    ctx->pc = reg(ctx, 31);
}
