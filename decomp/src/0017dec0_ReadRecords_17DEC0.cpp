// 0x17DEC0 ReadRecords_17DEC0(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader,
// src, the word 0x6BF988)) and walks its records {size, type, data...} until a size of 0 (jump table 0x697880):
// types 0 / 1 keep the data word in obj+0x34 / +0x38, type 2 "data word set" in +0x3C, type 3 the data float in
// +0x40, types 4-7 DuplicateString (0x206D58)(data, 0) in +0x44 / +0x48 / +0x4C / +0x50, deleting an empty copy
// again (OperatorDelete (0x2022E0), field = 0). Each step moves the cursor by the size and calls SkipToNextChunk
// (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17DEC0, ReadRecords_17DEC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6BF988u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 0 || type == 1)
            g.st32(obj + 0x34 + type * 4, g.ld32(record + 8));
        else if (type == 2)
            g.st32(obj + 0x3C, g.ld32(record + 8) != 0 ? 1u : 0u);
        else if (type == 3)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x40, ctx->f[0]);
        }
        else if (type < 8)
        {
            const uint32_t field = obj + 0x44 + (type - 4) * 4;
            const uint32_t text = call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0});
            g.st32(field, text);
            if (text != 0 && g.ld8(text) == 0)
            {
                call(rdram, ctx, runtime, 0x2022E0u, {text});
                g.st32(field, 0);
            }
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
