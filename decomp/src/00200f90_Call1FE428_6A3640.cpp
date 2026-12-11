// 0x200F90 Call1FE428_6A3640(a, b): 0x1FE428(b, 0x6A3640, a).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200F90, Call1FE428_6A3640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg64(ctx, 6, reg64(ctx, 4));
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 5, 0x6A3640u);
    call(rdram, ctx, runtime, 0x1FE428u);
    retVoid(ctx);
}
