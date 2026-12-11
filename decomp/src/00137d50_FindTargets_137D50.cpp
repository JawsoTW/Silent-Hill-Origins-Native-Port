// 0x137D50 FindTargets_137D50(obj, x): as FindTargets_138B78 with four lists: a marker +0x1AB0 is made
// first if missing (func_257830 (0x257830)(0x80), then func_2570E8 (0x2570E8)(it) with 10.0f); the bytes
// +0x1A80..+0x1A83
// are cleared and func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) finds records; for each record r with r->+4 = 0 whose
// name func_2018F0 (0x2018F0)(r + 8, &key, 0, &id) splits, the hook *(0x73108C + 0x24)(0x68E560, key) says no to and
// whose id is set: for each of the lists *0x3383E8..*0x3383F4 that func_1971A0 (0x1971A0)(list, id) finds it in,
// func_163568 (0x163568)(*0x338668, r + 8, +0xE4 ? +0xD8 : 0, obj + 0x1A80, 1) gives a target t, and t->+0x40 goes to
// +0x1A84 + 4 * list when t and t->+0x660 are set
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137D50, FindTargets_137D50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t cursor = frame.at(0), key = frame.at(0x10), id = frame.at(0x14);
    if (g.ld32(obj + 0x1AB0) == 0)
    {
        const uint32_t marker = call(rdram, ctx, runtime, 0x257830u, {0x80});
        g.st32(obj + 0x1AB0, marker);
        ctx->f[12] = 10.0f;
        call(rdram, ctx, runtime, 0x2570E8u, {marker});
    }
    g.st8(obj + 0x1A80, 0);
    g.st8(obj + 0x1A83, 0);
    g.st8(obj + 0x1A82, 0);
    g.st8(obj + 0x1A81, 0);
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
            if (call(rdram, ctx, runtime, hook, {0x68E560u, g.ld32(key)}) == 0 && g.ld32(id) != 0)
            {
                for (uint32_t k = 0; k < 4; ++k)
                {
                    if (call(rdram, ctx, runtime, 0x1971A0u, {g.ld32(0x3383E8u + 4 * k), g.ld32(id)}) == 0)
                        continue;
                    const uint32_t finder = g.ld32(0x338668u);
                    const uint32_t user = g.ld32(obj + 0xE4) != 0 ? g.ld32(obj + 0xD8) : 0u;
                    const uint32_t t = call(rdram, ctx, runtime, 0x163568u, {finder, r + 8, user, obj + 0x1A80, 1});
                    if (t != 0 && g.ld32(t + 0x660) != 0)
                        g.st32(obj + 0x1A84 + 4 * k, g.ld32(t + 0x40));
                }
            }
        }
        const uint32_t cur = g.ld32(cursor);
        g.st32(cursor, cur + g.ld32(cur));
        call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
    } while (g.ld32(g.ld32(cursor)) != 0);
    ret(ctx, g.ld32(cursor));
}
