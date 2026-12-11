// 0x165AB8 StartOrGetList_165AB8(obj, on, a2, a3, t0, t1): obj->+0x6B1C = 0; when on is set,
// func_163B38 (0x163B38)(obj, on, a2, a3, t0 & 0xFFFF, 0, 0, t1) and returns what that returns; else returns
// obj + 0x6AFC
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165AB8, StartOrGetList_165AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 8, reg64(ctx, 8) & 0xFFFF);
    g.st32(obj + 0x6B1C, 0);
    if (reg64(ctx, 5) != 0)
    {
        setReg64(ctx, 11, reg64(ctx, 9));
        setReg64(ctx, 10, 0);
        setReg64(ctx, 9, 0);
        call(rdram, ctx, runtime, 0x163B38u);
    }
    else
    {
        setReg(ctx, 2, obj + 0x6AFC);
    }
    retVoid(ctx);
}
