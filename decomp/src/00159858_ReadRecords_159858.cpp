// 0x159858 ReadRecords_159858(obj, src): ReadRecords_13B438 (0x13B438)(obj, src), then reads src's records
// (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF088); jump table 0x692C80, 24 types): type 0 names the
// matrix ref obj+0xD8 (Call1FEB08Then1FE690 (0x1FF380)(ref, data, "RwMatrix*")) and subscribes obj+0x38 to it
// (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, ref, 0, 0x8000)); type 1 copies a 0x40-byte matrix to obj+0xE0;
// types 2-19 copy their float to the settings at obj+0x29C ... +0x390; type 20 stores its float at +0x368 and lifts
// the points onto the dome (LiftPointsOntoDome 0x15A878); types 21-23 store "data word set" at +0x394 / +0x398 /
// +0x39C. Each step moves the cursor by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last
// cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x159858, ReadRecords_159858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t src = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13B438u); // a0 / a1 still hold obj / src
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {reader, src, g.ld32(0x6BF088u)});
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);

    // types 2-19: the float fields
    static const uint32_t kFloat[20] = {0,     0,     0x29C, 0x2C0, 0x2B8, 0x2B0, 0x2B4, 0x2C8, 0x2CC, 0x2BC,
                                        0x36C, 0x370, 0x374, 0x378, 0x37C, 0x380, 0x384, 0x388, 0x38C, 0x390};
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        const uint32_t data = record + 8;
        setReg(ctx, 2, 0x690000u);
        if (type == 0)
        {
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0xD8, data, 0x692C70u}); // "RwMatrix*"
            call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, obj + 0xD8, 0, 0x8000});
        }
        else if (type == 1)
        {
            // copied as the game does: two halves of four doublewords, each loaded before it is stored
            uint64_t half[4];
            for (uint32_t h = 0; h < 0x40; h += 0x20)
            {
                for (uint32_t k = 0; k < 4; ++k)
                    half[k] = g.ldu64(data + h + 8 * k);
                for (uint32_t k = 0; k < 4; ++k)
                    g.stu64(obj + 0xE0 + h + 8 * k, half[k]);
            }
            setReg64(ctx, 6, half[3]); // a2 still holds the last copied doubleword
        }
        else if (type < 20)
            g.st32(obj + kFloat[type], g.ld32(data)); // lwc1 / swc1: the bits as they are
        else if (type == 20)
        {
            g.st32(obj + 0x368, g.ld32(data));
            call(rdram, ctx, runtime, 0x15A878u, {obj});
        }
        else if (type < 24)
            g.st32(obj + 0x394 + (type - 21) * 4, g.ld32(data) != 0 ? 1 : 0);
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
