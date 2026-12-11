// 0x18B850 FindByName2CPlus24(obj, name): FindByName2C (0x18B7A0)'s search (IdHash (0x197100) of name
// against item->+0x20, then StrEqualNoCase (0x1971A0)) done inline; returns the item found + 0x24, else 0 (also for
// no name)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18B850, FindByName2CPlus24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
    const uint64_t h = reg64(ctx, 2);
    for (uint32_t e = g.ld32(obj + 0x2C); e != 0; e = g.ld32(e + 4))
    {
        const uint32_t it = g.ld32(e);
        if (sext(g.ld32(it + 0x20)) != h)
            continue;
        call(rdram, ctx, runtime, 0x1971A0u, {name, it});
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, it != 0 ? it + 0x24 : 0u);
            return;
        }
    }
    ret(ctx, 0);
}
