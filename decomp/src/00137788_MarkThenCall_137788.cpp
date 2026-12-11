// 0x137788 MarkThenCall_137788(a0, a1, c): c->+0x8->+0x90 = 1 when c->+0x8 is set; then func_122AE0
// (0x122AE0)(a0, a1, c); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137788, MarkThenCall_137788, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 2) + 8);
    setReg(ctx, 3, p);
    setReg(ctx, 2, 1);
    if (p != 0)
        g.st32(p + 0x90, 1);
    call(rdram, ctx, runtime, 0x122AE0u);
    retVoid(ctx);
}
