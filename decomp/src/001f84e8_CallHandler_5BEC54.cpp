// 0x1F84E8 CallHandler_5BEC54(): calls the function pointer at 0x5BEC54 (arguments passed through) and returns
// what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F84E8, CallHandler_5BEC54, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t handler = ld32(rdram, 0x5BEC54u);
    setReg(ctx, 3, 0x5C0000u);
    setReg(ctx, 2, handler);
    call(rdram, ctx, runtime, handler);
    retVoid(ctx);
}
