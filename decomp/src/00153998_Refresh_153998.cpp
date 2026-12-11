// 0x153998 Refresh_153998(obj): unless obj->+0x4C is set or obj->+0x84 is 0: +0x7C = func_1F3648
// (0x1F3648)(obj->+0x84,
// 1), and when that is 0, +0x7C = +0x80 = func_206EA8 (0x206EA8)(obj->+0x84, 0, 0); always ends with +0x78 = +0x74 =
// 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153998, Refresh_153998, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x4C));
    if (g.ld32(obj + 0x4C) == 0 && g.ld32(obj + 0x84) != 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(obj + 0x84), 1});
        g.st32(obj + 0x7C, r);
        if (r == 0)
        {
            const uint32_t h = call(rdram, ctx, runtime, 0x206EA8u, {g.ld32(obj + 0x84), 0, 0});
            g.st32(obj + 0x7C, h);
            g.st32(obj + 0x80, h);
        }
    }
    g.st32(obj + 0x78, 0);
    g.st32(obj + 0x74, 0);
    retVoid(ctx);
}
