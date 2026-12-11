// 0x273488 CallHandler4C(key, ...): handler = 0x273060(key); if there is one, returns handler->fn_4C(handler, key)
// (the remaining arguments as 0x273060 left them), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x273488, CallHandler4C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t key = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x273060u);
    const uint64_t handler = reg64(ctx, 2); // tested as the whole register
    setReg64(ctx, 4, handler);
    if (handler == 0)
        return ret(ctx, 0);
    const uint32_t fn = g.ld32(static_cast<uint32_t>(handler) + 0x4Cu);
    setReg(ctx, 2, fn);
    setReg64(ctx, 5, key);
    call(rdram, ctx, runtime, fn);
    ctx->pc = reg(ctx, 31);
}
