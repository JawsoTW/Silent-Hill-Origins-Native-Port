// 0x1C1178 Start_1C1178(obj): +0x20 = 0; 0x196838(obj); sets the flags of the state at +0x44 (+0x2C, +0x1E0..+0x1EC
// and +0x1D0 = 1); then 0x1C1780(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1178, Start_1C1178, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    call(rdram, ctx, runtime, 0x196838u, {});
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 1);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 1);
    const uint32_t state = g.ld32(obj + 0x44u);
    g.st32(state + 0x1D0u, 1);
    setReg(ctx, 2, 1);
    setReg(ctx, 3, state);
    setReg(ctx, 5, 8);
    setReg(ctx, 6, 1);
    call(rdram, ctx, runtime, 0x1C1780u, {obj});
    retVoid(ctx);
}
