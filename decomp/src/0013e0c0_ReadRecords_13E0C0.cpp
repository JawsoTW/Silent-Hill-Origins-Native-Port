// 0x13E0C0 ReadRecords_13E0C0(obj, x): the base reader func_13B438 (0x13B438)(obj, x); for the records of
// func_1FC700 (0x1FC700)(&c, x, *0x6B47F0): kind 0 copies r->+8 to +0xD8, kind 1 gives func_1FF380 (0x1FF380)(obj +
// 0xCC + 0x100, r + 8, 0); then each record of kind 1 that func_1FC700(&cursor, x, *0x701A68) finds is a 64-byte
// matrix
// handed (as a copy on the stack) to the virtual call +0x34 slot 0x38
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13E0C0, ReadRecords_13E0C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t first = frame.at(0), cursor = frame.at(0x10), matrix = frame.at(0x20);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x6B47F0u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        const uint32_t r = g.ld32(first);
        if (g.ld32(r + 4) == 0)
            g.st32(obj + 0xD8, g.ld32(r + 8));
        else if (g.ld32(r + 4) == 1)
            call(rdram, ctx, runtime, 0x1FF380u, {obj + 0x1CC, r + 8, 0});
        const uint32_t cur = g.ld32(first);
        g.st32(first, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 1)
            {
                for (uint32_t i = 0; i < 0x40; i += 8)
                    g.stu64(matrix + i, g.ldu64(r + 8 + i));
                for (int k = 0; k < 3; ++k) // a2, a3, t0 still hold the last words copied
                    setReg64(ctx, 6 + k, g.ldu64(r + 0x30 + 8 * k));
                const uint32_t vtable = g.ld32(obj + 0x34);
                const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
                const uint32_t method = g.ld32(vtable + 0x3C);
                setReg(ctx, 2, vtable);
                setReg(ctx, 3, method);
                call(rdram, ctx, runtime, method, {obj + delta, matrix});
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
