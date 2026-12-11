// 0x18FC10 PickFieldE0FromLists(obj): cur = obj->+0x6C, or GetPartE0UnlessKind11 (0x191330)(obj) when
// obj->+0xE4 is set; by cur's kind cur->+0x50 (2: the list obj->+0x40, 3: obj->+0x50; entries {item +0, next +4,
// +8 a pointer to the value}): for the entry of cur with a value pointer, SetFieldE0 (0x191370)(obj, *value) and
// returns 1; else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18FC10, PickFieldE0FromLists, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    uint32_t cur = g.ld32(obj + 0x6C);
    if (g.ld32(obj + 0xE4) != 0)
        cur = call(rdram, ctx, runtime, 0x191330u);
    if (cur == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t kind = g.ld32(cur + 0x50);
    if (kind != 2 && kind != 3)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t found = 0;
    for (uint32_t e = g.ld32(obj + (kind == 2 ? 0x40u : 0x50u)); e != 0; e = g.ld32(e + 4))
    {
        if (g.ld32(e) == cur)
        {
            found = e;
            break;
        }
    }
    if (found == 0 || g.ld32(found + 8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, g.ld32(g.ld32(found + 8)));
    call(rdram, ctx, runtime, 0x191370u);
    ret(ctx, 1);
}
