// 0x249108 RxPipelineCreate() (RenderWare): takes a pipeline (0x34 bytes) from the pipeline module's free list
// (module at RwEngineInstance + the offset in 0x6B4190, free list at +0; memoryFuncs freeListAlloc with hint
// 0x30409), clears it (0x3124F4 memset) and returns it. Out of memory: reports error 0x80000013 (E_RW_NOMEM,
// 0x24A120 with size 0x34, then 0x24A068 RwError on an error record {1, code} on the stack) and returns NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x249108, RxPipelineCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B4190u;
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(module), 0x30409u});
    const uint64_t pipeline = reg64(ctx, 2);
    setReg64(ctx, 4, pipeline);
    if (pipeline == 0)
    {
        const uint32_t errorRecord = stackFrame.at(0);
        g.st32(errorRecord, 1);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, 0x34u});
        g.st32(errorRecord + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {errorRecord});
        return ret(ctx, 0);
    }
    setReg64(ctx, 5, 0);
    setReg(ctx, 6, 0x34u);
    call(rdram, ctx, runtime, 0x3124F4u);
    g.st32(static_cast<uint32_t>(pipeline), 0);
    setReg64(ctx, 2, pipeline);
    ctx->pc = reg(ctx, 31);
}
