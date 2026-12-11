// 0x17F728 Call1E48E0Ex_17F728(value): *0x3389A0 = value, then 0x1E48E0(); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17F728, Call1E48E0Ex_17F728, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x3389A0u, value);
    call(rdram, ctx, runtime, 0x1E48E0u);
    retVoid(ctx);
}
