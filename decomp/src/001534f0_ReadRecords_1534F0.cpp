// 0x1534F0 ReadRecords_1534F0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF000)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x692690): type 0 AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x58, data, 0), types 1 / 5 / 6
// Call1FEB08Then1FE690 (0x1FF380)(obj+0x60 / +0x8C / +0x94, data, 0), type 2 keeps DuplicateString (0x206D58)
// (data, 0) in obj+0x84, types 3 / 4 / 7 / 8 copy the data word to obj+0x48 / +0xA4 / +0x50 / +0xA8, type 9 keeps
// "data word is set" in obj+0xBC. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1534F0, ReadRecords_1534F0, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF000u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x58, data, 0}); break;
        case 1: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x60, data, 0}); break;
        case 2: g.st32(obj + 0x84, call(rdram, ctx, runtime, 0x206D58u, {data, 0})); break;
        case 3: g.st32(obj + 0x48, g.ld32(data)); break;
        case 4: g.st32(obj + 0xA4, g.ld32(data)); break;
        case 5: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x8C, data, 0}); break;
        case 6: call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x94, data, 0}); break;
        case 7: g.st32(obj + 0x50, g.ld32(data)); break;
        case 8: g.st32(obj + 0xA8, g.ld32(data)); break;
        case 9: g.st32(obj + 0xBC, g.ld32(data) != 0 ? 1u : 0u); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
