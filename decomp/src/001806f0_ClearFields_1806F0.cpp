// 0x1806F0 ClearFields_1806F0(): *0x3389F0 = 0, then memset (0x3124F4)(0x735080, 0, 56); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1806F0, ClearFields_1806F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x3389F0u, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {0x735080u, 0, 56u});
    retVoid(ctx);
}
