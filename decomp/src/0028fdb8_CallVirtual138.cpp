// 0x28FDB8 CallVirtual138(object, ...): calls the function pointer at object + 0x138 with the same arguments and
// returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28FDB8, CallVirtual138, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t fn = g.ld32(arg(ctx, 0) + 0x138u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
