// 0x1943A8 CallMemset_1943A8(): memset (0x3124F4)(a0 as it came, 0, 20); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1943A8, CallMemset_1943A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 20u);
    call(rdram, ctx, runtime, 0x3124F4u);
    retVoid(ctx);
}
