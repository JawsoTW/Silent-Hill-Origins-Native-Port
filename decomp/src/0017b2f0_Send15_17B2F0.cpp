// 0x17B2F0 Send15_17B2F0(a, b): returns func_179B20 (0x179B20)(a, 0xF, b, 0, 0, 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B2F0, Send15_17B2F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t b = reg64(ctx, 5);
    setReg64(ctx, 6, b);
    setReg(ctx, 5, 0xF);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    call(rdram, ctx, runtime, 0x179B20u);
    retVoid(ctx);
}
