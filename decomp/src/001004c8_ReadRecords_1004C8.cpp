// 0x1004C8 ReadRecords_1004C8(obj, x): the base reader func_13B438 (0x13B438)(obj, x); without a table at
// +0xD8 one is made: +0xE8 = 0xC0 entries when +0x44 is 1, else 0x30, of 0x60 bytes each (func_202490 (0x202490)(n *
// 0x60, 2)), each with its byte +0 and words +0x20, +0x24, +0x58, +0x5C cleared; then for each record r of kind 0
// that
// func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) finds: func_100698 (0x100698)(obj, r + 8); while still looking, the
// name is split (func_2018F0 (0x2018F0)) and the search stops at the first key func_197160 (0x197160)(0x6892E0, key)
// does not know; after that, each name is split again and the target func_1654F8 (0x1654F8)(*0x338668, r + 8) with
// +0x660 set goes to func_102600 (0x102600)(obj, target)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1004C8, ReadRecords_1004C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    if (g.ld32(obj + 0xD8) == 0)
    {
        const uint32_t n = g.ld32(obj + 0x44) == 1 ? 0xC0u : 0x30u;
        g.st32(obj + 0xE8, n);
        setReg(ctx, 6, 0xC0); // a2 holds the larger count from the selection
        g.st32(obj + 0xD8, call(rdram, ctx, runtime, 0x202490u, {n * 0x60, 2}));
        for (uint32_t i = 0; i < g.ld32(obj + 0xE8); ++i)
        {
            g.st8(g.ld32(obj + 0xD8) + i * 0x60, 0);
            g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x20, 0);
            g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x24, 0);
            g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x58, 0);
            g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x5C, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    uint32_t looking = 1;
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                call(rdram, ctx, runtime, 0x100698u, {obj, r + 8});
                if (looking != 0)
                {
                    call(rdram, ctx, runtime, 0x2018F0u, {r + 8, frame.at(0x10), 0, frame.at(0x14)});
                    if (call(rdram, ctx, runtime, 0x197160u, {0x6892E0u, g.ld32(frame.at(0x10))}) == 0)
                        --looking;
                }
                else
                {
                    call(rdram, ctx, runtime, 0x2018F0u, {r + 8, frame.at(0x18), 0, frame.at(0x1C)});
                    const uint32_t target = call(rdram, ctx, runtime, 0x1654F8u, {g.ld32(0x338668u), r + 8});
                    if (target != 0 && g.ld32(target + 0x660) != 0)
                        call(rdram, ctx, runtime, 0x102600u, {obj, target});
                }
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
