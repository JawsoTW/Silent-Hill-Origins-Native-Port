// 0x1420B8 Call1402D0Mode9C(obj, mode): 0x1402D0(obj, 0) when obj->+0x9C is set, else 0x1402D0(obj, mode);
// returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1420B8, Call1402D0Mode9C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x9C) != 0)
        setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x1402D0u); // obj (a0) as it came
    retVoid(ctx);
}
