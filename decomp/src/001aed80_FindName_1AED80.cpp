// 0x1AED80 FindName_1AED80(name): the index (0..15) of the first of the 16 names at 0x3390F8 that 0x317258(entry,
// name) says equals name (returns 0), or 50 when none does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AED80, FindName_1AED80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0);
    for (uint32_t i = 0; i < 16; ++i)
    {
        if (call(rdram, ctx, runtime, 0x317258u, {g.ld32(0x3390F8u + i * 4u), name}) == 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 50);
}
