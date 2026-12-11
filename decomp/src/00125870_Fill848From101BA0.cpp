// 0x125870 Fill848From101BA0(obj): list = (obj + 0x320)->+0x804; *list == 0: returns list; else for i below
// *list (unsigned, re-read each time): word i of (obj + 0x320)->+0x848 = 0x101BA0(obj, list->+8 + i * 0x98 +
// 0x30); returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125870, Fill848From101BA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t base = obj + 0x320;
    const uint32_t list = g.ld32(base + 0x804);
    if (g.ld32(list) == 0)
    {
        ret(ctx, list);
        return;
    }
    for (uint32_t i = 0;;)
    {
        const uint32_t entry = g.ld32(g.ld32(base + 0x804) + 8) + i * 0x98 + 0x30;
        const uint32_t r = call(rdram, ctx, runtime, 0x101BA0u, {obj, entry});
        g.st32(g.ld32(base + 0x848) + (i << 2), r);
        ++i;
        if (!(static_cast<uint64_t>(i) < sext(g.ld32(g.ld32(base + 0x804)))))
            break;
    }
    ret(ctx, 0);
}
