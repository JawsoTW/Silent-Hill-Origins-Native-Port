// 0x147508 ReadRecords_147508(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6BEE50) after func_13BF68 (0x13BF68)(obj,
// x)):
// kind 0 gives func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44, r + 8, 0x6910A0), kinds 1 and 2 replace the names +0x4C
// /
// +0x50 (the old one freed with func_2022E0 (0x2022E0), the new one from func_206D58 (0x206D58)(r + 8, 0)), kinds 3-5
// the floats +0x54, +0x58, +0x5C
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147508, ReadRecords_147508, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE50u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x6910B0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, r + 8, 0x6910A0u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x4C)});
                g.st32(obj + 0x4C, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
                break;
            case 2:
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x50)});
                g.st32(obj + 0x50, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x54, ctx->f[0]);
                break;
            case 4:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x58, ctx->f[0]);
                break;
            case 5:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x5C, ctx->f[0]);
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
