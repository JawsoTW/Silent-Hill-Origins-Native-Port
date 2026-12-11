// 0x1674E0 CallDoNothing_1674E0(): DoNothing_166FD8 (0x166FD8)(1, 0xFFFF); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1674E0, CallDoNothing_1674E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x166FD8u, {1, 0xFFFFu});
    retVoid(ctx);
}
