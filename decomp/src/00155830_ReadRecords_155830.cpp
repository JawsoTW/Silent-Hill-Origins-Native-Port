// 0x155830 ReadRecords_155830(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF058)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x692940): types 0 / 1 / 3 / 4 look the data name up (func_1B44D0 0x1B44D0) into obj+0xF8 /
// +0xFC / +0x100 / +0x104 and count a use (+0x54) on what was found; type 2 copies the float to obj+0xB0. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x155830, ReadRecords_155830, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF058u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        constexpr uint32_t kField[5] = {0xF8u, 0xFCu, 0, 0x100u, 0x104u};
        if (type == 2)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0xB0, ctx->f[0]);
        }
        else if (type < 5)
        {
            const uint32_t found = call(rdram, ctx, runtime, 0x1B44D0u, {g.ld32(reader) + 8});
            g.st32(obj + kField[type], found);
            if (found != 0)
                g.st32(found + 0x54, g.ld32(found + 0x54) + 1);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
