// 0x22AFA0 UnlinkIfLinked4(node): when node+4 is set: clears it and takes node out of its list (+8 next, +0xC the
// link pointing at it); returns node.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22AFA0, UnlinkIfLinked4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    if (g.ld32(node + 4) != 0)
    {
        const uint32_t next = g.ld32(node + 8), link = g.ld32(node + 0xC);
        g.st32(node + 4, 0);
        g.st32(link, next);
        const uint32_t next2 = g.ld32(node + 8), link2 = g.ld32(node + 0xC);
        g.st32(next2 + 4, link2);
    }
    setReg64(ctx, 2, reg64(ctx, 4)); // returns node (the whole register)
    retVoid(ctx);
}
