// 0x1B70C8 Call1B70F0IfSet(a, b): 0 if b is 0 (whole register), else 0x1B70F0(a, b).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B70C8, Call1B70F0IfSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 2, 0);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x1B70F0u);
    retVoid(ctx);
}
