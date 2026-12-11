// 0x1B3398 LoadAll_1B3398(): the 13 words at 0x6F8630 = 0x1B44D0 of the 13 names at 0x3391F8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B3398, LoadAll_1B3398, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 13; ++i)
        g.st32(0x6F8630u + i * 4u, call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(0x3391F8u + i * 4u)}));
    retVoid(ctx);
}
