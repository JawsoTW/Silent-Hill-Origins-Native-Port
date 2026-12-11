// 0x13DB48 ReadRecords_13DB48(obj, x): the record reader as in
// ReadRecords_10B550 but on the base reader func_13B438 (0x13B438)(obj, x) and the records from func_1FC700
// (0x1FC700)
// (&cursor, x, *0x6B47E0): kinds 0 and 1 the floats +0xD8 / +0xDC, kinds 2-7 func_1FF3D0 (0x1FF3D0)(obj + 0x38,
// obj + 0xEC / 0xF4 / 0xFC / 0x104 / 0x10C / 0x114, r + 8, 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13DB48, ReadRecords_13DB48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47E0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68FC50
            {
            case 0:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0xD8, ctx->f[0]);
                break;
            case 1:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0xDC, ctx->f[0]);
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xEC, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF4, r + 8, 0});
                break;
            case 4:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xFC, r + 8, 0});
                break;
            case 5:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x104, r + 8, 0});
                break;
            case 6:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x10C, r + 8, 0});
                break;
            case 7:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x114, r + 8, 0});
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
