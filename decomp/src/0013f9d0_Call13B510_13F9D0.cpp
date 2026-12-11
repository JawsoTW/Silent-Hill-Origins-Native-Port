// 0x13F9D0 Call13B510_13F9D0(a0, a1, a2, a3): func_13B510 (0x13B510) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F9D0, Call13B510_13F9D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13B510u);
    retVoid(ctx);
}
