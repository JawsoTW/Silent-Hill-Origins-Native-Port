// 0x1B2350 CreateGlobal_1B2350(): *0x339168 = 0x1AF638(0x2023C0(0x24C, 2)) (allocate and construct).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2350, CreateGlobal_1B2350, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mem = call(rdram, ctx, runtime, 0x2023C0u, {0x24Cu, 2});
    g.st32(0x339168u, call(rdram, ctx, runtime, 0x1AF638u, {mem}));
    retVoid(ctx);
}
