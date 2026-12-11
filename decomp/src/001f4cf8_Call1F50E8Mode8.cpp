// 0x1F4CF8 Call1F50E8Mode8(a, b, c, d): 0x1F50E8(a, b, 8, c, d).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4CF8, Call1F50E8Mode8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 8, reg64(ctx, 7));
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, 8);
    call(rdram, ctx, runtime, 0x1F50E8u);
    retVoid(ctx);
}
