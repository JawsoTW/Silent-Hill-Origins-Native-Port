// 0x214348 Call212570Mode15(a, b, c): 0x212570(a, 15, b, c).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x214348, Call212570Mode15, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 5));
    setReg(ctx, 5, 15);
    call(rdram, ctx, runtime, 0x212570u);
    retVoid(ctx);
}
