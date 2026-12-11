// 0x149AA0 ReadRecords_149AA0(obj, x): the base call func_1493E8 (0x1493E8)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6BEE90) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 0 makes obj->+0x54 point at its text r + 8, or 0
// when that text is empty
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149AA0, ReadRecords_149AA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x1493E8u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE90u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                g.st32(obj + 0x54, r + 8);
                if (g.ld8(r + 8) == 0)
                    g.st32(obj + 0x54, 0);
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
