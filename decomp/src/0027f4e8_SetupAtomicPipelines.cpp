// 0x27F4E8 SetupAtomicPipelines(obj): 0x256598(obj->geometry (+0x18), 0x27F548, 0x265168(0x1002E)), then
// obj->pipeline (+0x6C) = 0x265168(2). Returns obj (the whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27F4E8, SetupAtomicPipelines, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t geometry = g.ld32(static_cast<uint32_t>(obj) + 0x18u);
    const uint32_t pipeline = call(rdram, ctx, runtime, 0x265168u, {0x1002Eu});
    call(rdram, ctx, runtime, 0x256598u, {geometry, 0x27F548u, pipeline});
    const uint32_t atomicPipeline = call(rdram, ctx, runtime, 0x265168u, {2});
    g.st32(static_cast<uint32_t>(obj) + 0x6Cu, atomicPipeline);
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
