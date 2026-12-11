// 0x16CC08 ReadRecords_16CC08(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6A0)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x694B30): types 0 / 14 / 15 assign the refs obj+0x44 / +0xB8 / +0xC0 (AssignRef1FECD8
// (0x1FF3D0)(obj+0x38, ref, data, 0)), types 1-10 name the refs obj+0x4C..+0x94 (Call1FEB08Then1FE690 (0x1FF380)
// (ref, data, 0)), types 11 / 19 copy the data string to obj+0xC8 / +0xD0 (DuplicateString (0x206D58)(data, 0)),
// types 12 / 13 / 20 / 21 store "data word set" in obj+0xCC / +0xB4 / +0xD4 / +0xD8, type 16 the data float in
// obj+0xA4 and types 17 / 18 the data word in obj+0xA0 / +0xB0. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16CC08, ReadRecords_16CC08, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF6A0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0:
        case 14:
        case 15:
        {
            const uint32_t field = type == 0 ? 0x44u : type == 14 ? 0xB8u : 0xC0u;
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + field, data, 0});
            break;
        }
        case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C + 8 * (type - 1), data, 0});
            break;
        case 11:
            g.st32(obj + 0xC8, call(rdram, ctx, runtime, 0x206D58u, {data, 0}));
            break;
        case 19:
            g.st32(obj + 0xD0, call(rdram, ctx, runtime, 0x206D58u, {data, 0}));
            break;
        case 12:
            g.st32(obj + 0xCC, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 13:
            g.st32(obj + 0xB4, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 16:
            ctx->f[0] = g.ldf(data);
            g.stf(obj + 0xA4, ctx->f[0]);
            break;
        case 17:
            g.st32(obj + 0xA0, g.ld32(data));
            break;
        case 18:
            g.st32(obj + 0xB0, g.ld32(data));
            break;
        case 20:
            g.st32(obj + 0xD4, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 21:
            g.st32(obj + 0xD8, g.ld32(data) != 0 ? 1 : 0);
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
