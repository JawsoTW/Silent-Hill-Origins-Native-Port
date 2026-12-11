// 0x1D33F8 Call1D2C00On(): 0x1D2C00(1, 0xFFFF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D33F8, Call1D2C00On, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x1D2C00u, {1u, 0xFFFFu});
    retVoid(ctx);
}
