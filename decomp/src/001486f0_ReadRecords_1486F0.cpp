// 0x1486F0 ReadRecords_1486F0(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6BEE78) after func_147878 (0x147878)(obj,
// x)):
// kind 0 gives func_1FF380 (0x1FF380)(obj + 0xE0, r + 8, 0x6915D0), kinds 1, 2 func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj
// +
// 0xE8 / + 0xF0, r + 8, 0), kinds 3, 4 func_1FF380(obj + 0xF8 / + 0x100, r + 8, 0x6915E0), kinds 5-7 the flags
// +0x108,
// +0x10C, +0x110 (r->+8 != 0), kinds 8-11 the floats +0x114, +0x118, +0x11C, +0x120
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1486F0, ReadRecords_1486F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x147878u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE78u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x6915F0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xE0, r + 8, 0x6915D0u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xE8, r + 8, 0});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF0, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xF8, r + 8, 0x6915E0u});
                break;
            case 4:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x100, r + 8, 0x6915E0u});
                break;
            case 5:
                g.st32(obj + 0x108, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 6:
                g.st32(obj + 0x10C, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 7:
                g.st32(obj + 0x110, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 8:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x114, ctx->f[0]);
                break;
            case 9:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x118, ctx->f[0]);
                break;
            case 10:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x11C, ctx->f[0]);
                break;
            case 11:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x120, ctx->f[0]);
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
