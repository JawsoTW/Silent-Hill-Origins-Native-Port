// 0x119B88 ReadRecords_119B88(obj, x): the base reader func_111670 (0x111670)(obj, x); the records that
// func_1FC700 (0x1FC700)(&c, x, *0x701A68) finds are only stepped over; then for the records of func_1FC700(&cursor,
// x,
// *0x6B4538), switched on r->+4 (the jump table at 0x68AE50): kinds 0-2 the floats +0x8C, +0x90, +0x94, kinds 3-7
// func_1FF380 (0x1FF380)(obj + 0x98 / + 0xA0 / + 0xA8 / + 0xB0 / + 0xB8, r + 8, 0x68AE40)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x119B88, ReadRecords_119B88, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    const uint32_t first = frame.at(0), cursor = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        const uint32_t r = g.ld32(first);
        g.st32(first, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4538u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68AE50
            {
            case 0:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x8C, ctx->f[0]);
                break;
            case 1:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x90, ctx->f[0]);
                break;
            case 2:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x94, ctx->f[0]);
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x98 + 8 * (g.ld32(r + 4) - 3), r + 8, 0x68AE40u});
                break;
            default:
                break;
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
