// 0x180F90 IsSet_180F90(): the first time only (flag at 0x6BFA60) func_180C00 (0x180C00)(the object at 0x6BFA38) and
// func_314EB8
// (0x314EB8)(func_1810C8) (atexit) to undo it; then returns whether the object's +8 is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180F90, IsSet_180F90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {0x6BFA38u});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    setReg(ctx, 3, 0x6BFA38u);
    ret(ctx, g.ld32(0x6BFA40u) != 0 ? 1u : 0u);
}
