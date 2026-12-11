// 0x13B750 Load_13B750(obj, x, flag): +0xC4 = func_200F40 (0x200F40)(x, obj + 0x38) when flag is set, else
// func_200F70 (0x200F70)(x, obj + 0x38); +0xD4 = flag; when +0xC4 is set func_2018F0 (0x2018F0)(func_1FE2A8
// (0x1FE2A8)(x), &a, 0, &b), else func_107070 (0x107070)(obj + 0x4C, x), +0xC4 = func_107B60 (0x107B60)(obj + 0x4C)
// and the message 0x6F8880 registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); then +0xC8 = +0xCC = 0,
// func_13C2A8 (0x13C2A8)(obj, obj->+0xC4->+4), func_226810 (0x226810)(obj->+0x40), func_13BD00 (0x13BD00)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B750, Load_13B750, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1), flag = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    g.st32(obj + 0xC4, call(rdram, ctx, runtime, flag != 0 ? 0x200F40u : 0x200F70u, {x, obj + 0x38}));
    g.st32(obj + 0xD4, flag);
    if (g.ld32(obj + 0xC4) != 0)
    {
        const uint32_t k = call(rdram, ctx, runtime, 0x1FE2A8u, {x});
        call(rdram, ctx, runtime, 0x2018F0u, {k, frame.at(0), 0, frame.at(4)});
    }
    else
    {
        call(rdram, ctx, runtime, 0x107070u, {obj + 0x4C, x});
        g.st32(obj + 0xC4, call(rdram, ctx, runtime, 0x107B60u, {obj + 0x4C}));
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    }
    const uint32_t c4 = g.ld32(obj + 0xC4);
    g.st32(obj + 0xC8, 0);
    g.st32(obj + 0xCC, 0);
    call(rdram, ctx, runtime, 0x13C2A8u, {obj, g.ld32(c4 + 4)});
    call(rdram, ctx, runtime, 0x226810u, {g.ld32(obj + 0x40)});
    call(rdram, ctx, runtime, 0x13BD00u, {obj});
    retVoid(ctx);
}
