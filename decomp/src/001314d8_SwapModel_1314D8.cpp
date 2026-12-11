// 0x1314D8 SwapModel_1314D8(obj): +0x1B5C = 0, +0x14C0 = +0x16D0, and func_123B78 (0x123B78)(obj) when
// +0x1A54 is 0. When the camera *0x338B2C->+0x6C is in mode 2 / 0x10 (its +0x50, +0x54): without a model at +0x1B9C
// one
// is made (func_255658 (0x255658)(+0x16C8)), handed to func_17BA40 (0x17BA40)(*0x33870C, model, *0x33870C->+0xC)
// unless
// func_25E7D8 (0x25E7D8)(model) says it is in already, and the sounds *0x6B4768 and *0x6B4778 go out for it.
// Otherwise
// a model at +0x1B9C is taken out (func_17BA68 (0x17BA68)(*0x33870C, model)), the sounds *0x6B4780 and *0x6B4770 go
// out, and it is freed (func_2557E0 (0x2557E0)) and +0x1B9C = 0. A sound goes to func_1FF460 (0x1FF460)(&{sound,
// model}) unless it is the "none" sound *0x701A70 or its +0 is 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1314D8, SwapModel_1314D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t msg = frame.at(0);
    const auto send = [&](uint32_t handleAt) -> uint32_t
    {
        const uint32_t sound = g.ld32(handleAt), model = g.ld32(obj + 0x1B9C);
        if (sound == g.ld32(0x701A70u))
            return 0x6B0000u; // v0 still holds the lui of the handle's address
        if (g.ld32(sound) == 0)
            return 0;
        g.st32(msg, sound);
        g.st32(msg + 4, model);
        return call(rdram, ctx, runtime, 0x1FF460u, {msg});
    };
    g.st32(obj + 0x1B5C, 0);
    g.st32(obj + 0x14C0, g.ld32(obj + 0x16D0));
    if (g.ld32(obj + 0x1A54) == 0)
        call(rdram, ctx, runtime, 0x123B78u, {obj});
    const uint32_t camera = g.ld32(g.ld32(0x338B2Cu) + 0x6C);
    if (camera != 0 && g.ld32(camera + 0x50) == 2 && g.ld32(camera + 0x54) == 0x10)
    {
        if (g.ld32(obj + 0x1B9C) != 0)
        {
            ret(ctx, g.ld32(obj + 0x1B9C));
            return;
        }
        const uint32_t model = call(rdram, ctx, runtime, 0x255658u, {g.ld32(obj + 0x16C8)});
        g.st32(obj + 0x1B9C, model);
        if (call(rdram, ctx, runtime, 0x25E7D8u, {model}) == 0)
        {
            const uint32_t scene = g.ld32(0x33870Cu);
            call(rdram, ctx, runtime, 0x17BA40u, {scene, g.ld32(obj + 0x1B9C), g.ld32(scene + 0xC)});
        }
        send(0x6B4768u);
        ret(ctx, send(0x6B4778u));
        return;
    }
    if (g.ld32(obj + 0x1B9C) == 0)
    {
        ret(ctx, 0x340000u); // set in the branch delay slot
        return;
    }
    call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0x1B9C)});
    send(0x6B4780u);
    send(0x6B4770u);
    call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0x1B9C)});
    g.st32(obj + 0x1B9C, 0);
    retVoid(ctx);
}
