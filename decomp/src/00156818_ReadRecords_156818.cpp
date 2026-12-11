// 0x156818 ReadRecords_156818(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF068)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x692A60): types 0-12 and 16 / 17 copy the data float to obj+0x54 / +0x58 / +0x5C / +0x60
// / +0x64 / +0x88 / +0x8C / +0x90 / +0x94 / +0x78 / +0x7C / +0x80 / +0x84 and +0x98 / +0x9C, type 13 calls
// SetState338608 (0x156D78)("data word set"), types 14 / 15 assign the refs obj+0xA8 / +0xB0 (AssignRef1FECD8
// (0x1FF3D0)(obj+0x38, ref, data, 0)). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156818, ReadRecords_156818, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    // the float field per type (0 = not a float record)
    static const uint32_t kFloat[18] = {0x54, 0x58, 0x5C, 0x60, 0x64, 0x88, 0x8C, 0x90, 0x94,
                                        0x78, 0x7C, 0x80, 0x84, 0,    0,    0,    0x98, 0x9C};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF068u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 13)
            call(rdram, ctx, runtime, 0x156D78u, {g.ld32(record + 8) != 0 ? 1u : 0u});
        else if (type == 14 || type == 15)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (type == 14 ? 0xA8u : 0xB0u), record + 8, 0});
        else if (type < 18)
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
