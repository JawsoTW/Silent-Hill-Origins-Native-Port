// 0x190230 CallOn699438_190230(): func_205A10 (0x205A10)(0x699438); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190230, CallOn699438_190230, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x205A10u, {0x699438u});
    retVoid(ctx);
}
