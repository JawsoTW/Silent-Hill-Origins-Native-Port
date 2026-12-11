// 0x106690 FindEntry_106690(obj, id): func_1069B8 (0x1069B8)(obj, id) first when +0x4B8 is set; returns 1
// when the entry id is found among the obj->+0 entries of 0x78 bytes at +0x78 (word +0 of each), trying the
// remembered
// index +0x4BC first and remembering a newly found one; an id of -1 is never looked for
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106690, FindEntry_106690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), id = arg(ctx, 1);
    if (g.ld32(obj + 0x4B8) != 0)
        call(rdram, ctx, runtime, 0x1069B8u, {obj, id});
    const uint32_t last = g.ld32(obj + 0x4BC);
    if (last != 0xFFFFFFFFu && g.ld32(obj + last * 0x78 + 0x78) == id)
    {
        ret(ctx, 1);
        return;
    }
    if (id != 0xFFFFFFFFu)
    {
        const uint32_t count = g.ld32(obj);
        for (uint32_t i = 0; i < count; ++i)
        {
            if (g.ld32(obj + i * 0x78 + 0x78) == id)
            {
                g.st32(obj + 0x4BC, i);
                ret(ctx, 1);
                return;
            }
        }
    }
    ret(ctx, 0);
}
