// 0x137AC8 SetHeld_137AC8(obj, on): when on and obj->+0x1B8C is 0: +0x1B90 = 1 and, when +0x1B94 is 0, it gets
// func_1902B8 (0x1902B8)(the object at 0x338B2C); when not on and +0x1B8C is set, +0x1B90 = 0; then returns
// func_1364A0
// (0x1364A0)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137AC8, SetHeld_137AC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 5) != 0)
    {
        setReg(ctx, 2, 1);
        if (g.ld32(obj + 0x1B8C) == 0)
        {
            const uint32_t held = g.ld32(obj + 0x1B94);
            g.st32(obj + 0x1B90, 1);
            if (held == 0)
                g.st32(obj + 0x1B94, call(rdram, ctx, runtime, 0x1902B8u, {g.ld32(0x338B2Cu)}));
        }
    }
    else if (g.ld32(obj + 0x1B8C) != 0)
    {
        g.st32(obj + 0x1B90, 0);
    }
    call(rdram, ctx, runtime, 0x1364A0u, {obj});
    retVoid(ctx);
}
