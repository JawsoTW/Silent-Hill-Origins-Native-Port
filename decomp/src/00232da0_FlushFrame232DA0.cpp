// 0x232DA0 FlushFrame232DA0(): clears the pending flags (the 64-bit word at gp - 0x7BC0 and the word at
// gp - 0x7BB8) when the first is set, calls 0x2466E8 (does nothing), sends the flush packet of the draw-buffer block
// at 0x7350C0 (0x22E6B8(block, low byte of the frame counter at gp - 0x7B4C), the counter then counted up), links
// the draw buffers (0x23A588), and sets the word at gp - 0x7B2C to 1 when any of the block's four chain words
// (+0x3C0 .. +0x3CC) is set. Returns 1.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x232DA0, FlushFrame232DA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    constexpr uint32_t kBlock = 0x7350C0u;
    const uint64_t pending = g.ld64(gp - 0x7BC0u);
    setReg64(ctx, 2, pending);
    if (pending != 0)
    {
        g.st64(gp - 0x7BC0u, 0);
        g.st32(gp - 0x7BB8u, 0);
    }
    call(rdram, ctx, runtime, 0x2466E8u, {});
    const uint32_t counter = g.ld32(gp - 0x7B4Cu);
    setReg(ctx, 16, kBlock);
    setReg(ctx, 2, 0x730000);
    setReg(ctx, 3, counter + 1u);
    g.st32(gp - 0x7B4Cu, counter + 1u);
    call(rdram, ctx, runtime, 0x22E6B8u, {kBlock, counter & 0xFFu});
    call(rdram, ctx, runtime, 0x23A588u, {});
    for (uint32_t i = 0; i < 4; ++i)
        if (g.ld32(kBlock + 0x3C0u + 4u * i) != 0)
        {
            g.st32(gp - 0x7B2Cu, 1u);
            break;
        }
    setReg(ctx, 2, 1);
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
