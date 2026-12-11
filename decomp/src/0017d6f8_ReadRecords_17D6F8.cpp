// 0x17D6F8 ReadRecords_17D6F8(obj, src): func_13BF68 (0x13BF68)(obj, src), then reads src twice with the chunk reader
// (InitPair_1FC320 (0x1FC700)(&reader, src, key); records {size, type, data...} until a size of 0, each step moving
// the cursor by the size and calling SkipToNextChunk (0x1FC320)(&reader, 1)):
// - with the key 0x6BF968, type 0 keeps the data word (a mode) in obj+0x54. Unless obj+0x58 is already set, modes 0
//   and 1 set it to 0x6B46A0 and mode 2 to 0; a set obj+0x58 is then taken as a ref into obj+0x38
//   (Call1FECD8IfNot701A70 (0x1FF260)(obj+0x38, it, 0, 0x8000)).
// - with the key 0x701A68, type 0 appends a node {data address, next, prev} (func_202160 (0x202160)(12)) to the
//   list obj+0x44 {count, head, tail}.
// v0 = the last cursor of the second pass (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D6F8, ReadRecords_17D6F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t reader = frame.at(0), second = frame.at(0x10);
    const auto next = [&](uint32_t r) {
        const uint32_t at = g.ld32(r);
        g.st32(r, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {r, 1});
    };
    call(rdram, ctx, runtime, 0x13BF68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF968u));
    call(rdram, ctx, runtime, 0x1FC700u);
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader);
        if (g.ld32(record + 4) == 0)
            g.st32(obj + 0x54, g.ld32(record + 8));
        next(reader);
    }
    if (g.ld32(obj + 0x58) == 0)
    {
        const int32_t mode = static_cast<int32_t>(g.ld32(obj + 0x54));
        if (mode == 0 || mode == 1)
            g.st32(obj + 0x58, 0x6B46A0u);
        else if (mode == 2)
            g.st32(obj + 0x58, 0);
        const uint32_t ref = g.ld32(obj + 0x58);
        if (ref != 0)
            call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, ref, 0, 0x8000});
    }
    setReg(ctx, 4, second);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(second)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(second);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {12});
            const uint32_t list = obj + 0x44;
            g.st32(node + 0, record + 8);
            const uint32_t tail = g.ld32(list + 8);
            g.st32(node + 4, 0);
            g.st32(node + 8, tail);
            const uint32_t last = g.ld32(list + 8);
            if (last != 0)
                g.st32(last + 4, node);
            if (g.ld32(list + 4) == 0)
                g.st32(list + 4, node);
            g.st32(list + 8, node);
            g.st32(obj + 0x44, g.ld32(obj + 0x44) + 1);
        }
        next(second);
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
