// 0x10F398 FindEntry38ByName(obj, key): tab = *obj; 0 for no tab, no key (all 64 bits) or tab->+0 <= 0;
// else the first entry e = tab->+4 + i * 0x38 (i below tab->+0, signed; tab re-read after each call) whose
// 0x317258(key, *e) is 0 (all 64 bits), else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F398, FindEntry38ByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), key = arg(ctx, 1);
    uint32_t tab = g.ld32(obj);
    if (tab == 0 || reg64(ctx, 5) == 0 || static_cast<int32_t>(g.ld32(tab)) <= 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0, off = 0;; ++i, off += 0x38)
    {
        call(rdram, ctx, runtime, 0x317258u, {key, g.ld32(g.ld32(tab + 4) + off)});
        tab = g.ld32(obj);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, g.ld32(tab + 4) + off);
            return;
        }
        if (static_cast<int32_t>(i + 1) >= static_cast<int32_t>(g.ld32(tab)))
            break;
    }
    ret(ctx, 0);
}
