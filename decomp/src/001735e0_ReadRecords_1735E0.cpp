// 0x1735E0 ReadRecords_1735E0(obj, src): base func_175E68 (0x175E68)(obj, src), then walks the chunk records (reader
// at the stack: InitPair_1FC320 (0x1FC700)(&reader, src, the word 0x6BF7B0); {size, type, data...} until a size of
// 0): type 0 sets obj->+0x5C and type 1 obj->+0x60 to func_206D58 (0x206D58)(data, 0); each step moves the cursor by
// the size and calls func_1FC320 (0x1FC320)(&reader, 1). v0 = the last cursor (0 without records).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1735E0, ReadRecords_1735E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0x40);
    const uint32_t reader = frame.at(0);
    call(rdram, ctx, runtime, 0x175E68u);
    setReg(ctx, 4, reader);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x6BF7B0u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(reader)) == 0)
        return ret(ctx, 0);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        if (type == 0 || type == 1)
        {
            call(rdram, ctx, runtime, 0x206D58u, {record + 8, 0});
            g.st32(obj + (type == 0 ? 0x5C : 0x60), reg(ctx, 2));
        }
        const uint32_t at = g.ld32(reader);
        g.st32(reader, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {reader, 1});
        cursor = g.ld32(reader);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
