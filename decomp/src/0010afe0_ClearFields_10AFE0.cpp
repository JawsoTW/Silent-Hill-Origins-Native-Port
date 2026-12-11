// 0x10AFE0 ClearFields_10AFE0(): memset (0x3124F4)(a0 as it came, 0, 56), then returns value (64-bit)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10AFE0, ClearFields_10AFE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t valueWhole = reg64(ctx, 4); // a0, all 64 bits
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 56u);
    call(rdram, ctx, runtime, 0x3124F4u);
    setReg64(ctx, 2, valueWhole); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
