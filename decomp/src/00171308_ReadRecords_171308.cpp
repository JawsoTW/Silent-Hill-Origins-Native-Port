// 0x171308 ReadRecords_171308(obj, src): Call170690_171B48 (0x171B48)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF770)) and walks its records {size, type, data...}
// until a size of 0 (jump table 0x695540): types 0 / 1 Call1FEB08Then1FE690 (0x1FF380)(obj+0xF0 / +0xF8, data, 0),
// types 2 / 4 keep DuplicateString (0x206D58)(data, 0) in obj+0x100 / +0x108, types 3 / 5 / 6 keep "data word is
// set" in obj+0x104 / +0x10C / +0x110. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171308, ReadRecords_171308, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x171B48u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF770u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xF0, data, 0}); break;
        case 1: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xF8, data, 0}); break;
        case 2: g.st32(obj + 0x100, call(rdram, ctx, runtime, 0x206D58u, {data, 0})); break;
        case 3: g.st32(obj + 0x104, g.ld32(data) != 0 ? 1u : 0u); break;
        case 4: g.st32(obj + 0x108, call(rdram, ctx, runtime, 0x206D58u, {data, 0})); break;
        case 5: g.st32(obj + 0x10C, g.ld32(data) != 0 ? 1u : 0u); break;
        case 6: g.st32(obj + 0x110, g.ld32(data) != 0 ? 1u : 0u); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
