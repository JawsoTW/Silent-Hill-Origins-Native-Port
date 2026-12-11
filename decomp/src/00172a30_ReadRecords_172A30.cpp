// 0x172A30 ReadRecords_172A30(obj, src): ReadRecords_175E68 (0x175E68)(obj, src), then opens the chunk reader at the
// stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF790)) and walks its records {size, type, data...}
// until a size of 0 (jump table 0x695940): types 0-5 Call1FEB08Then1FE690 (0x1FF380)(obj+0x5C + 8*type, data, 0),
// types 6-10 keep DuplicateString (0x206D58)(data, 0) in obj+0x94 + 4*(type-6), type 11 AssignRef1FECD8 (0x1FF3D0)
// (obj+0x38, obj+0x8C, data, 0). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172A30, ReadRecords_172A30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF790u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x690000u);
        if (type < 6)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x5C + type * 8, data, 0});
        else if (type < 11)
            g.st32(obj + 0x94 + (type - 6) * 4, call(rdram, ctx, runtime, 0x206D58u, {data, 0}));
        else if (type == 11)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x8C, data, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
