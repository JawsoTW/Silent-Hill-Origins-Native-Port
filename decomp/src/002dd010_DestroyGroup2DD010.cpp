// 0x2DD010 DestroyGroup2DD010 (group): unlinks group from its list (+0x1C next, +0x20 prev), then for every member of its own ring (head at
// +0xC, +0x10 first, members +4 next, +8 the item) looks the item up in the global ring at gp-0x6FE0 (0x2DD1B0(entry -
// 0x1C, item) answers non-zero for the owner); an item nobody owns is freed with 0x2DF138 (twice when the global ring is
// empty, as the game does). Then 0x2E0DC0(group + 0xC), moves the current-group pointer gp-0x741C to gp-0x7420 when it
// was this group, and ends with 0x2DD418(group)
#include "decomp_d.h"

PS2X_DECOMP(0x2DD010, DestroyGroup2DD010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0), ring = group + 0xC;
    const uint32_t gp = reg(ctx, 28), all = gp - 0x6FE0;
    g.st32(g.ld32(group + 0x20), g.ld32(group + 0x1C));
    g.st32(g.ld32(group + 0x1C) + 4, g.ld32(group + 0x20));
    for (uint32_t m = g.ld32(group + 0x10); m != ring; m = g.ld32(m + 4))
    {
        const uint32_t item = g.ld32(m + 8);
        uint32_t e = g.ld32(all);
        if (e == all)
            jal(rdram, ctx, runtime, 0x2DF138u, {item});
        bool owned = false;
        for (; e != all; e = g.ld32(e))
            if (jal(rdram, ctx, runtime, 0x2DD1B0u, {e - 0x1C, item}) != 0)
            {
                owned = true;
                break;
            }
        if (!owned)
            jal(rdram, ctx, runtime, 0x2DF138u, {item});
    }
    jal(rdram, ctx, runtime, 0x2E0DC0u, {ring});
    if (group == g.ld32(gp - 0x741C))
        g.st32(gp - 0x741C, g.ld32(gp - 0x7420));
    jal(rdram, ctx, runtime, 0x2DD418u, {group});
    retVoid(ctx);
}
