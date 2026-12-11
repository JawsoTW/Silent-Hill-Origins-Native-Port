// 0x25EEF0 PipelineModuleOpen() (RenderWare, default pipelines start-up): clears the module's pipeline slots
// (RwEngineInstance + the offset in 0x6B4190, +0x3C..+0x5C), then sets up each default pipeline in turn
// (0x263698, 0x2637E8, 0x263740, 0x25F0B8). Returns 1 if all of them work; at the first failure tears down again
// (0x25EEB8) and returns 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x25EEF0, PipelineModuleOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B4190u;
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 2, rw_engine::kGlobals);
    setReg(ctx, 3, module);
    g.st32(module + 0x5Cu, 0);
    for (uint32_t slot = 0x3Cu; slot <= 0x58u; slot += 4u)
        g.st32(module + slot, 0);
    for (const uint32_t setup : {0x263698u, 0x2637E8u, 0x263740u, 0x25F0B8u})
    {
        call(rdram, ctx, runtime, setup);
        if (reg64(ctx, 2) == 0)
        {
            call(rdram, ctx, runtime, 0x25EEB8u);
            return ret(ctx, 0);
        }
    }
    return ret(ctx, 1);
}
