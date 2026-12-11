// 0x25D148 ClearCurrentWorldAndCallHook(object): clears the current world (0x730FCC), then calls the hook at +0x14
// of the object's plugin data (at the offset in gp-0x7A08) with the same arguments, returning what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D148, ClearCurrentWorldAndCallHook, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t data = arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x7A08u);
    g.st32(0x730FCCu, 0);
    setReg(ctx, 3, data);
    call(rdram, ctx, runtime, g.ld32(data + 0x14u));
    ctx->pc = reg(ctx, 31);
}
