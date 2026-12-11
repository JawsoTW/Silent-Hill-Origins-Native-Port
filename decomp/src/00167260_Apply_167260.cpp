// 0x167260 Apply_167260(obj): func_25E4F8 (0x25E4F8)(obj->+0x68, obj->+0x20); then when obj->+0x24 is set,
// func_25E668 (0x25E668)(the player's +0xC->+0x5C, or obj->+0x60 when that is 0, obj->+0x24)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x167260, Apply_167260, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x25E4F8u, {g.ld32(obj + 0x68), g.ld32(obj + 0x20)});
    const uint32_t what = g.ld32(obj + 0x24);
    setReg(ctx, 2, 0x340000u);
    if (what != 0)
    {
        uint32_t to = g.ld32(g.ld32(g.ld32(0x33870Cu) + 0xC) + 0x5C);
        if (to == 0)
            to = g.ld32(obj + 0x60);
        call(rdram, ctx, runtime, 0x25E668u, {to, what});
    }
    retVoid(ctx);
}
