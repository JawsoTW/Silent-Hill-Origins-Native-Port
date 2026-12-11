// 0x2548E8 DestroyAtomicCallback(x): a for-all callback: destroys the atomic (0x2554D0 RpAtomicDestroy). Returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2548E8, DestroyAtomicCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2554D0u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
