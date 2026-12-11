// 0x152280 Call180F38_152280(a0, a1, a2, a3): func_180F38 (0x180F38) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x152280, Call180F38_152280, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x180F38u);
    retVoid(ctx);
}
