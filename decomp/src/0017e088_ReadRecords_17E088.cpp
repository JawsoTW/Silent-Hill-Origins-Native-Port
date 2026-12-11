// 0x17E088 ReadRecords_17E088(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader,
// src, the word 0x6BF994)) and walks its records {size, type, data...} until a size of 0 (jump table 0x697A00):
// types 0 / 1 copy the data word to obj+0x34 / +0x38, types 2-5 keep DuplicateString (0x206D58)(data, 0) in
// obj+0x3C + 4*(type-2), deleting (OperatorDelete (0x2022E0)) and clearing an empty copy. Each step moves the cursor
// by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E088, ReadRecords_17E088, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6BF994u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x690000u);
        if (type < 2)
            g.st32(obj + 0x34 + type * 4, g.ld32(data));
        else if (type < 6)
        {
            const uint32_t slot = obj + 0x3C + (type - 2) * 4;
            const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {data, 0});
            g.st32(slot, copy);
            if (copy != 0 && g.ld8(copy) == 0)
            {
                call(rdram, ctx, runtime, 0x2022E0u, {copy});
                g.st32(slot, 0);
            }
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
