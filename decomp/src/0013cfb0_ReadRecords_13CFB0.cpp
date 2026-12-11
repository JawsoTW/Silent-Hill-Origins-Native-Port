// 0x13CFB0 ReadRecords_13CFB0(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6B47C0) after func_13B438 (0x13B438)(obj,
// x)):
// kinds 0, 1 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0xD8 / + 0xE0, r + 8, 0), kind 2 the flag +0xEC, kind 3
// copies r->+8 to +0x140, kinds 4-6 the floats +0x16C, +0x170, +0x174, kinds 7-10 the flags +0x178, +0x17C, +0x180,
// +0x190 (r->+8 != 0)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13CFB0, ReadRecords_13CFB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47C0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x68F7E0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xD8, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xE0, r + 8, 0});
                break;
            case 2:
                g.st32(obj + 0xEC, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 3:
                g.st32(obj + 0x140, g.ld32(r + 8));
                break;
            case 4:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x16C, ctx->f[0]);
                break;
            case 5:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x170, ctx->f[0]);
                break;
            case 6:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x174, ctx->f[0]);
                break;
            case 7:
                g.st32(obj + 0x178, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 8:
                g.st32(obj + 0x17C, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 9:
                g.st32(obj + 0x180, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 10:
                g.st32(obj + 0x190, g.ld32(r + 8) != 0 ? 1u : 0u);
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
