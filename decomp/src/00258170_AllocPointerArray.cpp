// 0x258170 AllocPointerArray(count): count * 4 bytes from RenderWare's malloc (memoryFuncs.rwmalloc) with memory
// hint 0x1030008. Returns the block.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x258170, AllocPointerArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t rwMalloc = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 2, rwMalloc);
    call(rdram, ctx, runtime, rwMalloc, {arg(ctx, 0) << 2, 0x1030008u});
    ctx->pc = reg(ctx, 31);
}
