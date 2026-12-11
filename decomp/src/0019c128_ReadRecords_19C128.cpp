// 0x19C128 ReadRecords_19C128(obj, src): opens the chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader,
// src, the word 0x6F8160)) and walks its records {size, type, data...} until a size of 0: types 0 / 1
// AssignRef1FECD8 (0x1FF3D0)(obj+0x38, obj+0x40 / +0x48, data, 0); type 2 stops a playing sound obj+0x50
// (Call2EDCF0At2C0 (0x2E9D80)(it, 1), DetachSoundChannel (0x2DA708)(it, 0, 0)), frees the name obj+0x54 through the
// allocator table 0x730FC8 (+0x10C), keeps a fresh copy of the data string (+0x108 (strlen + 1, 0x10000), strncpy) in
// obj+0x54 and calls OpenStream_19C5A8 (0x19C5A8)(obj, it). Each step moves the cursor by the size and calls
// SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0x730000 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19C128, ReadRecords_19C128, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t reader = frame.at(0);
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6F8160u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0x730000u);
    constexpr uint32_t kAllocTable = 0x730FC8u;
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4), data = record + 8;
        setReg(ctx, 5, record); // still in a1 / a2 when the free function at +0x10C is called
        setReg(ctx, 6, data);
        if (type == 0 || type == 1)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (type == 0 ? 0x40u : 0x48u), data, 0});
        else if (type == 2)
        {
            if (g.ld32(obj + 0x50) != 0)
            {
                call(rdram, ctx, runtime, 0x2E9D80u, {g.ld32(obj + 0x50), 1});
                call(rdram, ctx, runtime, 0x2DA708u, {g.ld32(obj + 0x50), 0, 0});
                g.st32(obj + 0x50, 0);
            }
            if (g.ld32(obj + 0x54) != 0)
                call(rdram, ctx, runtime, g.ld32(kAllocTable + 0x10C), {g.ld32(obj + 0x54)});
            const uint32_t size = call(rdram, ctx, runtime, 0x312AE0u, {data}) + 1;
            g.st32(obj + 0x54, call(rdram, ctx, runtime, g.ld32(kAllocTable + 0x108), {size, 0x10000}));
            const uint32_t length = call(rdram, ctx, runtime, 0x312AE0u, {data});
            call(rdram, ctx, runtime, 0x312FA8u, {g.ld32(obj + 0x54), data, length + 1});
            call(rdram, ctx, runtime, 0x19C5A8u, {obj, g.ld32(obj + 0x54)});
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
