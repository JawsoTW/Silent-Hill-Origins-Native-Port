// 0x25EDD0 ExecuteObjectPipeline(obj, flags) (RenderWare): with the render flags at gp-0x79E8 set to
// flags | 0x40000000, runs obj's pipeline (+0x6C), or the module's default one (word 0x3C of the module globals at
// offset 0x6B4190) when obj has none, with 0x249038 RxPipelineExecute(pipeline, obj, 1). Clears the flags again
// and returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25EDD0, ExecuteObjectPipeline, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint64_t flags = reg64(ctx, 5) | 0x40000000u;
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x79E8u, static_cast<uint32_t>(flags));
    uint32_t pipeline = g.ld32(static_cast<uint32_t>(obj) + 0x6Cu);
    setReg(ctx, 2, 0x40000000u);
    if (pipeline == 0)
    {
        const uint32_t moduleGlobals = g.ld32(0x6B4190u) + rw_engine::kGlobals;
        pipeline = g.ld32(moduleGlobals + 0x3Cu);
        setReg(ctx, 3, moduleGlobals);
        setReg(ctx, 2, rw_engine::kGlobals);
    }
    setReg(ctx, 4, pipeline);
    setReg64(ctx, 5, obj);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x249038u);
    g.st32(gp - 0x79E8u, 0);
    ctx->pc = reg(ctx, 31);
}
