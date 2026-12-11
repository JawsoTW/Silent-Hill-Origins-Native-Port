// 0x181060 SetValue_181060(x): the first time only (flag at 0x6BFA60) func_180C00 (0x180C00)(the object at 0x6BFA38)
// and func_314EB8
// (0x314EB8)(func_1810C8) (atexit) to undo it; then the object's +0x24 = x; returns the object (0x6BFA38)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181060, SetValue_181060, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t x = arg(ctx, 0);
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    g.st32(0x6BFA5Cu, x);
    ret(ctx, 0x6BFA38u);
}
