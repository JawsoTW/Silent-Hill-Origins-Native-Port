// 0x1D5FC0 Call1F3750Then1D21B0(...): 0x1F3750(...), then 0x1D21B0 with the registers as that call left them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5FC0, Call1F3750Then1D21B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1F3750u);
    call(rdram, ctx, runtime, 0x1D21B0u);
    retVoid(ctx);
}
