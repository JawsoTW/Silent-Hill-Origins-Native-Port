// 0x10B100 ReadRecords_10B100(obj, x): the base call func_13BF68 (0x13BF68)(obj, x), then func_1FC700
// (0x1FC700)(&cursor, x, *0x6B42F0) finds x's records; for
// each record r (until one with r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)): records
// of kind 0 and 1 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44 or obj + 0x4C, r + 8, 0), kind 2 sets
// +0x54 = func_206D58 (0x206D58)(r + 8, 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10B100, ReadRecords_10B100, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B42F0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind == 0 || kind == 1)
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (kind == 0 ? 0x44u : 0x4Cu), r + 8, 0});
            else if (kind == 2)
                g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0, r + 8}));
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
