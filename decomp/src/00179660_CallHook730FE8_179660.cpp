// 0x179660 CallHook730FE8_179660(): the function at 0x730FE8 called with (0xE, 0); returns what it
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x179660, CallHook730FE8_179660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fn = g.ld32(0x730FE8u);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, fn);
    call(rdram, ctx, runtime, fn, {0xE, 0});
    retVoid(ctx);
}
