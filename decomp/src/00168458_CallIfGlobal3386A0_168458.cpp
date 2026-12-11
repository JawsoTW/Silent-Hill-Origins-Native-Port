// 0x168458 CallIfGlobal3386A0_168458(): func_167668 (0x167668)(the word at 0x3386A0) when that is set;
// returns what that returns (v0 is left as it was when it isn't)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x168458, CallIfGlobal3386A0_168458, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x3386A0u);
    setReg(ctx, 2, 0x340000u);
    setReg(ctx, 4, p);
    if (p != 0)
        call(rdram, ctx, runtime, 0x167668u);
    retVoid(ctx);
}
