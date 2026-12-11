// 0x1F4B88 Call1F5080Mode0(a, b): 0x1F5080(a, b, 0, 0, -1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4B88, Call1F5080Mode0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 6, 0);
    setReg(ctx, 7, 0);
    setReg(ctx, 8, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x1F5080u);
    retVoid(ctx);
}
