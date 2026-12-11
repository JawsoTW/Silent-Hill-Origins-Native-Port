// 0x146310 ReadRecords_146310(obj, x): the base reader func_13BF68 (0x13BF68)(obj, x); x's records from
// func_1FC700 (0x1FC700)(&cursor, x, *0x6B488C) of kind 0 set the float +0x48 from r->+8, then those from func_1FC700
// (&cursor2, x, *0x701A68) of kind 1 copy their 64 bytes at r + 8 to obj->+0x54
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146310, ReadRecords_146310, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t cursor = frame.at(0), cursor2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B488Cu)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 0)
        {
            ctx->f[0] = g.ldf(r + 8);
            g.stf(obj + 0x48, ctx->f[0]);
        }
        const uint32_t at = g.ld32(cursor);
        g.st32(cursor, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor2, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor2)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor2);
            if (g.ld32(r + 4) == 1)
            {
                const uint32_t to = g.ld32(obj + 0x54);
                g.stu64(to + 0x0, g.ldu64((r + 8) + 0x0));
                g.stu64(to + 0x8, g.ldu64((r + 8) + 0x8));
                g.stu64(to + 0x10, g.ldu64((r + 8) + 0x10));
                g.stu64(to + 0x18, g.ldu64((r + 8) + 0x18));
                g.stu64(to + 0x20, g.ldu64((r + 8) + 0x20));
                g.stu64(to + 0x28, g.ldu64((r + 8) + 0x28));
                g.stu64(to + 0x30, g.ldu64((r + 8) + 0x30));
                g.stu64(to + 0x38, g.ldu64((r + 8) + 0x38));
            }
            const uint32_t at = g.ld32(cursor2);
            g.st32(cursor2, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor2, 1});
        } while (g.ld32(g.ld32(cursor2)) != 0);
        v0 = g.ld32(cursor2);
    }
    ret(ctx, v0);
}
