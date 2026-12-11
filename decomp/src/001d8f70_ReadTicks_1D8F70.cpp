// 0x1D8F70 ReadTicks_1D8F70(): the time in ticks: (the 64-bit overflow count at 0x339DC8 | T0_COUNT's low 16 bits),
// read twice so that an overflow between the two reads is caught (the second pair is used then), scaled as the game
// does (bits 10-41, as a sign-extended word) and divided by 9 (divu). Returns the quotient.
// Tested in the kit with the hardware model (HWMODEL=1, decomp-0900/JUMPOUT.md): register reads and writes and
// ei are compared, 4,000 cases match, mutants caught. Not yet run in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8F70, ReadTicks_1D8F70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTicks = 0x339DC8u;
    constexpr uint32_t kT0Count = 0x10000000u;
    const uint64_t high1 = g.ld64(kTicks);
    const uint64_t count1 = g.ld32(kT0Count);
    const uint64_t high2 = g.ld64(kTicks);
    const uint64_t count2 = g.ld32(kT0Count);
    setReg64(ctx, 6, high1);
    setReg64(ctx, 4, high2);
    setReg64(ctx, 5, count2);
    const uint64_t ticks = high2 | ((high1 != high2 ? count2 : count1) & 0xFFFFu);
    const uint32_t scaled = static_cast<uint32_t>(static_cast<uint64_t>(static_cast<int64_t>(ticks << 22) >> 32));
    const uint32_t q = scaled / 9u, r = scaled % 9u;
    ctx->lo = sext(q);
    ctx->hi = sext(r);
    setReg64(ctx, 3, ctx->lo);
    setReg64(ctx, 2, ctx->lo);
    retVoid(ctx);
}
