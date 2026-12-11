// 0x2ED880 Call2EE380Mode0 (x, y): 0x2EE380(0x70E890, x, y, 0); returns what it returns
#include "decomp_d.h"

PS2X_DECOMP(0x2ED880, Call2EE380Mode0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EE380u, {0x70E890u, arg(ctx, 0), arg(ctx, 1), 0u});
    retVoid(ctx);
}
