// 0x1109B8 ReadRecords_1109B8(obj, x): the sound set's record reader. After the base reader (ReadRecords_13BF68
// (0x13BF68)), and only for the sound set at 0x338304, the records func_1FC700 (0x1FC700) finds for the key at
// 0x6B4498
// each name a sound (FindEntry38ByName_10F398 (0x10F398) in obj+0x44) for one of 31 slots by kind (the jump table at
// 0x68A630; slots +0x4C..+0xC4). Returns the cursor (0 with no records; 0x340000, left from a lui, for another set).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1109B8, ReadRecords_1109B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t cursor = frame.at(0);
    // the slot of obj each record kind's sound goes to
    static const uint16_t kSlot[31] = {
        0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x6C, 0x74, 0x78, 0x7C, 0x80, 0x84, 0x88, 0x8C,
        0x94, 0x98, 0x9C, 0x90, 0xA0, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC, 0xC0, 0x70, 0xC4};
    call(rdram, ctx, runtime, 0x13BF68u, {obj, x});
    if (g.ld32(0x338304u) != obj)
    {
        ret(ctx, 0x340000u);
        return;
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B4498u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            const uint32_t kind = g.ld32(r + 4);
            if (kind < 31) // the jump table at 0x68A630
                g.st32(obj + kSlot[kind], call(rdram, ctx, runtime, 0x10F398u, {obj + 0x44, r + 8}));
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
