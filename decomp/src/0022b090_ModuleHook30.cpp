// 0x22B090 ModuleHook30(a, b, flag): if the module (offset into RwEngineInstance at 0x6B3EA0) has a hook at +0x30,
// calls it with (a, b, flag & 0xFF) and returns what it returns; otherwise returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x22B090, ModuleHook30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t moduleGlobals = g.ld32(0x6B3EA0u) + rw_engine::kGlobals;
    const uint32_t hook = g.ld32(moduleGlobals + 0x30u);
    setReg(ctx, 3, moduleGlobals);
    setReg64(ctx, 6, reg64(ctx, 6) & 0xFF);
    if (hook == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, hook);
    call(rdram, ctx, runtime, hook);
    ctx->pc = reg(ctx, 31);
}
