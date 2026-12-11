// 0x181D20 Call181AA8Ex_181D20(): 0x181AA8(a0 as it came, a1 as it came, a2 as it came, 0x400, value, value2);
// returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181D20, Call181AA8Ex_181D20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t valueWhole = reg64(ctx, 7); // a3, all 64 bits
    const uint64_t value2Whole = reg64(ctx, 8); // t0, all 64 bits
    setReg(ctx, 7, 0x400u);
    setReg64(ctx, 8, valueWhole);
    setReg64(ctx, 9, value2Whole);
    call(rdram, ctx, runtime, 0x181AA8u);
    retVoid(ctx);
}
