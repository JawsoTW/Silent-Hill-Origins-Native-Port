// 0x10E340 Open_10E340(obj): the first time (obj->+8 is 0): obj->+0x1244 = func_2E9B80 (0x2E9B80)(func_1D9908
// (0x1D9908)(), 0, 0, 0, 0) and obj->+8 = 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10E340, Open_10E340, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 8));
    if (g.ld32(obj + 8) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x1D9908u);
    setReg(ctx, 8, 0);
    const uint32_t h = call(rdram, ctx, runtime, 0x2E9B80u, {r, 0, 0, 0});
    g.st32(obj + 0x1244, h);
    g.st32(obj + 8, 1);
    retVoid(ctx);
}
