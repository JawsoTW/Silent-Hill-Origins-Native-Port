// 0x28FBD8 PassTo308990(x): calls 0x308990 with the same arguments. Returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28FBD8, PassTo308990, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x308990u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
