// 0x103CB8 ReadRecords_103CB8(obj, x): the record reader as in
// ReadRecords_10B550 (records from func_1FC700 (0x1FC700)(&cursor, x, *0x6B4208) after func_13B438 (0x13B438)(obj,
// x)):
// kinds 0-3 give func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0xDC / + 0xE4 / + 0xEC / + 0xF4, r + 8, 0), kinds 4-7 the
// flags +0x104, +0x108, +0x10C, +0x100 (r->+8 != 0), kind 8 +0xFC = r + 8, kind 9 the flag +0x110
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103CB8, ReadRecords_103CB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4208u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            switch (g.ld32(r + 4)) // the jump table at 0x6895B0
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xDC, r + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xE4, r + 8, 0});
                break;
            case 2:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xEC, r + 8, 0});
                break;
            case 3:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF4, r + 8, 0});
                break;
            case 4:
                g.st32(obj + 0x104, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 5:
                g.st32(obj + 0x108, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 6:
                g.st32(obj + 0x10C, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 7:
                g.st32(obj + 0x100, g.ld32(r + 8) != 0 ? 1u : 0u);
                break;
            case 8:
                g.st32(obj + 0xFC, r + 8);
                break;
            case 9:
                g.st32(obj + 0x110, g.ld32(r + 8) != 0 ? 1u : 0u);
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
