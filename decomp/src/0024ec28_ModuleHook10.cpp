// 0x24EC28 ModuleHook10(obj, ...): calls the hook at +0x10 of a module's globals (offset into RwEngineInstance at
// 0x6B3F80) with the same arguments, then returns obj (the whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24EC28, ModuleHook10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t moduleGlobals = g.ld32(0x6B3F80u) + rw_engine::kGlobals;
    const uint32_t hook = g.ld32(moduleGlobals + 0x10u);
    setReg(ctx, 3, moduleGlobals);
    setReg(ctx, 2, hook);
    call(rdram, ctx, runtime, hook);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
