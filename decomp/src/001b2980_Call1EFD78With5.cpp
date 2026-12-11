// 0x1B2980 Call1EFD78With5(): 0x1EFD78(word at 0x6B4120, 0, 0, 0, 5.0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2980, Call1EFD78With5, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[12] = asFloat(0x40A00000u);
    call(rdram, ctx, runtime, 0x1EFD78u, {g.ld32(0x6B4120u), 0u, 0u, 0u});
    retVoid(ctx);
}
