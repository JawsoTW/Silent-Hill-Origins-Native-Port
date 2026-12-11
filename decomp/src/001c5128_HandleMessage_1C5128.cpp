// 0x1C5128 HandleMessage_1C5128(obj, message): passes the message to the base handler 0x1AE9B0 first; message 6
// takes one off the count at +0x2D8, 7 adds one (all 64 bits compared), and either then runs 0x1C51A0(obj). v0 is
// what the game leaves (7 for other messages).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C5128, HandleMessage_1C5128, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t message = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x1AE9B0u, {});
    if (message != 6 && message != 7)
    {
        ret(ctx, 7);
        return;
    }
    g.st32(obj + 0x2D8u, g.ld32(obj + 0x2D8u) + (message == 6 ? 0xFFFFFFFFu : 1u));
    call(rdram, ctx, runtime, 0x1C51A0u, {obj});
    retVoid(ctx);
}
