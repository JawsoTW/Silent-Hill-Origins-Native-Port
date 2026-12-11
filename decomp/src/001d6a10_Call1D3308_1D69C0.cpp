// 0x1D6A10 Call1D3308_1D69C0(obj): 0x1D3308(obj+0x84, 0x1D69C0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6A10, Call1D3308_1D69C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x1D3308u, {g.ld32(arg(ctx, 0) + 0x84u), 0x1D69C0u});
    retVoid(ctx);
}
