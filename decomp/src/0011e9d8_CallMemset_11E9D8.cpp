// 0x11E9D8 CallMemset_11E9D8(): memset (0x3124F4)(a0 as it came, 0, 24); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11E9D8, CallMemset_11E9D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 24u);
    call(rdram, ctx, runtime, 0x3124F4u);
    retVoid(ctx);
}
