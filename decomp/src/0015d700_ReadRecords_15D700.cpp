// 0x15D700 ReadRecords_15D700(obj, src): func_13BF68 (0x13BF68)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, tag)). Pass 1 (tag = the word 0x6BF0D0; jump table 0x6932A0):
// types 0-3 / 5 / 6 store the data float in obj+0x7E0 / +0x7E4 / +0x7E8 / +0x7EC / +0x7F0 / +0x7F4, type 4 in the
// global 0x33863C. Then the bytes obj+0x44..+0x47 are cleared. Pass 2 (tag = the word 0x701A68): a type 0 record
// names a resource (FindByKey16 (0x2018F0)(data, &kind, 0, &label)); when the hook in 0x7310B0 ("rwID_RWS", kind)
// answers 0 and the label is set, each of the four effect names in 0x693390 ("FX_FL_Projectile", ...) that equals the
// label (StrEqualNoCase (0x1971A0)) looks the object up (func_163568 (0x163568)(the word 0x338668, data, 0x693290, 0,
// 1)) and a found one with +0x660 set stores its +0x40 in obj+0x48 + 4 * index. Each step moves the cursor by the
// size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor of pass 2 (0x730000 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15D700, ReadRecords_15D700, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    call(rdram, ctx, runtime, 0x13BF68u);
    const auto next = [&](uint32_t reader) {
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        return g.ld32(reader);
    };

    // pass 1: the floats
    static const uint32_t kFloat[7] = {0x7E0, 0x7E4, 0x7E8, 0x7EC, 0, 0x7F0, 0x7F4};
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF0D0u)});
    if (g.ld32(g.ld32(reader)) != 0)
    {
        uint32_t cursor;
        do
        {
            const uint32_t record = g.ld32(reader);
            const uint32_t type = g.ld32(record + 4);
            setReg(ctx, 2, 0x690000u);
            if (type < 7)
            {
                ctx->f[0] = g.ldf(record + 8);
                g.stf(type == 4 ? 0x33863Cu : obj + kFloat[type], ctx->f[0]);
            }
            cursor = next(reader);
        } while (g.ld32(cursor) != 0);
    }
    g.st8(obj + 0x44, 0);
    g.st8(obj + 0x47, 0);
    g.st8(obj + 0x46, 0);
    g.st8(obj + 0x45, 0);

    // pass 2: the four effect objects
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
                call(rdram, ctx, runtime, g.ld32(0x7310B0u), {0x693280u, g.ld32(kind)}) == 0 && g.ld32(label) != 0)
            {
                for (uint32_t i = 0; i < 4; ++i)
                {
                    if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(0x693390u + 4 * i), g.ld32(label)}) == 0)
                        continue;
                    const uint32_t found =
                        call(rdram, ctx, runtime, 0x163568u, {g.ld32(0x338668u), data, 0x693290u, 0, 1});
                    if (found != 0 && g.ld32(found + 0x660) != 0)
                        g.st32(obj + 0x48 + 4 * i, g.ld32(found + 0x40));
                }
            }
        }
        cursor = next(reader2);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
