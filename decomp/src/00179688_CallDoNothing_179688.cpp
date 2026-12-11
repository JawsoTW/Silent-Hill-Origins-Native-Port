// 0x179688 CallDoNothing_179688(): DoNothing_1794C8 (0x1794C8)(1, 0xFFFF); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x179688, CallDoNothing_179688, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1794C8u, {1, 0xFFFFu});
    retVoid(ctx);
}
