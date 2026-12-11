// 0x1FE580 Call1FE5A0Plus8(a, b, ...): 0x1FE5A0(a, b + 8, ...).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FE580, Call1FE5A0Plus8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1FE5A0u, {arg(ctx, 0), arg(ctx, 1) + 8u});
    retVoid(ctx);
}
