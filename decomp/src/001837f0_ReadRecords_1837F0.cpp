// 0x1837F0 ReadRecords_1837F0(obj, src): func_111670 (0x111670)(obj, src), then two passes over src with the chunk
// reader (InitPair_1FC320 (0x1FC700), SkipToNextChunk (0x1FC320)(&reader, 1)): records {size, type, data...} of type 0
// in the chunk 0x701A68 name a part (FindNamedA4 (0x183D68)(obj, data)); the last one of type 0 in the chunk 0x6C3C08
// is kept as obj+0x8C = its data. v0 = the last cursor of the second pass (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1837F0, ReadRecords_1837F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x60);
    const uint32_t first = frame.at(0), second = frame.at(0x10);
    call(rdram, ctx, runtime, 0x111670u);
    setReg(ctx, 4, first);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(first)) != 0)
    {
        do
        {
            const uint32_t record = g.ld32(first);
            if (g.ld32(record + 4) == 0)
                call(rdram, ctx, runtime, 0x183D68u, {obj, record + 8});
            const uint32_t at = g.ld32(first);
            g.st32(first, at + g.ld32(at));
            call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
        } while (g.ld32(g.ld32(first)) != 0);
    }
    setReg(ctx, 4, second);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6C3C08u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(second)) == 0)
        return ret(ctx, 0u);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(second);
        if (g.ld32(record + 4) == 0)
            g.st32(obj + 0x8C, record + 8);
        const uint32_t at = g.ld32(second);
        g.st32(second, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {second, 1});
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
