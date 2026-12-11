// 0x104498 ApplyGroupMask(obj, mask): obj->+0x18 = mask; for each of the obj->+4 groups at obj->+8 (0xC
// bytes: +0 item count, +4 bits, +8 items of 0x80 bytes) whose bits now match the mask differently than they matched
// the old one: for each item, SetItemFlag2ACEE0 (0x2ACEE0)(t->+0x24, t, item->+0x74 when it now matches, else
// item->+0x78) with t = item->+0x60; returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x104498, ApplyGroupMask, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t old = g.ld32(obj + 0x18);
    g.st32(obj + 0x18, arg(ctx, 1));
    if (g.ld32(obj + 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t i = 0; i < g.ld32(obj + 4); ++i)
    {
        const uint32_t grp = g.ld32(obj + 8) + i * 0xC;
        const uint32_t bits = g.ld32(grp + 4);
        const bool now = (g.ld32(obj + 0x18) & bits) != 0, was = (old & bits) != 0;
        if (was == now || g.ld32(grp) == 0)
            continue;
        for (uint32_t j = 0; j < g.ld32(g.ld32(obj + 8) + i * 0xC); ++j)
        {
            const uint32_t item = g.ld32(g.ld32(obj + 8) + i * 0xC + 8) + (j << 7);
            const uint32_t t = g.ld32(item + 0x60);
            const uint32_t which = g.ld16(item + (now ? 0x74u : 0x78u));
            call(rdram, ctx, runtime, 0x2ACEE0u, {g.ld32(t + 0x24), t, which});
        }
    }
    ret(ctx, 0);
}
