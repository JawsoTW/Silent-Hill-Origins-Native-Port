// 0x16EDB0 ReadRecords_16EDB0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF6F8)) and walks its records {size, type, data...} until a
// size of 0 (jump table 0x695000): type 0 / 1 AssignRef1FECD8 (0x1FF3D0)(obj + 0x38, obj + 0x44 / obj + 0x4C, data,
// 0), 2-5 copy the float to obj+0x54 / +0x5C / +0x58 / +0x60, 6 the word to obj+0x64. Each step moves the cursor by
// the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16EDB0, ReadRecords_16EDB0, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF6F8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        constexpr uint32_t kFloatField[4] = {0x54u, 0x5Cu, 0x58u, 0x60u};
        switch (type)
        {
        case 0: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0}); break;
        case 1: call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x4C, record + 8, 0}); break;
        case 2:
        case 3:
        case 4:
        case 5:
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + kFloatField[type - 2], ctx->f[0]);
            break;
        case 6: g.st32(obj + 0x64, g.ld32(record + 8)); break;
        default: break;
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
