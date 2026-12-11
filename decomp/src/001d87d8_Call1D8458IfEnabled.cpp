// 0x1D87D8 Call1D8458IfEnabled(...): 0x1D8458(...) when the word at 0x339DA0 is not 0. v0 is left as 0x340000
// otherwise, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D87D8, Call1D8458IfEnabled, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x339DA0u) == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    setReg(ctx, 2, 0x340000u);
    call(rdram, ctx, runtime, 0x1D8458u);
    retVoid(ctx);
}
