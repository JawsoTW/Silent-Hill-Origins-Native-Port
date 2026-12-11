// 0x293FC8 PortSlotStatus(port, slot): 0 when the entry at 0x707690 + port * 0x70 + slot * 0x1C has nothing at +0x10;
// else the byte at +0x71 of what 0x293CC0(port, slot, 0) returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x293FC8, PortSlotStatus, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t port = reg64(ctx, 4);
    const int64_t p70 = static_cast<int64_t>(static_cast<int32_t>(port)) * 0x70; // mult1: LO1 / HI1
    ctx->lo1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p70)));
    ctx->hi1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p70 >> 32)));
    const int64_t s1c = static_cast<int64_t>(static_cast<int32_t>(reg(ctx, 5))) * 0x1C; // mult: LO / HI
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(s1c)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(s1c >> 32)));
    const uint32_t entry = 0x707690u + static_cast<uint32_t>(s1c) + static_cast<uint32_t>(p70);
    const uint32_t word = g.ld32(entry + 0x10u);
    setReg64(ctx, 4, port);
    setReg64(ctx, 6, port);
    setReg(ctx, 3, word);
    if (word == 0)
        return ret(ctx, 0);
    setReg(ctx, 2, entry);
    setReg(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x293CC0u);
    return ret(ctx, g.ld8(reg(ctx, 2) + 0x71u));
}
