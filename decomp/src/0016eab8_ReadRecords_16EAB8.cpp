// 0x16EAB8 ReadRecords_16EAB8(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6E8)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x694F60): type 0 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44, data, 0), 1 / 2 / 3 copy
// the first float of the data to obj+0x4C / +0x50 / +0x54, 4 / 5 the first word to obj+0x58 / +0x5C. Each step moves
// the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16EAB8, ReadRecords_16EAB8, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF6E8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        else if (type <= 3)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x4C + (type - 1) * 4, ctx->f[0]);
        }
        else if (type <= 5)
            g.st32(obj + 0x58 + (type - 4) * 4, g.ld32(record + 8));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
