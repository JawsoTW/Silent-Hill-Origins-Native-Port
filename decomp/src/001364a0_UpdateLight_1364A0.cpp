// 0x1364A0 UpdateLight_1364A0(obj): turns the light +0x1B98 on or off to match +0x1B8C / +0x1B90: when off and
// +0x1B90 asks for it, func_1E4908 (0x1E4908)(1), +0x1B98 = func_18C978 (0x18C978)(+0x1B94) when that is set, the
// light
// is added (func_17BA40 (0x17BA40)(*0x33870C, light, scene->+0xC)) and the messages *0x6B4768 / *0x6B4778 get it
// (func_1FF460 (0x1FF460)), and +0x1B8C = +0x1B90 = 1; when on and +0x1B90 is 0, func_1E4908(0), the messages
// *0x6B4780 /
// *0x6B4770 get the light, it is removed (func_17BA68 (0x17BA68)) and freed (func_2557E0 (0x2557E0)), +0x1B94 is let
// go
// (func_1903E8 (0x1903E8)(*0x338B2C, it)) and all three are cleared; while on, a light with a frame +4 is placed
// (func_24B670 (0x24B670)(frame + 0x10, +0x19CC, +0x40 + 0x10), with +0x19D4 = func_101A20 (0x101A20)(obj, 5) when it
// is
// -1 and +0x19CC = func_101A60 (0x101A60)(obj, +0x19D4) when 0, then func_2264B8 (0x2264B8)(frame)), and *0x6B4788
// gets
// it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1364A0, UpdateLight_1364A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t msg = frame.at(0);
    auto send = [&](uint32_t to, uint32_t a1, uint32_t a2) -> uint32_t
    {
        // the caller skips the message 0x701A70 and empty ones; v0 is what the check left in it
        if (to == g.ld32(0x701A70u))
            return 0x6B0000u;
        if (g.ld32(to) == 0)
            return 0;
        g.st32(msg, to);
        g.st32(msg + 4, g.ld32(obj + 0x1B98));
        return call(rdram, ctx, runtime, 0x1FF460u, {msg, a1, a2});
    };
    if (g.ld32(obj + 0x1B8C) == 0)
    {
        if (g.ld32(obj + 0x1B90) == 0)
        {
            ret(ctx, 0);
            return;
        }
        call(rdram, ctx, runtime, 0x1E4908u, {1});
        if (g.ld32(obj + 0x1B94) != 0)
            g.st32(obj + 0x1B98, call(rdram, ctx, runtime, 0x18C978u, {g.ld32(obj + 0x1B94)}));
        if (g.ld32(obj + 0x1B98) != 0)
        {
            const uint32_t scene = g.ld32(0x33870Cu);
            call(rdram, ctx, runtime, 0x17BA40u, {scene, g.ld32(obj + 0x1B98), g.ld32(scene + 0xC)});
            const uint32_t to = g.ld32(0x6B4768u);
            send(to, to, g.ld32(obj + 0x1B98));
            send(g.ld32(0x6B4778u), g.ld32(obj + 0x1B98), g.ld32(obj + 0x1B98));
        }
        g.st32(obj + 0x1B8C, 1);
        g.st32(obj + 0x1B90, 1);
    }
    else if (g.ld32(obj + 0x1B90) == 0)
    {
        call(rdram, ctx, runtime, 0x1E4908u, {0});
        if (g.ld32(obj + 0x1B98) != 0)
        {
            send(g.ld32(0x6B4780u), g.ld32(obj + 0x1B98), arg(ctx, 2));
            send(g.ld32(0x6B4770u), g.ld32(obj + 0x1B98), arg(ctx, 2));
            call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), g.ld32(obj + 0x1B98)});
            call(rdram, ctx, runtime, 0x2557E0u, {g.ld32(obj + 0x1B98)});
            g.st32(obj + 0x1B98, 0);
        }
        if (g.ld32(obj + 0x1B94) != 0)
        {
            call(rdram, ctx, runtime, 0x1903E8u, {g.ld32(0x338B2Cu), g.ld32(obj + 0x1B94)});
            g.st32(obj + 0x1B94, 0);
        }
        g.st32(obj + 0x1B90, 0);
        g.st32(obj + 0x1B8C, 0);
    }
    if (g.ld32(obj + 0x1B8C) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t light = g.ld32(obj + 0x1B98);
    if (light != 0 && g.ld32(light + 4) != 0)
    {
        const uint32_t lframe = g.ld32(light + 4);
        if (g.ld32(obj + 0x19D4) == 0xFFFFFFFFu)
            g.st32(obj + 0x19D4, call(rdram, ctx, runtime, 0x101A20u, {obj, 5}));
        if (g.ld32(obj + 0x19CC) == 0)
            g.st32(obj + 0x19CC, call(rdram, ctx, runtime, 0x101A60u, {obj, g.ld32(obj + 0x19D4)}));
        call(rdram, ctx, runtime, 0x24B670u, {lframe + 0x10, g.ld32(obj + 0x19CC), g.ld32(obj + 0x40) + 0x10});
        call(rdram, ctx, runtime, 0x2264B8u, {lframe});
    }
    const uint32_t to = g.ld32(0x6B4788u);
    ret(ctx, send(to, to, arg(ctx, 2)));
}
