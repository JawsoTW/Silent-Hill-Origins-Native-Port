// 0x1915F0 ReadRecords_1915F0(obj, src): func_188CF8 (0x188CF8)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6CBD98)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6995A0): type 0 keeps the data address in obj+0xC0, 1 in obj+0xC4 (0 for an empty
// string), 2 sets obj+0xE0 = (first data word != 0), 3 AssignRef1FECD8 (0x1FF3D0)(obj + 0x78, obj + 0xE4, data, 0),
// 4 copies the word to obj+0x110. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader,
// 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1915F0, ReadRecords_1915F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x188CF8u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6CBD98u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x6A0000u);
        switch (type)
        {
        case 0: g.st32(obj + 0xC0, record + 8); break;
        case 1:
            g.st32(obj + 0xC4, record + 8);
            if (record + 8 != 0 && g.ld8(record + 8) == 0)
                g.st32(obj + 0xC4, 0);
            break;
        case 2: g.st32(obj + 0xE0, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 3: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x78, obj + 0xE4, record + 8, 0}); break;
        case 4: g.st32(obj + 0x110, g.ld32(record + 8)); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
