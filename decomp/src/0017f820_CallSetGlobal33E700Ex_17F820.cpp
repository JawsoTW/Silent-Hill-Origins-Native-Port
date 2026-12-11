// 0x17F820 CallSetGlobal33E700Ex_17F820(value): *0x338998 = value, then SetGlobal33E700_1E48F8 (0x1E48F8)(a0 as it
// came); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F820, CallSetGlobal33E700Ex_17F820, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x338998u, value);
    call(rdram, ctx, runtime, 0x1E48F8u);
    retVoid(ctx);
}
