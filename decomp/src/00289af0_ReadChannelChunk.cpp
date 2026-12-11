// 0x289AF0 ReadChannelChunk(channel, stream): channel->record (+0xB0) = 0x288A28 NewChannelRecord(), clears flag
// bit 0 of channel->flags (+8), then finds chunk 0x1A1 in the stream (0x249C28 RwStreamFindChunk(stream, 0x1A1,
// &length, &version), two stack words) and reads it into the record (0x289130 ReadChunkVersion1). Returns channel
// when both worked, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289AF0, ReadChannelChunk, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: callees see the same stack addresses
    const uint64_t channel = reg64(ctx, 4), stream = reg64(ctx, 5);
    const uint32_t c = static_cast<uint32_t>(channel);
    const uint32_t record = call(rdram, ctx, runtime, 0x288A28u);
    const uint32_t flags = g.ld32(c + 8u) & ~1u;
    g.st32(c + 0xB0u, record);
    g.st32(c + 8u, flags);
    setReg(ctx, 3, flags);
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 0x1A1);
    setReg(ctx, 6, stackFrame.at(0));
    setReg(ctx, 7, stackFrame.at(0) | 4u);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    setReg64(ctx, 5, stream);
    call(rdram, ctx, runtime, 0x289130u, {g.ld32(c + 0xB0u)});
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : channel);
    ctx->pc = reg(ctx, 31);
}
