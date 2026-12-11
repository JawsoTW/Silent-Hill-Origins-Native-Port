// 0x170D98 ReadRecords_170D98(obj, src): func_171308 (0x171308)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF760)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x695430): type 0 copies the data word to obj+0x120, types 1-5 keep DuplicateString
// (0x206D58)(data, 0) in obj+0x12C + 4*(type-1) and count a non-empty copy (strlen (0x312AE0)) in obj+0x128. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170D98, ReadRecords_170D98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x171308u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF760u));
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
            g.st32(obj + 0x120, g.ld32(record + 8));
        else if (type < 6)
        {
            const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0});
            g.st32(obj + 0x12C + (type - 1) * 4, copy);
            if (copy != 0 && call(rdram, ctx, runtime, 0x312AE0u, {copy}) != 0)
                g.st32(obj + 0x128, g.ld32(obj + 0x128) + 1);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
