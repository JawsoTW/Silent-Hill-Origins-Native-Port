// 0x10E4A8 Refresh_10E4A8(obj, x): func_10E6C0 (0x10E6C0)(obj, 1); unless x is 0 and the flag *0x3382EC is
// 0: the flag = 0 and, when func_10E8E0 (0x10E8E0)(obj) and h = obj->+0x1244 are set, func_2E9D80 (0x2E9D80)(h, 2)
// and func_2E9C60 (0x2E9C60)(h, 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10E4A8, Refresh_10E4A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x10E6C0u, {obj, 1});
    if (x == 0)
    {
        setReg(ctx, 2, g.ld32(0x3382ECu));
        if (g.ld32(0x3382ECu) == 0)
        {
            retVoid(ctx);
            return;
        }
    }
    g.st32(0x3382ECu, 0);
    if (call(rdram, ctx, runtime, 0x10E8E0u, {obj}) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t h = g.ld32(obj + 0x1244);
    if (h != 0)
    {
        call(rdram, ctx, runtime, 0x2E9D80u, {h, 2});
        call(rdram, ctx, runtime, 0x2E9C60u, {h, 0});
    }
    retVoid(ctx);
}
