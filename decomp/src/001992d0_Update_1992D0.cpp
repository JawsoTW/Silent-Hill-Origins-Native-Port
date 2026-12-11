// 0x1992D0 Update_1992D0(obj, x): when obj->+0x5B0 is set: func_22F4F8 (0x22F4F8)(obj), and when obj->+0xC
// is set, func_199338, SetValue_1993F0 and func_198DB8 each (obj, x)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1992D0, Update_1992D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float x = farg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x5B0));
    if (g.ld32(obj + 0x5B0) != 0)
    {
        call(rdram, ctx, runtime, 0x22F4F8u);
        setReg(ctx, 2, g.ld32(obj + 0xC));
        if (g.ld32(obj + 0xC) != 0)
        {
            for (uint32_t fn : {0x199338u, 0x1993F0u, 0x198DB8u})
            {
                ctx->f[12] = x;
                call(rdram, ctx, runtime, fn, {obj});
            }
        }
    }
    retVoid(ctx);
}
