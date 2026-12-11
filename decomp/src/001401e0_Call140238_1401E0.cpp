// 0x1401E0 Call140238_1401E0(): 0x140238(a0 as it came); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1401E0, Call140238_1401E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x140238u);
    retVoid(ctx);
}
