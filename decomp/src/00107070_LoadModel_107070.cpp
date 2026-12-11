// 0x107070 LoadModel_107070(obj, x): the setup block func_1FE338 (0x1FE338)(x, 0x689B28) is searched for the
// entries 0x689AB8, 0x689AC0, 0x689AC8, 0x689A08 and 0x6899F8 (func_196B88 (0x196B88)); the last one's file (+0x18)
// gives the model +0x20 = func_255658 (0x255658), with +0x24 = its +0x10; the model gets a skin +0x1C = func_206F90
// (0x206F90) (bound by func_206FE8 (0x206FE8), flag 0x1000, func_250638 (0x250638)) when the 0x689A08 entry exists,
// or
// func_107A18 (0x107A18)(0x689B70) and +0x1C = 0 when it does not; +0x10 = func_1DF728 (0x1DF728)(model->+4),
// func_1DB878 (0x1DB878)(model, 0, second, first) with the +0x18 values of the first two entries, an old +0x30 goes
// (func_1ED508 (0x1ED508)(it, 3)) and +0x30 = func_1ECE68 (0x1ECE68)(model, third), started by func_1ED5C0
// (0x1ED5C0); last, with a skin and a 0x689A08 value, func_275570 (0x275570)(skin->+0x20, value) and func_250BC8
// (0x250BC8)(skin)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107070, LoadModel_107070, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xA0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t block = call(rdram, ctx, runtime, 0x1FE338u, {x, 0x689B28u});
    if (block == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t first = call(rdram, ctx, runtime, 0x196B88u, {block, 0x689AB8u});
    const uint32_t second = call(rdram, ctx, runtime, 0x196B88u, {block, 0x689AC0u});
    const uint32_t third = call(rdram, ctx, runtime, 0x196B88u, {block, 0x689AC8u});
    const uint32_t skinEntry = call(rdram, ctx, runtime, 0x196B88u, {block, 0x689A08u});
    const uint32_t file = call(rdram, ctx, runtime, 0x196B88u, {block, 0x6899F8u});
    uint32_t v0 = file;
    const uint32_t a = first != 0 ? g.ld32(first + 0x18) : 0u;
    const uint32_t b = second != 0 ? g.ld32(second + 0x18) : 0u;
    const uint32_t c = third != 0 ? g.ld32(third + 0x18) : 0u;
    if (file != 0)
    {
        const uint32_t model = call(rdram, ctx, runtime, 0x255658u, {g.ld32(file + 0x18)});
        g.st32(obj + 0x20, model);
        v0 = g.ld32(file + 0x10);
        g.st32(obj + 0x24, v0);
        if (model != 0)
        {
            const uint32_t skin = call(rdram, ctx, runtime, 0x206F90u, {model});
            g.st32(obj + 0x1C, skin);
            if (skin != 0)
            {
                if (skinEntry != 0)
                {
                    call(rdram, ctx, runtime, 0x206FE8u, {g.ld32(obj + 0x20), skin});
                    g.st32(g.ld32(obj + 0x1C), g.ld32(g.ld32(obj + 0x1C)) | 0x1000);
                    call(rdram, ctx, runtime, 0x250638u, {g.ld32(obj + 0x1C)});
                }
                else
                {
                    call(rdram, ctx, runtime, 0x107A18u, {0x689B70u});
                    g.st32(obj + 0x1C, 0);
                }
            }
            g.st32(obj + 0x10, call(rdram, ctx, runtime, 0x1DF728u, {g.ld32(g.ld32(obj + 0x20) + 4)}));
            call(rdram, ctx, runtime, 0x1DB878u, {g.ld32(obj + 0x20), 0, b, a});
            if (g.ld32(obj + 0x30) != 0)
                call(rdram, ctx, runtime, 0x1ED508u, {g.ld32(obj + 0x30), 3});
            v0 = call(rdram, ctx, runtime, 0x1ECE68u, {g.ld32(obj + 0x20), c});
            g.st32(obj + 0x30, v0);
            if (v0 != 0)
                v0 = call(rdram, ctx, runtime, 0x1ED5C0u, {v0});
        }
    }
    if (skinEntry != 0 && g.ld32(skinEntry + 0x18) != 0 && g.ld32(obj + 0x1C) != 0)
    {
        call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0x1C) + 0x20), g.ld32(skinEntry + 0x18)});
        v0 = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0x1C)});
    }
    ret(ctx, v0);
}
