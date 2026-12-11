// 0x1DE578 Call255168_1DE700(p): 0x255168(p, 0x1DE700, 0) when p is not 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE578, Call255168_1DE700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) != 0)
        call(rdram, ctx, runtime, 0x255168u, {arg(ctx, 0), 0x1DE700u, 0u});
    retVoid(ctx);
}
