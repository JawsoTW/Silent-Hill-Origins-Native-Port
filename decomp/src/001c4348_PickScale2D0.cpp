// 0x1C4348 PickScale2D0(obj): by the word at obj+0x2E8: 0 -> float obj+0x2D0 = 0x17F598(), 1 -> = 0x17F5C0(),
// else nothing (returns 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4348, PickScale2D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t k = g.ld32(obj + 0x2E8u);
    setReg(ctx, 2, 1);
    if (k == 0)
    {
        call(rdram, ctx, runtime, 0x17F598u);
        g.stf(obj + 0x2D0u, ctx->f[0]);
    }
    else if (k == 1)
    {
        call(rdram, ctx, runtime, 0x17F5C0u);
        g.stf(obj + 0x2D0u, ctx->f[0]);
    }
    retVoid(ctx);
}
