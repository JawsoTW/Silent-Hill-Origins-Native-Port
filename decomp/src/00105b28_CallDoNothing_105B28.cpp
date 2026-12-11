// 0x105B28 CallDoNothing_105B28(): DoNothing_105560 (0x105560)(1, 0xFFFF); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105B28, CallDoNothing_105B28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x105560u, {1, 0xFFFFu});
    retVoid(ctx);
}
