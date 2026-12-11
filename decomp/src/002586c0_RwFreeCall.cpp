// 0x2586C0 RwFreeCall(p): frees p with RenderWare's free function (RwEngineInstance memoryFuncs.rwfree). Returns
// what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2586C0, RwFreeCall, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree);
    ctx->pc = reg(ctx, 31);
}
