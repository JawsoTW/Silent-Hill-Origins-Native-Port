// 0x1B23F0 ApplyPair_1B23F0(x): 0x1FEC30(x, 0x6F8918), then 0x1FEC30(x, 0x6F8910).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B23F0, ApplyPair_1B23F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t x = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {x, 0x6F8918u});
    call(rdram, ctx, runtime, 0x1FEC30u, {x, 0x6F8910u});
    retVoid(ctx);
}
