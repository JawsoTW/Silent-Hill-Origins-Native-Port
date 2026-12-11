// 0x1D0528 Call1D0380On(): 0x1D0380(1, 0xFFFF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0528, Call1D0380On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D0380u, {1u, 0xFFFFu});
    retVoid(ctx);
}
