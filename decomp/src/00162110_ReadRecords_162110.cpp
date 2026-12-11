// 0x162110 ReadRecords_162110(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF5B8)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6938B0): type 0 keeps "data word set" in obj+0x4C, types 1-13 copy the data float to
// obj+0x50 / +0x54 / +0x58 / +0x5C / +0x60 / +0x84 / +0x88 / +0x8C / +0x90 / +0x74 / +0x78 / +0x7C / +0x80. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162110, ReadRecords_162110, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    static const uint32_t kFloatField[13] = {0x50, 0x54, 0x58, 0x5C, 0x60, 0x84, 0x88,
                                             0x8C, 0x90, 0x74, 0x78, 0x7C, 0x80};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF5B8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 0)
            g.st32(obj + 0x4C, g.ld32(record + 8) != 0 ? 1u : 0u);
        else if (type < 14)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloatField[type - 1], ctx->f[0]);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
