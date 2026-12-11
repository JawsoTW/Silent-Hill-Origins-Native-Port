// 0x193A30 ReadRecords_193A30(obj, chunk): after the base reader (func_13BF68), walks the chunk's records
// ({size, kind, value...}, InitPair_1FC320 with the type 0x6CBE00, SkipToNextChunk after each): kind 0 / 1 store the
// value word at +0x68 / +0x6C, kind 2 the value float at +0x70 and in 0x33836C, kinds 3..27 assign the named ref at
// rec+8 to one of the object's ref slots (AssignRef1FECD8 on its list +0x38, type 0x699720; slots by the table
// below, jump table 0x699870); other kinds are skipped. Returns 0 for an empty chunk, else the cursor it ends on.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x193A30, ReadRecords_193A30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), chunk = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    // the ref slot of each kind from 3 on
    static constexpr uint16_t kSlots[25] = {0x74,  0x7C,  0x84,  0x8C,  0x94,  0x9C,  0xA4,  0xAC,  0xB4,
                                            0xBC,  0xCC,  0xC4,  0xE4,  0xEC,  0xF4,  0xFC,  0xD4,  0xDC,
                                            0x104, 0x10C, 0x114, 0x11C, 0x124, 0x12C, 0x134};

    call(rdram, ctx, runtime, 0x13BF68u, {obj, chunk});
    call(rdram, ctx, runtime, 0x1FC700u, {reader, chunk, g.ld32(0x6CBE00u)}); // InitPair_1FC320
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    do
    {
        const uint32_t rec = g.ld32(reader);
        const uint32_t kind = g.ld32(rec + 4);
        if (kind == 0)
            g.st32(obj + 0x68, g.ld32(rec + 8));
        else if (kind == 1)
            g.st32(obj + 0x6C, g.ld32(rec + 8));
        else if (kind == 2)
        {
            const uint32_t value = g.ld32(rec + 8);
            g.st32(obj + 0x70, value);
            g.st32(0x33836Cu, value);
        }
        else if (kind < 0x1C)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + kSlots[kind - 3], rec + 8, 0x699720u}); // AssignRef1FECD8
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1}); // SkipToNextChunk
    } while (g.ld32(g.ld32(reader)) != 0);
    ret(ctx, g.ld32(reader));
}
