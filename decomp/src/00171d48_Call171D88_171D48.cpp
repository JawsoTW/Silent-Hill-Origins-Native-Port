// 0x171D48 Call171D88_171D48(a0, a1, a2, a3): func_171D88 (0x171D88) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171D48, Call171D88_171D48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x171D88u);
    retVoid(ctx);
}
