// 0x1843D0 ReadRecords_1843D0(obj, src): func_120200 (0x120200)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6C3C18)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x698100): types 0 / 2 / 4 set the flags obj+0x14C0 / +0x14C8 / +0x14D0 = (first data word
// != 0), types 1 / 3 keep the data address in obj+0x14C4 / +0x14CC. Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1843D0, ReadRecords_1843D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x120200u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6C3C18u));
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
        case 0: g.st32(obj + 0x14C0, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 1: g.st32(obj + 0x14C4, record + 8); break;
        case 2: g.st32(obj + 0x14C8, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 3: g.st32(obj + 0x14CC, record + 8); break;
        case 4: g.st32(obj + 0x14D0, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
