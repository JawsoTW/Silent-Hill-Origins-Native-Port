// 0x180FF0 IsReady_6BFA38(): sets up the object at 0x6BFA38 the first time (func_180C00 (0x180C00)(it), the flag
// 0x6BFA60 = 1, atexit (0x314EB8)(0x1810C8)); returns Return1_182BA8 (0x182BA8)(1) when its +8 is set, else 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180FF0, IsReady_6BFA38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = 0x6BFA38u;
    if (g.ld32(0x6BFA60u) == 0)
    {
        call(rdram, ctx, runtime, 0x180C00u, {object});
        g.st32(0x6BFA60u, 1);
        call(rdram, ctx, runtime, 0x314EB8u, {0x1810C8u});
    }
    setReg(ctx, 3, object);
    if (g.ld32(object + 8) == 0)
    {
        setReg(ctx, 4, 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t result = call(rdram, ctx, runtime, 0x182BA8u, {1});
    setReg(ctx, 4, result);
    retVoid(ctx);
}
