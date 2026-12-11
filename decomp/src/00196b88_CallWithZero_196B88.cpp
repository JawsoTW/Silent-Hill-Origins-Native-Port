// 0x196B88 CallWithZero_196B88(a0, a1): func_196BA8 (0x196BA8)(a0, a1, 0); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196B88, CallWithZero_196B88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x196BA8u);
    retVoid(ctx);
}
