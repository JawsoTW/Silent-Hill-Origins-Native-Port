// 0x263740 SetupPipeline1003() (RenderWare, part of a pipeline module's start-up): gets pipeline 0x1003 from 0x265168
// and keeps it in the module (RwEngineInstance + the offset in 0x6B4190, slot +0x58). If there is one, finishes with
// 0x25EE28; if not, runs 0x263720 and reports error 0x80000006 (0x24A120 with 0x6AB868, then 0x24A068 RwError on an
// error record {2, code} on the stack). Returns 1 either way.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x263740, SetupPipeline1003, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kModuleOffset = 0x6B4190u;
    call(rdram, ctx, runtime, 0x265168u, {0x1003u});
    const uint64_t pipeline = reg64(ctx, 2);
    setReg64(ctx, 4, pipeline);
    setReg(ctx, 2, rw_engine::kGlobals);
    const uint32_t module = g.ld32(kModuleOffset) + rw_engine::kGlobals;
    setReg(ctx, 3, module);
    g.st32(module + 0x58u, static_cast<uint32_t>(pipeline));
    if (pipeline != 0)
    {
        call(rdram, ctx, runtime, 0x25EE28u);
        return ret(ctx, 1);
    }
    call(rdram, ctx, runtime, 0x263720u);
    const uint32_t errorRecord = stackFrame.at(0);
    g.st32(errorRecord, 2);
    call(rdram, ctx, runtime, 0x24A120u, {0x80000006u, 0x6AB868u});
    g.st32(errorRecord + 4u, reg(ctx, 2));
    call(rdram, ctx, runtime, 0x24A068u, {errorRecord});
    return ret(ctx, 1);
}
