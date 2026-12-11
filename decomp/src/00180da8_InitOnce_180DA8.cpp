// 0x180DA8 InitOnce_180DA8(): the first time only (flag at 0x6BFA60): func_180C00 (0x180C00)(the object at
// 0x6BFA38), then registers func_1810C8 (0x1810C8) with func_314EB8 (0x314EB8) (atexit) to undo it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180DA8, InitOnce_180DA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, g.ld32(0x6BFA60u));
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        setReg(ctx, 3, 1);
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    retVoid(ctx);
}
