// 0x11BEF0 ReadRecords_11BEF0(obj, x): the base call func_111670 (0x111670)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B4568) finds x's records; for
// each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): records
// of kind 0, 1, 2, 3 set the floats +0x8C, +0x90, +0x94, +0x98 from r->+8
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11BEF0, ReadRecords_11BEF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4568u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind <= 3)
            {
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x8C + kind * 4, ctx->f[0]);
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
