// 0x10F438 ReadRecords_10F438(obj, x): the base call func_13BF68 (0x13BF68)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B4378) finds x's records; for each record r (until one with r->+0 = 0; the next is r +
// r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): records of kind 2, 1, 0 set +0x48, +0x4C, +0x50 to func_206D58
// (0x206D58)(r + 8, 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F438, ReadRecords_10F438, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4378u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 0 || kind == 1 || kind == 2)
            {
                const uint32_t at = kind == 2 ? 0x48u : kind == 1 ? 0x4Cu : 0x50u;
                g.st32(obj + at, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
