// 0x188CF8 ReadRecords_188CF8(obj, src): func_13BF68 (0x13BF68)(obj+0x40, src) and ReadRecords_187F28 (0x187F28)(obj,
// src), then opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD20)) and
// walks its records {size, type, data...} until a size of 0 (jump table 0x698B20): types 0-2 set the names
// obj+0x84 / +0x8C / +0x94 (Call1FEB08Then1FE690 (0x1FF380)(name, data, 0)), types 3 / 5 / 8 keep DuplicateString
// (0x206D58)(data, 0) in +0xB0 / +0x9C / +0xA8, types 4 / 6 / 7 / 9 / 10 keep "data word set" in +0xB4 / +0xA0 /
// +0xA4 / +0xAC / +0xB8. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1).
// v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188CF8, ReadRecords_188CF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    enum Kind { kName, kString, kFlag };
    static const struct { Kind kind; uint32_t field; } kRecord[11] = {
        {kName, 0x84},   {kName, 0x8C}, {kName, 0x94}, {kString, 0xB0}, {kFlag, 0xB4}, {kString, 0x9C},
        {kFlag, 0xA0},   {kFlag, 0xA4}, {kString, 0xA8}, {kFlag, 0xAC}, {kFlag, 0xB8}};
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u, {obj + 0x40});
    setReg64(ctx, 5, src);
    call(rdram, ctx, runtime, 0x187F28u, {obj});
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD20u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x6A0000u);
        if (type < 11)
        {
            const uint32_t field = obj + kRecord[type].field;
            if (kRecord[type].kind == kName)
                call(rdram, ctx, runtime, 0x1FF380u, {field, record + 8, 0});
            else if (kRecord[type].kind == kString)
                g.st32(field, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
            else
                g.st32(field, g.ld32(record + 8) != 0 ? 1u : 0u);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
