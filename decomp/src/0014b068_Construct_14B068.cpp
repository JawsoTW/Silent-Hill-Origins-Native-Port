// 0x14B068 Construct_14B068(obj, x): the base constructor func_149640 (0x149640)(obj, x), +0x50 = x, the vtables
// 0x691D10 (+0x3C) and 0x691D30 (+0x34), +0x54/+0x58/+0x60/+0x64/+0x68 = 0, +0x5C = obj, obj listens for 0x6BF898 and
// 0x6BF8A0; when func_1FE2A8 (0x1FE2A8)(x) agrees, func_107A18 (0x107A18)(0x691CE8, name) with the name of x's last
// record of kind 0 (func_1FC700 (0x1FC700)(&cursor, x, *0x6BEF50); 0x691CE0 by default); then it listens for 0x6F8880
// and the first one (*0x3384E8) also for 0x6F8888; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14B068, Construct_14B068, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x149640u, {obj, x});
    g.st32(obj + 0x54, 0);
    g.st32(obj + 0x64, 0);
    g.st32(obj + 0x68, 0);
    g.st32(obj + 0x50, x);
    g.st32(obj + 0x3C, 0x691D10u);
    g.st32(obj + 0x34, 0x691D30u);
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF898u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6BF8A0u, 0, 0x8000});
    g.st32(obj + 0x60, 0);
    g.st32(obj + 0x58, 0);
    g.st32(obj + 0x5C, obj);
    if (call(rdram, ctx, runtime, 0x1FE2A8u, {x}) != 0)
    {
        uint32_t name = 0x691CE0u;
        call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEF50u)});
        while (g.ld32(g.ld32(cursor)) != 0)
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
                name = r + 8;
            setReg(ctx, 7, r + 8);
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        }
        call(rdram, ctx, runtime, 0x107A18u, {0x691CE8u, name});
    }
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000});
    if (g.ld32(0x3384E8u) == 0)
    {
        g.st32(0x3384E8u, obj);
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8888u, 0, 0});
    }
    ret(ctx, obj);
}
