// 0x17DBB0 ReadRecords_17DBB0(obj, src): like ReadRecords_16F280 (0x16F280) with the reader's table at the word
// 0x6BF978: func_13BF68 (0x13BF68)(obj, src), InitPair_1FC320 (0x1FC700)(&reader, src, table), each type-0 record's
// data to func_1FF3D0 (0x1FF3D0)(obj + 0x38, obj + 0x44, data, 0), stepping with func_1FC320 (0x1FC320)(&reader, 1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17DBB0, ReadRecords_17DBB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF978u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + 0x44, record + 8, 0});
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
