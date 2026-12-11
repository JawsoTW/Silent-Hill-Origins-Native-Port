// 0x1EF3A0 Call226760Field4(obj, x): 0x226760(word at obj+4, x, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EF3A0, Call226760Field4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x226760u, {g.ld32(arg(ctx, 0) + 4u), arg(ctx, 1), 0u});
    retVoid(ctx);
}
