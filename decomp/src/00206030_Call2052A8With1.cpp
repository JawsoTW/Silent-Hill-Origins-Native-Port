// 0x206030 Call2052A8With1(a, b): 0x2052A8(a, b, 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206030, Call2052A8With1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x2052A8u);
    retVoid(ctx);
}
