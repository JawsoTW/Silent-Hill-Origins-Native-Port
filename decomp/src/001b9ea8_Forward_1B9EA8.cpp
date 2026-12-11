// 0x1B9EA8 Forward_1B9EA8(...): calls 0x1AF040 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9EA8, Forward_1B9EA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1AF040u, {});
    retVoid(ctx);
}
