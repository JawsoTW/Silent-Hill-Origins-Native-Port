// 0x18FD30 PickNextFieldE0(obj): cur = obj->+0x6C, or GetPartE0UnlessKind11 (0x191330)(obj) when obj->+0xE4
// is set; kind cur->+0x50 2 / 3: finds cur's entry in the list obj->+0x40 / obj->+0x50 (entries {item +0, next +4})
// and, when there is a next entry, SetFieldE0 (0x191370)(obj, its item) and returns 1; no cur: when obj->+0x3C is 2
// or more, SetFieldE0(obj, the first item of obj->+0x40, or the second when the first has kind +0x54 17) and returns
// 1; else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18FD30, PickNextFieldE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    uint32_t cur = g.ld32(obj + 0x6C);
    if (g.ld32(obj + 0xE4) != 0)
        cur = call(rdram, ctx, runtime, 0x191330u);
    uint32_t item;
    if (cur == 0)
    {
        if (static_cast<int32_t>(g.ld32(obj + 0x3C)) < 2)
        {
            ret(ctx, 0);
            return;
        }
        uint32_t e = g.ld32(obj + 0x40);
        if (g.ld32(g.ld32(e) + 0x54) == 0x11)
            e = g.ld32(e + 4);
        item = g.ld32(e);
    }
    else
    {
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
        if (found == 0 || g.ld32(found + 4) == 0)
        {
            ret(ctx, 0);
            return;
        }
        item = g.ld32(g.ld32(found + 4));
    }
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, item);
    call(rdram, ctx, runtime, 0x191370u);
    ret(ctx, 1);
}
