// 0x25EEB8 RunFourSteps(...): calls 0x25F1C0, 0x263720, 0x2637C8 and 0x263678 one after the other (each gets the
// registers the one before left). v0 as the last one leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EEB8, RunFourSteps, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x25F1C0u);
    call(rdram, ctx, runtime, 0x263720u);
    call(rdram, ctx, runtime, 0x2637C8u);
    call(rdram, ctx, runtime, 0x263678u);
    ctx->pc = reg(ctx, 31);
}
