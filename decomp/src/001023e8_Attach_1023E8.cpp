// 0x1023E8 Attach_1023E8(model, obj): when model is obj->+0x198 and +0x1E0 is 0: +0x1C8 and the words
// +0x1F0 .. +0x1F8 and +0x200 .. +0x208 = 0, func_276498 (0x276498)(model, obj) with the float at model->+0->+0xC,
// and
// func_1015B8 (0x1015B8)(obj) when +0x29C is set; then when obj->+0x180->+0x2C is set and +0x1E0 is 1 the words +0x10
// .. +0x18 of obj->+0x180 = 0; +0x1D8 = 1; returns model
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1023E8, Attach_1023E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t model64 = reg64(ctx, 4);
    const uint32_t model = static_cast<uint32_t>(model64), obj = arg(ctx, 1);
    if (model == g.ld32(obj + 0x198) && g.ld32(obj + 0x1E0) == 0)
    {
        g.st32(obj + 0x1C8, 0);
        g.st32(obj + 0x1F4, 0);
        g.st32(obj + 0x1F8, 0);
        g.st32(obj + 0x1F0, 0);
        g.st32(obj + 0x204, 0);
        g.st32(obj + 0x208, 0);
        g.st32(obj + 0x200, 0);
        ctx->f[12] = g.ldf(g.ld32(model) + 0xC);
        call(rdram, ctx, runtime, 0x276498u, {model, obj});
        if (g.ld32(obj + 0x29C) != 0)
            call(rdram, ctx, runtime, 0x1015B8u, {obj});
    }
    const uint32_t p = g.ld32(obj + 0x180);
    if (g.ld32(p + 0x2C) != 0 && g.ld32(obj + 0x1E0) == 1)
    {
        g.st32(p + 0x14, 0);
        g.st32(p + 0x18, 0);
        g.st32(p + 0x10, 0);
    }
    g.st32(obj + 0x1D8, 1);
    setReg64(ctx, 2, model64);
    retVoid(ctx);
}
