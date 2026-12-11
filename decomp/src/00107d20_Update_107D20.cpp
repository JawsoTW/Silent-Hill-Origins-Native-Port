// 0x107D20 Update_107D20(obj): func_1074A0 (0x1074A0)(obj, x) where x is the float at
// obj->+0x1C->+0x20->+0->+0xC when obj->+0x14 is 2 or 3 and that chain is all set, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107D20, Update_107D20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[12] = 0.0f;
    if (g.ld32(obj + 0x14) - 2 < 2)
    {
        uint32_t p = g.ld32(obj + 0x1C);
        if (p != 0 && (p = g.ld32(p + 0x20)) != 0 && (p = g.ld32(p)) != 0)
            ctx->f[12] = g.ldf(p + 0xC);
        setReg(ctx, 2, p);
    }
    call(rdram, ctx, runtime, 0x1074A0u);
    retVoid(ctx);
}
