// 0x19BF60 ReadFrameRecords_19BF60(obj, src): with a clump +0x3C, func_1DA6C0 (0x1DA6C0)(clump, src) first. Then the
// chunk reader at the stack (InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x701A68)) walks its records {size,
// type, data...} until a size of 0: for type 1 the clump's frame (+4) gets Call1FE5A0Plus8 (0x1FE580)(frame, record)
// when set, and SyncFramePosition_19C0A8 (0x19C0A8)(obj, RwFrameGetLTM (0x226528)(frame)). Each step moves the cursor
// by the size and calls SkipToNextChunk (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19BF60, ReadFrameRecords_19BF60, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4), src = reg64(ctx, 5);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    if (const uint32_t clump = g.ld32(obj + 0x3C); clump != 0)
    {
        setReg(ctx, 4, clump);
        call(rdram, ctx, runtime, 0x1DA6C0u);
    }
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        setReg(ctx, 5, record);
        if (g.ld32(record + 4) == 1)
        {
            if (const uint32_t target = g.ld32(g.ld32(obj + 0x3C) + 4); target != 0)
            {
                setReg(ctx, 4, target);
                call(rdram, ctx, runtime, 0x1FE580u);
            }
            call(rdram, ctx, runtime, 0x226528u, {g.ld32(g.ld32(obj + 0x3C) + 4)});
            setReg64(ctx, 5, reg64(ctx, 2));
            setReg64(ctx, 4, objWhole);
            call(rdram, ctx, runtime, 0x19C0A8u);
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
