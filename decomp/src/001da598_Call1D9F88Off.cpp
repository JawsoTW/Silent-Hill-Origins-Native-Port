// 0x1DA598 Call1D9F88Off(): 0x1D9F88(0, 0xFFFF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA598, Call1D9F88Off, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D9F88u, {0u, 0xFFFFu});
    retVoid(ctx);
}
