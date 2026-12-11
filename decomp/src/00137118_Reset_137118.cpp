// 0x137118 Reset_137118(obj, x): when obj->+0x1BB0 is 2: func_191390 (0x191390)(the object at 0x338B2C),
// func_19FF28 (0x19FF28)(obj + 0x320, obj + 0x1BC8, 0), +0x1BB8 = +0x1BB0 = 0; then returns func_1242C0
// (0x1242C0)(obj,
// x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137118, Reset_137118, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    setReg(ctx, 2, 2);
    if (g.ld32(obj + 0x1BB0) == 2)
    {
        call(rdram, ctx, runtime, 0x191390u, {g.ld32(0x338B2Cu)});
        call(rdram, ctx, runtime, 0x19FF28u, {obj + 0x320, obj + 0x1BC8, 0});
        g.st32(obj + 0x1BB8, 0);
        g.st32(obj + 0x1BB0, 0);
    }
    call(rdram, ctx, runtime, 0x1242C0u, {obj, x});
    retVoid(ctx);
}
