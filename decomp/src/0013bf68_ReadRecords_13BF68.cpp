// 0x13BF68 ReadRecords_13BF68(obj, x): the base record reader of many objects: each record of kind 1 that
// func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) finds is a 64-byte matrix copied to obj->+0x40 + 0x10, which
// func_24B528 (0x24B528)(it, 0) and func_2264B8 (0x2264B8)(obj->+0x40) then take; for the records of
// func_1FC700(&cursor, x, *0x6B47BC), kind 0 replaces the name +0x10 (the old one freed with func_2022E0 (0x2022E0),
// the
// new one from func_206D58 (0x206D58)(r + 8, 0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BF68, ReadRecords_13BF68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    while (g.ld32(g.ld32(cursor)) != 0)
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 1)
        {
            const uint32_t model = g.ld32(obj + 0x40);
            for (uint32_t i = 0; i < 0x40; i += 8)
                g.stu64(model + 0x10 + i, g.ldu64(r + 8 + i));
            for (int k = 0; k < 4; ++k) // a2, a3, t0, t1 still hold the last four words copied
                setReg64(ctx, 6 + k, g.ldu64(r + 0x28 + 8 * k));
            call(rdram, ctx, runtime, 0x24B528u, {model + 0x10, 0});
            call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
        }
        g.st32(cursor, r + g.ld32(r));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x6B47BCu)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x10)});
                g.st32(obj + 0x10, call(rdram, ctx, runtime, 0x206D58u, {r + 8, 0}));
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
