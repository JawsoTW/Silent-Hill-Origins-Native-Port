// 0x17FD58 ReadSettings_17FD58(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BFA28)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x697D20), storing the data into globals: types 0-3 / 8 / 13 the word into 0x734FC8 /
// 0x734FCC / 0x734FD0 / 0x734FD4 / 0x734FD8 / 0x734FDC, types 4-7 / 9 / 10 / 11 the float into 0x735048 / 0x73504C
// / 0x735050 / 0x735054 / 0x735058 / 0x73505C / 0x735060, type 12 the (unaligned) word into 0x6B4128. Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without
// records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17FD58, ReadSettings_17FD58, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    // per type: the destination and whether it is a float (copied through f0)
    static const struct { uint32_t to; bool isFloat; } kField[14] = {
        {0x734FC8u, false}, {0x734FCCu, false}, {0x734FD0u, false}, {0x734FD4u, false}, {0x735048u, true},
        {0x73504Cu, true},  {0x735050u, true},  {0x735054u, true},  {0x734FD8u, false}, {0x735058u, true},
        {0x73505Cu, true},  {0x735060u, true},  {0x6B4128u, false}, {0x734FDCu, false}};
    const Guest g{rdram, ctx, runtime};
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x30);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BFA28u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type == 12)
        {
            setReg(ctx, 7, 0x6B4128u);
            g.stu32(0x6B4128u, g.ldu32(record + 8));
        }
        else if (type < 14 && kField[type].isFloat)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(kField[type].to, ctx->f[0]);
        }
        else if (type < 14)
            g.st32(kField[type].to, g.ld32(record + 8));
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
