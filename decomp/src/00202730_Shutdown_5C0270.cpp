// 0x202730 Shutdown_5C0270(...): 0x24C9C8(...), then 0x202A28(p) for p = word at 0x5C0270 and 0x202F28(q) for q =
// word at 0x5C0274, each when not 0. v0 is left as 0x5C0000 when the last is skipped, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202730, Shutdown_5C0270, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x24C9C8u);
    const uint32_t p = g.ld32(0x5C0270u);
    setReg(ctx, 4, p);
    if (p != 0)
        call(rdram, ctx, runtime, 0x202A28u);
    const uint32_t q = g.ld32(0x5C0274u);
    setReg(ctx, 4, q);
    setReg(ctx, 2, 0x5C0000u);
    if (q != 0)
        call(rdram, ctx, runtime, 0x202F28u);
    retVoid(ctx);
}
