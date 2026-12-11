// 0x111670 ReadRecords_111670(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6B44A8) after func_13BF68 (0x13BF68)(obj,
// x)):
// kinds 0, 1 and 4 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x60 / + 0x68 / + 0x70, r + 8, 0), kind 2 calls
// func_111B18 (0x111B18)(obj) with the float r->+8, kinds 3, 6 and 7 set the floats +0x5C, +0x7C, +0x80, kinds 5, 8
// and
// 9 the flags +0x78, +0x84, +0x88
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111670, ReadRecords_111670, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B44A8u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68A7D0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x60, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x68, r + 8, 0});
                break;
            case 2:
                ctx->f[12] = g.ldf(r + 8);
                call(rdram, ctx, runtime, 0x111B18u, {obj});
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x5C, ctx->f[0]);
                break;
            case 4:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x70, r + 8, 0});
                break;
            case 5:
                g.st32(obj + 0x78, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 6:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x7C, ctx->f[0]);
                break;
            case 7:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x80, ctx->f[0]);
                break;
            case 8:
                g.st32(obj + 0x84, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 9:
                g.st32(obj + 0x88, g.ld32(r + 8) != 0 ? 1u : 0u);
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
