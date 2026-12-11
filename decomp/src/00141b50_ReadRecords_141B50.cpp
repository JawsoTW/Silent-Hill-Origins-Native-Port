// 0x141B50 ReadRecords_141B50(obj, x): the base call func_140318 (0x140318)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B4860) finds x's records; for
// each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record
// of kind 0 gives func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x6C, r + 8, 0); one of kind 1 copies its 12
// bytes at +8 to +0x74 and from there to +0x8C
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141B50, ReadRecords_141B50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x140318u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4860u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 0)
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x6C, r + 8, 0});
            else if (kind == 1)
            {
                g.stu64(obj + 0x74, g.ldu64(r + 8));
                g.st32(obj + 0x7C, g.ld32(r + 0x10));
                g.stu64(obj + 0x8C, g.ldu64(obj + 0x74));
                g.st32(obj + 0x94, g.ld32(obj + 0x7C));
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
