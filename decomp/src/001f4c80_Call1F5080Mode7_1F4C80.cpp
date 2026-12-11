// 0x1F4C80 Call1F5080Mode7_1F4C80(a, b, c): 0x1F5080(a, b, 7, c, -1) (same code as 0x1F4C58).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4C80, Call1F5080Mode7_1F4C80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 7);
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
