// 0x15D1B0 ReadRecords_15D1B0(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x701A68): a type 0 record names an
// object (func_163568 (0x163568)(the word 0x338668, data, 0x693138, 0, 1)); a found one with +0x660 set and its name
// +0x664 "spawn" / "death" / "penance_death" (strcmp (0x31287C)) stores its +0x40 in obj+0x22C / +0x230 / +0x234. Pass 2
// (tag = the word 0x6BF098; jump table 0x693160): types 0-4 store the data float in the globals 0x338624..0x338634.
// Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor of
// pass 2 (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15D1B0, ReadRecords_15D1B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    call(rdram, ctx, runtime, 0x13BF68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };

    // pass 1: the linked spawn / death / penance objects
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            if (g.ld32(record + 4) == 0)
            {
                const uint32_t found = call(rdram, ctx, runtime, 0x163568u, {g.ld32(0x338668u), record + 8, 0x693138u, 0, 1});
                if (found != 0 && g.ld32(found + 0x660) != 0)
                {
                    uint32_t slot;
                    if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(found + 0x664), 0x693140u}) == 0) // "death"
                        slot = 1;
                    else if (call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(found + 0x664), 0x693148u}) == 0) // "spawn"
                        slot = 0;
                    else
                        slot = call(rdram, ctx, runtime, 0x31287Cu, {g.ld32(found + 0x664), 0x693150u}) == 0 ? 2 : 3;
                    if (slot != 3)
                        g.st32(obj + 0x22C + 4 * slot, g.ld32(found + 0x40));
                }
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }

    // pass 2: five global floats
    const uint32_t reader2 = frame.at(0x10);
    call(rdram, ctx, runtime, 0x1FC700u, {reader2, src, g.ld32(0x6BF098u)});
    if (g.ld32(g.ld32(reader2)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader2);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type < 5)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(0x338624u + 4 * type, ctx->f[0]);
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
