// 0x16C3D8 ReadRecords_16C3D8(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x701A68) stops at the first type 1
// record: its 0x40-byte matrix goes to obj+0x70 (MatrixOptimize24B528 (0x24B528)(m, 0)) and a copy to obj+0xB0
// (CopyMatrixFast (0x24B9F0), then optimised too). Pass 2 (tag = the word 0x6BF69C; jump table 0x6949E0): types 0 / 7
// / 8 assign the refs obj+0x50 / +0xFC / +0x104 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)), type 1 names
// the ref obj+0x48 (Call1FEB08Then1FE690 (0x1FF380)(ref, data, 0)), types 2 / 3 / 6 store "data word set" in
// obj+0xF0 / +0xF4 / +0xF8, type 5 drops the ref obj+0x44 (ReleaseRef from obj+0x38), picks 0x6BF738 / 0x6BF740 /
// 0x6BF748 by the data word 0 / 1 / 2 and subscribes obj+0x38 to it (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, ref,
// 0, 0x8000)). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the
// last cursor of pass 2 (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16C3D8, ReadRecords_16C3D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    call(rdram, ctx, runtime, 0x13BF68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };
    const uint32_t subscriber = obj + 0x38;

    // pass 1: the matrix
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            if (g.ld32(record + 4) == 1)
            {
                const uint32_t matrix = obj + 0x70, copy = obj + 0xB0;
                // copied as the game does: two halves of four doublewords, each loaded before it is stored
                uint64_t half[4];
                for (uint32_t h = 0; h < 0x40; h += 0x20)
                {
                    for (uint32_t k = 0; k < 4; ++k)
                        half[k] = g.ldu64(record + 8 + h + 8 * k);
                    for (uint32_t k = 0; k < 4; ++k)
                        g.stu64(matrix + h + 8 * k, half[k]);
                }
                setReg64(ctx, 6, half[1]); // a2 / a3 / t0 still hold the last three copied doublewords
                setReg64(ctx, 7, half[2]);
                setReg64(ctx, 8, half[3]);
                call(rdram, ctx, runtime, 0x24B528u, {matrix, 0});
                call(rdram, ctx, runtime, 0x24B9F0u, {copy, matrix});
                call(rdram, ctx, runtime, 0x24B528u, {copy, 0});
                break;
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: the refs and the flag
    const uint32_t reader2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x6BF69Cu)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        switch (type)
        {
        case 0:
            call(rdram, ctx, runtime, 0x1FF3D0u, {subscriber, obj + 0x50, data, 0});
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x48, data, 0});
            break;
        case 2:
            g.st32(obj + 0xF0, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 3:
            g.st32(obj + 0xF4, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 5:
        {
            if (g.ld32(obj + 0x44) != 0)
            {
                call(rdram, ctx, runtime, 0x1FEC30u, {subscriber, g.ld32(obj + 0x44)});
                g.st32(obj + 0x44, 0);
            }
            const uint32_t which = g.ld32(data);
            if (which == 0)
                g.st32(obj + 0x44, 0x6BF738u);
            else if (which == 1)
                g.st32(obj + 0x44, 0x6BF740u);
            else if (which == 2)
                g.st32(obj + 0x44, 0x6BF748u);
            const uint32_t ref = g.ld32(obj + 0x44);
            if (ref != 0)
                call(rdram, ctx, runtime, 0x1FF260u, {subscriber, ref, 0, 0x8000});
            break;
        }
        case 6:
            g.st32(obj + 0xF8, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 7:
            call(rdram, ctx, runtime, 0x1FF3D0u, {subscriber, obj + 0xFC, data, 0});
            break;
        case 8:
            call(rdram, ctx, runtime, 0x1FF3D0u, {subscriber, obj + 0x104, data, 0});
            break;
        default: // 4 and above 8: nothing
            break;
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
