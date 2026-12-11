// 0x290E70 FreeChannelBuffers(channel): frees channel->buffer (+0xB0) with RwFree when set; then, when channel->part
// (+0xB4) is set, returns 0x28F030(part), else 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x290E70, FreeChannelBuffers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t channel = arg(ctx, 0);
    const uint32_t buffer = g.ld32(channel + 0xB0u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        const uint32_t rwFree = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 2, rwFree);
        call(rdram, ctx, runtime, rwFree);
    }
    const uint32_t part = g.ld32(channel + 0xB4u);
    if (part == 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, 0x28F030u, {part});
    ctx->pc = reg(ctx, 31); // v0 (all 64 bits) as the callee left it
}
