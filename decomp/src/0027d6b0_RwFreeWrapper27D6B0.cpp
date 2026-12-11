// 0x27D6B0 RwFreeWrapper27D6B0(p): frees p with RenderWare's free function (RwEngineInstance memoryFuncs.rwfree) and
// returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x27D6B0, RwFreeWrapper27D6B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree);
    ctx->pc = reg(ctx, 31);
}
