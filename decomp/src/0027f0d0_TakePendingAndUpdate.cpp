// 0x27F0D0 TakePendingAndUpdate(obj): the plugin data of obj (offset at gp-0x7804) holds a pending word at +8; if
// it is set, it moves to obj+0x48 and the pending word is cleared. Then 0x27F4E8(obj, ...); returns what that
// returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F0D0, TakePendingAndUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t pluginData = obj + g.ld32(reg(ctx, 28) - 0x7804u);
    const uint32_t pending = g.ld32(pluginData + 8u);
    if (pending != 0)
    {
        g.st32(obj + 0x48u, pending);
        g.st32(pluginData + 8u, 0);
    }
    setReg(ctx, 3, pluginData);
    setReg(ctx, 2, pending);
    call(rdram, ctx, runtime, 0x27F4E8u);
    ctx->pc = reg(ctx, 31);
}
