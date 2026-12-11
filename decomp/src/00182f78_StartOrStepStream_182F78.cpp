// 0x182F78 StartOrStepStream_182F78(): when the word at 0x6C3BC0 is 0, func_325BE0 (0x325BE0)(the word at
// 0x6C3BF0, 0, 0); else func_296EF0 (0x296EF0)(the word at 0x6C3BC8); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182F78, StartOrStepStream_182F78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 3, 0x6C0000u);
    if (g.ld32(0x6C3BC0u) == 0)
        call(rdram, ctx, runtime, 0x325BE0u, {g.ld32(0x6C3BF0u), 0, 0});
    else
        call(rdram, ctx, runtime, 0x296EF0u, {g.ld32(0x6C3BC8u)});
    retVoid(ctx);
}
