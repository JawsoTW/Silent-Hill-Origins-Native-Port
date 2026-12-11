// 0x1058A0 SetActive_1058A0(obj, on): obj->+0x1C = on; when on and +0x20 is 0, func_1045D0 (0x1045D0)(obj,
// obj->+0x24); when +0x1C ends up 0 and +0x20 is set, func_105900 (0x105900)(obj, obj->+0x24)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1058A0, SetActive_1058A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), on = arg(ctx, 1);
    g.st32(obj + 0x1C, on);
    if (on != 0)
    {
        if (g.ld32(obj + 0x20) == 0)
            call(rdram, ctx, runtime, 0x1045D0u, {obj, g.ld32(obj + 0x24)});
        setReg(ctx, 2, g.ld32(obj + 0x1C));
        if (g.ld32(obj + 0x1C) != 0)
        {
            retVoid(ctx);
            return;
        }
    }
    setReg(ctx, 2, g.ld32(obj + 0x20));
    if (g.ld32(obj + 0x20) != 0)
        call(rdram, ctx, runtime, 0x105900u, {obj, g.ld32(obj + 0x24)});
    retVoid(ctx);
}
