// 0x1DE3E0 ForEachSetTime_1DE3E0(list, t f12): 0x2EF720(item, t) for each item from 0x24A5D0(list) (begin) to
// 0x24A5D8(list) (end, asked again each time).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE3E0, ForEachSetTime_1DE3E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const float t = ctx->f[12];
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x24A5D0u, {list});
    uint64_t it = reg64(ctx, 2);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x24A5D8u, {list});
        if (it == reg64(ctx, 2))
            break;
        ctx->f[12] = t;
        call(rdram, ctx, runtime, 0x2EF720u, {g.ld32(static_cast<uint32_t>(it))});
        it = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(it) + 4u)));
    }
    retVoid(ctx);
}
