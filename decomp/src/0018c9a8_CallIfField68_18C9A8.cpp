// 0x18C9A8 CallIfField68_18C9A8(obj): func_255658 (0x255658)(obj->+0x68) when that is set, returning
// what that returns; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18C9A8, CallIfField68_18C9A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x68);
    setReg(ctx, 4, p);
    setReg64(ctx, 2, 0);
    if (p != 0)
        call(rdram, ctx, runtime, 0x255658u);
    retVoid(ctx);
}
