// 0x13FA30 ReadRecords_13FA30(obj, x): the base call func_13B438 (0x13B438)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B4828) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): a record of kind 0 gives func_107C30 (0x107C30)(obj + 0x4C, mode)
// with mode 0 or 1 for r->+8 = 0 or 1, else 2
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13FA30, ReadRecords_13FA30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4828u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                const uint32_t mode = g.ld32(r + 8);
                call(rdram, ctx, runtime, 0x107C30u, {obj + 0x4C, mode == 0 ? 0u : mode == 1 ? 1u : 2u});
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
