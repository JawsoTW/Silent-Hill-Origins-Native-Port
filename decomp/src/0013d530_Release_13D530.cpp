// 0x13D530 Release_13D530(obj): when obj->+0xF4 is set: func_199028 (0x199028)(*0x338BC4, it),
// func_2D7278 (0x2D7278)(obj->+0xF0, 0) when that is set, func_2D6E18 (0x2D6E18)(obj->+0xF4) and +0xF4 = 0; then when
// m = obj->+0xF0 is set: func_255FC0 (0x255FC0)(m, 0), func_226348 (0x226348)(m->+4 as it was before),
// func_2554D0 (0x2554D0)(obj->+0xF0) and +0xF0 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D530, Release_13D530, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(obj + 0xF4) != 0)
    {
        call(rdram, ctx, runtime, 0x199028u, {g.ld32(0x338BC4u), g.ld32(obj + 0xF4)});
        if (g.ld32(obj + 0xF0) != 0)
            call(rdram, ctx, runtime, 0x2D7278u, {g.ld32(obj + 0xF0), 0});
        call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0xF4)});
        g.st32(obj + 0xF4, 0);
    }
    const uint32_t m = g.ld32(obj + 0xF0);
    setReg(ctx, 2, m);
    setReg(ctx, 5, 0);
    if (m != 0)
    {
        const uint32_t inner = g.ld32(m + 4);
        call(rdram, ctx, runtime, 0x255FC0u, {m, 0});
        call(rdram, ctx, runtime, 0x226348u, {inner});
        call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj + 0xF0)});
        g.st32(obj + 0xF0, 0);
    }
    retVoid(ctx);
}
