// 0x2ED908 Reset70E890 (): 0x2EE380(0x70E890, 0, 0x5400, 0), then 0x2EE2F0(0x70E890); returns what the last one returns
#include "decomp_d.h"

PS2X_DECOMP(0x2ED908, Reset70E890, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EE380u, {0x70E890u, 0, 0x5400, 0});
    jal(rdram, ctx, runtime, 0x2EE2F0u, {0x70E890u});
    retVoid(ctx);
}
