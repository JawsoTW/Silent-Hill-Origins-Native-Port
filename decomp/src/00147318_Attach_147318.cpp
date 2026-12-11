// 0x147318 Attach_147318(obj, x, flag): func_199548 (0x199548)(*0x338BC4, x, obj->+0x54, -1, 7), obj->
// +0x54->+0x28 = obj->+0x50, func_198C60 (0x198C60)(*0x338BC4, obj->+0x54, obj->+0x50), +0x60 = 3 when flag is set
// else 2, func_2ACEE0 (0x2ACEE0)(obj->+0x54->+0x24, obj->+0x54, that as an unsigned short); then on the model
// obj->+0x54->+0x10->+0: func_2A9DE8 (0x2A9DE8) with 0.0f when +0x40 is set and func_2A9D58 (0x2A9D58) with the float
// +0x4C when +0x48 is set; +0x58 = obj->+0x54->+0x24; returns obj->+0x54
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147318, Attach_147318, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1), flag = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x199548u, {g.ld32(0x338BC4u), x, g.ld32(obj + 0x54), 0xFFFFFFFFu, 7});
    g.st32(g.ld32(obj + 0x54) + 0x28, g.ld32(obj + 0x50));
    call(rdram, ctx, runtime, 0x198C60u, {g.ld32(0x338BC4u), g.ld32(obj + 0x54), g.ld32(obj + 0x50)});
    g.st32(obj + 0x60, flag != 0 ? 3u : 2u);
    const uint32_t item = g.ld32(obj + 0x54);
    call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(item + 0x24), item, g.ld16(obj + 0x60)});
    const uint32_t model = g.ld32(g.ld32(g.ld32(obj + 0x54) + 0x10));
    if (g.ld32(obj + 0x40) != 0)
    {
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x2A9DE8u, {model});
    }
    if (g.ld32(obj + 0x48) != 0)
    {
        ctx->f[12] = g.ldf(obj + 0x4C);
        call(rdram, ctx, runtime, 0x2A9D58u, {model});
    }
    const uint32_t item2 = g.ld32(obj + 0x54);
    g.st32(obj + 0x58, g.ld32(item2 + 0x24));
    ret(ctx, item2);
}
