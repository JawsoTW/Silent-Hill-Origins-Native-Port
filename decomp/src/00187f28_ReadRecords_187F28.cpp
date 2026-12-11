// 0x187F28 ReadRecords_187F28(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src,
// the word 0x6CBD18)) and walks its records {size, type, data...} until a size of 0 (jump table 0x698A10): type 0
// keeps the data address in obj+4, 1 / 5 / 6 copy the float to obj+8 / +0x28 / +0x2C, 2 copies a 12-byte vector to
// obj+0x10, 3 / 4 set obj+0x20 / +0x24 = (first data word != 0). Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x187F28, ReadRecords_187F28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6CBD18u));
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
        case 0: g.st32(obj + 4, record + 8); break;
        case 1:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 8, ctx->f[0]);
            break;
        case 2:
        {
            const uint64_t xy = g.ldu64(record + 8);
            const uint32_t z = g.ld32(record + 0x10);
            g.stu64(obj + 0x10, xy);
            g.st32(obj + 0x18, z);
            break;
        }
        case 3: g.st32(obj + 0x20, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 4: g.st32(obj + 0x24, g.ld32(record + 8) != 0 ? 1u : 0u); break;
        case 5:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x28, ctx->f[0]);
            break;
        case 6:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x2C, ctx->f[0]);
            break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
