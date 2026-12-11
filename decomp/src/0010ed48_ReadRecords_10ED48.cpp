// 0x10ED48 ReadRecords_10ED48(obj, x): the base reader func_13BF68 (0x13BF68)(obj, x), then for each record r of x
// found by func_1FC700 (0x1FC700)(&cursor, x, *0x6B4360): a kind k = r->+4 below 17 (a switch through the jump table
// at
// 0x68A1E0, every case picks the slot 2k) sets the slot +0x4C + 4k = func_10F398 (0x10F398)(obj + 0x44, r + 8)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10ED48, ReadRecords_10ED48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4360u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            setReg(ctx, 5, r);
            if (kind < 17)
                g.st32(obj + 0x4C + kind * 4, call(rdram, ctx, runtime, 0x10F398u, {obj + 0x44, r + 8}));
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
