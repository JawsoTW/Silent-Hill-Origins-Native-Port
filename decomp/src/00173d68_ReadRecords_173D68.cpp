// 0x173D68 ReadRecords_173D68(obj, src): the base ReadRecords_175E68 (0x175E68)(obj, src), then two passes over src
// with the chunk reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x6BF7D0; jump table
// 0x695DA0): types 0-4 copy the data string to obj+0x5C..+0x6C (DuplicateString (0x206D58)(data, 0)). Pass 2 (tag =
// the word 0x701A68): a type 0 record names a resource (FindByKey16 (0x2018F0)(data, &kind, 0, &label)); when the
// hook in 0x7310B0 (0x695D68, kind) answers 0 and the label is "0x695D78" (StrEqualNoCase (0x1971A0)), it looks the
// name up with func_163568 (0x163568)(the word 0x338668, data, 0x695D90, 0, 1) and, for a found object whose +0x660
// is set, stores its +0x40 in obj+0xE8. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)
// (&reader, 1). v0 = the last cursor of pass 2 (0x730000 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x173D68, ReadRecords_173D68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    call(rdram, ctx, runtime, 0x175E68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };

    // pass 1: the five strings
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF7D0u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            setReg(ctx, 2, 0x690000u);
            if (type < 5)
                g.st32(obj + 0x5C + 4 * type, call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0}));
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: the linked object
    const uint32_t reader2 = frame.at(0x10), kind = frame.at(0x20), label = frame.at(0x24);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0x730000u); // the lui left in v0
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t data = record + 8;
            if (call(rdram, ctx, runtime, 0x2018F0u, {data, kind, 0, label}) != 0 &&
                call(rdram, ctx, runtime, g.ld32(0x7310B0u), {0x695D68u, g.ld32(kind)}) == 0)
            {
                const uint32_t text = g.ld32(label);
                if (text != 0 && call(rdram, ctx, runtime, 0x1971A0u, {0x695D78u, text}) != 0)
                {
                    const uint32_t found = call(rdram, ctx, runtime, 0x163568u, {g.ld32(0x338668u), data, 0x695D90u, 0, 1});
                    if (found != 0 && g.ld32(found + 0x660) != 0)
                        g.st32(obj + 0xE8, g.ld32(found + 0x40));
                }
            }
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
