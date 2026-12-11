// 0x146D10 ReadRecords_146D10(obj, x): each record of kind 1 that func_1FC700 (0x1FC700)(&c, x, *0x701A68)
// finds restarts the model m = +0x54: func_2AD448 (0x2AD448)(m->+0x24, m), func_2ABC18 (0x2ABC18)(m, 0), func_2D6C00
// (0x2D6C00)(m), func_2AD0B8 (0x2AD0B8)(m->+0x24, m, 0), func_2AD350 (0x2AD350)(m->+0x24, m), func_2AD0B8(m->+0x24,
// m, 1);
// then for each record of func_1FC700(&cursor, x, *0x6BEE40): kind 0 the flag +0x40 (r->+8 != 0), 1 the float +0x44,
// 2
// the flag +0x48, 3 the float +0x4C, and after every record (any kind) func_147258 (0x147258)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146D10, ReadRecords_146D10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t first = frame.at(0), cursor = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        const uint32_t r = g.ld32(first);
        if (g.ld32(r + 4) == 1)
        {
            call(rdram, ctx, runtime, 0x2AD448u, {g.ld32(g.ld32(obj + 0x54) + 0x24), g.ld32(obj + 0x54)});
            call(rdram, ctx, runtime, 0x2ABC18u, {g.ld32(obj + 0x54), 0});
            call(rdram, ctx, runtime, 0x2D6C00u, {g.ld32(obj + 0x54)});
            call(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(g.ld32(obj + 0x54) + 0x24), g.ld32(obj + 0x54), 0});
            call(rdram, ctx, runtime, 0x2AD350u, {g.ld32(g.ld32(obj + 0x54) + 0x24), g.ld32(obj + 0x54)});
            call(rdram, ctx, runtime, 0x2AD0B8u, {g.ld32(g.ld32(obj + 0x54) + 0x24), g.ld32(obj + 0x54), 1});
        }
        const uint32_t cur = g.ld32(first);
        g.st32(first, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE40u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4))
            {
            case 0:
                g.st32(obj + 0x40, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 1:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x44, ctx->f[0]);
                break;
            case 2:
                g.st32(obj + 0x48, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x4C, ctx->f[0]);
                break;
            default:
                break;
            }
            call(rdram, ctx, runtime, 0x147258u, {obj});
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
