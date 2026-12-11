// 0x293E18 ReadPortSlotData(port, slot, out): 0 when the entry at 0x707690 + port * 0x70 + slot * 0x1C has nothing at
// +0x10; else reads it into a stack buffer with 0x293CC0(port, slot, buffer), copies the buffer's size (buffer +0x60)
// bytes to out (0x1D7F70 memcpy) and returns that size.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x293E18, ReadPortSlotData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t port = reg64(ctx, 4), out = reg64(ctx, 6);
    const int64_t p70 = static_cast<int64_t>(static_cast<int32_t>(port)) * 0x70; // mult1: LO1 / HI1
    ctx->lo1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p70)));
    ctx->hi1 = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(p70 >> 32)));
    const int64_t s1c = static_cast<int64_t>(static_cast<int32_t>(reg(ctx, 5))) * 0x1C; // mult: LO / HI
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(s1c)));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(s1c >> 32)));
    Frame stackFrame(ctx, 0xA0); // the game's stack frame: callees see the same stack addresses
    const uint32_t entry = 0x707690u + static_cast<uint32_t>(s1c) + static_cast<uint32_t>(p70);
    const uint32_t word = g.ld32(entry + 0x10u);
    setReg64(ctx, 7, port);
    setReg(ctx, 4, static_cast<uint32_t>(s1c) + static_cast<uint32_t>(p70));
    setReg(ctx, 3, word);
    setReg(ctx, 2, entry);
    if (word == 0)
        return ret(ctx, 0);
    const uint32_t buffer = stackFrame.at(0);
    setReg64(ctx, 4, port);
    setReg(ctx, 6, buffer);
    call(rdram, ctx, runtime, 0x293CC0u);
    setReg(ctx, 6, g.ld32(buffer + 0x60u));
    setReg64(ctx, 4, out);
    setReg(ctx, 5, buffer);
    call(rdram, ctx, runtime, 0x1D7F70u);
    return ret(ctx, g.ld32(buffer + 0x60u));
}
