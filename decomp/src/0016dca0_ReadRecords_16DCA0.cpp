// 0x16DCA0 ReadRecords_16DCA0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6D0)) and walks its records {size, type, data...} until a
// size of 0: type 0 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, its data, 0), type 1 to
// Call1FEB08Then1FE690 (0x1FF380)(obj + 0x4C, its data, 0), type 2 is copied (DuplicateString (0x206D58)(its data,
// 0)) to obj+0x54. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the
// last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16DCA0, ReadRecords_16DCA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x50);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF6D0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 1)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, record + 8, 0});
        else if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type == 2)
            g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0, record + 8}));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
