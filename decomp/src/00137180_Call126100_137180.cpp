// 0x137180 Call126100_137180(): 0x126100(a0 as it came); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137180, Call126100_137180, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x126100u);
    retVoid(ctx);
}
