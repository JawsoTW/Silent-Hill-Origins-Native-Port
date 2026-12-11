// 0x11AF38 ReadRecords_11AF38(obj, x): the record reader as in
// ReadRecords_10B550 but on the base reader func_111670 (0x111670)(obj, x) and the records from func_1FC700
// (0x1FC700)
// (&cursor, x, *0x6B4554): kinds 0 and 1 give func_1FF380 (0x1FF380)(obj + 0xA0 / + 0x98, r + 8, 0x68AFA0 /
// 0x68AFB0),
// kinds 2-5 copy r->+8 to +0x90, +0x8C, +0x94, +0x110, kinds 6-8 and 10 the floats +0x114, +0x118, +0x11C, +0xF4,
// kind 9
// the flag +0xF0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11AF38, ReadRecords_11AF38, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x111670u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4554u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68AFE0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xA0, r + 8, 0x68AFA0u});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x98, r + 8, 0x68AFB0u});
                break;
            case 2:
                g.st32(obj + 0x90, g.ld32(r + 8));
                break;
            case 3:
                g.st32(obj + 0x8C, g.ld32(r + 8));
                break;
            case 4:
                g.st32(obj + 0x94, g.ld32(r + 8));
                break;
            case 5:
                g.st32(obj + 0x110, g.ld32(r + 8));
                break;
            case 6:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x114, ctx->f[0]);
                break;
            case 7:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x118, ctx->f[0]);
                break;
            case 8:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x11C, ctx->f[0]);
                break;
            case 9:
                g.st32(obj + 0xF0, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 10:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0xF4, ctx->f[0]);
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
