// 0x190E98 HasName20(obj, name): h = IdHash (0x197100)(name, -1), or 0 for no name (all 64 bits); 1 when
// an item of the list obj->+0x20 (next at +4, item at +0) has item->+0x4C == h (all 64 bits) and StrEqualNoCase
// (0x1971A0)(name, item + 0x28) non-zero (all 64 bits); else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190E98, HasName20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    uint64_t h = 0;
    if (reg64(ctx, 5) != 0)
    {
        call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
        h = reg64(ctx, 2);
    }
    for (uint32_t e = g.ld32(obj + 0x20); e != 0; e = g.ld32(e + 4))
    {
        const uint32_t it = g.ld32(e);
        if (h != sext(g.ld32(it + 0x4C)))
            continue;
        call(rdram, ctx, runtime, 0x1971A0u, {name, it + 0x28});
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 1);
            return;
        }
    }
    ret(ctx, 0);
}
