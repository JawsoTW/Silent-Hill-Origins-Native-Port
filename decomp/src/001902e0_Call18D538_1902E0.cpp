// 0x1902E0 Call18D538_1902E0(a0, a1, a2, a3): func_18D538 (0x18D538) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1902E0, Call18D538_1902E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x18D538u);
    retVoid(ctx);
}
