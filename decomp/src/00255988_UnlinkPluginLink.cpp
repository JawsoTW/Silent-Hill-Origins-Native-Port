// 0x255988 UnlinkPluginLink(owner, obj): takes obj's plugin link {owner, next, prev} (at obj + the plugin offset in
// the global at gp - 0x7A48) out of its list (prev->next = next, next->prev = prev) and clears it; returns owner.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255988, UnlinkPluginLink, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const uint32_t link = arg(ctx, 1) + g.ld32(reg(ctx, 28) - 0x7A48u);
    const uint32_t next = g.ld32(link + 4u), prev = g.ld32(link + 8u);
    g.st32(prev, next);
    const uint32_t next2 = g.ld32(link + 4u), prev2 = g.ld32(link + 8u);
    g.st32(next2 + 4u, prev2);
    g.st32(link, 0);
    g.st32(link + 8u, 0);
    g.st32(link + 4u, 0);
    setReg(ctx, 5, link);
    setReg(ctx, 4, prev);
    setReg(ctx, 6, next2);
    setReg(ctx, 3, prev2);
    return ret(ctx, owner);
}
