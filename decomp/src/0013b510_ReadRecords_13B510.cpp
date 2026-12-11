// 0x13B510 ReadRecords_13B510(obj, x): func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) finds x's records; for
// each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record
// of kind 1 gives func_1FE580 (0x1FE580)(obj->+0x40, r) when obj->+0x40 is set; one of kind 4 gives
// func_13BBC0 (0x13BBC0)(obj, obj->+0xC4, r->+8 == 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B510, ReadRecords_13B510, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 1 && g.ld32(obj + 0x40) != 0)
                call(rdram, ctx, runtime, 0x1FE580u, {g.ld32(obj + 0x40), r});
            else if (kind == 4)
                call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), g.ld32(r + 8) == 0 ? 1u : 0u});
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
