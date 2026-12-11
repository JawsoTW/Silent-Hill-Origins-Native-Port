// 0x180DF8 Call1807D8On6BFA38(a, b): sets up the object at 0x6BFA38 the first time (func_180C00 (0x180C00)(it),
// the flag 0x6BFA60 = 1, atexit (0x314EB8)(0x1810C8)), then func_1807D8 (0x1807D8)(it, a, b)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180DF8, Call1807D8On6BFA38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    const uint32_t object = 0x6BFA38u;
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {object});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    setReg(ctx, 4, object);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    call(rdram, ctx, runtime, 0x1807D8u);
    retVoid(ctx);
}
