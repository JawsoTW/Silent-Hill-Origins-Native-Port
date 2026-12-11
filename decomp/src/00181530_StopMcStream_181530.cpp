// 0x181530 StopMcStream(stream): marks the stream state 3, clears its two handlers (SetTwoHandlers_181A60 with 0),
// asks the IOP side (McCallRpc 0x2F88B0, all on channel 1, waiting) for the stream position (0x80E0) and keeps it
// as +0x58 = position - +0x44, sends the stop (0x80D0 with +0x60, 0x4000, +0x64), then the flush (0x8180) and polls
// 0x8100 until it answers 0 in its low 24 bits. Then the state and +0x2C/+0x34/+0x38/+0x40/+0x4C/+0x58/+0x5C are 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181530, StopMcStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0)), &ctx->r[31], 8);
    constexpr uint32_t kRpc = 0x2F88B0u, kLow24 = 0xFFFFFFu;

    g.st32(stream, 3u);
    setReg(ctx, 4, 0u);
    call(rdram, ctx, runtime, 0x181A60u, {}); // SetTwoHandlers_181A60
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0x80E0u);
    setReg(ctx, 6, 1u);
    setReg(ctx, 7, 2u);
    setReg(ctx, 8, 0u);
    setReg(ctx, 9, 0u);
    call(rdram, ctx, runtime, kRpc, {}); // the position
    const uint32_t position = static_cast<uint32_t>(reg64(ctx, 2)) & kLow24;
    const uint32_t base = g.ld32(stream + 0x44u);
    setReg64(ctx, 10, sext(g.ld32(stream + 0x64u)));
    setReg64(ctx, 8, sext(g.ld32(stream + 0x60u)));
    g.st32(stream + 0x58u, position - base);
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0x80D0u);
    setReg(ctx, 6, 1u);
    setReg(ctx, 7, 0u);
    setReg(ctx, 9, 0x4000u);
    call(rdram, ctx, runtime, kRpc, {}); // stop
    setReg(ctx, 4, 1u);
    setReg(ctx, 5, 0x8180u);
    setReg(ctx, 6, 1u);
    call(rdram, ctx, runtime, kRpc, {}); // flush
    do
    {
        setReg(ctx, 4, 1u);
        setReg(ctx, 5, 0x8100u);
        setReg(ctx, 6, 1u);
        call(rdram, ctx, runtime, kRpc, {});
    } while ((static_cast<uint32_t>(reg64(ctx, 2)) & kLow24) != 0);
    setReg(ctx, 4, 1u); // the delay slot
    for (uint32_t off : {0x58u, 0x0u, 0x2Cu, 0x34u, 0x38u, 0x40u, 0x5Cu, 0x4Cu})
        g.st32(stream + off, 0u);

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0)), 8);
    ret(ctx, 0u);
}
