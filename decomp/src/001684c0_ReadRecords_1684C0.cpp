// 0x1684C0 ReadRecords_1684C0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF608)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x694060): types 0-3 copy the float to obj+0x54 / +0x58 / +0x60 / +0x64, type 4 sets
// obj+0x50 = 1, +0x5C = 1.0 for a set first data word (else both 0), 5 / 6 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38,
// obj + 0x74 / +0x7C, data, 0). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the
// last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1684C0, ReadRecords_1684C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF608u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        constexpr uint32_t kFloatField[4] = {0x54u, 0x58u, 0x60u, 0x64u};
        switch (type)
        {
        case 4:
            if (g.ld32(record + 8) != 0)
            {
                ctx->f[0] = 1.0f;
                g.st32(obj + 0x50, 1);
                g.stf(obj + 0x5C, 1.0f);
            }
            else
            {
                g.st32(obj + 0x50, 0);
                g.st32(obj + 0x5C, 0);
            }
            break;
        case 5: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x74, record + 8, 0}); break;
        case 6: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x7C, record + 8, 0}); break;
        case 0:
        case 1:
        case 2:
        case 3:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloatField[type], ctx->f[0]);
            break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
