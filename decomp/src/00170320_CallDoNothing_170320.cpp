// 0x170320 CallDoNothing_170320(value): DoNothing_196A90 (0x196A90)(value + 0xF0, 1); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170320, CallDoNothing_170320, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x196A90u, {value + 0xF0, 1});
    retVoid(ctx);
}
