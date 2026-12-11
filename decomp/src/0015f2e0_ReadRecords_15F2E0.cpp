// 0x15F2E0 ReadRecords_15F2E0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF580)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6934E0): type 0 keeps the data's address in obj+0x48, types 1 / 13 keep the data word in
// +0x54 / +0x70 and free the array built from the old value (+0x50 / +0x6C, OperatorDeleteArray (0x202350), then
// 0), type 7 the data word in +0xB4, and the rest copy the data float: 2-6 to +0x58 / +0x60 / +0x5C / +0x64 /
// +0x68, 8-12 to +0xA4 / +0xAC / +0x9C / +0xA0 / +0x98, 14-18 to +0x74 / +0x7C / +0x78 / +0x80 / +0x84. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15F2E0, ReadRecords_15F2E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    // the float field per type (0 = not a float record)
    static const uint32_t kFloat[19] = {0,    0,    0x58, 0x60, 0x5C, 0x64, 0x68, 0,    0xA4, 0xAC,
                                        0x9C, 0xA0, 0x98, 0,    0x74, 0x7C, 0x78, 0x80, 0x84};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF580u));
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
            g.st32(obj + 0x48, record + 8);
        else if (type == 1 || type == 13)
        {
            // the count word and the array built for the old count
            const uint32_t array = obj + (type == 1 ? 0x50 : 0x6C);
            const uint32_t old = g.ld32(array);
            g.st32(array + 4, g.ld32(record + 8));
            if (old != 0)
            {
                call(rdram, ctx, runtime, 0x202350u, {old});
                g.st32(array, 0);
            }
        }
        else if (type == 7)
            g.st32(obj + 0xB4, g.ld32(record + 8));
        else if (type < 19)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloat[type], ctx->f[0]);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
