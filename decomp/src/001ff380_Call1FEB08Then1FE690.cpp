// 0x1FF380 Call1FEB08Then1FE690(a, b, c): 0x1FEB08(a, b, c), then 0x1FE690(a, b, c); returns what the second
// returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF380, Call1FEB08Then1FE690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x1FEB08u);
    call(rdram, ctx, runtime, 0x1FE690u, {a, b, c});
    retVoid(ctx);
}
