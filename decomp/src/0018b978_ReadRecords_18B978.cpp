// 0x18B978 ReadRecords_18B978(obj, src): func_1915F0 (0x1915F0)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD50)) and walks its records {size, type, data...} until a
// size of 0: the first data word of type 0, 1 and 2 goes to obj+0x120, +0x124 and +0x128. Each step moves the cursor
// by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). At the end +0xC4 = 0. v0 = the last cursor (0
// without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18B978, ReadRecords_18B978, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1915F0u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD50u));
    call(rdram, ctx, runtime, 0x1FC700u);
    uint32_t cursor = 0;
    if (g.ld32(g.ld32(reader)) != 0)
    {
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            if (type <= 2)
                g.st32(obj + 0x120 + type * 4, g.ld32(record + 8));
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
            cursor = g.ld32(reader);
        } while (g.ld32(cursor) != 0);
    }
    g.st32(obj + 0xC4, 0);
    ret(ctx, cursor);
}
