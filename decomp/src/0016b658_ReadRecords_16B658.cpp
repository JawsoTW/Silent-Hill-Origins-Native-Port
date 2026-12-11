// 0x16B658 ReadRecords_16B658(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF678)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x6947D0): type 0 assigns the ref (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x44, data, 0)),
// 1 sets obj+0x4C (Call1FEB08Then1FE690 (0x1FF380)(obj+0x4C, data, 0)), 2 keeps DuplicateString (0x206D58)(data, 0)
// in obj+0x54, 4 / 5 keep the data word in obj+0x5C / +0x60, 7 / 8 the data float in obj+0x78 / +0x7C, 9 / 10
// "data word set" in obj+0x80 / +0x84 (3 and 6 do nothing). Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). Then obj+0x88 = 0x100 and a set obj+0x80 becomes 1. v0 = 1 when obj+0x80
// is set, else 0x100.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16B658, ReadRecords_16B658, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF678u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) != 0)
    {
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            setReg(ctx, 2, 0x690000u);
            switch (type)
            {
            case 0:
                call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
                break;
            case 1:
                call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x4C, record + 8, 0});
                break;
            case 2:
                g.st32(obj + 0x54, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
                break;
            case 4:
                g.st32(obj + 0x5C, g.ld32(record + 8));
                break;
            case 5:
                g.st32(obj + 0x60, g.ld32(record + 8));
                break;
            case 7:
                ctx->f[0] = g.ldf(record + 8);
                g.stf(obj + 0x78, ctx->f[0]);
                break;
            case 8:
                ctx->f[0] = g.ldf(record + 8);
                g.stf(obj + 0x7C, ctx->f[0]);
                break;
            case 9:
                g.st32(obj + 0x80, g.ld32(record + 8) != 0 ? 1u : 0u);
                break;
            case 10:
                g.st32(obj + 0x84, g.ld32(record + 8) != 0 ? 1u : 0u);
                break;
            default:
                break;
            }
            const uint32_t at = g.ld32(reader);
            g.st32(reader, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        } while (g.ld32(g.ld32(reader)) != 0);
    }
    g.st32(obj + 0x88, 0x100);
    if (g.ld32(obj + 0x80) != 0)
    {
        g.st32(obj + 0x80, 1);
        return ret(ctx, 1);
    }
    ret(ctx, 0x100);
}
