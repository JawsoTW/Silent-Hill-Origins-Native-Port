// 0x17BFC0 ReadRecords_17BFC0(obj, src): the base Call170690_171B48 (0x171B48)(obj, src), then opens the chunk reader at
// the stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF8D8)) and walks its records {size, type, data...}
// until a size of 0 (jump table 0x696F70): types 0 / 1 / 11 / 12 / 13 point obj+0xF0 / +0xF4 / +0x160 / +0x164 / +0x168
// at the data string (0 for an empty one), type 15 points obj+0x16C at the data, types 2 / 3 assign the refs obj+0xF8 /
// +0x100 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)), type 4 names the ref obj+0x108 (Call1FEB08Then1FE690
// (0x1FF380)(ref, data, 0)), types 5 / 7 / 9 copy the data word to obj+0x11C / +0x150 / +0x13C, types 8 / 10 the data
// float to obj+0x154 / +0x140, and types 6 / 14 / 16 store "data word set" in obj+0x110 / +0x114 / +0x148. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17BFC0, ReadRecords_17BFC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x171B48u);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF8D8u)});
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    // a string field points at the data, or holds 0 when the string is empty
    const auto setString = [&](uint32_t field, uint32_t data) {
        g.st32(obj + field, data);
        if (data != 0 && int8_t(g.ld8(data)) == 0)
            g.st32(obj + field, 0);
    };
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0: setString(0xF0, data); break;
        case 1: setString(0xF4, data); break;
        case 11: setString(0x160, data); break;
        case 12: setString(0x164, data); break;
        case 13: setString(0x168, data); break;
        case 15: g.st32(obj + 0x16C, data); break;
        case 2: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xF8, data, 0}); break;
        case 3: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x100, data, 0}); break;
        case 4: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x108, data, 0}); break;
        case 5: g.st32(obj + 0x11C, g.ld32(data)); break;
        case 7: g.st32(obj + 0x150, g.ld32(data)); break;
        case 9: g.st32(obj + 0x13C, g.ld32(data)); break;
        case 8:
            ctx->f[0] = g.ldf(data);
            g.stf(obj + 0x154, ctx->f[0]);
            break;
        case 10:
            ctx->f[0] = g.ldf(data);
            g.stf(obj + 0x140, ctx->f[0]);
            break;
        case 6: g.st32(obj + 0x110, g.ld32(data) != 0 ? 1 : 0); break;
        case 14: g.st32(obj + 0x114, g.ld32(data) != 0 ? 1 : 0); break;
        case 16: g.st32(obj + 0x148, g.ld32(data) != 0 ? 1 : 0); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
