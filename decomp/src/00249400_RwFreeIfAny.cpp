// 0x249400 RwFreeIfAny(p): frees p with RenderWare's free function (memoryFuncs.rwfree) unless p (the whole
// register) is NULL. Returns what that returns; with NULL, v0 is left as it was.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x249400, RwFreeIfAny, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    if (reg64(ctx, 4) == 0)
        return retVoid(ctx);
    const uint32_t rwFree = g.ld32(rw_engine::kFree);
    setReg(ctx, 2, rwFree);
    call(rdram, ctx, runtime, rwFree);
    ctx->pc = reg(ctx, 31);
}
