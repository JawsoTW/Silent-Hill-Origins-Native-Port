// 0x2896C8 Return64Plus2C(p): 0x306568 Return64_306568(p + 0x10) + 0x2C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2896C8, Return64Plus2C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x306568u, {arg(ctx, 0) + 0x10});
    setReg(ctx, 2, reg(ctx, 2) + 0x2C);
    ctx->pc = reg(ctx, 31);
}
