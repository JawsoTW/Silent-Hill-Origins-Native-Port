// 0x1B4D70 Release14_1B4D70(obj): when obj+0x14 is set, 0x2557E0(it) and clear it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4D70, Release14_1B4D70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (const uint32_t h = g.ld32(obj + 0x14u))
    {
        call(rdram, ctx, runtime, 0x2557E0u, {h});
        g.st32(obj + 0x14u, 0);
    }
    retVoid(ctx);
}
