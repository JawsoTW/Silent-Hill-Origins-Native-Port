// 0x196660 ClearFields_196660(): memset (0x3124F4)(0x6CBF80, 0, 0x2C0E0), then *0x6F8060 (byte) = 0; returns what
// that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x196660, ClearFields_196660, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x3124F4u, {0x6CBF80u, 0, 0x2C0E0u});
    g.st8(0x6F8060u, 0);
    retVoid(ctx);
}
