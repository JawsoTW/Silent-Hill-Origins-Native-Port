// 0x142D58 Update_142D58(obj): the three names +0x1AC/+0x1B0/+0x1B4 (when set) are looked up with func_1FC8A0
// (0x1FC8A0)(obj + 4, name) into +0x1B8/+0x1BC/+0x1C0; when +0x1BC or +0x1C0 is found: +0xE8 = m = func_2552E0
// (0x2552E0)(), func_255FC0 (0x255FC0)(m, +0x120), func_17B9D8 (0x17B9D8)(*0x33870C, m, +0xC), func_1DCF10
// (0x1DCF10)(m, obj + 0x44) and m->+0x1C..+0x28 = 0, 0, 0, 1.0f; then when +0x50 is *0x6B46F8 and the handle
// *0x6B4708 is not *0x701A70 and still live, func_1FF460 (0x1FF460)(&{handle, 0})
#include "ps2x_decomp.h"

PS2X_DECOMP(0x142D58, Update_142D58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t names[] = {0x1ACu, 0x1B0u, 0x1B4u};
    for (uint32_t i = 0; i < 3; ++i)
    {
        const uint32_t name = g.ld32(obj + names[i]);
        if (name != 0)
            g.st32(obj + 0x1B8 + i * 4, call(rdram, ctx, runtime, 0x1FC8A0u, {obj + 4, name}));
    }
    if (g.ld32(obj + 0x1BC) != 0 || g.ld32(obj + 0x1C0) != 0)
    {
        const uint32_t m = call(rdram, ctx, runtime, 0x2552E0u);
        g.st32(obj + 0xE8, m);
        call(rdram, ctx, runtime, 0x255FC0u, {m, g.ld32(obj + 0x120)});
        call(rdram, ctx, runtime, 0x17B9D8u, {g.ld32(0x33870Cu), g.ld32(obj + 0xE8), g.ld32(obj + 0xC)});
        call(rdram, ctx, runtime, 0x1DCF10u, {g.ld32(obj + 0xE8), obj + 0x44});
        ctx->f[0] = 1.0f;
        g.st32(g.ld32(obj + 0xE8) + 0x1C, 0);
        g.st32(g.ld32(obj + 0xE8) + 0x20, 0);
        g.st32(g.ld32(obj + 0xE8) + 0x24, 0);
        g.stf(g.ld32(obj + 0xE8) + 0x28, ctx->f[0]);
    }
    setReg(ctx, 2, 0x6B0000u);
    if (g.ld32(obj + 0x50) == g.ld32(0x6B46F8u))
    {
        const uint32_t handle = g.ld32(0x6B4708u);
        if (handle != g.ld32(0x701A70u))
        {
            setReg(ctx, 2, g.ld32(handle));
            if (g.ld32(handle) != 0)
            {
                g.st32(frame.at(0), handle);
                g.st32(frame.at(4), 0);
                call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
            }
        }
    }
    retVoid(ctx);
}
