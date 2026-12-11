// 0x147C18 ReadRecords_147C18(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6BEE68) after func_147878 (0x147878)(obj,
// x)):
// kinds 0, 1 give func_1FF380 (0x1FF380)(obj + 0xE0 / + 0xF0, r + 8, 0x691360), kinds 2, 3 func_1FF3D0 (0x1FF3D0)(obj
// +
// 0x38, obj + 0xF8 / + 0x100, r + 8, 0), kinds 4-6 func_1FF380(obj + 0x108 / + 0x110 / + 0x118, r + 8, 0x691370),
// kinds 7, 8 the flags +0x130 / +0x134 (r->+8 != 0), kind 9 the float +0x138
#include "ps2x_decomp.h"

PS2X_DECOMP(0x147C18, ReadRecords_147C18, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x147878u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEE68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x691380
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xE0, r + 8, 0x691360u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xF0, r + 8, 0x691360u});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF8, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x100, r + 8, 0});
                break;
            case 4:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x108, r + 8, 0x691370u});
                break;
            case 5:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x110, r + 8, 0x691370u});
                break;
            case 6:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x118, r + 8, 0x691370u});
                break;
            case 7:
                g.st32(obj + 0x130, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 8:
                g.st32(obj + 0x134, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 9:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x138, ctx->f[0]);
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
