// 0x1879D8 ReadRecords_1879D8(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBCE0)) and walks its records {size, type, data...} until a
// size of 0: type 0 assigns the ref obj+0x44 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x44, data, 0)), 1 sets the
// name obj+0x4C (Call1FEB08Then1FE690 (0x1FF380)(obj+0x4C, data, 0)), 2 / 1000 keep the data's address in +0x54 /
// +0x78, 5 / 6 / 7 / 8 keep "data word set" in +0x58 / +0x5C / +0x60 / +0x74, 1001 the data float in +0x7C, 1002 /
// 1003 / 1004 the data word in +0x88 / +0x8C / +0x90. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1879D8, ReadRecords_1879D8, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6CBCE0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t data = record + 8;
        const auto flag = [&](uint32_t off) { g.st32(obj + off, g.ld32(data) != 0 ? 1u : 0u); };
        switch (g.ld32(record + 4))
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, data, 0});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, data, 0});
            break;
        case 2:
            g.st32(obj + 0x54, data);
            break;
        case 5:
            flag(0x58);
            break;
        case 6:
            flag(0x5C);
            break;
        case 7:
            flag(0x60);
            break;
        case 8:
            flag(0x74);
            break;
        case 1000:
            g.st32(obj + 0x78, data);
            break;
        case 1001:
            ctx->f[0] = g.ldf(data);
            g.stf(obj + 0x7C, ctx->f[0]);
            break;
        case 1002:
            g.st32(obj + 0x88, g.ld32(data));
            break;
        case 1003:
            g.st32(obj + 0x8C, g.ld32(data));
            break;
        case 1004:
            g.st32(obj + 0x90, g.ld32(data));
            break;
        default:
            break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
