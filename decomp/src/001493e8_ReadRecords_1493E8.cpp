// 0x1493E8 ReadRecords_1493E8(obj, x): the base call func_13BF68 (0x13BF68)(obj, x), then func_1FC700 (0x1FC700)
// (&cursor, x, *0x6BEE88) finds x's records; for each record r (until one with r->+0 = 0; the next is r + r->+0, then
// func_1FC320 (0x1FC320)(&cursor, 1)): kinds 4 and 5 point +0x44 / +0x48 at the text r + 8 (0 when it is empty),
// kind 6 sets +0x4C = (r->+8 != 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1493E8, ReadRecords_1493E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE88u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 4 || kind == 5)
            {
                const uint32_t at = kind == 4 ? 0x44u : 0x48u;
                g.st32(obj + at, r + 8);
                if (g.ld8(r + 8) == 0)
                    g.st32(obj + at, 0);
            }
            else if (kind == 6)
                g.st32(obj + 0x4C, g.ld32(r + 8) != 0 ? 1u : 0u);
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
