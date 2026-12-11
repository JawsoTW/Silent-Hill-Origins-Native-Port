// 0x1D8320 Call1D7E98Off(): 0x1D7E98(0, 0xFFFF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8320, Call1D7E98Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D7E98u, {0u, 0xFFFFu});
    retVoid(ctx);
}
