// 0x11EFE8 FindTargets_11EFE8(obj, x): as FindTargets_13A648 with its lists in records: func_1285A8 (0x1285A8)(obj,
// x); the bytes +0x2D98..+0x2D9B are cleared; the records of func_1FC700 (0x1FC700)(&c, x, *0x6B45D0) give the two
// lists
// (kind 0: +0x2D90 = r + 8, kind 1: +0x2D94 = r + 8); then for each record r with r->+4 = 0 that func_1FC700(&cursor,
// x,
// *0x701A68) finds, whose name func_2018F0 (0x2018F0)(r + 8, &key, 0, &id) splits, the hook *(0x73108C +
// 0x24)(0x68B670,
// key) says no to and whose id is set: for both lists that func_1971A0 (0x1971A0)(list, id) finds it in (+0x2D9B = 1
// before the second), func_163568 (0x163568)(*0x338668, r + 8, +0x124 ? +0x118 : 0, obj + 0x2D98, 1) gives a target
// t,
// and t->+0x40 goes to +0x2D9C / +0x2DA0 when t and t->+0x660 are set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11EFE8, FindTargets_11EFE8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    const uint32_t first = frame.at(0), cursor = frame.at(0x10), key = frame.at(0x20), id = frame.at(0x24);
    call(rdram, ctx, runtime, 0x1285A8u, {obj, x});
    g.st8(obj + 0x2D98, 0);
    g.st8(obj + 0x2D9B, 0);
    g.st8(obj + 0x2D9A, 0);
    g.st8(obj + 0x2D99, 0);
    call(rdram, ctx, runtime, 0x1FC700u, {first, x, g.ld32(0x6B45D0u)});
    while (g.ld32(g.ld32(first)) != 0)
    {
        const uint32_t r = g.ld32(first);
        if (g.ld32(r + 4) == 0)
            g.st32(obj + 0x2D90, r + 8);
        else if (g.ld32(r + 4) == 1)
            g.st32(obj + 0x2D94, r + 8);
        const uint32_t cur = g.ld32(first);
        g.st32(first, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {first, 1});
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    if (g.ld32(g.ld32(cursor)) == 0)
    {
        ret(ctx, 0x730000u); // set in the branch delay slot
        return;
    }
    do
    {
        const uint32_t r = g.ld32(cursor);
        if (g.ld32(r + 4) == 0 && call(rdram, ctx, runtime, 0x2018F0u, {r + 8, key, 0, id}) != 0)
        {
            const uint32_t hook = g.ld32(0x73108Cu + 0x24);
            setReg(ctx, 2, hook);
            if (call(rdram, ctx, runtime, hook, {0x68B670u, g.ld32(key)}) == 0 && g.ld32(id) != 0)
            {
                for (uint32_t k = 0; k < 2; ++k)
                {
                    if (k == 1)
                        g.st8(obj + 0x2D9B, 1);
                    if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(obj + 0x2D90 + 4 * k), g.ld32(id)}) == 0)
                        continue;
                    const uint32_t finder = g.ld32(0x338668u);
                    const uint32_t user = g.ld32(obj + 0x124) != 0 ? g.ld32(obj + 0x118) : 0u;
                    const uint32_t t = call(rdram, ctx, runtime, 0x163568u, {finder, r + 8, user, obj + 0x2D98, 1});
                    if (t != 0 && g.ld32(t + 0x660) != 0)
                        g.st32(obj + 0x2D9C + 4 * k, g.ld32(t + 0x40));
                }
            }
        }
        const uint32_t cur = g.ld32(cursor);
        g.st32(cursor, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    } while (g.ld32(g.ld32(cursor)) != 0);
    ret(ctx, g.ld32(cursor));
}
