// 0x12B918 ClearFields_12B918(obj): memset (0x3124F4)(obj + 0x2AAD, 0, 0x100), then obj->+0x2AAC (byte) = 0; returns
// what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B918, ClearFields_12B918, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x2AAD, 0, 0x100u});
    g.st8(obj + 0x2AAC, 0);
    retVoid(ctx);
}
