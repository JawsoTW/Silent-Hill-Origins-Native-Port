// 0x138B78 FindTargets_138B78(obj, a1): only while +0x1A98 is 0: the bytes +0x1A94..+0x1A97 are cleared and
// func_1FC700 (0x1FC700)(&cursor, a1, *0x701A68) finds records; for each record r with r->+4 = 0 whose name r + 8
// func_2018F0 (0x2018F0)(r + 8, &key, 0, &id) splits, the hook *(0x73108C + 0x24)(0x68E560, key) says no to and whose
// id
// is set: for both lists *0x3383F8 and *0x3383FC that func_1971A0 (0x1971A0)(list, id) finds it in,
// func_163568 (0x163568)(*0x338668, r + 8, +0xE4 ? +0xD8 : 0, obj + 0x1A94, 1) gives a target t, and t->+0x40 goes to
// +0x1A98 / +0x1A9C when t and t->+0x660 are set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x138B78, FindTargets_138B78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0xB0);
    const uint32_t cursor = frame.at(0), key = frame.at(0x10), id = frame.at(0x14);
    if (g.ld32(obj + 0x1A98) != 0)
    {
        ret(ctx, g.ld32(obj + 0x1A98));
        return;
    }
    g.st8(obj + 0x1A94, 0);
    g.st8(obj + 0x1A97, 0);
    g.st8(obj + 0x1A96, 0);
    g.st8(obj + 0x1A95, 0);
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, arg(ctx, 1), g.ld32(0x701A68u)});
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
            if (call(rdram, ctx, runtime, hook, {0x68E560u, g.ld32(key)}) == 0 && g.ld32(id) != 0)
            {
                for (uint32_t k = 0; k < 2; ++k)
                {
                    if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(0x3383F8u + 4 * k), g.ld32(id)}) == 0)
                        continue;
                    const uint32_t user = g.ld32(obj + 0xE4) != 0 ? g.ld32(obj + 0xD8) : 0u;
                    const uint32_t finder = g.ld32(0x338668u);
                    const uint32_t t = call(rdram, ctx, runtime, 0x163568u, {finder, r + 8, user, obj + 0x1A94, 1});
                    if (t != 0 && g.ld32(t + 0x660) != 0)
                        g.st32(obj + 0x1A98 + 4 * k, g.ld32(t + 0x40));
                }
            }
        }
        const uint32_t cur = g.ld32(cursor);
        g.st32(cursor, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    } while (g.ld32(g.ld32(cursor)) != 0);
    ret(ctx, g.ld32(cursor));
}
