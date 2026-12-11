// 0x1DE450 ForEach_1DE450(list): 0x2EF0C8 runs on each word from 0x24A5D0(list) up to 0x24A5D8(list) (asked again
// after each one).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE450, ForEach_1DE450, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    if (list == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t at = call(rdram, ctx, runtime, 0x24A5D0u, {list});
    while (at != call(rdram, ctx, runtime, 0x24A5D8u, {list}))
    {
        call(rdram, ctx, runtime, 0x2EF0C8u, {g.ld32(at)});
        at += 4u;
    }
    retVoid(ctx);
}
