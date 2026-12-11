// 0x248A78 PassTo248AB0(x): calls 0x248AB0 with the same arguments. Returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x248A78, PassTo248AB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x248AB0u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
