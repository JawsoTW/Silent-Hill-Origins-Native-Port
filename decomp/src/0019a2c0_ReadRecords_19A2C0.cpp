// 0x19A2C0 ReadRecords_19A2C0(obj, src): reads src twice with the chunk reader (InitPair_1FC320 (0x1FC700)(&reader,
// src, key); records {size, type, data...} until a size of 0, each step moving the cursor by the size and calling
// SkipToNextChunk (0x1FC320)(&reader, 1)):
// - with the key 0x6F8130, types 0 / 1 / 2 / 3 assign the refs obj+0x50 / +0x48 / +0x60 / +0x58 from the holder
//   obj+0x38 (AssignRef1FECD8 (0x1FF3D0)(obj+0x38, ref, data, 0)).
// - with the key 0x701A68, type 0 looks the data name up (FindByKey16 (0x2018F0)(data, &found, 0, 0)) and, when it
//   gave a key that the hook 0x7310B0 does not take (hook(0x699EE0, key) == 0), keeps FindIn6F89E0 (0x1D9728)(the
//   result) in obj+0x40.
// v0 = the last cursor of the second pass (0x730000 without records there).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19A2C0, ReadRecords_19A2C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t src = reg64(ctx, 5);
    const Frame frame(ctx, 0xA0);
    const uint32_t reader = frame.at(0), second = frame.at(0x10), found = frame.at(0x20);
    const auto next = [&](uint32_t r) {
        const uint32_t at = g.ld32(r);
        g.st32(r, at + g.ld32(at));
        call(rdram, ctx, runtime, 0x1FC320u, {r, 1});
    };
    setReg(ctx, 4, reader);
    setReg(ctx, 6, g.ld32(0x6F8130u));
    call(rdram, ctx, runtime, 0x1FC700u);
    while (g.ld32(g.ld32(reader)) != 0)
    {
        const uint32_t record = g.ld32(reader);
        const uint32_t type = g.ld32(record + 4);
        static const uint32_t kRef[4] = {0x50, 0x48, 0x60, 0x58};
        if (type < 4)
            call(rdram, ctx, runtime, 0x1FF3D0u, {obj + 0x38, obj + kRef[type], record + 8, 0});
        next(reader);
    }
    setReg(ctx, 4, second);
    setReg64(ctx, 5, src);
    setReg(ctx, 6, g.ld32(0x701A68u));
    call(rdram, ctx, runtime, 0x1FC700u);
    if (g.ld32(g.ld32(second)) == 0)
        return ret(ctx, 0x730000u);
    uint32_t cursor;
    do
    {
        const uint32_t record = g.ld32(second);
        if (g.ld32(record + 4) == 0)
        {
            const uint32_t result = call(rdram, ctx, runtime, 0x2018F0u, {record + 8, found, 0, 0});
            const uint32_t key = g.ld32(found);
            if (key != 0)
            {
                const uint32_t hook = g.ld32(0x7310B0u);
                setReg(ctx, 2, hook);
                if (call(rdram, ctx, runtime, hook, {0x699EE0u, key}) == 0)
                    g.st32(obj + 0x40, call(rdram, ctx, runtime, 0x1D9728u, {result}));
            }
        }
        next(second);
        cursor = g.ld32(second);
    } while (g.ld32(cursor) != 0);
    ret(ctx, cursor);
}
