// 0x14A000 ReadRecords_14A000(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6BEEC0) after func_13BF68 (0x13BF68)(obj,
// x)):
// kinds 0-2 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x4C / + 0x54 / + 0x44, r + 8, 0), kind 3 func_1FF380
// (0x1FF380)(obj + 0x5C, r + 8, 0), kinds 4-6 the flags +0x64, +0x6C, +0x70 (r->+8 != 0), kind 7 nothing
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14A000, ReadRecords_14A000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6BEEC0u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x691A50
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x54, r + 8, 0});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x5C, r + 8, 0});
                break;
            case 4:
                g.st32(obj + 0x64, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 5:
                g.st32(obj + 0x6C, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 6:
                g.st32(obj + 0x70, g.ld32(r + 8) != 0 ? 1u : 0u);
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
