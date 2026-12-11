// 0x1FF308 Init1FECD8_701A80(p): *p = 0, then 0x1FECD8(p, 0x701A80, 0, 0x8000).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF308, Init1FECD8_701A80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    call(rdram, ctx, runtime, 0x1FECD8u, {arg(ctx, 0), 0x701A80u, 0u, 0x8000u});
    retVoid(ctx);
}
