// 0x24E098 ResetAndFreeStream(stream, freeList) (RenderWare): if the stream's position block (+0x38) is in use
// (+0x10), resets it (+0 = +4, +0x10 = +0x14 = 0); then gives the stream back with memoryFuncs
// freeListFree(freeList, stream) and returns what that returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24E098, ResetAndFreeStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t stream = reg64(ctx, 4), freeList = reg64(ctx, 5);
    const uint32_t s = static_cast<uint32_t>(stream);
    setReg64(ctx, 6, stream);
    const uint32_t block = g.ld32(s + 0x38u);
    if (g.ld32(block + 0x10u) != 0)
    {
        g.st32(block, g.ld32(block + 4u));
        g.st32(g.ld32(s + 0x38u) + 0x10u, 0);
        g.st32(g.ld32(s + 0x38u) + 0x14u, 0);
    }
    setReg(ctx, 3, 0x730000u);
    setReg64(ctx, 4, freeList);
    setReg64(ctx, 5, stream);
    call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListFree));
    ctx->pc = reg(ctx, 31);
}
