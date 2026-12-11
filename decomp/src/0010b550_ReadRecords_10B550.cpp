// 0x10B550 ReadRecords_10B550(obj, x): the base reader func_13BF68 (0x13BF68)
// (obj, x), then func_1FC700 (0x1FC700)(&cursor, x, *0x6B4300) finds x's records; for each record r (until one with
// r->+0 = 0; the next is r + r->+0, then func_1FC320 (0x1FC320)(&cursor, 1)) the switch on the kind r->+4: kinds 0
// and 1
// give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44 or + 0x4C, r + 8, 0), kind 2 sets +0x54 = func_206D58 (0x206D58)
// (r + 8, 0), kinds 3 and 4 set the floats +0x58 and +0x5C from r->+8
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10B550, ReadRecords_10B550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4300u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x689DB0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, r + 8, 0});
                break;
            case 2:
                g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
                break;
            case 3:
                ctx->f[0] = g.ldf(r + 8);
                g.stf(obj + 0x58, ctx->f[0]);
                break;
            case 4:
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
