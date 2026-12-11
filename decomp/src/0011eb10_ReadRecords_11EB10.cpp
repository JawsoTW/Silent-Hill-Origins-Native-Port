// 0x11EB10 ReadRecords_11EB10(obj, x): the base call func_111670 (0x111670)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B45C0) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 0 sets the float obj->+0xD4 from r->+8
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11EB10, ReadRecords_11EB10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B45C0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0xD4, ctx->f[0]);
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
