// 0x247FA8 SendPacketToGs(data, size, extra, flags): sizes over 0x10000 report error {1, 0x24A120(0x32)} with
// 0x24A068 and return 0. Otherwise fills the request block in the engine globals at the offset in 0x6B4188 (+0x48
// size halfword, +0x4C data, +0x50 = 0x24, +0x54 = flags | 0x18, +0x58 extra) and sends it with
// 0x249038(block word +0, request, 1). Returns data when that worked, else 0.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x247FA8, SendPacketToGs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t data = reg64(ctx, 4);
    const uint32_t size = arg(ctx, 1), extra = arg(ctx, 2);
    setReg64(ctx, 8, reg64(ctx, 5));
    setReg64(ctx, 9, reg64(ctx, 6));
    if (size > 0x10000u)
    {
        const uint32_t error = stackFrame.at(0);
        g.st32(error, 1);
        setReg(ctx, 2, 1);
        g.st32(error + 4, call(rdram, ctx, runtime, 0x24A120u, {0x32}));
        call(rdram, ctx, runtime, 0x24A068u, {error});
        return ret(ctx, 0);
    }
    const uint32_t offset = g.ld32(0x6B4188u);
    const uint32_t block = offset + rw_engine::kGlobals;
    const uint64_t flags = reg64(ctx, 7) | 0x18;
    setReg64(ctx, 7, flags);
    setReg(ctx, 3, 0x24);
    setReg(ctx, 2, block);
    const uint32_t channel = g.ld32(block);
    g.st32(block + 0x50, 0x24);
    g.st16(block + 0x48, static_cast<uint16_t>(size));
    g.st32(block + 0x58, extra);
    g.st32(block + 0x54, static_cast<uint32_t>(flags));
    g.st32(block + 0x4C, static_cast<uint32_t>(data));
    call(rdram, ctx, runtime, 0x249038u, {channel, offset + rw_engine::kGlobals + 0x48, 1});
    const uint64_t ok = reg64(ctx, 2);
    setReg64(ctx, 3, ok);
    if (ok == 0)
        return ret(ctx, 0);
    setReg64(ctx, 2, data);
    ctx->pc = reg(ctx, 31);
}
