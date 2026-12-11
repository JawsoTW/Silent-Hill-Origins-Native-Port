// 0x1A4DC8 Clear44Bytes(p): memset(p, 0, 0x44).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4DC8, Clear44Bytes, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x3124F4u, {arg(ctx, 0), 0u, 0x44u});
    retVoid(ctx);
}
