// 0x1A0340 Clear20At870(obj): memset(obj + 0x870, 0, 0x20).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0340, Clear20At870, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x3124F4u, {arg(ctx, 0) + 0x870u, 0u, 0x20u});
    retVoid(ctx);
}
