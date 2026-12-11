// 0x275050 CallStateHook(obj, which): which 1 calls obj's hook at +0x20, which 2 its hook at +0x24, each with
// obj + 0x50 and only when set (returning 0 when not set, else what the hook returns); any other which returns 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x275050, CallStateHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint64_t which = reg64(ctx, 5);
    uint32_t hookOffset;
    if (which == 1)
        hookOffset = 0x20u;
    else if (which == 2)
        hookOffset = 0x24u;
    else
        return ret(ctx, 2);
    const uint32_t hook = g.ld32(obj + hookOffset);
    if (hook == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, hook);
    call(rdram, ctx, runtime, hook, {obj + 0x50u});
    ctx->pc = reg(ctx, 31);
}
