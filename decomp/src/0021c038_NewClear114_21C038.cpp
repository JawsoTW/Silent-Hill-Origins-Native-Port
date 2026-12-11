// 0x21C038 NewClear114_21C038(obj): as 0x21C008 with size 0x118 and r+0x114 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21C038, NewClear114_21C038, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(g.ld32(arg(ctx, 0) + 4u));
    setReg(ctx, 2, fn);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x118u);
    call(rdram, ctx, runtime, fn);
    g.st32(reg(ctx, 2) + 0x114u, 0);
    retVoid(ctx);
}
