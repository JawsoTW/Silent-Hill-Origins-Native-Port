// 0x10E440 Enter_10E440(obj, on): func_10CF80 (0x10CF80)(obj, 1); when on: the word at 0x3382EC = 1, and when
// func_10E8E0 (0x10E8E0)(obj) says so and obj->+0x1244 is set, func_2E9D80 (0x2E9D80)(it, 3)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10E440, Enter_10E440, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x10CF80u, {obj, 1});
    if (on != 0)
    {
        g.st32(0x3382ECu, 1);
        if (call(rdram, ctx, runtime, 0x10E8E0u, {obj}) != 0 && g.ld32(obj + 0x1244) != 0)
            call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x1244), 3});
    }
    retVoid(ctx);
}
