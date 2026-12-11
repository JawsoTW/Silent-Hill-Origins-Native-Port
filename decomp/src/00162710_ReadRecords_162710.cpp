// 0x162710 ReadRecords_162710(obj, src): func_13BF68 (0x13BF68)(obj, src), then reads src twice with the chunk
// reader (InitPair_1FC320 (0x1FC700)(&reader, src, key); records {size, type, data...} until a size of 0, each step
// moving the cursor by the size and calling SkipToNextChunk (0x1FC320)(&reader, 1)):
// - with the key 0x6BF5C8 (jump table 0x693B60): types 0-7 copy the data float to the tuning floats obj+0x1D08 ...
//   +0x1D24, 8 keeps "data word set" in +0x1D28, 9 / 10 assign the refs +0x1D2C / +0x1D34 (AssignRef1FECD8
//   (0x1FF3D0)(obj+0x38, ref, data, 0)).
// - with the key 0x701A68: type 1 stores the negated direction data+0x10 / +0x14 / +0x18 in +0x1D94 / +0x1D98 /
//   +0x1D9C.
// v0 = the last cursor of the second pass (0 without records there).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162710, ReadRecords_162710, ps2x_decomp::Calls)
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
    setReg(ctx, 6, g.ld32(0x6BF5C8u));
    call(rdram, ctx, runtime, 0x1FC700u);
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        setReg(ctx, 2, 0x690000u);
        if (type < 8)
        {
            ctx->f[0] = g.ldf(record + 8);
            g.stf(obj + 0x1D08 + 4 * type, ctx->f[0]);
        }
        else if (type == 8)
            g.st32(obj + 0x1D28, g.ld32(record + 8) != 0 ? 1u : 0u);
        else if (type == 9 || type == 10)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + (type == 9 ? 0x1D2Cu : 0x1D34u), record + 8, 0});
        next(reader);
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
        if (g.ld32(record + 4) == 1)
        {
            const uint32_t data = record + 8;
            ctx->f[0] = -g.ldf(data + 0x10);
            g.stf(obj + 0x1D94, ctx->f[0]);
            ctx->f[1] = -g.ldf(data + 0x14);
            g.stf(obj + 0x1D98, ctx->f[1]);
            ctx->f[0] = -g.ldf(data + 0x18);
            g.stf(obj + 0x1D9C, ctx->f[0]);
        }
        next(second);
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
