// 0x204DA8 Call201820On4(obj): 0x201820(obj+4, 0) when obj+4 is not 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204DA8, Call201820On4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 4u);
    setReg(ctx, 4, p);
    if (p != 0)
        call(rdram, ctx, runtime, 0x201820u, {p, 0u});
    retVoid(ctx);
}
