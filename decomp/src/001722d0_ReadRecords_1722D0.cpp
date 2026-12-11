// 0x1722D0 ReadRecords_1722D0(obj, src): func_13BF68 (0x13BF68)(obj, src), then opens the chunk reader at the stack
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x701A68)) and walks its records {size, type, data...} until a
// size of 0: a type 1 record copies its 0x40 data bytes to the matrix obj+0x50, then MatrixOptimize24B528 (0x24B528)
// (obj+0x50, 0), CopyMatrixFast (0x24B9F0)(obj+0x90, obj+0x50) and MatrixOptimize24B528(obj+0x90, 0). Each step
// moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1722D0, ReadRecords_1722D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    const uint32_t matrix = obj + 0x50, copy = obj + 0x90;
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 1)
        {
            for (uint32_t half = 0; half < 0x40; half += 0x20)
            {
                uint64_t d[4];
                for (uint32_t k = 0; k < 4; ++k)
                    d[k] = g.ldu64(record + 8 + half + k * 8);
                for (uint32_t k = 0; k < 4; ++k)
                    g.stu64(matrix + half + k * 8, d[k]);
            }
            call(rdram, ctx, runtime, 0x24B528u, {matrix, 0});
            call(rdram, ctx, runtime, 0x24B9F0u, {copy, matrix});
            call(rdram, ctx, runtime, 0x24B528u, {copy, 0});
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
