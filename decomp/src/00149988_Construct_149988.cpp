// 0x149988 Construct_149988(obj, x): a constructor: the base constructor func_149640 (0x149640)(obj, x),
// +0x54 = +0x58 = 0, +0x50 = x, vtables +0x3C = 0x691960 and +0x34 = 0x691980, the messages 0x6BF898 and 0x6BF8A0
// registered on obj + 0x38 (func_1FF260 (0x1FF260)(.., 0, 0x8000)); then the name n = 0x691930, or, when func_1FE2A8
// (0x1FE2A8)(x) is set, the text r + 8 of the last record of kind 0 among x's records (func_1FC700 (0x1FC700)
// (&cursor, x, *0x6BEE90), walked with func_1FC320 (0x1FC320)) when there is one, goes to func_107A18 (0x107A18)
// (0x691938, n) (only when func_1FE2A8 was set); returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149988, Construct_149988, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x149640u, {o, x});
    g.st32(o + 0x54, 0);
    g.st32(o + 0x58, 0);
    g.st32(o + 0x50, x);
    g.st32(o + 0x3C, 0x691960u);
    g.st32(o + 0x34, 0x691980u);
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF898u, 0, 0x8000});
    call(rdram, ctx, runtime, 0x1FF260u, {o + 0x38, 0x6BF8A0u, 0, 0x8000});
    if (call(rdram, ctx, runtime, 0x1FE2A8u, {x}) != 0)
    {
        uint32_t name = 0x691930u;
        call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE90u)});
        while (g.ld32(g.ld32(cursor)) != 0)
        {
            const uint32_t r = g.ld32(cursor);
            setReg(ctx, 6, g.ld32(r));
            setReg(ctx, 7, r + 8);
            setReg(ctx, 3, g.ld32(r + 4));
            if (g.ld32(r + 4) == 0)
                name = r + 8;
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        }
        call(rdram, ctx, runtime, 0x107A18u, {0x691938u, name});
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
