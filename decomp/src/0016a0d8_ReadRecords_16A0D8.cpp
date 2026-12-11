// 0x16A0D8 ReadRecords_16A0D8(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF638)) and walks its records {size, type, data...} until a
// size of 0: type 0 is copied (DuplicateString (0x206D58)(its data, 0)) to obj+0x44, type 1 sets obj+0x48 = (its
// first word != 0), type 2 goes to AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x4C, its data, 0), type 3 sets
// obj+0x54 = (its first word != 0). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16A0D8, ReadRecords_16A0D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF638u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 1)
            g.st32(obj + 0x48, g.ld32(record + 8) != 0 ? 1u : 0u);
        else if (type == 0)
        {
            // a2 is left as it was
            setReg(ctx, 4, record + 8);
            setReg(ctx, 5, 0);
            g.st32(obj + 0x44, call(rdram, ctx, runtime, 0x206D58u));
        }
        else
        {
            setReg(ctx, 6, record + 8);
            if (type == 2)
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, record + 8, 0});
            else if (type == 3)
                g.st32(obj + 0x54, g.ld32(record + 8) != 0 ? 1u : 0u);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
