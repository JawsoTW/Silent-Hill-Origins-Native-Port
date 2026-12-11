// 0x1725A8 CallDoNothing_1725A8(): DoNothing_13C2F0 (0x13C2F0)(); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1725A8, CallDoNothing_1725A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13C2F0u);
    retVoid(ctx);
}
