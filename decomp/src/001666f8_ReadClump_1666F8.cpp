// 0x1666F8 ReadClump_1666F8(obj, src, value): obj->+0x44 = 0, +0x4C = +0x50 = 0.5, +0x48 = value; walks the chunk
// records of src (InitPair_1FC320 0x1FC700 with the word 0x701A68; SkipToNextChunk 0x1FC320) and for each type-0
// record looks its data up (FindByKey16 0x2018F0 with two stack words); on the second "rwID_CLUMP" (0x693F00, strcmp
// 0x31287C) it clones the clump found->+0x18 (RpClumpClone 0x255658) into +0x24, with its frame (+4) in +0x30 and
// the frame's matrix (+0x10) in +0x3C. v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1666F8, ReadClump_1666F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t reader = frame.at(0), name = frame.at(0x10), extra = frame.at(0x14);
    ctx->f[0] = 0.5f;
    g.st32(obj + 0x44, 0);
    g.stf(obj + 0x50, 0.5f);
    g.stf(obj + 0x4C, 0.5f);
    g.st32(obj + 0x48, arg(ctx, 2));
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0u);
    uint32_t clumps = 0, cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
        {
            g.st32(name, 0);
            g.st32(extra, 0);
            const uint32_t found = call(rdram, ctx, runtime, 0x2018F0u, {record + 8, name, 0, extra});
            const uint32_t text = g.ld32(name);
            setReg(ctx, 5, text);
            if (found != 0 && text != 0 && call(rdram, ctx, runtime, 0x31287Cu, {0x693F00u, text}) == 0 &&
                ++clumps == 2)
            {
                const uint32_t clone = call(rdram, ctx, runtime, 0x255658u, {g.ld32(found + 0x18)});
                g.st32(obj + 0x24, clone);
                g.st32(obj + 0x30, g.ld32(clone + 4));
                const uint32_t frameObj = g.ld32(clone + 4);
                g.st32(obj + 0x30, frameObj);
                g.st32(obj + 0x3C, frameObj + 0x10);
            }
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
