// 0x170690 ReadRecords_170690(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x701A68): every type 1 record's
// 0x40-byte matrix goes to obj+0x50 (MatrixOptimize24B528 (0x24B528)(m, 0)) and a copy to obj+0x90 (CopyMatrixFast
// (0x24B9F0), then optimised too). Pass 2 (tag = the word 0x6BF758; jump table 0x695310): type 0 stores "data word
// set" in obj+0xE4, types 1 / 2 assign the refs obj+0xD4 / +0xDC (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data,
// 0)), type 3 calls SetMode_170C58 (0x170C58)(obj, data word), type 5 swaps the mode ref obj+0xEC (ReleaseRef
// (0x1FEC30) the old one; modes 0 / 1 / 2 pick 0x6BF738 / 0x6BF740 / 0x6BF748, added with Call1FECD8IfNot701A70
// (0x1FF260)(obj+0x38, ref, 0, 0x8000)). Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor of pass 2 (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x170690, ReadRecords_170690, ps2x_decomp::Calls)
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

    // pass 1: the matrices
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
                const uint32_t matrix = obj + 0x50, copy = obj + 0x90;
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
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: the flags, refs and mode
    const uint32_t reader2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x6BF758u)});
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
            g.st32(obj + 0xE4, g.ld32(data) != 0 ? 1 : 0);
            break;
        case 1:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xD4, data, 0});
            break;
        case 2:
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0xDC, data, 0});
            break;
        case 3:
            call(rdram, ctx, runtime, 0x170C58u, {obj, g.ld32(data)});
            break;
        case 5:
        {
            const uint32_t old = g.ld32(obj + 0xEC);
            if (old != 0)
                call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, old});
            g.st32(obj + 0xEC, 0);
            const uint32_t mode = g.ld32(data);
            if (mode == 0)
                g.st32(obj + 0xEC, 0x6BF738u);
            else if (mode == 1)
                g.st32(obj + 0xEC, 0x6BF740u);
            else if (mode == 2)
                g.st32(obj + 0xEC, 0x6BF748u);
            const uint32_t ref = g.ld32(obj + 0xEC);
            if (ref != 0)
                call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, ref, 0, 0x8000});
            break;
        }
        default:
            break;
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
