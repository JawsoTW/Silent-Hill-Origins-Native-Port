// 0x13D168 ReadRecords_13D168(obj, x): the base call func_13B510 (0x13B510)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x701A68) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 1 gives func_1FE580 (0x1FE580)(obj->+0x40, r)
// when obj->+0x40 is set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13D168, ReadRecords_13D168, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B510u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 1 && g.ld32(obj + 0x40) != 0)
                call(rdram, ctx, runtime, 0x1FE580u, {g.ld32(obj + 0x40), r});
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
