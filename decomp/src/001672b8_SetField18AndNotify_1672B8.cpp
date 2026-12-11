// 0x1672B8 SetField18AndNotify_1672B8(obj, value): obj->+0x18 = value; when obj->+0x24 is set,
// func_255168 (0x255168)(it, 0x167468, value) and returns what that returns; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1672B8, SetField18AndNotify_1672B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 6, reg64(ctx, 5));
    g.st32(obj + 0x18, arg(ctx, 2));
    const uint32_t target = g.ld32(obj + 0x24);
    setReg(ctx, 2, target);
    setReg(ctx, 4, target);
    if (target != 0)
    {
        setReg(ctx, 5, 0x167468u);
        call(rdram, ctx, runtime, 0x255168u);
    }
    retVoid(ctx);
}
