// 0x225578 MallocWordSize225578(sizeAt): RwEngineInstance memoryFuncs.rwmalloc(*sizeAt), with a1 left as the caller
// had it (the game passes no hint). Returns what rwmalloc returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x225578, MallocWordSize225578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t fn = g.ld32(rw_engine::kMalloc);
    setReg(ctx, 3, 0x730000u); // the game's v1 / v0 as it reads the hook
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {g.ld32(arg(ctx, 0))});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31); // v0 is the hook's
}
