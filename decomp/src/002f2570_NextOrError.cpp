// 0x2F2570 NextOrError (a, b, &err): r = 0x2F2458(a, b, &err); when r is 0x7FFFFFFF, err = 0x81019002; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x2F2570, NextOrError, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t err = arg(ctx, 2);
    jal(rdram, ctx, runtime, 0x2F2458u);
    if (reg64(ctx, 2) == 0x7FFFFFFFu)
        g.st32(err, 0x81019002u);
    retVoid(ctx);
}
