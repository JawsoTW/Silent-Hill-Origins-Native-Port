// 0x1995B0 CountAndForward_1995B0(unused, a, b, c, d): the counter at 0x338BCC += 1, then func_2AC5E0
// (0x2AC5E0)(a, b, c, d); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1995B0, CountAndForward_1995B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 7));
    setReg64(ctx, 7, reg64(ctx, 8));
    const uint32_t count = g.ld32(0x338BCCu) + 1;
    setReg(ctx, 3, 0x340000u);
    setReg(ctx, 2, count);
    g.st32(0x338BCCu, count);
    call(rdram, ctx, runtime, 0x2AC5E0u);
    retVoid(ctx);
}
