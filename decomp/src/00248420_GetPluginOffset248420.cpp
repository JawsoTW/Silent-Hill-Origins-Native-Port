// 0x248420 GetPluginOffset248420(which): one of seven words (which 1-7) of the block at the engine instance
// (0x730FC8) + *(0x6B4188): 1 +0x10, 2 +0x14, 3 +4, 4 +0xC, 5 +8, 6 +0x18, 7 +0x1C. Any other value sets the error
// {1, 0x24A120(0x25, which)} (0x24A068) and gives 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x248420, GetPluginOffset248420, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    static const uint32_t kField[7] = {0x10, 0x14, 4, 0xC, 8, 0x18, 0x1C};
    const uint32_t which = reg(ctx, 4);
    uint32_t result = 0;
    if (static_cast<uint64_t>(sext(which - 1u)) < 7u)
        result = g.ld32(0x730FC8u + g.ld32(0x6B4188u) + kField[which - 1u]);
    else
    {
        setReg64(ctx, 16, 0); // s0 (callees save it)
        const uint32_t error = frame.at(0);
        g.st32(error, 1);
        setReg64(ctx, 5, reg64(ctx, 4));
        setReg64(ctx, 4, 0x25);
        g.st32(error + 4u, call(rdram, ctx, runtime, 0x24A120u, {}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 2, sext(result));
    ctx->pc = reg(ctx, 31);
}
