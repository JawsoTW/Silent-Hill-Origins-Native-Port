// 0x2ED8B0 InitBuffers70E890 (): 0x2EDE10(0, 0x200000, 0x80, 0x70E890, t0 = 0x70E8A8), then 0x2EE380(0x70E890, 0, 0x5400, 1)
#include "decomp_d.h"

PS2X_DECOMP(0x2ED8B0, InitBuffers70E890, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 8, 0x70E8A8u);
    jal(rdram, ctx, runtime, 0x2EDE10u, {0u, 0x200000u, 0x80u, 0x70E890u});
    jal(rdram, ctx, runtime, 0x2EE380u, {0x70E890u, 0u, 0x5400u, 1u});
    retVoid(ctx);
}
