// 0x189098 Call189500_189098(a0, a1, a2, a3): func_189500 (0x189500) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x189098, Call189500_189098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x189500u);
    retVoid(ctx);
}
