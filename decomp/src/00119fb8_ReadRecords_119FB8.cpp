// 0x119FB8 ReadRecords_119FB8(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6B4550) after func_13BF68 (0x13BF68)(obj,
// x)):
// kind 0 gives func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44, r + 8, 0x68AFA0), kinds 1 and 2 func_1FF380 (0x1FF380)
// (obj + 0x4C / + 0x54, r + 8, 0x68AFB0 / 0x68AFA0), kinds 3-5 the floats +0x5C, +0x60, +0x64
#include "ps2x_decomp.h"

PS2X_DECOMP(0x119FB8, ReadRecords_119FB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4550u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68AFC0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, r + 8, 0x68AFA0u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, r + 8, 0x68AFB0u});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x54, r + 8, 0x68AFA0u});
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x5C, ctx->f[0]);
                break;
            case 4:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x60, ctx->f[0]);
                break;
            case 5:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x64, ctx->f[0]);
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
