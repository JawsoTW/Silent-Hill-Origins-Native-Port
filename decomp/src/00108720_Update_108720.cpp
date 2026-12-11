// 0x108720 Update_108720(obj): returns 1 while obj->+0x1C is 0; with state obj->+0x44 == 1: r =
// func_108328 (0x108328)(obj) when obj->+0x18 is set, else returns 2; state 2: r = func_1084D0 (0x1084D0)(obj); other
// states return 2; when r is set the state goes back to 0; returns r
#include "ps2x_decomp.h"

PS2X_DECOMP(0x108720, Update_108720, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1C) == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t state = g.ld32(obj + 0x44);
    uint32_t r = 0;
    if (state == 1 && g.ld32(obj + 0x18) != 0)
        r = call(rdram, ctx, runtime, 0x108328u, {obj});
    else if (state == 2)
        r = call(rdram, ctx, runtime, 0x1084D0u, {obj});
    else
    {
        ret(ctx, 2);
        return;
    }
    if (r != 0)
        g.st32(obj + 0x44, 0);
    retVoid(ctx);
}
